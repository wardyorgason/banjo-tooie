#!/usr/bin/env python3
"""A6 A/B oracle (DEC-85, rev2): compare GLideN64 native replay (side A) with
bt_replay (side B) for a capture set (default: the 17 matching captures;
DEC-99 adds the gameplay set selected by CAPSET/CAPROOT in a6_run.sh).

Frame matching: events.bin is a uint32 stream; type 1 = OSTask (draw),
type 2 = VI update (side A writes vi_<n>.png per event). Side B draws every
task onto one screen, so the matched side-A frame is the LAST type-2 event
after the LAST type-1 task (the last colour image shown after the final draw).

Picture rectangle (side A): the 640x480 capture is a VI output window, not
the frame buffer. The rect is computed from the matched VI event's ViRegs the
way GLideN64 places the picture (all cite FrameBuffer.cpp of
/home/ward/source/bt-bench/wasm/gfx/GLideN64, the tree the replay builds):
  RdpUpdate::update: x1/x2 = H_START halves (:1164/:1166),
    y1/y2 = V_START halves (:1165/:1167), ispal = V_SYNC>550, vitype from
    STATUS (:1173-1176), h_start = x1-108 (:1203), v_start = (y1-34)/2
    (:1204), vres = (y2-y1)>>1 (:1221), minhpass/maxhpass = 8/7 unless
    clamped (:1259-1260), lowerfield = 0 when the serration bit (0x40) is
    clear (:1176, :1180) - true for these captures (STATUS 0x13006).
  renderBuffer: dstY0 = v_start (:1516), dstScaleY = wnd.getHeight()/240
    (getScaleY :1334; overscan off -> wnd 640x480, aspect a43), --dstY0 for
    the upper field (:1539), dstY1 = dstY0+vres (:1561); viScaleX = x_scale
    (:1569), dstScaleX = getDrawingWidth()/(640*viScaleX) (:1571,
    getDrawingWidth = 640, FrameBuffer.h:171), hx0 = h_start+minhpass
    (:1572), hx1 = h0+640-hEnd+maxhpass (:1575), dstX0/dstX1 (:1577-1578);
    offsets hOff/vOff = 0 (overscan off, getHOffset/getVOffset :1306-1319,
    OverscanBuffer::init :1344-1345); window placed at dstCoord (:1596-1599).
  -> RECT = (28, 12, 621, 464) for every capture (ViRegs are identical
     across all 17 captures; only VI_ORIGIN differs). Verified against the
     images: side-A content x is 28..620 in all 17 frames, and the 7
     captures whose frame fills the window span rows 12..463 exactly.

Side-A rect -> 304x228 with BOX (area average). Two side-B variants:
  Bcrop    : side B top-left 304x228 (native; side B is 320x240)
  Bstretch : side B full 320x240 resized to 304x228 with BOX (tests the
             frame_geom.c viewport behaviour: it records vscale/vtrans but
             maps NDC to the whole target, so the 304x228 picture may be
             stretched over 320x240)
All 4 flip options (none/vert/horiz/both) tried on side A per variant; the
lowest mean-diff one is kept and reported. Flipping is x-uniform per y row,
so cropping the rect first does not change the outcome.

DEC-126 adds a third variant as new columns (Bcrop/Bstretch keep their
meaning, so the history stays comparable):
  Bsrc     : side B cropped to GLideN64's VI SOURCE rect -- the pixels
             renderBuffer actually reads from the colour image
             (FrameBuffer.cpp:1546-1578), computed from the capture's VI
             registers plus its SETCIMG by model_oracle_compare.vi_source_rect,
             then resized to 304x228 with BOX. The same crop the model oracle
             applies to side B.

DEC-131 adds region scores as the last columns (all earlier columns keep
their index and meaning, so old tables stay comparable). A whole-frame mean
hides a wrong small region: a TEXRECT bug that broke every glyph of the
title-screen text did not move Bcrop (cap_1280 16.64 with the bug, 16.63
without). Each score is computed twice, once on the Bcrop alignment and
once on the Bsrc alignment (each with its own flip from the table):
  worst32  : the highest mean-abs-diff (channel mean) of any 32x32 tile, with
             the tile's top-left corner. Tiles step by 16 px and the last
             row/column is aligned to the image edge, so every pixel is in a
             full 32x32 tile.
  band170  : the mean-abs-diff (channel mean) of rows 170..227 (the bottom
             band, where the title and file-select text sits).
Small features such as text need the two sides aligned to the pixel; Bcrop
is a few pixels off, so its region scores mostly measure that offset. Read
the Bsrc ones unless Bsrc itself is broken for the capture (a Bsrc mean far
above Bcrop's means its VI source rect is wrong).
"""
import os
import struct
import sys
import glob
import numpy as np
from PIL import Image

