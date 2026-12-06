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

#include "gbi_decode.h"
#include "frame_internal.h"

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

    f->stats.texrects++;
    m = frame_material_get(f, st, texSize);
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
    frame_rdp_scissor(f, ulx, uly, lrx, lry);
}

static void cb_unknown(void *user, uint32_t w0, uint32_t w1)
{
    FrameCtx *f = (FrameCtx *)user;
    (void)w0;
    (void)w1;
    f->stats.unknownOps++;
}

/* --- public API ----------------------------------------------------------- */

int bt_frame_init(const BtFrameDesc *d)
{
    FrameCtx *f = &g_frame;

    memset(f, 0, sizeof(*f));
    if (!d || !d->rdram || d->rdramSize == 0) {
        return -1;
    }
    f->decoder = gbi_create();
    if (!f->decoder) {
        return -1;
    }
    f->mem.ram = d->rdram;
    f->mem.ramBase = 0x80000000u;
    f->mem.ramSize = d->rdramSize;
    f->mem.wordSwapped = d->wordSwapped ? 1 : 0;
    f->width = d->width;
    f->height = d->height;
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

    memset(&f->stats, 0, sizeof(f->stats));
    f->stats.tasks = 1;
    gbi_reset(f->decoder);
    frame_geom_begin(f);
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

void bt_frame_end_frame(void)
{
    FrameCtx *f = &g_frame;

    if (!f->initialised) {
        return;
    }
    frame_geom_end(f);
}

void bt_frame_shutdown(void)
{
    FrameCtx *f = &g_frame;

    if (f->decoder) {
        gbi_destroy(f->decoder);
    }
    memset(f, 0, sizeof(*f));
}
