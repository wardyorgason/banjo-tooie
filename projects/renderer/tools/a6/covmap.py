#!/usr/bin/env python3
"""DEC-90: WHERE do the two renderers disagree on coverage? (numbers only)

compare.py reports %cov 23.2-24.2 on every intro capture cap_300..cap_3000.
This script describes the shape of that mismatched area as numbers, per
capture, without anyone looking at the images:

  1. the bounding box (x0, y0, x1, y1) of the mismatched pixels, in the
     304x228 comparison space (x1/y1 exclusive, same convention as the
     side-A VI rect);
  2. how many mismatched pixels have content on side A only (GLideN64 draws,
     bt_replay is near-black) and on side B only (the reverse);
  3. a row profile: mismatched-pixel counts per 8-row band, one line;
  4. the same per 8-column band.

Everything that decides WHICH pixels are compared is imported from
compare.py (paths, VI frame matching, side-A picture rect, BOX resize,
side-B crop, flip choice, the BLACK threshold in the coverage test), so the
two scripts cannot drift apart. The coverage mask is the one compare.metrics
uses: a pixel has "content" when its max channel is > compare.BLACK.

The headline variant is Bcrop (side-B top-left 304x228): the better of
compare.py's two side-B variants (median mean-abs-diff 58.58 vs 71.10).
For reference each capture also prints Bstretch's %cov and mismatch bbox.

Edge case: a capture with no mismatched pixels prints "none" instead of a
bounding box and profiles.
"""
import glob
import os
import sys

import numpy as np
from PIL import Image

import compare

BAND = 8   # rows / columns per profile band


def pick_flip(a_rect, b_target):
    """-> (flip name, flipped side-A array) exactly as compare.best_flip
    chooses it (lowest mean channel diff; ties keep the earlier candidate)."""
    cands = {"none": a_rect, "vert": a_rect[::-1, :, :],
             "horiz": a_rect[:, ::-1, :], "both": a_rect[::-1, ::-1, :]}
    best = min(cands,
               key=lambda k: compare.metrics(cands[k], b_target)[0].mean())
    return best, cands[best]


def cov_stats(a, b):
    """-> (mask, %cov, a_only, b_only) using compare.py's coverage test.

    ca/cb True = near-black on that side (no content), so a mismatched
    pixel with content on A only has ca False, cb True.
    """
    ca = a.max(axis=2) <= compare.BLACK
    cb = b.max(axis=2) <= compare.BLACK
    mask = ca != cb
    return (mask, float(mask.mean() * 100.0),
            int((mask & cb).sum()), int((mask & ca).sum()))


def bbox(mask):
    """-> "(x0,y0,x1,y1) w=.. h=.." or "none" (x1/y1 exclusive)."""
    rows = np.flatnonzero(mask.any(axis=1))
    cols = np.flatnonzero(mask.any(axis=0))
    if rows.size == 0:
        return "none"
    x0, x1 = int(cols[0]), int(cols[-1]) + 1
    y0, y1 = int(rows[0]), int(rows[-1]) + 1
    return "(%d,%d,%d,%d) w=%d h=%d" % (x0, y0, x1, y1, x1 - x0, y1 - y0)


def band_profile(mask, axis):
    """-> [count per 8-row (axis=0) / 8-column (axis=1) band]."""
    n = mask.shape[axis]
    out = []
    for i in range(0, n, BAND):
        band = mask[i:i + BAND] if axis == 0 else mask[:, i:i + BAND]
        out.append(int(band.sum()))
    return out


