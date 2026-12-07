#!/usr/bin/env python3
"""Model oracle comparison (DEC-113): side A (GLideN64) against side B (bt_replay).

For every model capture under ROOT/cap_<id> this reads

  ROOT/A/<id>.png      side A, the GLideN64 native replay frame (640x480)
  ROOT/B/<id>.png      side B, bt_replay's 320x240 screen
  ROOT/cap_<id>/events.bin   the capture (for the ViRegs that give side A's rect)
  ROOT/log/<id>.log    the run's stdout, for the texture counts

and writes ROOT/table.txt with one row per id:

  id | A model% | B model% | mean | %>16 | A tiles | B tiles | status

"model%" is the share of the picture that is not the flat background fill:
side A over its VI picture rect, side B over the whole 320x240 image. The
background is the most common colour in that rect; a pixel is model when some
channel is more than BG_TOL away from it. Both sides therefore measure the
same thing in the same way.

mean and %>16 are the mean absolute RGB difference and the share of pixels
more than 16 apart, measured at 304x228: side A's VI rect resized with BOX,
side B's 320x240 resized with BOX, best of the four flips, as tools/a6/compare.py
does.

tiles are the texture counts the runs report: side A's are not available (the
native replay prints none), side B's "replay" is bt_replay's matCache
"textured" (materials whose texture decoded, not every material created), and
bt_view's own "textures" is carried alongside for reference.

status is
  ok            mean <= 20 and the two model shares are within 1.5x
  differs       mean > 20 or the shares are more than 1.5x apart
  no reference  side A drew nothing usable (no frame, or no model pixels),
                with the reason
"""
import glob
import os
import re
import struct
import sys

import numpy as np
from PIL import Image

ROOT = os.environ.get(
    "ROOT", "/home/ward/source/bt-bench/tmp/render/t7/a3/model-oracle")
DST_W, DST_H = 304, 228
BG_TOL = 16          # a channel this far from the background is model
NEAR_BLACK = 8       # a pixel this dark everywhere is black
P16 = 16             # the "pixels apart" threshold
MIN_SHARE = 2.0      # below this the share ratio is not meaningful (%)


def parse_events(path):
    """-> (last task index, [(vi, regs)]) from events.bin."""
    data = open(path, "rb").read()
    p = 0
    last_task = -1
    vis = []
    while p + 4 <= len(data):
        (t,) = struct.unpack_from("<I", data, p)
        p += 4
        if t == 1:
            p += 64 + 4                       # 16 OSTask words + snapshot index
            last_task += 1
        elif t == 2:
            (vi,) = struct.unpack_from("<I", data, p)
            p += 4
            regs = list(struct.unpack_from("<14I", data, p))
            p += 56
            vis.append((vi, regs))
        else:
            break
    return last_task, vis


