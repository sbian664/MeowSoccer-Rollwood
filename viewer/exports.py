"""Mac replay export settings and safe, paired TXT/CSV operations."""

import hashlib
import json
import os
from pathlib import Path
import re
import secrets
import subprocess
import tempfile
import threading
import unicodedata

DEFAULT = Path(__file__).resolve().parent / "matches"
CONFIG = Path.home() / "Library/Application Support/MeowSoccer/replay-export.json"
LOCK = threading.RLock()
PICKER = threading.Lock()
LIMIT = 8 * 1024 * 1024
# Only previously saved files or byte-identical imports get a rename handle.
bindings = {}


def directory():
    if CONFIG.exists():
        return Path(json.loads(CONFIG.read_text(encoding="utf-8"))["folder"])
    return DEFAULT


def check_folder(folder):
    if folder == DEFAULT:
        folder.mkdir(mode=0o700, exist_ok=True)
    if not folder.is_dir() or folder.resolve() != folder:
        raise ValueError("原导出文件夹不可用，请重新选择。")
    with tempfile.TemporaryFile(dir=folder):
        pass


def settings():
    folder = directory()
    return dict(folder=str(folder), default=str(DEFAULT))


def configure(value):
    if not isinstance(value, str) or not value.strip():
        raise ValueError("请选择已有文件夹或输入完整路径。")
    folder = Path(value.strip()).expanduser()
    if not folder.is_absolute() or not folder.is_dir():
        raise ValueError("请填写已有文件夹的绝对路径，也可用 ~/ 开头。")
    folder = folder.resolve()
    check_folder(folder)
    if folder == DEFAULT:
        CONFIG.unlink(missing_ok=True)
    else:
        CONFIG.parent.mkdir(mode=0o700, parents=True, exist_ok=True)
        with tempfile.NamedTemporaryFile(
            "w", dir=CONFIG.parent, delete=False, encoding="utf-8"
        ) as f:
            json.dump({"folder": str(folder)}, f, ensure_ascii=False)
        try:
            os.replace(f.name, CONFIG)
        finally:
            Path(f.name).unlink(missing_ok=True)
    return settings()


def choose():
    if not PICKER.acquire(blocking=False):
        raise ValueError("请先完成已打开的文件夹选择。")
    try:
        p = subprocess.run(
            [
                "/usr/bin/osascript",
                "-e",
                "activate",
                "-e",
                'return POSIX path of (choose folder with prompt "选择默认回放导出文件夹")',
            ],
            capture_output=True,
            text=True,
            timeout=120,
        )
    finally:
        PICKER.release()
    if p.returncode:
        if "-128" in p.stderr:
            return dict(cancelled=True)
        raise ValueError("未能打开系统选择器，请直接填写文件夹路径。")
    return dict(selected=str(Path(p.stdout.rstrip("\n"))))


def stem(name):
    if not isinstance(name, str):
        raise ValueError("请输入文件名。")
    name = re.sub(r"(?:\.txt)+$", "", name.strip(), flags=re.I).strip()
    name = unicodedata.normalize("NFC", name)
    if not name or name.startswith(".") or re.search(r'[\\/:*?"<>|\x00-\x1f\x7f]', name):
        raise ValueError("文件名不能为空、以点开头或包含路径及特殊符号。")
    if len(name.encode("utf-8")) > 240:
        raise ValueError("文件名太长，请缩短后重试。")
    return name


def replay_bytes(text):
    if not isinstance(text, str) or not re.match(r"^\s*SOCCER2V2-REPLAY\s+2\b", text):
        raise ValueError("只可导出足球回放。")
    raw = text.encode("utf-8")
    if len(raw) > LIMIT:
        raise ValueError("回放超过 8 MiB。")
    return raw


def read_regular(path, limit=LIMIT):
    if path.is_symlink() or not path.is_file() or path.stat().st_size > limit:
        raise ValueError("文件已变动，请重新导入。")
    return path.read_bytes()


def remember(path, raw, timing):
    key = secrets.token_urlsafe(24)
    bindings[key] = (
        path,
        hashlib.sha256(raw).digest(),
        hashlib.sha256(timing).digest() if timing is not None else None,
    )
    return dict(ref=key, saved=path.name, folder=str(path.parent), paired=timing is not None)


