/*
 * frame: the bt_frame_* functions (task A2). C99.
 *
 * Creates one GbiDecoder, builds a GbiMemory from BtFrameDesc, and runs
 * gbi_run for each graphics task. It routes the decoder callbacks:
 *
 *   tri, viewport            -> frame_geom.c   (A3)
 *   fillrect, texrect,
 *   setcimg, setzimg, scissor-> frame_rdp.c    (A4)
 *   material lookup          -> frame_material.c (A5)
 *
 * The three files are stubs in A2: they count calls into the stats. This file
 * is not expected to change when they are filled in.
 */
#include "bt_frame.h"

#include <string.h>
#include <stdio.h>
#include <stdlib.h>

#include "gbi_decode.h"
#include "frame_internal.h"
#include "bt_record.h"

static FrameCtx g_frame;

FrameCtx *frame_ctx(void)
{
    return &g_frame;
}

/* --- decoder callbacks ---------------------------------------------------- */

static void cb_tri(void *user, const GbiVtx v[3], const GbiState *st)
{
    FrameCtx *f = (FrameCtx *)user;
    BtMaterial m;
    int texSize[2];

    if (frame_geom_skip_group(st)) {
        return;                 /* DEC-126: BT_GEOM_GROUP attribution filter */
    }
    if (frame_geom_skip_color(v)) {
        return;                 /* DEC-126: BT_GEOM_COLOR attribution filter */
    }
    frame_rdp_mark_scene_draw(f);
    f->stats.tris++;
    /* The material is looked up once per draw; A5 caches it. */
    m = frame_material_get(f, st, texSize);
    frame_geom_tri(f, v, st, m, texSize);
}

static void cb_viewport(void *user, const int16_t vscale[4], const int16_t vtrans[4])
{
    FrameCtx *f = (FrameCtx *)user;
    frame_geom_viewport(f, vscale, vtrans);
}

static void cb_fillrect(void *user, int ulx, int uly, int lrx, int lry,
                        const GbiState *st)
{
    FrameCtx *f = (FrameCtx *)user;
    /* DEC-123: triangles are batched until the task's end (frame_geom_flush in
     * frame_geom_end), but a rectangle draws immediately, so without this flush
     * every triangle queued before the rectangle in the display list would be
     * replayed after it and paint over it. GLideN64 draws in display-list order
     * (gDPFillRectangle executes as it decodes), so queue the triangles first. */
    frame_geom_flush();
    /* DEC-130: a fill into the z image is a depth clear; no colour target is
     * drawn, so none may be read back over RDRAM (frame_rdp_fill_rdram). */
    if (!frame_rdp_fill_is_zimage(f))
        frame_rdp_mark_draw(f);
    f->stats.fillrects++;
    frame_rdp_fillrect(f, ulx, uly, lrx, lry, st);
}

