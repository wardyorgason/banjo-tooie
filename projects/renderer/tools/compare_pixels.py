#!/usr/bin/env python3
"""Compare two RGBA8 PNG render directories numerically, without showing images.

Reports six counts: total reference models, identical, within tolerance,
different, reference-only and converted-only. Ids are the PNG stems (asset
ids), sorted numerically. Exits 0 only when every reference model has a
converted counterpart that matches, and no converted-only file exists.
"""
import argparse
import os
import sys

import numpy as np
from PIL import Image

SKIP = {"contact_sheet.png"}


def pngs(directory):
    out = {}
    for name in os.listdir(directory):
        if name.endswith(".png") and name not in SKIP:
            out[name] = os.path.join(directory, name)
    return out


def id_of(name):
    try:
        return int(os.path.splitext(name)[0])
    except ValueError:
        return 0


def ids(names):
    return sorted(id_of(n) for n in names)


def read_rgba(path):
    return np.asarray(Image.open(path).convert("RGBA"), dtype=np.int16)


def main():
    ap = argparse.ArgumentParser(description=__doc__)
    ap.add_argument("reference", help="bt_view reference PNG directory")
    ap.add_argument("converted", help="converted-render PNG directory")
    ap.add_argument("--tolerance", type=int, default=1,
                    help="per-channel max difference counted as within tolerance")
    args = ap.parse_args()

    refs = pngs(args.reference)
    others = pngs(args.converted)

    identical = within = different = 0
    scores = []
    diff_ids, gbi_only, btm_only = [], [], []

    for name in refs:
        if name not in others:
            gbi_only.append(name)
            different += 1
            scores.append((float("inf"), name))
            continue
        a = read_rgba(refs[name])
        b = read_rgba(others[name])
        if a.shape != b.shape:
            different += 1
            diff_ids.append(name)
            scores.append((float("inf"), name))
            continue
        d = np.abs(a - b)
        mean = float(d.mean()) if d.size else 0.0
        scores.append((mean, name))
        if not d.any():
            identical += 1
        elif int(d.max()) <= args.tolerance:
            within += 1
        else:
            different += 1
            diff_ids.append(name)

    for name in others:
        if name not in refs:
            btm_only.append(name)

    total = len(refs)
    print(f"total={total} identical={identical} within_{args.tolerance}={within} "
          f"different={different} reference_only={len(gbi_only)} "
          f"converted_only={len(btm_only)}")
    if diff_ids:
        print("different ids:", " ".join(map(str, ids(diff_ids))))
    if gbi_only:
        print("reference-only ids:", " ".join(map(str, ids(gbi_only))))
    if btm_only:
        print("converted-only ids:", " ".join(map(str, ids(btm_only))))
    print("worst10 (mean_abs_channel_diff):")
    for score, name in sorted(scores, reverse=True)[:10]:
        print(f"{name} {score:.6f}")

    ok = (not gbi_only and not btm_only and different == 0 and within == 0)
    return 0 if ok else 1


if __name__ == "__main__":
    sys.exit(main())
