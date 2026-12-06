#!/usr/bin/env python3
"""Static file server for the bt-render web build.

Serves the repository root on 127.0.0.1 only, so web/smoke.html can load
build/web/bt_smoke.js and build/web/bt_smoke.wasm. Sends COOP/COEP headers,
which cross-origin-isolated WebAssembly builds need.

Usage:
    scripts/serve.py [--port N] [--root DIR]

Defaults: port 8093 (the model viewer's port), root = the repo root.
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


class Handler(http.server.SimpleHTTPRequestHandler):
    def end_headers(self):
        self.send_header("Cross-Origin-Opener-Policy", COOP)
        self.send_header("Cross-Origin-Embedder-Policy", COEP)
        self.send_header("Cross-Origin-Resource-Policy", "same-origin")
        self.send_header("Cache-Control", "no-store")
        super().end_headers()

    def log_message(self, fmt, *args):
        sys.stderr.write("serve.py: " + (fmt % args) + "\n")


class Server(socketserver.TCPServer):
    allow_reuse_address = True


def main():
    parser = argparse.ArgumentParser(description="bt-render static file server (127.0.0.1 only)")
    parser.add_argument("--port", type=int, default=8093)
    parser.add_argument("--root", default=None,
                        help="directory to serve (default: the repo root)")
    args = parser.parse_args()

    root = args.root
    if root is None:
        root = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
    root = os.path.abspath(root)
    if not os.path.isdir(root):
        sys.stderr.write("serve.py: not a directory: %s\n" % root)
        return 2

    handler = functools.partial(Handler, directory=root)
    with Server(("127.0.0.1", args.port), handler) as httpd:
        sys.stderr.write("serve.py: serving %s on http://127.0.0.1:%d/\n" % (root, args.port))
        sys.stderr.flush()
        try:
            httpd.serve_forever()
        except KeyboardInterrupt:
            sys.stderr.write("serve.py: stopping\n")
    return 0


if __name__ == "__main__":
    sys.exit(main())