static void cb_texrect(void *user, int ulx, int uly, int lrx, int lry, int tile,
                       int s, int t, int dsdx, int dtdy, int flip,
                       const GbiState *st)
{
    FrameCtx *f = (FrameCtx *)user;
    BtMaterial m;
    int texSize[2];
    const char *reason = "ok";
    uint32_t texAddr = 0;

    /* DEC-123: same reason as cb_fillrect - the triangles batched so far must
     * be queued before this rectangle, or they replay after it and cover it. */
    frame_geom_flush();
    frame_rdp_mark_draw(f);
    f->stats.texrects++;
    m = frame_material_get_texrect(f, st, tile, texSize, &reason, &texAddr);
    if (getenv("BT_TEXRECT_CENSUS")) {
        /* DEC-123: one raw line per TEXRECT. cycle is othermodeH bits 20-21
         * (G_CYC_2CYCLE=1, COPY=2, FILL=3); tlut is bits 14-15 (G_TLUT_*).
         * comb is the word pair actually drawn: material_rect_combine replaces
         * it for COPY and FILL the way CombinerInfo::update does. */
        unsigned cycle = (st->othermodeH >> 20) & 3u;
        unsigned tlut = (st->othermodeH >> 14) & 3u;
        uint32_t cw[2];
        char line[256];

        cw[0] = st->combine[0];
        cw[1] = st->combine[1];
        {
            uint32_t rectWords[2];

            if (material_rect_combine(cycle, rectWords)) {
                cw[0] = rectWords[0];
                cw[1] = rectWords[1];
            }
        }
        snprintf(line, sizeof(line),
                 "raw=(%d,%d)-(%d,%d) tile=%d cyc=%u fmt=%u siz=%u tex=%dx%d "
                 "img=%s tlut=%u dsdx=%d dtdy=%d flip=%d mat=%u comb=%08X/%08X",
                 ulx, uly, lrx, lry, tile & 7, cycle, st->tile[tile & 7].fmt,
                 st->tile[tile & 7].siz, texSize[0], texSize[1],
                 texAddr ? "yes" : "no", tlut,
                 dsdx, dtdy, flip ? 1 : 0, m.id,
                 (unsigned)cw[0], (unsigned)cw[1]);
        if (!texAddr) {
            /* DEC-123: a rect with no image is the one worth diagnosing, so
             * list every tile descriptor the decoder holds: index/tmem/fmt and
             * the image address each has (0 = none). */
            size_t at = strlen(line);
            int i;

            for (i = 0; i < 8 && at + 40 < sizeof(line); i++) {
                if (st->texImagePhys[i] == 0 && st->tile[i].tmem == 0 &&
                    st->tile[i].fmt == 0) {
                    continue;
                }
                at += (size_t)snprintf(line + at, sizeof(line) - at,
                                       " t%d=%u/%u/%08X", i,
                                       (unsigned)st->tile[i].tmem,
                                       (unsigned)st->tile[i].fmt,
                                       (unsigned)st->texImagePhys[i]);
            }
        }
        frame_material_texrect_census_add(reason, line);
    }
    if (getenv("BT_FB_TRACE"))
        fprintf(stderr, "FBTRACE task=%d TEXRECT raw=(%d,%d)-(%d,%d) tile=%d material=%u tex=%dx%d "
                "img=0x%08X s=%d t=%d dsdx=%d dtdy=%d comb=%08X/%08X omH=%08X omL=%08X\n",
                f->traceTask, ulx, uly, lrx, lry, tile, m.id, texSize[0], texSize[1],
                (unsigned)f->colorImageAddr, s, t, dsdx, dtdy,
                (unsigned)st->combine[0], (unsigned)st->combine[1],
                (unsigned)st->othermodeH, (unsigned)st->othermodeL);
    frame_rdp_texrect(f, ulx, uly, lrx, lry, tile, s, t, dsdx, dtdy, flip, st,
                      m, texSize);
}

static void cb_setcimg(void *user, uint32_t addr, int fmt, int siz, int width)
{
    FrameCtx *f = (FrameCtx *)user;
    f->stats.targetBinds++;
    frame_rdp_setcimg(f, addr, fmt, siz, width);
}

static void cb_setzimg(void *user, uint32_t addr)
{
    FrameCtx *f = (FrameCtx *)user;
    frame_rdp_setzimg(f, addr);
}

static void cb_scissor(void *user, int ulx, int uly, int lrx, int lry)
{
    FrameCtx *f = (FrameCtx *)user;
    frame_geom_scissor(f, ulx >> 2, uly >> 2, (lrx - ulx) >> 2, (lry - uly) >> 2);
    frame_rdp_scissor(f, ulx, uly, lrx, lry);
}

static void cb_unknown(void *user, uint32_t w0, uint32_t w1)
{
    FrameCtx *f = (FrameCtx *)user;
    (void)w0;
    (void)w1;
    f->stats.unknownOps++;
}

