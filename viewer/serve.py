"""Serve the viewer, public ranked replays and local C++ matches on loopback."""

import argparse
import datetime
import gzip
import io
import json
import re
import secrets
import subprocess
import sys
import threading
import webbrowser
import zlib
from http.server import BaseHTTPRequestHandler, ThreadingHTTPServer
from pathlib import Path
from urllib.parse import urlsplit

TOKEN = secrets.token_hex(24)
LOCK = threading.Lock()
RANK_SLOTS = threading.BoundedSemaphore(3)
PAGE = Path(__file__).with_name("index.html")
LOCAL_MATCH = sys.platform == "darwin" and PAGE.with_name("duel.py").is_file()
LOCAL_EXPORT = sys.platform == "darwin" and PAGE.with_name("exports.py").is_file()
MAX_BYTES = 8 * 1024 * 1024
PUBLIC_ID = re.compile(r"m_[0-9a-f]{16}")
ORIGIN = "https://rank-origin.meowllm.top/api/rank/replays/"


def unpack(raw):
    if raw.startswith(b"\x1f\x8b"):
        with gzip.GzipFile(fileobj=io.BytesIO(raw)) as f:
            raw = f.read(MAX_BYTES + 1)
    if len(raw) > MAX_BYTES or not raw.startswith(b"SOCCER2V2-REPLAY 2"):
        raise ValueError("invalid replay")
    raw.decode("utf-8")
    if not re.fullmatch(rb"END \d+ \d+ [a-f0-9]{16}", raw.rstrip().splitlines()[-1]):
        raise ValueError("missing end")
    return raw


def ranked_replay(mid):
    if not PUBLIC_ID.fullmatch(mid):
        return 400, b"", ""
    filename = mid + ".txt.gz"
    status = 502
    try:
        response = subprocess.run(
            [
                "/usr/bin/curl",
                "-q",
                "--proto",
                "=https",
                "--silent",
                "--connect-timeout",
                "5",
                "--max-time",
                "14",
                "--max-filesize",
                str(MAX_BYTES),
                "--write-out",
                "%{http_code}",
                ORIGIN + filename,
            ],
            stdin=subprocess.DEVNULL,
            stdout=subprocess.PIPE,
            timeout=16,
        )
        raw, code = response.stdout[:-3], response.stdout[-3:]
        if response.returncode == 0 and code == b"200":
            return 200, unpack(raw), "rank"
        if code in (b"404", b"410", b"403", b"429"):
            status = int(code)
        elif response.returncode == 28:
            status = 504
    except subprocess.TimeoutExpired:
        status = 504
    except (OSError, ValueError, EOFError, zlib.error):
        pass
    return status, b"", ""


class Viewer(BaseHTTPRequestHandler):
    def ranked(self, mid):
        if (
            self.headers.get("Host") != f"127.0.0.1:{self.server.server_port}"
            or self.headers.get("X-Viewer-Token") != TOKEN
        ):
            self.send_error(401)
            return
        if not RANK_SLOTS.acquire(blocking=False):
            self.send_error(429)
            return
        try:
            status, data, source = ranked_replay(mid)
        finally:
            RANK_SLOTS.release()
        self.send_response(status)
        self.send_header("Content-Type", "text/plain; charset=utf-8")
        self.send_header("X-Replay-Source", source)
        self.send_header("Content-Length", str(len(data)))
        self.send_header("Cache-Control", "no-store")
        self.send_header("X-Content-Type-Options", "nosniff")
        self.end_headers()
        try:
            self.wfile.write(data)
        except (BrokenPipeError, ConnectionResetError):
            pass

    def do_POST(self):
        host = f"127.0.0.1:{self.server.server_port}"
        export = LOCAL_EXPORT and self.path.startswith("/export/")
        if (
            not (export or (LOCAL_MATCH and self.path == "/match"))
            or self.headers.get("Host") != host
            or self.headers.get("Origin") != "http://" + host
            or self.headers.get("X-Viewer-Token") != TOKEN
            or self.headers.get_content_type() != "application/json"
        ):
            self.send_error(403)
            return
        if not export and not LOCK.acquire(blocking=False):
            self.send_error(409)
            return
        try:
            import exports

            self.connection.settimeout(15)
            length = int(self.headers.get("Content-Length", "0"))
            limit = (
                72 * 1024 * 1024
                if not export
                else (16 * 1024 * 1024 if self.path == "/export/save" else 16384)
            )
            if not 0 < length <= limit:
                raise ValueError("请求大小超出范围。")
            data = json.loads(self.rfile.read(length))
            if not isinstance(data, dict):
                raise ValueError("请求格式无效。")
            if export:
                payload = exports.api(self.path[len("/export/") :], data)
            else:
                from duel import match

                text, timing = match(data)
                key = (
                    datetime.datetime.now().strftime("%Y%m%d-%H%M%S-%f")
                    + "-"
                    + str(int(data["seed"]))
                )
                payload = dict(text=text, **exports.auto_save(key, text, timing))
        except subprocess.TimeoutExpired:
            payload = dict(error="选择文件夹超时，请重试。" if export else "编译超时")
        except (
            KeyError,
            TypeError,
            ValueError,
            OSError,
            RuntimeError,
            subprocess.SubprocessError,
        ) as exc:
            payload = dict(error=str(exc)[:1800])
        finally:
            if not export:
                LOCK.release()
        body = json.dumps(payload, ensure_ascii=False).encode()
        self.send_response(200)
        self.send_header("Content-Type", "application/json; charset=utf-8")
        self.send_header("Content-Length", str(len(body)))
        self.send_header("Cache-Control", "no-store")
        self.end_headers()
        self.wfile.write(body)

    def do_HEAD(self):
        self.reply(body=False)

    def do_GET(self):
        if self.path.startswith("/ranked/"):
            self.ranked(self.path[len("/ranked/") :])
            return
        self.reply(body=True)

    def reply(self, body):
        if urlsplit(self.path).path not in ("/", "/index.html"):
            self.send_error(404)
            return
        data = PAGE.read_bytes().replace(b"__LOCAL_TOKEN__", TOKEN.encode())
        data = data.replace(b"__LOCAL_MATCH__", b"yes" if LOCAL_MATCH else b"no")
        data = data.replace(b"__LOCAL_EXPORT__", b"yes" if LOCAL_EXPORT else b"no")
        self.send_response(200)
        self.send_header("Content-Type", "text/html; charset=utf-8")
        self.send_header("Content-Length", str(len(data)))
        self.send_header("Content-Security-Policy", "frame-ancestors 'none'; object-src 'none'")
        self.send_header("Cache-Control", "no-store")
        self.send_header("X-Content-Type-Options", "nosniff")
        self.send_header("Referrer-Policy", "no-referrer")
        self.end_headers()
        if body:
            self.wfile.write(data)

    def log_request(self, *args):
        pass  # No request history.


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description="MeowArena 回放室")
    parser.add_argument("--port", type=int, default=8713)
    parser.add_argument("--open", action="store_true", help="在默认浏览器打开")
    args = parser.parse_args()
    with ThreadingHTTPServer(("127.0.0.1", args.port), Viewer) as server:
        url = f"http://127.0.0.1:{server.server_port}/"
        print(f"MeowArena  {url}   Ctrl+C 退出", flush=True)
        if args.open:
            webbrowser.open(url)
        try:
            server.serve_forever()
        except KeyboardInterrupt:
            pass