# DEC-126: the VI source rect (side B's crop) needs the same derivation as the
# oracle, so share it rather than fork it. dont_write_bytecode keeps the import
# from leaving an untracked tools/__pycache__/ behind.
sys.dont_write_bytecode = True
sys.path.insert(0, os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
from model_oracle_compare import capture_color_image, vi_source_rect  # noqa: E402

CAPROOT = os.environ.get(
    "CAPROOT", "/home/ward/source/bt-bench/tmp/webnm/frames/cull/matching")
ADIR = os.environ.get("ADIR", "/home/ward/source/bt-bench/tmp/webnm/frames/a6gl")
BDIR = os.environ.get("BDIR", "/home/ward/source/bt-bench/tmp/render/t7/a3/a6")
TABLE = os.environ.get("TABLE", os.path.join(BDIR, "table.txt"))

DST_W, DST_H = 304, 228             # both sides compared at 304x228
BLACK = 8                           # "near black" threshold per channel
TILE, TILE_STEP = 32, 16            # DEC-131 region score tiles
BAND_Y0 = 170                       # DEC-131 bottom band: rows 170..227


def parse_events(path):
    """-> (last_type1_pos, [(pos, vi, regs), ...]); regs = 14 ViRegs words."""
    ev = open(path, "rb").read()
    p, n = 0, len(ev)
    last_task = -1
    vis = []
    while p + 4 <= n:
        pos = p
        (t,) = struct.unpack_from("<I", ev, p)
        p += 4
        if t == 1:
            p += 68                   # 16 task words + snapshot index
            if p > n:
                break
            last_task = pos
        elif t == 2:
            if p + 4 + 56 > n:
                break
            (vi,) = struct.unpack_from("<I", ev, p)
            p += 4
            regs = struct.unpack_from("<14I", ev, p)
            p += 56
            vis.append((pos, vi, regs))
        else:
            break
    return last_task, vis


def vi_rect(regs):
    """Side-A picture rect from ViRegs, replicating GLideN64 (cites above)."""
    # ViRegs order (replay.cpp:34): status, origin, width, intr, v_current,
    # timing, v_sync, h_sync, leap, h_start, v_start, v_burst, x_scale, y_scale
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
    v_start = (y1 - v0) // 2
    h_start_off = h_start_raw if h_start_raw >= 0 else 0
    v_start_off = v_start if v_start >= 0 else 0
    hres_clamped = hres + h_start_off > 640
    minhpass = 0 if h_start_raw < 0 else 8
    maxhpass = 0 if hres_clamped else 7
    serrate = status & 0x40
    validinterlace = ((status & 3) & 2) != 0 and serrate
    lowerfield = False               # validinterlace false for our captures
    dstY0 = v_start_off
    if not lowerfield and dstY0 > 0:
        dstY0 -= 1
    dstY1 = dstY0 + vres
    # overscan off: wnd = 640x480 (pbuffer), aspect a43 (Config.cpp:79)
    W, H = 640, 480
    vFullHeight = 288 if ispal else 240
    dstScaleY = H / float(vFullHeight)
    viScaleX = (xs & 0xFFF) / 1024.0
    dstScaleX = W / (640.0 * viScaleX)
    hx0 = h_start_off + minhpass
    hx1 = max(0, h0 + 640 - x2 + maxhpass)
    dstX0 = int(hx0 * viScaleX * dstScaleX)
    dstX1 = W - int(hx1 * viScaleX * dstScaleX)
    hOff = (W - W) // 2
    vOff = (H - H) // 2
    return (dstX0 + hOff, vOff + int(dstY0 * dstScaleY),
            hOff + dstX1, vOff + int(dstY1 * dstScaleY))


def target(cap):
    """-> (vi, regs, why) of the side-A frame matching side B's final screen."""
    last_task, vis = parse_events(os.path.join(cap, "events.bin"))
    after = [v for v in vis if v[0] > last_task]
    if after:
        _, vi, regs = after[-1]
        return vi, regs, "last type-2 VI after last type-1 task"
    if vis:
        _, vi, regs = vis[-1]
        return vi, regs, "last type-2 VI (no type-2 after last type-1 task)"
    return None, None, "no type-2 events"


def existing_frame(cap_out, vi):
    """The vi_%05u.png we want, or the closest earlier one that exists."""
    files = sorted(glob.glob(os.path.join(cap_out, "vi_*.png")))
    if not files:
        return None, None
    wanted = os.path.join(cap_out, "vi_%05d.png" % vi)
    if os.path.exists(wanted):
        return wanted, "exact VI"
    best = None
    for f in files:
        fv = int(os.path.basename(f)[3:8])
        if fv <= vi:
            best = f
    if best is not None:
        return best, "nearest earlier VI"
    return files[-1], "only frame available"


def metrics(a, b):
    """a, b: uint8 HxWx3, same size."""
    d = np.abs(a.astype(np.int16) - b.astype(np.int16))
    per = d.reshape(-1, 3).mean(axis=0)
    p16 = float((d.max(axis=2) > 16).mean() * 100.0)
    ca = a.max(axis=2) <= BLACK
    cb = b.max(axis=2) <= BLACK
    cov = float((ca != cb).mean() * 100.0)
    return per, p16, cov


def best_flip(a_rect, b_target):
    cands = {"none": a_rect, "vert": a_rect[::-1, :, :],
             "horiz": a_rect[:, ::-1, :], "both": a_rect[::-1, ::-1, :]}
    best, scores = None, {}
    for fname, arr in cands.items():
        per, _, _ = metrics(arr, b_target)
        scores[fname] = per.mean()
        if best is None or scores[fname] < scores[best]:
            best = fname
    per, p16, cov = metrics(cands[best], b_target)
    return best, scores, per, p16, cov


FLIPS = {"none": lambda a: a, "vert": lambda a: a[::-1, :, :],
         "horiz": lambda a: a[:, ::-1, :], "both": lambda a: a[::-1, ::-1, :]}


def tile_starts(n):
    """Tile origins along an axis of n px: every TILE_STEP, plus n-TILE."""
    xs = list(range(0, n - TILE + 1, TILE_STEP))
    if xs[-1] != n - TILE:
        xs.append(n - TILE)
    return xs


def region_scores(a, b):
    """DEC-131: (worst 32x32 tile mean-abs-diff, (x, y), bottom-band mean)."""
    d = np.abs(a.astype(np.int16) - b.astype(np.int16)).mean(axis=2)
    worst, at = -1.0, (0, 0)
    for y in tile_starts(d.shape[0]):
        for x in tile_starts(d.shape[1]):
            m = float(d[y:y + TILE, x:x + TILE].mean())
            if m > worst:
                worst, at = m, (x, y)
    return worst, at, float(d[BAND_Y0:, :].mean())


def fmt3(per):
    return "%.2f/%.2f/%.2f" % (per[0], per[1], per[2])


def err_row(name):
    # name, VI, rect, fA, fB, scale, variants, 6 legacy metric cells, 4 Bsrc,
    # 4 DEC-131 region cells
    return [name] + ["-"] * 6 + ["ERR"] * 6 + ["-"] * 4 + ["-"] * 4


def main():
    caps = sorted(glob.glob(os.path.join(CAPROOT, "cap_*")),
                  key=lambda s: int(os.path.basename(s)[4:]))
    rows, errs, rects = [], [], set()
    for cap in caps:
        name = os.path.basename(cap)
        bpath = os.path.join(BDIR, name + ".png")
        try:
            vi, regs, why = target(cap)
        except Exception as e:
            errs.append("%s: events.bin parse failed: %s" % (name, e))
            rows.append(err_row(name))
            continue
        if vi is None:
            errs.append("%s: no side-A VI frame (no type-2 events)" % name)
            rows.append(err_row(name))
            continue
        apath, note = existing_frame(os.path.join(ADIR, name), vi)
        if apath is None:
            errs.append("%s: side A wrote no frame (empty %s)" %
                        (name, os.path.join(ADIR, name)))
            rows.append(err_row(name))
            continue
        if not os.path.exists(bpath):
            errs.append("%s: side B output missing: %s" % (name, bpath))
            rows.append(err_row(name))
            continue

        rect = vi_rect(regs)
        rects.add(rect)
        x0, y0, x1, y1 = rect
        a_img = Image.open(apath).convert("RGB")
        if a_img.width < x1 or a_img.height < y1:
            errs.append("%s: side A frame %r smaller than rect %r" %
                        (name, a_img.size, rect))
            rows.append(err_row(name))
            continue
        a_rect = np.asarray(
            a_img.crop((x0, y0, x1, y1)).resize((DST_W, DST_H), Image.BOX))
        b_img = Image.open(bpath).convert("RGB")
        if b_img.height < DST_H or b_img.width < DST_W:
            errs.append("%s: side B smaller than %dx%d: %s" %
                        (name, DST_W, DST_H, (b_img.width, b_img.height)))
            rows.append(err_row(name))
            continue
        b = np.asarray(b_img)
        b_crop = b[:DST_H, :DST_W]
        b_stretch = np.asarray(b_img.resize((DST_W, DST_H), Image.BOX))
        # DEC-126: side B cropped to GLideN64's VI source rect (new variant).
        src_rect = vi_source_rect(regs, capture_color_image(cap, regs[1]))
        if src_rect is not None:
            x0b, y0b, x1b, y1b = src_rect
            b_src = np.asarray(b_img.crop((x0b, y0b, x1b, y1b))
                               .resize((DST_W, DST_H), Image.BOX))
        else:
            b_src = b_stretch

        fA, _, perA, p16A, covA = best_flip(a_rect, b_crop)
        fB, _, perB, p16B, covB = best_flip(a_rect, b_stretch)
        fS, _, perS, p16S, covS = best_flip(a_rect, b_src)
        # DEC-131: region scores on the Bcrop and Bsrc alignments.
        wC, atC, bandC = region_scores(FLIPS[fA](a_rect), b_crop)
        wS, atS, bandS = region_scores(FLIPS[fS](a_rect), b_src)
        rows.append([name,
                     "%s (VI %d, %s)" % (os.path.basename(apath), vi, note),
                     "(%d,%d,%d,%d)" % rect,
                     fA, fB,
                     "%dx%d rect -> 304x228 BOX" % (x1 - x0, y1 - y0),
                     "crop 304x228; stretch 320x240->304x228"
                     + ("; Bsrc %s" % (src_rect,)),
                     fmt3(perA), "%.2f" % p16A, "%.2f" % covA,
                     fmt3(perB), "%.2f" % p16B, "%.2f" % covB,
                     fS, fmt3(perS), "%.2f" % p16S, "%.2f" % covS,
                     "%.2f (%d,%d)" % ((wC,) + atC), "%.2f" % bandC,
                     "%.2f (%d,%d)" % ((wS,) + atS), "%.2f" % bandS])

    hdr = ("capture | side-A frame (file, VI, match) | VI rect | "
           "flip Bcrop | flip Bstretch | side-A scale | variants | "
           "Bcrop mean R/G/B | Bcrop %>16 | Bcrop %cov | "
           "Bstretch mean R/G/B | Bstretch %>16 | Bstretch %cov | "
           "flip Bsrc | Bsrc mean R/G/B | Bsrc %>16 | Bsrc %cov | "
           "Bcrop worst32 (x,y) | Bcrop band170 | "
           "Bsrc worst32 (x,y) | Bsrc band170")
    lines = [hdr, "-" * len(hdr)]
    for r in rows:
        lines.append(" | ".join(str(x) for x in r))
    lines.append("")
    lines.append("side-A picture rect (from ViRegs, identical for all captures): %s"
                 % sorted(rects))

    def col(i):
        return [sum(float(x) for x in r[i].split("/")) / 3.0
                for r in rows if "/" in str(r[i])]

    mc, ms = col(7), col(10)
    if mc and ms:
        med_c, med_s = float(np.median(mc)), float(np.median(ms))
        lines.append("median mean-abs-diff (channel mean): Bcrop=%.2f  "
                     "Bstretch=%.2f  -> better variant: %s"
                     % (med_c, med_s,
                        "Bcrop" if med_c <= med_s else "Bstretch"))
    # DEC-126: the new Bsrc variant's median (columns 13-16 are new; the two
    # medians above keep their indices 7 and 10 and their meaning).
    msrc = col(14)
    if msrc:
        lines.append("median mean-abs-diff (channel mean): Bsrc=%.2f "
                     "(VI source rect crop)" % float(np.median(msrc)))
    # DEC-131: region scores (columns 17-20): medians and the worst capture.
    for label, iw in (("Bcrop", 17), ("Bsrc", 19)):
        reg = [(float(r[iw].split()[0]), float(r[iw + 1]), r[0])
               for r in rows if r[iw] != "-"]
        if reg:
            worst = max(reg)
            lines.append("median %s worst32=%.2f band170=%.2f; max worst32=%.2f "
                         "(%s)" % (label,
                                   float(np.median([x[0] for x in reg])),
                                   float(np.median([x[1] for x in reg])),
                                   worst[0], worst[2]))
    if errs:
        lines.append("")
        lines.append("ERRORS:")
        lines.extend("  " + e for e in errs)

    out = "\n".join(lines) + "\n"
    with open(TABLE, "w") as f:
        f.write(out)
    sys.stdout.write(out)
    print("wrote %s (%d rows)" % (TABLE, len(rows)))


if __name__ == "__main__":
    main()