static void cb_command(void *user, uint8_t opcode, uint32_t w0, uint32_t w1,
                       const GbiState *st)
{
    FrameCtx *f = (FrameCtx *)user;
    int i;
    if (opcode == 0x00 && (w0 & 0xffu) == 0x42u) {
        BtRecord rec;
        /* DEC-112: a fill marker is drawn through the frame path, so the fill
         * keeps the draw order with the triangles around it: flush the
         * triangles batched so far first (frame_geom_flush), then queue the
         * fill exactly as a GBI FILLRECT with the same words would. */
        if (bt_record_peek(w1, &rec) && (BtRecKind)rec.kind == BT_REC_FILL) {
            frame_geom_flush();
            frame_rdp_mark_draw(f);
            f->stats.hostFills++;
            frame_rdp_fill_raw(f, rec.a[0], rec.a[1], rec.a[2], rec.a[3],
                               rec.rgba);
            return;
        }
        /* Phase C (C3b): a mesh marker draws the converted mesh's submeshes for
         * the display list that follows it, then skips that G_DL. When the
         * frame path has no mesh (or no entry for the DL index), the marker
         * draws nothing and the G_DL decodes as before, so GLideN64's output
         * does not change. */
        if (bt_record_peek(w1, &rec) && (BtRecKind)rec.kind == BT_REC_MESH) {
            f->stats.meshMarkers++;
            if (frame_geom_mesh(f, (uint32_t)rec.a[0], rec.a[1], st) == 1) {
                gbi_skip_next_dl(f->decoder);
                frame_rdp_mark_draw(f);
            }
            return;             /* a mesh record is never drawn by bt_record_draw */
        }
        /* Any other record (and an invalid marker: bt_record_draw counts its
         * own error) is drawn the way B0 defined it. */
        bt_record_draw(w1);
        return;
    }
    if (opcode == 0xDC && (w0 & 0xffu) == 0x0au) f->stats.movememLights++;
    if (opcode == 0xDB && ((w0 >> 16) & 0xffu) == 0x02u)
        f->stats.numLights = st->numLights;
    if (opcode == 0xDB && ((w0 >> 16) & 0xffu) == 0x08u) {
        f->stats.fogMul = st->fogMul; f->stats.fogOff = st->fogOff;
    }
    if (opcode == 0xF8) memcpy(f->stats.fogColor, st->fog, 4);
    {
        /* DEC-132: BT_TEX_CMD_TRACE=1 prints the texture-state commands
         * (G_TEXTURE, SETTIMG, SETTILE, SETTILESIZE, LOADBLOCK/LOADTILE,
         * TEXRECT, SETCOMBINE, SETOTHERMODE), so the tile+1 setup a TEXEL1
         * combiner reads can be followed. Diagnostic only. */
        static int texCmd = -1;

        if (texCmd < 0) texCmd = getenv("BT_TEX_CMD_TRACE") != NULL;
        if (texCmd && (opcode == 0xD7 || opcode == 0xFD || opcode == 0xF5 ||
                       opcode == 0xF2 || opcode == 0xF3 || opcode == 0xF4 ||
                       opcode == 0xE4 || opcode == 0xFC || opcode == 0xE2 ||
                       opcode == 0xE3 || opcode == 0xF0)) {
            fprintf(stderr, "TEXCMD op=%02X w0=%08X w1=%08X\n",
                    (unsigned)opcode, (unsigned)w0, (unsigned)w1);
        }
    }
    if (!f->traceEnabled) return;
    if (opcode == 0xFF) {
        unsigned fmt = (w0 >> 21) & 7u, siz = (w0 >> 19) & 3u;
        fprintf(stderr, "FBTRACE task=%d op=%d SETCIMG w0=0x%08X addr=0x%08X fmt=%u size=%u width=%u\n",
                f->traceTask, f->traceOp, (unsigned)w0, (unsigned)w1,
                fmt, siz, (unsigned)((w0 & 0xfffu) + 1u));
        f->traceImages[f->traceImageCount < 32 ? f->traceImageCount++ : 31].addr = w1;
        if (f->traceImageCount <= 32) {
            int at = f->traceImageCount - 1;
            f->traceImages[at].width = (int)((w0 & 0xfffu) + 1u);
            f->traceImages[at].fmt = (int)fmt;
            f->traceImages[at].siz = (int)siz;
            f->traceImages[at].bytes = (uint32_t)f->traceImages[at].width *
                                       (uint32_t)f->height *
                                       (siz == 1 ? 1u : (siz == 3 ? 4u : 2u));
            f->traceImages[at].written = 0;
        }
    } else if (opcode == 0xFD) {
        uint32_t addr = st->texImagePhys[0];
        for (i = 0; i < f->traceImageCount && i < 32; i++) {
            uint64_t start = f->traceImages[i].addr;
            uint64_t end = start + f->traceImages[i].bytes;
            if (addr >= start && addr < end) {
                unsigned t = st->texTile & 7u;
                fprintf(stderr, "FBTRACE task=%d op=%d SETTIMG fmt=%u size=%u width=%u addr=0x%08X image=0x%08X range=[0x%08X,0x%08llX) tile=%u tfmt=%u tsiz=%u line=%u tmem=%u\n",
                        f->traceTask, f->traceOp,
                        (unsigned)((w0 >> 21) & 7u), (unsigned)((w0 >> 19) & 3u),
                        (unsigned)((w0 & 0xfffu) + 1u),
                        (unsigned)addr, (unsigned)f->traceImages[i].addr,
                        (unsigned)start, (unsigned long long)end, t,
                        (unsigned)st->tile[t].fmt, (unsigned)st->tile[t].siz,
                        (unsigned)st->tile[t].line, (unsigned)st->tile[t].tmem);
                break;
            }
        }
    } else if (opcode == 0xF3 || opcode == 0xF4 || opcode == 0xF0) {
        uint32_t addr = st->texImagePhys[(w1 >> 24) & 7u];
        for (i = 0; i < f->traceImageCount && i < 32; i++) {
            uint64_t start = f->traceImages[i].addr;
            uint64_t end = start + f->traceImages[i].bytes;
            if (f->traceImages[i].written && addr >= start && addr < end) {
                fprintf(stderr, "FBTRACE task=%d op=%d LOAD%02X addr=0x%08X range=[0x%08X,0x%08llX) image=0x%08X width=%d tile=%u fmt=%u size=%u line=%u tmem=%u\n",
                        f->traceTask, f->traceOp, opcode, (unsigned)addr,
                        (unsigned)start, (unsigned long long)end,
                        (unsigned)f->traceImages[i].addr, f->traceImages[i].width,
                        (unsigned)((w1 >> 24) & 7u),
                        (unsigned)st->tile[(w1 >> 24) & 7u].fmt,
                        (unsigned)st->tile[(w1 >> 24) & 7u].siz,
                        (unsigned)st->tile[(w1 >> 24) & 7u].line,
                        (unsigned)st->tile[(w1 >> 24) & 7u].tmem);
                break;
            }
        }
    } else if (opcode == 0xE4 || opcode == 0xE5 || opcode == 0x05 || opcode == 0x06 || opcode == 0x07) {
        for (i = 0; i < f->traceImageCount && i < 32; i++) {
            unsigned t;
            for (t = 0; t < 8; t++) {
                uint32_t addr = st->texImagePhys[t];
                if (f->traceImages[i].written && addr >= f->traceImages[i].addr &&
                    addr < f->traceImages[i].addr + f->traceImages[i].bytes) {
                    fprintf(stderr, "FBTRACE task=%d op=%d SAMPLE%02X addr=0x%08X image=0x%08X\n",
                            f->traceTask, f->traceOp, opcode, (unsigned)addr,
                            (unsigned)f->traceImages[i].addr);
                    i = f->traceImageCount;
                    break;
                }
            }
        }
    } else if (opcode == 0xFE) {
        fprintf(stderr, "FBTRACE task=%d op=%d SETZIMG addr=0x%08X colorImg=0x%08X same=%d\n",
                f->traceTask, f->traceOp, (unsigned)w1,
                (unsigned)f->colorImageAddr, w1 == f->colorImageAddr);
    } else if (opcode == 0xF6) {
        fprintf(stderr, "FBTRACE task=%d op=%d FILLRECT\n", f->traceTask, f->traceOp);
    }
    if (opcode == 0x05 || opcode == 0x06 || opcode == 0x07) {
        for (i = 0; i < f->traceImageCount && i < 32; i++)
            f->traceImages[i].written = 1;
    }
    if (opcode == 0xF6) {
        for (i = 0; i < f->traceImageCount && i < 32; i++)
            if (f->traceImages[i].addr == f->colorImageAddr) f->traceImages[i].written = 1;
    }
    f->traceOp++;
}

