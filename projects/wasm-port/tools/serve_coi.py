"""Serve one folder on 127.0.0.1 with the COOP/COEP headers wasm threads need.

usage: python3 serve_coi.py <folder> <port>
"""
import functools
import http.server
import os
import re
import sys
import threading
import time
import urllib.parse

LOG_DIR = '/home/ward/source/bt-bench/tmp/weblog'
CAPTURE_DIR = '/home/ward/source/bt-bench/tmp/webcap'
MAX_POST = 256 * 1024
MAX_FILE = 64 * 1024 * 1024
CAPTURE_MAX_FILE = 16 * 1024 * 1024
CAPTURE_MAX_SESSION = 512 * 1024 * 1024
LOG_LOCK = threading.Lock()
CAPTURE_LOCK = threading.Lock()


def handle_capture(handler, query, root=CAPTURE_DIR):
    """Write one validated capture file; separated so tests need no server."""
    values = urllib.parse.parse_qs(query, keep_blank_values=True)
    session = values.get('s', [''])[0]
    cap = values.get('cap', [''])[0]
    name = values.get('file', [''])[0]
    def valid_name(value):
        return re.fullmatch(r'[A-Za-z0-9_.-]{1,64}', value) is not None and value not in ('.', '..') and '..' not in value
    if not all(valid_name(value) for value in (session, cap, name)):
        handler.send_error(400, 'invalid capture path')
        return
    length_text = handler.headers.get('Content-Length') or '0'
    try:
        length = int(length_text)
    except ValueError:
        handler.send_error(400, 'invalid content length')
        return
    if length <= 0 or length > CAPTURE_MAX_FILE:
        handler.send_error(413, 'capture file must be 1..16777216 bytes')
        return
    body = handler.rfile.read(length)
    if len(body) != length:
        handler.send_error(400, 'incomplete capture file')
        return
    session_dir = os.path.join(root, session)
    path = os.path.join(session_dir, cap, name)
    with CAPTURE_LOCK:
        os.makedirs(root, exist_ok=True)
        if os.path.islink(session_dir):
            handler.send_error(400, 'capture session path is not a directory')
            return
        os.makedirs(session_dir, exist_ok=True)
        cap_dir = os.path.join(session_dir, cap)
        if os.path.islink(cap_dir):
            handler.send_error(400, 'capture cap path is not a directory')
            return
        os.makedirs(cap_dir, exist_ok=True)
        if os.path.islink(path):
            handler.send_error(400, 'capture file path is not a regular file')
            return
        total = 0
        for base, _, files in os.walk(session_dir):
            for existing in files:
                total += os.path.getsize(os.path.join(base, existing))
        old_size = os.path.getsize(path) if os.path.exists(path) else 0
        if total - old_size + length > CAPTURE_MAX_SESSION:
            handler.send_error(413, 'capture session exceeds 512 MiB')
            return
        with open(path, 'wb') as output:
            output.write(body)
    handler.send_response(204)
    handler.end_headers()


class Handler(http.server.SimpleHTTPRequestHandler):
    extensions_map = dict(http.server.SimpleHTTPRequestHandler.extensions_map)
    extensions_map.update({'.wasm': 'application/wasm', '.js': 'text/javascript'})

    def end_headers(self):
        self.send_header('Cross-Origin-Opener-Policy', 'same-origin')
        self.send_header('Cross-Origin-Embedder-Policy', 'require-corp')
        self.send_header('Cross-Origin-Resource-Policy', 'same-origin')
        self.send_header('Cache-Control', 'no-store')
        super().end_headers()

    def list_directory(self, path):
        self.send_error(404)
        return None

    def do_POST(self):
        url = urllib.parse.urlparse(self.path)
        if url.path == '/capture':
            handle_capture(self, url.query)
            return
        # POST /log?s=<session> appends the body to LOG_DIR/<session>.log, so a
        # page can report its log without anyone copying it by hand.
        if url.path != '/log':
            self.send_error(404)
            return
        session = urllib.parse.parse_qs(url.query).get('s', ['default'])[0]
        if not re.fullmatch(r'[A-Za-z0-9_-]{1,64}', session):
            self.send_error(400)
            return
        length = int(self.headers.get('Content-Length') or 0)
        if length <= 0 or length > MAX_POST:
            self.send_error(413)
            return
        body = self.rfile.read(length).decode('utf-8', 'replace')
        os.makedirs(LOG_DIR, exist_ok=True)
        path = os.path.join(LOG_DIR, session + '.log')
        with LOG_LOCK:
            if os.path.exists(path) and os.path.getsize(path) > MAX_FILE:
                self.send_error(507)
                return
            with open(path, 'a', encoding='utf-8') as f:
                stamp = time.strftime('%H:%M:%S')
                for line in body.splitlines():
                    f.write('%s %s\n' % (stamp, line))
        self.send_response(204)
        self.end_headers()


def main():
    folder, port = sys.argv[1], int(sys.argv[2])
    handler = functools.partial(Handler, directory=folder)
    http.server.ThreadingHTTPServer.allow_reuse_address = True
    with http.server.ThreadingHTTPServer(('127.0.0.1', port), handler) as httpd:
        print('serving %s on http://127.0.0.1:%d/' % (folder, port), flush=True)
        httpd.serve_forever()


if __name__ == '__main__':
    main()
