#!/usr/bin/env python3
"""DEC-107 diagnosis: explain the gate's texpack misses with raw counters.

Joins three raw logs:
  dec107-miss-trace.log  TEXPACK-MISS lines (renderer, BT_TEXPACK_TRACE=1)
  dec107-pairs.log       TEXDUMP-PAIR lines (bt_texdump, temporary diagnostic)
and reports one category per miss with counts, plus a sample of each.
"""
import re
import collections
import sys

BASE = "/home/ward/source/bt-bench/tmp/render/t7/"

pairs = collections.defaultdict(list)
with open(BASE + "dec107-pairs.log") as f:
    for line in f:
        m = re.match(r"TEXDUMP-PAIR off=(0x[0-9a-f]+) key=(\w+) "
                     r"r=(\d)(\d) l=(\d)(\d) w=(\d+) h=(\d+)", line.strip())
        if m:
            off, rk, rf, rs, lf, ls, w, h = m.groups()
            pairs[off].append((rk, rf + rs, lf + ls, int(w), int(h)))

misses = []
with open(BASE + "dec107-miss-trace.log") as f:
    for line in f:
        m = re.match(r"TEXPACK-MISS key=(\w+) off=(\d+) fmt=(\d+) siz=(\d+) "
                     r"w=(\d+) h=(\d+) tlut=(\d+)", line.strip())
        if m:
            k, off, fmt, siz, w, h, tlut = m.groups()
            misses.append((k, hex(int(off)), fmt + siz, int(w), int(h)))

print("export pair offsets: %d" % len(pairs))
print("renderer misses: %d" % len(misses))

agg = collections.Counter()
samples = collections.defaultdict(list)
for k, off, fs, w, h in misses:
    cand = pairs.get(off, [])
    has_render = any(rk == k for rk, rd, ld, w2, h2 in cand)
    has_load = any(ld == fs and w2 == w and h2 == h for rk, rd, ld, w2, h2 in cand)
    if has_render and not has_load:
        cat = ("render-key exported at this offset, but the export's "
               "load-tile fmt/siz/size differs from the draw's")
    elif has_render:
        cat = "render-key exported with same fmt/siz/size (pack lacks the file?)"
    elif has_load:
        cat = "load-key exported, render key differs (tile mismatch)"
    elif cand:
        cat = "offset exported only with other sizes/formats"
    else:
        cat = "offset never exported by pairing A"
    agg[cat] += 1
    if len(samples[cat]) < 5:
        samples[cat].append("key=%s off=%s %s %dx%d" % (k, off, fs, w, h))

for cat, n in agg.most_common():
    print("%5d  %s" % (n, cat))
    for s in samples[cat]:
        print("        e.g. %s" % s)