def vi_rect(regs):
    """Side A's picture rect from ViRegs (tools/a6/compare.py:vi_rect)."""
    (status, _origin, _width, _intr, _vcur, _timing, v_sync, _hsync, _leap,
     h_start, v_start, _vb, xs, _ys) = regs
    x1 = (h_start >> 16) & 0x3FF
    y1 = (v_start >> 16) & 0x3FF
    x2 = h_start & 0x3FF
    y2 = v_start & 0x3FF
    ispal = (v_sync & 0x3FF) > 550
    if y2 < y1:
        y2 = 44 + 576 if ispal else 34 + 480
    h0 = 128 if ispal else 108
    v0 = 44 if ispal else 34
    hres = x2 - x1
    vres = (y2 - y1) >> 1
    h_start_raw = x1 - h0
    v_start_off = max((y1 - v0) // 2, 0)
    h_start_off = max(h_start_raw, 0)
    hres_clamped = hres + h_start_off > 640
    minhpass = 0 if h_start_raw < 0 else 8
    maxhpass = 0 if hres_clamped else 7
    serrate = status & 0x40
    validinterlace = ((status & 3) & 2) != 0 and serrate
    lowerfield = False
    dstY0 = v_start_off
    if not lowerfield and dstY0 > 0:
        dstY0 -= 1
    dstY1 = dstY0 + vres
    W, H = 640, 480
    vFullHeight = 288 if ispal else 240
    dstScaleY = H / float(vFullHeight)
    viScaleX = (xs & 0xFFF) / 1024.0
    dstScaleX = W / (640.0 * viScaleX)
    hx0 = h_start_off + minhpass
    hx1 = max(0, h0 + 640 - x2 + maxhpass)
    dstX0 = int(hx0 * viScaleX * dstScaleX)
    dstX1 = W - int(hx1 * viScaleX * dstScaleX)
    return (dstX0, int(dstY0 * dstScaleY), dstX1, int(dstY1 * dstScaleY))


def background(arr):
    """The most common colour of an HxWx3 uint8 image."""
    flat = arr.reshape(-1, 3)
    key = (flat[:, 0].astype(np.uint32) << 16) | \
          (flat[:, 1].astype(np.uint32) << 8) | flat[:, 2].astype(np.uint32)
    vals, counts = np.unique(key, return_counts=True)
    k = int(vals[int(np.argmax(counts))])
    return np.array([(k >> 16) & 0xFF, (k >> 8) & 0xFF, k & 0xFF], dtype=np.int16)


def model_share(arr):
    """(share of pixels that are not the background, background colour)."""
    a = arr.astype(np.int16)
    bg = background(arr)
    d = np.abs(a - bg).max(axis=2)
    return float((d > BG_TOL).mean() * 100.0), bg


def metrics(a, b):
    d = np.abs(a.astype(np.int16) - b.astype(np.int16))
    return float(d.mean()), float((d.max(axis=2) > P16).mean() * 100.0)


def best_flip(a_rect, b):
    best = None
    for name, cand in (("none", a_rect), ("vert", a_rect[::-1, :, :]),
                       ("horiz", a_rect[:, ::-1, :]),
                       ("both", a_rect[::-1, ::-1, :])):
        m, p = metrics(cand, b)
        if best is None or m < best[1]:
            best = (name, m, p)
    return best


def read_log(root, id):
    """The texture counts from the run's log."""
    out = {"a": "-", "b": "-", "view": "-"}
    path = os.path.join(root, "log", "%d.log" % id)
    if not os.path.exists(path):
        return out
    text = open(path, errors="replace").read()
    m = re.search(r"matCache entries=\d+ limit=\d+ created=\d+ textured=(\d+)", text)
    if m:
        out["b"] = m.group(1)
    m = re.search(r"model %d: groups=\d+ textures=(\d+)" % id, text)
    if m:
        out["view"] = m.group(1)
    m = re.search(r"\[replay\][^\n]*", text)
    if m:
        out["a"] = "?"                      # ran; the native replay reports no count
    return out


def one(root, id):
    cap = os.path.join(root, "cap_%d" % id)
    a_path = os.path.join(root, "A", "%d.png" % id)
    b_path = os.path.join(root, "B", "%d.png" % id)
    row = {"id": id, "a": "-", "b": "-", "mean": "-", "p16": "-",
           "atiles": "-", "btiles": "-", "status": ""}

    logs = read_log(root, id)
    row["btiles"] = logs["b"]
    if logs["view"] != "-":
        row["btiles"] = "%s/%s" % (logs["b"], logs["view"])

    if not os.path.exists(b_path):
        if not os.path.exists(cap):
            row["status"] = "no reference: no capture was written"
        else:
            row["status"] = "no reference: side B wrote no frame"
        return row
    b_img = Image.open(b_path).convert("RGB")
    if b_img.width < DST_W or b_img.height < DST_H:
        row["status"] = "no reference: side B frame is %dx%d" % b_img.size
        return row
    b_share, _ = model_share(np.asarray(b_img))
    row["b"] = "%.2f" % b_share

    if not os.path.exists(a_path):
        row["status"] = "no reference: side A wrote no frame"
        return row
    if not os.path.exists(os.path.join(cap, "events.bin")):
        row["status"] = "no reference: no events.bin"
        return row
    _, vis = parse_events(os.path.join(cap, "events.bin"))
    if not vis:
        row["status"] = "no reference: capture has no VI event"
        return row
    rect = vi_rect(vis[-1][1])
    a_img = Image.open(a_path).convert("RGB")
    a_full = np.asarray(a_img)
    a_rect = a_full[rect[1]:rect[3], rect[0]:rect[2]]
    if a_rect.size == 0:
        row["status"] = "no reference: side A rect %s is empty" % (rect,)
        return row
    a_share, bg = model_share(a_rect)
    row["a"] = "%.2f" % a_share
    if a_share < 0.5:
        row["status"] = "no reference: side A drew no model (rect %s, bg %s)" % (
            rect, tuple(int(v) for v in bg))
        return row

    a304 = np.asarray(Image.fromarray(a_rect).resize((DST_W, DST_H), Image.BOX))
    b304 = np.asarray(b_img.resize((DST_W, DST_H), Image.BOX))
    flip, mean, p16 = best_flip(a304, b304)
    row["mean"] = "%.2f" % mean
    row["p16"] = "%.2f" % p16
    row["flip"] = flip

    lo, hi = min(a_share, b_share), max(a_share, b_share)
    ratio = (hi / lo) if lo > MIN_SHARE else float("inf")
    if lo < MIN_SHARE and hi < MIN_SHARE:
        # Both sides drew almost nothing: there is no model to compare, so the
        # share ratio is noise. Fall back to the pixel difference alone.
        ratio = 1.0
    if mean > 20.0 or ratio > 1.5:
        row["status"] = "differs"
    else:
        row["status"] = "ok"
    return row


def main():
    ids = sorted(int(os.path.basename(p)[4:])
                 for p in glob.glob(os.path.join(ROOT, "cap_*"))
                 if os.path.basename(p)[4:].isdigit())
    # An id the driver asked for that produced no capture at all (bt_view could
    # not load it) still gets a row: it is a "no reference", with the reason.
    listed = os.path.join(ROOT, "ids.txt")
    if os.path.exists(listed):
        for line in open(listed):
            line = line.strip()
            if line.isdigit():
                ids.append(int(line))
    ids = sorted(set(ids))
    if len(sys.argv) > 1:
        wanted = set(int(x) for x in sys.argv[1:])
        ids = [i for i in ids if i in wanted]
    rows = [one(ROOT, i) for i in ids]

    hdr = ("id | A model% | B model% | mean | %>16 | flip | "
           "A tiles | B tex (replay/view) | status")
    lines = [hdr, "-" * len(hdr)]
    for r in rows:
        lines.append("%d | %s | %s | %s | %s | %s | %s | %s | %s" % (
            r["id"], r["a"], r["b"], r["mean"], r["p16"], r.get("flip", "-"),
            r["atiles"], r["btiles"], r["status"]))
    ok = sum(1 for r in rows if r["status"] == "ok")
    diff = sum(1 for r in rows if r["status"] == "differs")
    nref = sum(1 for r in rows if r["status"].startswith("no reference"))
    lines.append("")
    lines.append("models=%d ok=%d differs=%d no-reference=%d" % (
        len(rows), ok, diff, nref))
    out = "\n".join(lines) + "\n"
    with open(os.path.join(ROOT, "table.txt"), "w") as f:
        f.write(out)
    sys.stdout.write(out)


if __name__ == "__main__":
    main()
