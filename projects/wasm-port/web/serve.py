#!/usr/bin/env python3
"""Local static server for the Banjo-Tooie WebAssembly build.

Serves index.html, audio_worklet.js and the build output (bt_web.js / bt_web.wasm from
../game-build) with the cross-origin isolation headers that SharedArrayBuffer
(and so wasm threads) need:

    Cross-Origin-Opener-Policy: same-origin
    Cross-Origin-Embedder-Policy: require-corp

GET /rom.z64 streams the decomp build's decompressed ROM from a local path
(default below, or --rom) so it never has to be copied anywhere.  The server
listens on 127.0.0.1 only.

Usage (in WSL):  python3 /home/ward/source/bt-bench/wasm/web/serve.py [--port 8080] [--rom PATH]
Then open http://localhost:8080/ in the browser.
"""
import argparse
import http.server
import os
import socketserver

HERE = os.path.dirname(os.path.abspath(__file__))
BUILD = os.path.normpath(os.path.join(HERE, '..', 'game-build'))
DEFAULT_ROM = '/home/ward/source/bt-bench/wasm/game/rom/banjotooie_decompressed.z64'

# Files served from the build directory; everything else comes from HERE.
BUILD_FILES = {'bt_web.js', 'bt_web.wasm', 'bt_web.wasm.map', 'bt_web.worker.js'}
# Files served from this directory besides index.html.
WEB_FILES = {'audio_worklet.js'}


class Handler(http.server.SimpleHTTPRequestHandler):
    rom_path = DEFAULT_ROM

    extensions_map = dict(http.server.SimpleHTTPRequestHandler.extensions_map)
    extensions_map.update({'.wasm': 'application/wasm', '.js': 'text/javascript'})

    def end_headers(self):
        self.send_header('Cross-Origin-Opener-Policy', 'same-origin')
        self.send_header('Cross-Origin-Embedder-Policy', 'require-corp')
        self.send_header('Cross-Origin-Resource-Policy', 'same-origin')
        self.send_header('Cache-Control', 'no-store')
        super().end_headers()

    def translate_path(self, path):
        name = path.split('?', 1)[0].split('#', 1)[0].lstrip('/')
        if name == 'rom.z64':
            return self.rom_path
        if name in BUILD_FILES:
            return os.path.join(BUILD, name)
        if name in WEB_FILES:
            return os.path.join(HERE, name)
        if name in ('', 'index.html'):
            return os.path.join(HERE, 'index.html')
        # Nothing else is served (no directory listings, no other files).
        return os.path.join(HERE, '__not_found__')

    def log_message(self, fmt, *args):
        print('%s %s' % (self.address_string(), fmt % args))


def main():
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument('--port', type=int, default=8080)
    parser.add_argument('--rom', default=None, help='path of banjotooie_decompressed.z64')
    parser.add_argument('--variant', choices=('matching', 'nm'), default='matching',
                        help='nm: serve ../game-build-nm and the NONMATCHING ROM (wasm/variants/nm/rom)')
    args = parser.parse_args()
    global BUILD
    if args.variant == 'nm':
        BUILD = os.path.normpath(os.path.join(HERE, '..', 'game-build-nm'))
        if args.rom is None:
            args.rom = os.path.normpath(os.path.join(HERE, '..', 'variants', 'nm', 'rom', 'banjotooie_decompressed.z64'))
    if args.rom is None:
        args.rom = DEFAULT_ROM
    Handler.rom_path = args.rom
    if not os.path.isfile(args.rom):
        print('note: ROM not found at %s; the page can still load one with its file picker' % args.rom)
    for name in ('bt_web.js', 'bt_web.wasm'):
        if not os.path.isfile(os.path.join(BUILD, name)):
            print('note: %s is missing; build it with: cd %s && make bt_web' % (name, BUILD))

    socketserver.TCPServer.allow_reuse_address = True
    with http.server.ThreadingHTTPServer(('127.0.0.1', args.port), Handler) as httpd:
        print('Serving on http://localhost:%d/ (Ctrl+C to stop)' % args.port)
        try:
            httpd.serve_forever()
        except KeyboardInterrupt:
            pass


if __name__ == '__main__':
    main()
