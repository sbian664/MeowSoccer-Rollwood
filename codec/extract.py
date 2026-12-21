"""Recover the exact inference weights in the deployed C++ layout."""

import hashlib, json
from pathlib import Path
import numpy as np
from tensors import pattern, weights
from route import route

ROOT = Path(__file__).resolve().parent.parent


def extract():
    src = (ROOT / "src/MS9.cpp").read_text(encoding="utf-8")
    report = json.loads((ROOT / "reports/MS9-pack.json").read_text())["verified"]
    data = {}
    for i, m in enumerate(pattern.finditer(src)):
        w, b = weights(m)
        data[f"layer_{i:02d}_w"] = w
        data[f"layer_{i:02d}_b"] = b
    data["route"] = np.array(route(src, 16)["values"], dtype="<u4").view("<f4")
    digest = hashlib.sha256(
        b"".join(x.astype("<f4", copy=False).tobytes() for x in data.values())
    ).hexdigest()
    if digest != report["decoded_sha256"] or sum(x.size for x in data.values()) != report["values"]:
        raise ValueError("decoded weight mismatch")
    return data


if __name__ == "__main__":
    params = extract()
    dest = ROOT / "build/MS9.npz"
    dest.parent.mkdir(exist_ok=True)
    np.savez_compressed(dest, **params)
    print(
        dest,
        len(params) // 2,
        "layers + route",
        sum(x.size for x in params.values()),
        "float32 values",
    )