/* --- public API ----------------------------------------------------------- */

int bt_frame_init(const BtFrameDesc *d)
{
    FrameCtx *f = &g_frame;

    /* Phase C (C3b): a resident mesh's handles belong to the backend that
     * built them; a new frame context starts after bt_shutdown may have
     * replaced it, so drop them first. */
    frame_geom_reset();
    memset(f, 0, sizeof(*f));
    if (!d || !d->rdram || d->rdramSize == 0) {
        return -1;
    }
    f->decoder = gbi_create();
    if (!f->decoder) {
        return -1;
    }
    f->rdramCopy = (uint8_t *)malloc(d->rdramSize);
    if (!f->rdramCopy) {
        gbi_destroy(f->decoder);
        memset(f, 0, sizeof(*f));
        return -1;
    }
    memcpy(f->rdramCopy, d->rdram, d->rdramSize);
    f->sourceRdram = d->rdram;
    f->mem.ram = f->rdramCopy;
    f->mem.ramBase = 0x80000000u;
    f->mem.ramSize = d->rdramSize;
    f->mem.wordSwapped = d->wordSwapped ? 1 : 0;
    f->width = d->width;
    f->height = d->height;
    /* DEC-100: the scale reaches bt_gfx, which draws the frame s times larger
     * than the N64 frame f->width x f->height. */
    f->scale = (d->scale > 0) ? d->scale : 1;
    bt_gfx_set_scale(f->scale);
    f->initialised = 1;
    frame_material_reset(f);
    return 0;
}

