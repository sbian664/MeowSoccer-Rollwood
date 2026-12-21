"""Early route labels and grouped augmentation. Independent of the MS9 support head.
outcomes: [positions, 6 routes, 4 defenses, 10 outcome fields].
features: [positions, 6 routes, 96 route features]. Only labels use informed replies.
"""

import torch
from torch.nn import functional as F
from torch import nn

GOAL, LENGTH, STOP, US, THEM, WHO, SECOND_TOUCH, THIRD_TOUCH, COLLISION, ENTER = range(10)


def strict(y):
    won = (y[..., GOAL] == 1).float()
    loss = (y[..., GOAL] < 0).float()
    first = (y[..., THEM] >= 0) & ((y[..., US] < 0) | (y[..., THEM] <= y[..., US]))
    second = (y[..., THEM] >= 0) & ((y[..., SECOND_TOUCH] < 0) | (y[..., THEM] <= y[..., SECOND_TOUCH]))
    steps = y[..., LENGTH].clamp(max=120.0) / 40.0
    return torch.stack([loss, first.float(), second.float(), steps * won, won], -1)


def mix(y, profile):
    valid = y[..., 0] + y[..., 4]
    w = valid * valid.new_tensor(profile)
    w = w / w.sum(-1, keepdim=True).clamp_min(0.001)
    return (y * w.unsqueeze(-1)).sum(-2)


def value(z):
    return -(z[..., :3].sigmoid() * z.new_tensor([3.0, 0.30, 0.32])).sum(-1) - z[..., 3]


def objective(z, y):
    # Censored rows have neither a win nor a loss. A time difference exists only if both win.
    valid = (y[..., 0] + y[..., 4]).clamp(0, 1)
    w = y[..., 4]
    cls = F.binary_cross_entropy_with_logits(z[..., :3], y[..., :3], reduction="none").sum(-1)
    t = y[..., 3] / w.clamp_min(0.001)
    err = F.smooth_l1_loss(z[..., 3], t, beta=0.4, reduction="none")

    def diff(x):
        return x - x[:, :1, :]

    u = diff(z[..., :3].sigmoid())
    true = diff(y[..., :3])
    dw = diff(z[..., 3:4] - t.unsqueeze(-1)).squeeze(-1)
    pairs = (u - true).square().sum(-1) + w * w[:, :1] * F.smooth_l1_loss(
        dw, torch.zeros_like(dw), reduction="none"
    )
    loss = ((cls + 0.65 * w * err) * valid).sum() / valid.sum().clamp_min(1.0)
    pair = (pairs[:, 1:] * valid[:, 1:] * valid[:, :1]).mean()
    return loss + 1.5 * pair, loss, pair


def tables(dim, views, device):
    ix = torch.arange(dim).repeat(views, 1)
    sign = torch.ones(views, dim)
    for k in range(views):

        def swap(a, b, n=1):
            ix[k, a : a + n] = torch.arange(b, b + n)
            ix[k, b : b + n] = torch.arange(a, a + n)

        if k & 1:
            odd = [1, 3, 5, 7, 10, 12, 15, 17, 20, 22, 25, 28, 41, 43, 47, 53, 55]
            if dim >= 96:
                odd.extend([67, 69, 71, 73, 77, 82, 84, 86, 88, 90, 92, 94])
            else:
                odd.append(69)
            sign[k, odd] = -1
            swap(58, 59)
            swap(60, 62, 2)
        if k & 2:
            swap(4, 9, 5)
            swap(36, 37)
            swap(38, 39)
            if dim >= 96:
                swap(66, 68, 2)
                swap(78, 79)
                swap(81, 83, 2)
                swap(85, 87, 2)
        if k & 4:
            swap(14, 19, 5)
            swap(24, 27, 3)
    return ix.to(device), sign.to(device)


def transform(x, kind, t):
    idx, sg = t
    order = idx.index_select(0, kind).unsqueeze(1).expand(-1, x.shape[1], -1)
    return x.gather(2, order) * sg.index_select(0, kind).unsqueeze(1)


def augment(x, prior):
    # Normalize inputs with geometry, not fitted moments. First row is the executable reference.
    qx = x[..., 0] * 1.5 + x[..., 46]
    qy = x[..., 1] + x[..., 47]
    d = ((1.5 - qx) ** 2 + qy**2).sqrt()
    extra = torch.stack(
        (
            prior / 60,
            d,
            qx,
            qy,
            x[..., 36] * x[..., 38] + x[..., 37] * x[..., 39],
            x[..., 48].minimum(x[..., 51]),
        ),
        -1,
    )
    return torch.cat((x[..., :66], extra), -1).clamp(-4, 4)


