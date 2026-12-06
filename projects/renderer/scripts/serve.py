#!/usr/bin/env python3
"""Static file server for the bt-render web build.

Serves the repository root on 127.0.0.1 only, so web/smoke.html and
web/viewer.html can load build/web/*.js and *.wasm. Sends COOP/COEP headers,
which cross-origin-isolated WebAssembly builds need.

With --rom PATH the decompressed ROM is also served, as /rom, so the viewer
page can fetch it from the same origin. Nothing outside the served folders is
reachable, and the server listens on 127.0.0.1 only.

Usage:
    scripts/serve.py [--port N] [--root DIR] [--rom PATH]

Defaults: port 8093 (the model viewer's port), root = the repo root, no ROM.
Binds 127.0.0.1 only.
"""
import argparse
import functools
import http.server
import os
import socketserver
import sys

COOP = "same-origin"
COEP = "require-corp"

ROM_ROUTE = "/rom"


class Handler(http.server.SimpleHTTPRequestHandler):
    # Filled in by main(): the ROM bytes, or None when --rom was not given.
    rom_bytes = None

    def end_headers(self):
        self.send_header("Cross-Origin-Opener-Policy", COOP)
        self.send_header("Cross-Origin-Embedder-Policy", COEP)
        self.send_header("Cross-Origin-Resource-Policy", "same-origin")
        self.send_header("Cache-Control", "no-store")
        super().end_headers()

    def do_GET(self):
        if self.path.split("?", 1)[0] == ROM_ROUTE:
            self.serve_rom()
            return
        super().do_GET()

    def do_HEAD(self):
        if self.path.split("?", 1)[0] == ROM_ROUTE:
            self.serve_rom(body=False)
            return
        super().do_HEAD()

    def serve_rom(self, body=True):
        if self.rom_bytes is None:
            self.send_error(404, "no ROM was given (start with --rom PATH)")
            return
        self.send_response(200)
        self.send_header("Content-Type", "application/octet-stream")
        self.send_header("Content-Length", str(len(self.rom_bytes)))
        self.end_headers()
        if body:
            self.wfile.write(self.rom_bytes)

    def log_message(self, fmt, *args):
        sys.stderr.write("serve.py: " + (fmt % args) + "\n")


class Server(socketserver.TCPServer):
    allow_reuse_address = True


def main():
    parser = argparse.ArgumentParser(description="bt-render static file server (127.0.0.1 only)")
    parser.add_argument("--port", type=int, default=8093)
    parser.add_argument("--root", default=None,
                        help="directory to serve (default: the repo root)")
    parser.add_argument("--rom", default=None,
                        help="decompressed ROM to serve at /rom")
    args = parser.parse_args()

    root = args.root
    if root is None:
        root = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
    root = os.path.abspath(root)
    if not os.path.isdir(root):
        sys.stderr.write("serve.py: not a directory: %s\n" % root)
        return 2

    if args.rom is not None:
        rom_path = os.path.abspath(args.rom)
        if not os.path.isfile(rom_path):
            sys.stderr.write("serve.py: no such ROM: %s\n" % rom_path)
            return 2
        try:
            with open(rom_path, "rb") as f:
                Handler.rom_bytes = f.read()
        except OSError as e:
            sys.stderr.write("serve.py: cannot read %s: %s\n" % (rom_path, e))
            return 2

    handler = functools.partial(Handler, directory=root)
    with Server(("127.0.0.1", args.port), handler) as httpd:
        sys.stderr.write("serve.py: serving %s on http://127.0.0.1:%d/\n" % (root, args.port))
        if Handler.rom_bytes is not None:
            sys.stderr.write("serve.py: ROM at http://127.0.0.1:%d%s (%d bytes)\n"
                             % (args.port, ROM_ROUTE, len(Handler.rom_bytes)))
        sys.stderr.flush()
        try:
            httpd.serve_forever()
        except KeyboardInterrupt:
            sys.stderr.write("serve.py: stopping\n")
    return 0


if __name__ == "__main__":
    sys.exit(main())
