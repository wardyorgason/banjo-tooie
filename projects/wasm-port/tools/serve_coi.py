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
MAX_POST = 256 * 1024
MAX_FILE = 64 * 1024 * 1024
LOG_LOCK = threading.Lock()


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
        # POST /log?s=<session> appends the body to LOG_DIR/<session>.log, so a
        # page can report its log without anyone copying it by hand.
        url = urllib.parse.urlparse(self.path)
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
