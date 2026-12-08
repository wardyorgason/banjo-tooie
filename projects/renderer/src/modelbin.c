/*
 * modelbin: ModelBin header parser and geo-layout walker (task T7). C99.
 *
 * The command field offsets are those of docs/notes/geo-layout.md section 2,
 * read from the decompiled handlers. The walk is pre-order: a command's own
 * display lists are visited before its children, which is the order in which
 * the handlers emit G_DL and then recurse.
 */
#include "modelbin.h"

#include <stdio.h>
#include <string.h>

#define MB_MAX_DEPTH 64
#define MB_MAX_STEPS 100000
#define MB_MAX_DLS 4096

static uint32_t be32(const uint8_t *p)
{
    return ((uint32_t)p[0] << 24) | ((uint32_t)p[1] << 16) |
           ((uint32_t)p[2] << 8) | (uint32_t)p[3];
}

static int32_t be32s(const uint8_t *p)
{
    return (int32_t)be32(p);
}

static int16_t be16s(const uint8_t *p)
{
    return (int16_t)(((uint16_t)p[0] << 8) | (uint16_t)p[1]);
}

static uint16_t be16(const uint8_t *p)
{
    return (uint16_t)(((uint16_t)p[0] << 8) | (uint16_t)p[1]);
}

static void set_err(char *err, size_t errlen, const char *msg)
{
    if (err != NULL && errlen > 0) {
        snprintf(err, errlen, "%s", msg);
    }
}

int mb_parse(const uint8_t *asset, size_t size, MbModel *m,
             char *err, size_t errlen)
{
    uint32_t geo;
    uint32_t dl;
    uint32_t vtx;
    uint32_t tex;
    int32_t dlCount;
    int32_t texCount;

    if (asset == NULL || m == NULL) {
        set_err(err, errlen, "no asset");
        return -1;
    }
    memset(m, 0, sizeof(*m));
    if (size < 0x20) {
        set_err(err, errlen, "asset shorter than the ModelBin header");
        return -1;
    }
    if (be32(asset) != MB_MAGIC) {
        set_err(err, errlen, "not a model (magic is not 0x0000000B)");
        return -1;
    }
    geo = be32(asset + MB_OFF_GEO);
    dl = be32(asset + MB_OFF_DL);
    vtx = be32(asset + MB_OFF_VTX);
    tex = (uint32_t)(uint16_t)be16(asset + MB_OFF_TEX);
    if ((uint64_t)geo + 8 > size) {
        set_err(err, errlen, "geo layout offset outside the asset");
        return -1;
    }
    if ((uint64_t)dl + 8 > size) {
        set_err(err, errlen, "display-list block offset outside the asset");
        return -1;
    }
    if ((uint64_t)vtx + 0x18 > size) {
        set_err(err, errlen, "vertex setup offset outside the asset");
        return -1;
    }
    dlCount = be32s(asset + dl);
    if (dlCount < 0 || dlCount > 100000) {
        set_err(err, errlen, "display-list command count out of range");
        return -1;
    }
    m->asset = asset;
    m->size = size;
    m->geo = geo;
    m->dl = dl;
    m->vtx = vtx;
    m->tex = tex;
    m->flags = be16(asset + MB_OFF_FLAGS);
    m->dlCount = dlCount;
    m->texCount = 0;
    m->texBase = 0;
    m->romImage = NULL;
    m->romSize = 0;
    if (tex != 0 && (uint64_t)tex + 8 <= size) {
        texCount = be16s(asset + tex + 4);
        if (texCount > 0 && texCount < 4096 &&
            (uint64_t)tex + 8 + (uint64_t)texCount * 8 <= size) {
            m->texCount = texCount;
            m->texBase = tex + 8 + (uint32_t)texCount * 8;
        }
    }
    return 0;
}

uint32_t mb_dl_offset(const MbModel *m, int index)
{
    uint64_t off;

    if (m == NULL || index < 0) {
        return 0;
    }
    off = (uint64_t)m->dl + 8 + (uint64_t)index * 8;
    if (off + 8 > m->size) {
        return 0;
    }
    return (uint32_t)off;
}

typedef struct {
    const MbModel *m;
    const MbVisitor *v;
    int *count;
    char *err;
    size_t errlen;
    int depth;
    int steps;
    int failed;
} Walk;

static int in_asset(const Walk *w, int32_t off)
{
    return off >= 0 && (uint64_t)(uint32_t)off + 8 <= w->m->size;
}

static void visit_dl(Walk *w, int index)
{
    if (w->failed) {
        return;
    }
    if (mb_dl_offset(w->m, index) == 0) {
        set_err(w->err, w->errlen, "display-list index outside the block");
        w->failed = 1;
        return;
    }
    if (*w->count >= MB_MAX_DLS) {
        set_err(w->err, w->errlen, "too many display lists in one geo tree");
        w->failed = 1;
        return;
    }
    (*w->count)++;
    if (w->v != NULL && w->v->dl != NULL) {
        w->v->dl(w->v->user, index);
    }
}

static void walk_cmd(Walk *w, uint32_t at);

static void walk_child(Walk *w, uint32_t at, int32_t child)
{
    if (w->failed || child == 0) {
        return;
    }
    if (!in_asset(w, (int32_t)(at + (uint32_t)child))) {
        set_err(w->err, w->errlen, "child offset outside the asset");
        w->failed = 1;
        return;
    }
    walk_cmd(w, at + (uint32_t)child);
}

