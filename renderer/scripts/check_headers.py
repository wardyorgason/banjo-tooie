"""Compare include/texdec.h, include/btasset.h and include/gbi_decode.h with the
code blocks in RENDERER-PHASE0.md. Include guards, <stdint.h>/<stddef.h> and the
file banner comment are ignored (the lead approved those additions).

Usage: python3 scripts/check_headers.py [path/to/RENDERER-PHASE0.md]
"""
import difflib
import os
import re
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
REPO = os.path.dirname(HERE)
PLAN = sys.argv[1] if len(sys.argv) > 1 else \
    "/mnt/c/Users/wardy/source/banjo-tooie/decomp-work/RENDERER-PHASE0.md"
plan = open(PLAN, encoding='utf-8').read()

def block_after(heading):
    i = plan.index(heading)
    j = plan.index('```c', i)
    k = plan.index('```', j + 3)
    return plan[j + 4:k].strip('\n')

GUARDS = {
    '#endif /* BTREND_TEXDEC_H */',
    '#endif /* BTREND_BTASSET_H */',
    '#endif /* BTREND_GBI_DECODE_H */',
    '#endif /* BTREND_BT_GFX_H */',
}
BANNERS = (
    '/* texdec: N64 texture decoders. C99. */',
    '/* btasset: Banjo-Tooie ROM asset table',
    '/* gbi_decode: F3DEX2 display-list subset',
    '/* bt_gfx: small C renderer API',
)

def norm(text, is_header):
    out = []
    for line in text.split('\n'):
        s = line.rstrip()
        if is_header:
            if s.startswith('#ifndef BTREND_') or s.startswith('#define BTREND_'):
                continue
            if s in GUARDS:
                continue
            if re.match(r'#include <(stdint|stddef)\.h>', s):
                continue
            if any(s.startswith(b) for b in BANNERS):
                continue
        out.append(s)
    # drop leading/trailing blank lines
    while out and out[0] == '':
        out.pop(0)
    while out and out[-1] == '':
        out.pop()
    return '\n'.join(out)

ok = True
for hf, hh in [('include/texdec.h', '### `include/texdec.h`'),
               ('include/btasset.h', '### `include/btasset.h`'),
               ('include/gbi_decode.h', '### `include/gbi_decode.h`')]:
    p = norm(block_after(hh), False)
    h = norm(open(REPO + '/' + hf, encoding='utf-8').read(), True)
    status = 'MATCH' if p == h else 'DIFF'
    print(f'{hf}: {status}')
    if p != h:
        ok = False
        for line in difflib.unified_diff(p.split('\n'), h.split('\n'),
                                         fromfile='plan', tofile=hf, lineterm=''):
            print(line)

sys.exit(0 if ok else 1)
