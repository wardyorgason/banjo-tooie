#!/usr/bin/env python3
"""Filter jump-table entries out of asm data files for a NONMATCHING build.

Splat keeps the jump tables of core1/core2 functions in asm/data/<area>/*.rodata.s as
`.word .L8008E2E0` entries that point at labels inside the function's
asm/nonmatchings/.../<function>.s.  When the function is written as C in a NONMATCHING
build, its .s is no longer included, so the label is undefined and the link fails.

This tool copies each given .s file to <out-root>/<path> and replaces every
`.word .L<addr>` whose label is not defined by a GLOBAL_ASM function that is still
active in this build by `.word 0` (same size, so no later address moves).  A pragma is
active when it is outside `#ifndef NONMATCHING` (or inside `#ifdef NONMATCHING ... #else`),
or when its C file is in the exclude list (built without -DNONMATCHING).  The output is
only rewritten when its content changes, so make does not reassemble needlessly.

Usage: nm_jtbl_filter.py --exclude config/nonmatching_exclude.txt --src-root src --out-root build/us-nm FILE.s...
"""

import argparse
import os
import re
import sys

PRAGMA = re.compile(r'^\s*#\s*pragma\s+GLOBAL_ASM\(\s*"([^"]+)"\s*\)')
COND = re.compile(r'^\s*#\s*(ifdef|ifndef|if|elif|else|endif)\b\s*(.*)$')
LABEL = re.compile(r'\.L[0-9A-Fa-f]{8}\b')
WORD_LABEL = re.compile(r'(\.word\s+)(\.L[0-9A-Fa-f]{8})\b')


def active_pragmas(path, nonmatching):
    """GLOBAL_ASM paths that survive preprocessing of `path` (NONMATCHING defined or not).
    Only NONMATCHING conditionals are evaluated; any other #if is treated as taken."""
    out = []
    # stack of (parent_active, this_branch_active, is_nonmatching_cond)
    stack = []
    active = True
    with open(path, 'r', errors='replace') as f:
        for line in f:
            m = COND.match(line)
            if m:
                kind, arg = m.group(1), m.group(2).split('//')[0].split('/*')[0].strip()
                if kind in ('ifdef', 'ifndef'):
                    if arg == 'NONMATCHING':
                        val = nonmatching if kind == 'ifdef' else not nonmatching
                        stack.append((active, val, True))
                        active = active and val
                    else:
                        stack.append((active, True, False))
                elif kind == 'if':
                    stack.append((active, True, False))
                elif kind == 'elif':
                    if stack:
                        stack[-1] = (stack[-1][0], True, False)
                        active = stack[-1][0]
                elif kind == 'else':
                    if stack:
                        parent, val, nm = stack[-1]
                        if nm:
                            stack[-1] = (parent, not val, True)
                            active = parent and not val
                        # unknown #if: keep the else branch active too
                elif kind == 'endif':
                    if stack:
                        active = stack.pop()[0]
                continue
            if active:
                p = PRAGMA.match(line)
                if p:
                    out.append(p.group(1))
    return out


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('--exclude', required=True)
    ap.add_argument('--src-root', default='src')
    ap.add_argument('--out-root', required=True)
    ap.add_argument('files', nargs='+')
    args = ap.parse_args()

    excluded = set()
    if os.path.exists(args.exclude):
        with open(args.exclude) as f:
            for l in f:
                l = l.strip()
                if l and not l.startswith('#'):
                    excluded.add(os.path.normpath(l))

    texts = {}
    referenced = set()
    for fn in args.files:
        with open(fn, 'r', errors='surrogateescape') as f:
            texts[fn] = f.read()
        referenced.update(m.group(2) for m in WORD_LABEL.finditer(texts[fn]))

    defined = set()
    if referenced:
        for root, _, names in os.walk(args.src_root):
            for n in names:
                if not n.endswith('.c'):
                    continue
                p = os.path.join(root, n)
                nm = os.path.normpath(p) not in excluded
                for asm in active_pragmas(p, nm):
                    try:
                        with open(asm, 'r', errors='replace') as f:
                            defined.update(LABEL.findall(f.read()))
                    except OSError:
                        pass

    dropped = 0
    for fn, text in texts.items():
        def sub(m):
            nonlocal dropped
            if m.group(2) in defined:
                return m.group(0)
            dropped += 1
            return m.group(1) + '0'
        new = WORD_LABEL.sub(sub, text)
        out = os.path.join(args.out_root, fn)
        os.makedirs(os.path.dirname(out), exist_ok=True)
        old = None
        if os.path.exists(out):
            with open(out, 'r', errors='surrogateescape') as f:
                old = f.read()
        if old != new:
            with open(out, 'w', errors='surrogateescape') as f:
                f.write(new)
    print('nm_jtbl_filter: %d jump-table entries zeroed in %d files' % (dropped, len(texts)))
    return 0


if __name__ == '__main__':
    sys.exit(main())