/* A list of s16 display-list indices from `at`, ending at the first 0. */
static void walk_dl_list(Walk *w, uint32_t at)
{
    uint32_t p = at;

    for (;;) {
        int16_t index;

        if ((uint64_t)p + 2 > w->m->size) {
            set_err(w->err, w->errlen, "display-list list runs past the asset");
            w->failed = 1;
            return;
        }
        index = be16s(w->m->asset + p);
        /* DEC-129: the 0 ends the list but the first entry is always drawn,
         * even when it is display list 0: the game's handlers are do-while
         * loops (func_800DDB38 for 0x16, func_800DD998 for 0x18 emit
         * G_DL(list[0]) and only then test the next entry). Stopping on a
         * leading 0 dropped DL 0, e.g. model 1745's torso. */
        if (index == 0 && p != at) {
            return;
        }
        visit_dl(w, index);
        p += 2;
    }
}

static void walk_cmd(Walk *w, uint32_t at)
{
    const uint8_t *a = w->m->asset;
    int32_t id;
    int32_t next;

    if (w->failed) {
        return;
    }
    if (++w->steps > MB_MAX_STEPS) {
        set_err(w->err, w->errlen, "geo walk did not end");
        w->failed = 1;
        return;
    }
    if (++w->depth > MB_MAX_DEPTH) {
        set_err(w->err, w->errlen, "geo tree deeper than 64");
        w->failed = 1;
        return;
    }
    if ((uint64_t)at + 8 > w->m->size) {
        set_err(w->err, w->errlen, "geo command outside the asset");
        w->failed = 1;
        w->depth--;
        return;
    }
    id = be32s(a + at);
    next = be32s(a + at + 4);

    switch (id) {
    case 0x00:  /* billboard: child at 0x8 */
        walk_child(w, at, be16s(a + at + 0x8));
        break;
    case 0x01:  /* sort: children at 0x22 (s16) and 0x24 (s32) */
        walk_child(w, at, be16s(a + at + 0x22));
        walk_child(w, at, be32s(a + at + 0x24));
        break;
    case 0x02:  /* bone: child at 0x8 (u8) */
        walk_child(w, at, (int32_t)a[at + 0x8]);
        break;
    case 0x03:  /* load DL: index at 0x8 */
        visit_dl(w, be16s(a + at + 0x8));
        break;
    case 0x05:  /* skinning: DL at 0x8, then a 0-terminated list from 0xA */
        visit_dl(w, be16s(a + at + 0x8));
        walk_dl_list(w, at + 0xA);
        break;
    case 0x06:  /* branch: child at 0x8 (s32) */
        walk_child(w, at, be32s(a + at + 0x8));
        break;
    case 0x07:  /* load DL: index at 0xA */
        visit_dl(w, be16s(a + at + 0xA));
        break;
    case 0x08:  /* LOD: child at 0x1C (s32) */
        walk_child(w, at, be32s(a + at + 0x1C));
        break;
    case 0x0A:  /* reference point: no child */
        break;
    case 0x0C: { /* selector: entry 0 of the 0xC array, as state 1 would */
        int16_t count = be16s(a + at + 0x8);

        if (count > 0) {
            walk_child(w, at, be32s(a + at + 0xC));
        }
        break;
    }
    case 0x0D:  /* box frustum test: child at 0x14 */
        walk_child(w, at, be16s(a + at + 0x14));
        break;
    case 0x0E:  /* sphere frustum test: child at 0x10 */
        walk_child(w, at, be16s(a + at + 0x10));
        break;
    case 0x0F:  /* zone visibility: child at 0x8 */
        walk_child(w, at, be16s(a + at + 0x8));
        break;
    case 0x10:  /* mip-setup DL select: the game emits a template DL here */
        if (w->v != NULL && w->v->mip != NULL) {
            w->v->mip(w->v->user, be32s(a + at + 0x8));
        }
        break;
    case 0x11:  /* load DL with vertex callbacks: index at 0x8 */
        visit_dl(w, be16s(a + at + 0x8));
        break;
    case 0x16:  /* multi-DL, 0-terminated list at 0x8 */
    case 0x18:  /* multi-DL with callbacks, same list shape */
        walk_dl_list(w, at + 0x8);
        break;
    default:
        break;
    }

    w->depth--;
    if (w->failed || next == 0) {
        return;
    }
    if (next < 0 || (uint64_t)at + (uint64_t)(uint32_t)next + 8 > w->m->size) {
        set_err(w->err, w->errlen, "next-command offset outside the asset");
        w->failed = 1;
        return;
    }
    walk_cmd(w, at + (uint32_t)next);
}

int mb_walk(const MbModel *m, const MbVisitor *v,
            int *visitedCount, char *err, size_t errlen)
{
    Walk w;
    int count = 0;

    if (visitedCount != NULL) {
        *visitedCount = 0;
    }
    if (m == NULL || m->asset == NULL) {
        set_err(err, errlen, "no model");
        return -1;
    }
    memset(&w, 0, sizeof(w));
    w.m = m;
    w.v = v;
    w.count = &count;
    w.err = err;
    w.errlen = errlen;
    walk_cmd(&w, m->geo);
    if (visitedCount != NULL) {
        *visitedCount = count;
    }
    if (w.failed) {
        return -1;
    }
    return 0;
}

int mb_ext_texture_ids(const MbModel *m, int *ids, int maxIds)
{
    int i;

    if (m == NULL || m->asset == NULL || m->texCount <= 0 ||
        (uint64_t)m->tex + 8 + (uint64_t)m->texCount * 8 > m->size) {
        return 0;
    }
    if ((be16(m->asset + m->tex + 6) & MB_EXT_TEX_FLAG) == 0) {
        return 0;
    }
    for (i = 0; i < m->texCount && i < maxIds; i++) {
        ids[i] = (int)be32s(m->asset + m->tex + 8 + (uint32_t)i * 8) +
                 MB_EXT_TEX_BASE;
    }
    return m->texCount;
}