def main():
    caps = sorted(glob.glob(os.path.join(compare.CAPROOT, "cap_*")),
                  key=lambda s: int(os.path.basename(s)[4:]))
    out = []
    out.append("covmap: coverage-mismatch shape per capture, 304x228 space")
    out.append("coverage test: content = max channel > %d (compare.BLACK); "
               "mismatch = one side content, other near-black" % compare.BLACK)
    out.append("row band i = rows %d*i..%d*i+7 (%d rows -> %d bands, last band "
               "rows %d..%d)" % (BAND, BAND, compare.DST_H,
                                 (compare.DST_H + BAND - 1) // BAND,
                                 ((compare.DST_H - 1) // BAND) * BAND,
                                 compare.DST_H - 1))
    out.append("col band i = cols %d*i..%d*i+7 (%d cols -> %d bands)"
               % (BAND, BAND, compare.DST_W, compare.DST_W // BAND))
    out.append("")

    covs, errs = [], []
    for cap in caps:
        name = os.path.basename(cap)
        bpath = os.path.join(compare.BDIR, name + ".png")
        try:
            vi, regs, why = compare.target(cap)
            if vi is None:
                raise ValueError("no side-A VI frame (%s)" % why)
            apath, note = compare.existing_frame(
                os.path.join(compare.ADIR, name), vi)
            if apath is None:
                raise ValueError("side A wrote no frame in %s"
                                 % os.path.join(compare.ADIR, name))
            if not os.path.exists(bpath):
                raise ValueError("side B output missing: %s" % bpath)

            x0, y0, x1, y1 = compare.vi_rect(regs)
            a_img = Image.open(apath).convert("RGB")
            if a_img.width < x1 or a_img.height < y1:
                raise ValueError("side A frame %r smaller than rect %r"
                                 % (a_img.size, (x0, y0, x1, y1)))
            a_rect = np.asarray(a_img.crop((x0, y0, x1, y1)).resize(
                (compare.DST_W, compare.DST_H), Image.BOX))
            b_img = Image.open(bpath).convert("RGB")
            if b_img.height < compare.DST_H or b_img.width < compare.DST_W:
                raise ValueError("side B %r smaller than %dx%d"
                                 % (b_img.size, compare.DST_W, compare.DST_H))
            b_crop = np.asarray(b_img)[:compare.DST_H, :compare.DST_W]
            b_stretch = np.asarray(
                b_img.resize((compare.DST_W, compare.DST_H), Image.BOX))

            fA, a_f = pick_flip(a_rect, b_crop)
            mask, cov, a_only, b_only = cov_stats(a_f, b_crop)
            total = int(mask.sum())
            covs.append(cov)

            fB, b_f = pick_flip(a_rect, b_stretch)
            s_mask, s_cov, s_a, s_b = cov_stats(b_f, b_stretch)

            out.append("%s: side-A %s (VI %d, %s), rect (%d,%d,%d,%d)"
                       % (name, os.path.basename(apath), vi, note,
                          x0, y0, x1, y1))
            out.append("  Bcrop flip=%s  %%cov=%.2f   "
                       "(Bstretch flip=%s %%cov=%.2f)"
                       % (fA, cov, fB, s_cov))
            if total == 0:
                out.append("  Bcrop mismatch: none")
            else:
                out.append("  Bcrop bbox %s  (%.1f%% of the 304x228 area)"
                           % (bbox(mask), 100.0 * total / mask.size))
                out.append("  Bcrop A-only %d px, B-only %d px, total %d px "
                           "(= %.2f%% of %d px)"
                           % (a_only, b_only, total, cov, mask.size))
                out.append("  Bcrop row profile (%d bands, space-separated):"
                           % ((compare.DST_H + BAND - 1) // BAND))
                out.append("    " + " ".join(str(v) for v in
                                             band_profile(mask, 0)))
                out.append("  Bcrop col profile (%d bands):"
                           % (compare.DST_W // BAND))
                out.append("    " + " ".join(str(v) for v in
                                             band_profile(mask, 1)))
                out.append("  Bstretch ref: bbox %s, A-only %d px, B-only "
                           "%d px, %%cov %.2f"
                           % (bbox(s_mask), s_a, s_b, s_cov))
            out.append("")
        except Exception as e:                                   # noqa: BLE001
            errs.append("%s: %s" % (name, e))
            out.append("%s: ERR %s" % (name, e))
            out.append("")

    if covs:
        out.append("captures compared: %d, median Bcrop %%cov = %.2f"
                   % (len(covs), float(np.median(covs))))
    if errs:
        out.append("")
        out.append("ERRORS:")
        out.extend("  " + e for e in errs)

    sys.stdout.write("\n".join(out) + "\n")


if __name__ == "__main__":
    main()