def locate(name, sha):
    # Only search the selected folder by exact name and digest, never enumerate it.
    if not isinstance(name, str) or not name.endswith(".txt"):
        return {}
    try:
        folder = directory()
        if folder.resolve() != folder:
            return {}
        path = folder / (stem(name) + ".txt")
        raw = read_regular(path)
        if not raw.startswith(b"SOCCER2V2-REPLAY 2") or hashlib.sha256(raw).hexdigest() != sha:
            return {}
        timing = None
        csv = path.with_suffix(".csv")
        if os.path.lexists(csv):
            timing = read_regular(csv, 1024 * 1024)
            if not timing.startswith(b"step,A1_us,A2_us,B1_us,B2_us\n"):
                return {}
            rows = timing.splitlines()[1:]
            if len(rows) != 1200 or any(not re.fullmatch(rb"\d+(?:,\d+){4}", row) for row in rows):
                return {}
        return remember(path, raw, timing)
    except (ValueError, OSError):
        return {}


def original(key):
    record = bindings.get(key)
    if not record:
        raise ValueError("记录已过期，请重新导入，或另存副本。")
    path, digest, clock = record
    if path.parent.resolve() != path.parent:
        raise ValueError("文件夹路径已变动，请重新导入。")
    raw = read_regular(path)
    timing = read_regular(path.with_suffix(".csv")) if clock else None
    if hashlib.sha256(raw).digest() != digest or (
        clock and hashlib.sha256(timing).digest() != clock
    ):
        raise ValueError("文件已被其他程序修改，已保留原件。请重新导入。")
    return path, raw, timing


def destination(folder, base, unique):
    for i in range(1, 10001):
        name = base if i == 1 else f"{base} ({i})"
        if not any(os.path.lexists(folder / (name + ext)) for ext in (".txt", ".csv")):
            return folder / (name + ".txt")
        if not unique:
            raise ValueError("已有同名 TXT 或 CSV，请换个名字。")
    raise ValueError("重名文件过多，请换个名字。")


def create(folder, base, raw, timing=None):
    check_folder(folder)
    target = destination(folder, stem(base), True)
    files = [(target, raw)]
    if timing is not None:
        files.insert(0, (target.with_suffix(".csv"), timing))
    created = []
    try:
        for path, data in files:
            with path.open("xb") as f:
                created.append(path)
                f.write(data)
                f.flush()
                os.fsync(f.fileno())
    except OSError:
        for path in created:
            path.unlink(missing_ok=True)
        raise
    return remember(target, raw, timing)


def rename(key, name):
    path, raw, timing = original(key)
    base = stem(name)
    if base == unicodedata.normalize("NFC", path.stem):
        return dict(ref=key, saved=path.name, folder=str(path.parent), paired=timing is not None)
    target = destination(path.parent, base, False)
    pairs = [(path, target)]
    if timing is not None:
        pairs.insert(0, (path.with_suffix(".csv"), target.with_suffix(".csv")))
    # Reserve both names exclusively, then replace only our own empty files.
    reserved, moved = [], []
    try:
        for _, new in pairs:
            with new.open("xb"):
                reserved.append(new)
        for old, new in pairs:
            os.replace(old, new)
            moved.append((old, new))
            reserved.remove(new)
    except OSError:
        for old, new in reversed(moved):
            os.replace(new, old)
        raise
    finally:
        for path in reserved:
            path.unlink(missing_ok=True)
    del bindings[key]
    return remember(target, raw, timing)


def auto_save(name, text, timing):
    with LOCK:
        raw = replay_bytes(text)
        try:
            return create(directory(), name, raw, timing.encode())
        except (OSError, ValueError) as exc:
            # Do not discard a completed match if a removable drive went away.
            if directory() == DEFAULT:
                raise exc
            return dict(create(DEFAULT, name, raw, timing.encode()), fallback=True)


def api(action, data):
    if action == "choose":
        return choose()
    with LOCK:
        if action == "settings":
            return settings()
        if action == "configure":
            return configure(data["folder"])
        if action == "locate":
            return locate(data["name"], data["sha"])
        if action == "rename":
            return rename(data["ref"], data["name"])
        if action == "save":
            folder = directory()
            if data.get("folder") != str(folder):
                raise ValueError("默认目录已在其他页面更改，请重新打开保存窗口。")
            if data.get("ref"):
                _, raw, timing = original(data["ref"])
                return create(folder, data["name"], raw, timing)
            return create(folder, data["name"], replay_bytes(data["text"]))
        raise ValueError("未知的导出操作。")
