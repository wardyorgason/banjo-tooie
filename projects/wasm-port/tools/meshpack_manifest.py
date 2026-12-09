#!/usr/bin/env python3
"""Write manifest.json for a converted-model pack (the phase C mesh pack).

usage: python3 meshpack_manifest.py <dir>

The tool lists every *.btm file in <dir>, sorted by name. It writes
<dir>/manifest.json in the same form as the texture pack manifest:

    {"files": [{"file": "1500.btm"}, ...]}

The page fetches this file for ?phasec=1, and web_pre.js writes the pack
into MEMFS at /meshpack.
"""
import json
import os
import sys


def main():
    if len(sys.argv) != 2:
        print('usage: python3 meshpack_manifest.py <dir>', file=sys.stderr)
        return 2
    directory = sys.argv[1]
    if not os.path.isdir(directory):
        print('error: %s is not a folder' % directory, file=sys.stderr)
        return 1
    names = sorted(name for name in os.listdir(directory) if name.endswith('.btm'))
    manifest = {'files': [{'file': name} for name in names]}
    out_path = os.path.join(directory, 'manifest.json')
    with open(out_path, 'w') as handle:
        json.dump(manifest, handle)
    print('wrote %s with %d files' % (out_path, len(names)))
    return 0


if __name__ == '__main__':
    sys.exit(main())