def describe(raw, prior, wide):
    x = augment(raw, prior)
    if not wide:
        return x

    # Map into a frame relative to the current ball. Only invariant scalars
    # follow the 72 legacy fields. Permuting a whole branch group is lossless.
    def norm(v):
        return torch.linalg.vector_norm(v, dim=-1)

    def dot(a, b):
        return (a * b).sum(-1)

    def unit(v):
        return v / norm(v).clamp_min(0.001)[..., None]

    drift = [0.0]
    for _ in range(48):
        drift.append(1.0 + 0.9 * drift[-1])
    k = (x[..., 45] * 30).round().long().clamp(1, 48)
    dr = x.new_tensor(drift)[k]
    reach = 394.5 * (k - 0.9 * dr)
    q = x[..., 46:48] * 4000.0
    goal = torch.stack((6000.0 * (1 - x[..., 0]), -4000.0 * x[..., 1]), -1)
    g = goal - q
    center = lambda i: x[..., i : i + 2] * 4000.0 + x[..., i + 2 : i + 4] * 400.0 * dr[..., None]
    p0, p1, e0, e1 = [center(i) for i in (4, 9, 14, 19)]
    take = x[..., 38:39] > 0.5
    c = torch.where(take, p0, p1)
    b = torch.where(take, p1, p0)
    velocity = torch.where(take, x[..., 6:8], x[..., 11:13])
    r = q - c

    def nearest(v):
        return torch.minimum(norm(v - e0), norm(v - e1))

    def lane(end, e):
        v = end - q
        f = (dot(e - q, v) / (dot(v, v).clamp_min(1.0))).clamp(0.0, 1.0)
        return norm(q + v * f[..., None] - e)

    def margin(t):
        return torch.minimum(lane(t, e0), lane(t, e1))

    launch = x[..., 40:42]
    qbase = norm(q)
    dist = norm(g)
    partner = norm(b - q)
    # Scalar projections, depths, separation, and remaining room for a second leg.
    z = [
        (nearest(q) - reach - 500.0) / 500.0,
        (nearest(b) - reach - 500.0) / 750.0,
        (norm(r) - reach - 500.0) / 250.0,
        norm(r) / 2000.0,
        nearest(c) / 1800.0,
        partner / 4000.0,
        (b[..., 0] - q[..., 0]) / 4000.0,
        torch.abs(b[..., 1] - q[..., 1]) / 3000.0,
        dot(unit(g), unit(b - q)),
        margin(goal) / 1000.0,
        margin(b) / 1000.0,
        dot(unit(r), unit(g)),
        dot(velocity, unit(g)),
        dot(velocity, unit(r)),
        dot(unit(launch), unit(g)),
        norm(launch),
        qbase / 5000.0,
        (norm(goal) - dist) / 2000.0,
        (norm(goal - b) - dist) / 3000.0,
        (4000.0 - torch.abs(g[..., 1])) / 1500.0,
        (4000.0 - torch.abs((goal - b)[..., 1])) / 1500.0,
        (x[..., 49] - x[..., 48]) * 2,
        x[..., 48] * 5,
        x[..., 49] * 5,
    ]
    return torch.cat((x, torch.stack(z, -1).clamp(-4, 4)), -1)


def views(dim, device):
    ix, sg = tables(72, 8, device)
    if dim > 72:
        ix = torch.cat((ix, torch.arange(72, dim, device=device).expand(8, -1)), -1)
        sg = torch.cat((sg, sg.new_ones(8, dim - 72)), -1)
    return ix, sg


class Ranker(nn.Module):
    def __init__(self, width=96):
        super().__init__()
        self.net = nn.Sequential(
            nn.Linear(width, 64), nn.ReLU(), nn.Linear(64, 32), nn.ReLU(), nn.Linear(32, 4)
        )

    def forward(self, x):
        return self.net(x)


def score(x, z):
    return 0.55 * 40 * value(z) + 0.45 * 60 * x[..., 66]


# Each view applies to all sibling actions at once. A failed reflection check
# removes the vertical reflection bit for this group, preserving relabeling.
def batch(features, outcomes, kind, allow_y):
    if features.shape[-1] != 96 or outcomes.shape != (*features.shape[:2], 4, 10):
        raise ValueError("Early route schema expected")
    view = torch.where(allow_y, kind, kind & ~1)
    x = transform(features, view, views(96, features.device))
    labels = mix(strict(outcomes), (0.60, 0.0, 0.0, 0.40))
    return x, labels


def smoke():
    # Synthetic arithmetic check. A censored defense carries no target mass.
    raw = torch.zeros(8, 6, 81)
    raw[:, :, 38] = 1.0
    x = describe(raw, torch.zeros(8, 6), True)
    out = torch.full((8, 6, 4, 10), -1.0)
    out[..., LENGTH] = 40.0
    out[:, :, 0, GOAL] = 1.0
    out[:, 1, 3, GOAL] = 0.0
    k = torch.arange(8)
    alt, y = batch(x, out, k, torch.ones(8, dtype=torch.bool))
    assert torch.equal(x, transform(alt, k, views(96, x.device)))
    assert torch.allclose(y[:, 0, 4], torch.full((8,), 0.6))
    assert (y[:, 1, 4] == 1.0).all()
    pred = Ranker()(alt)
    loss = objective(pred, y)[0]
    assert torch.isfinite(loss) and torch.isfinite(score(alt, pred)).all()
    loss.backward()
    print("Grouped route transforms and labels OK")


if __name__ == "__main__":
    smoke()