int bt_frame_draw_task(uint32_t dlAddr, BtFrameStats *stats)
{
    FrameCtx *f = &g_frame;
    GbiCallbacks cb;
    int rc;

    if (!f->initialised) {
        return -1;
    }
    if (f->taskPresented) {
        frame_geom_begin(f);
        f->taskPresented = 0;
    }
    memset(&cb, 0, sizeof(cb));
    cb.user = f;
    cb.tri = cb_tri;
    cb.viewport = cb_viewport;
    cb.fillrect = cb_fillrect;
    cb.texrect = cb_texrect;
    cb.setcimg = cb_setcimg;
    cb.setzimg = cb_setzimg;
    cb.scissor = cb_scissor;
    cb.unknown = cb_unknown;
    cb.command = cb_command;

    f->traceEnabled = getenv("BT_FB_TRACE") != NULL;
    f->traceTask++;
    f->traceOp = 0;
    f->traceMatPrints = 0;
    if (f->sourceRdram != f->rdramCopy)
        memcpy(f->rdramCopy, f->sourceRdram, f->mem.ramSize);
    memset(&f->stats, 0, sizeof(f->stats));
    f->colorImageDirty = 0;
    memset(f->rdpTargetDirty, 0, sizeof(f->rdpTargetDirty));
    f->screenDirty = 0;
    f->stats.tasks = 1;
    /* DEC-116: a new task resets the RSP state only. The RDP state (combiner,
     * other mode, colours, tiles, texture image) survives, as gDPInfo does in
     * GLideN64 (RSP.cpp:124-155, RSP_SetDefaultState is RSP_Init's only). */
    gbi_reset_task(f->decoder);
    frame_geom_begin(f);
    /* DEC-130: the previous task's geometry is queued now; a long session
     * purges the full texture cache here, between two tasks. */
    frame_material_trim(f);
    rc = gbi_run(f->decoder, &f->mem, dlAddr, &cb);
    if (rc < 0) {
        f->stats.errors++;
    }
    f->stats.commands = (uint32_t)gbi_command_count(f->decoder);
    if (stats) {
        *stats = f->stats;
    }
    return rc < 0 ? rc : 0;
}

void bt_frame_set_vi_origin(uint32_t addr)
{
    g_frame.viOrigin = addr;
}

void bt_frame_present_task(void)
{
    FrameCtx *f = &g_frame;

    if (!f->initialised) return;
    frame_geom_flush();
    frame_rdp_present(f);
    f->taskPresented = 1;
}

void bt_frame_end_frame(void)
{
    FrameCtx *f = &g_frame;

    if (!f->initialised) {
        return;
    }
    bt_phase(BT_PHASE_END_FRAME_BEGIN, 0);
    frame_geom_end(f);
    frame_rdp_present(f);
    bt_phase(BT_PHASE_END_FRAME_END, 0);
}

void bt_frame_shutdown(void)
{
    FrameCtx *f = &g_frame;

    if (f->decoder) {
        gbi_destroy(f->decoder);
    }
    free(f->rdramCopy);
    free(f->traceReadRgba);
    memset(f, 0, sizeof(*f));
}
