/*
 * frame_material: the material cache (task A5). C99.
 *
 * frame_material_get turns the decoder state at a draw into a BtMaterial,
 * through the shared material code in src/material.c (the code the model
 * viewer uses), and caches it: the same state returns the same handle without
 * new GPU objects.
 *
 * Where the data comes from: a frame reads textures straight from RDRAM, at
 * the addresses the decoder resolved (G_SETTIMG / G_LOADBLOCK / G_LOADTLUT).
 * BtMatSource.addrMode = BT_MAT_ADDR_ABSOLUTE and the GbiMemory wordSwapped
 * flag make gbi_read_bytes return the same bytes from a recomp-layout image as
 * from a big-endian one.
 *
 * The cache key is everything that changes the material:
 *   - the texture: address, fmt, siz, size, palette address, bank and count,
 *     TLUT mode, wrap, mask, and a cheap content hash of the texel bytes, so a
 *     texture that changes at a fixed address (animated or streamed) is not
 *     reused (labelled choice: material_source_hash covers the first and last
 *     64 bytes plus the length and the palette head);
 *   - the combiner words;
 *   - the merged othermode L/H (render class, alpha compare, cycle type);
 *   - the geometry-mode cull, z-buffer and fog bits;
 *   - the blend colour, whose alpha is the G_AC_THRESHOLD reference.
 * Prim and env colours are per-draw arguments of bt_draw_mesh, so they are not
 * keyed on.
 *
 * The table has a fixed limit (FRAME_MAT_MAX, the backend's material slots).
 * When it is full the least recently used entry is evicted: its material is
 * destroyed and its slot is reused by the backend, so a long session with
 * animated textures does not run out of material slots.
 */
#include "frame_internal.h"
#include "texdec.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define FRAME_MAT_MAX      512      /* == BT_MAX_MAT in src/gfx_sokol.c */
#define FRAME_MAT_BUCKETS  1024     /* power of two, twice the entry limit */

#define G_FOG 0x00010000u
#define G_CULL_BACK  0x00000400u    /* DEC-116: TEXRECT clears these, see below */
#define G_CULL_FRONT 0x00000200u

typedef struct {
    BtMatKey key;
    uint32_t texHash;               /* content hash of the texture bytes */
    uint32_t used;                  /* LRU tick */
    BtMaterial mat;
    /* DEC-92: what the entry's material actually does, kept so the census can
     * report a cache hit without rebuilding the description. */
    int cls, blend, alphaRef, zTest, zWrite, cull, combiner;
} MatEntry;

static struct {
    FrameCtx *owner;                /* the context the table belongs to */
    const uint8_t *ram;             /* the RAM image the entries were built from */
    MatEntry entries[FRAME_MAT_MAX];
    int count;
    int limit;
    uint32_t buckets[FRAME_MAT_BUCKETS];  /* entry index + 1; 0 = empty */
    uint32_t tick;
    uint32_t hits, misses, created, evicted, overflow, errors, untextured;
    uint32_t textured;              /* created materials whose texture decoded */
    uint32_t purges;                /* DEC-130: frame_material_trim purges */
} C;

/* ------------------------------------------------------- DEC-92 census ---
 *
 * BT_MODE_CENSUS=1 makes frame_material_get record one row per distinct
 * (combiner pair, othermode H/L, geometry-mode bits that the render class
 * reads) tuple: how many draws used it, the material we chose, and whether
 * that material was a fallback. The table is dumped by bt_replay at exit.
 *
 * A "fallback" is a draw that reached the backend's default material: the
 * material cache could not hand bt_gfx a material for the draw. The reasons
 * are counted separately:
 *   create  bt_material_create returned 0 (backend table full / not inited);
 *   tex     the decoder named a texture outside RDRAM (drawn untextured);
 *   tile    the render tile had no image address and no load tile matched, so
 *           tile 0 was sampled (material_resolve_tile's fallback).
 * A combiner outside the 8 named ones (BT_CC_CUSTOM) is not a fallback: the
 * shader evaluates its raw words.
 */
#define FRAME_CENSUS_MAX 2048

typedef struct {
    uint32_t w0, w1, omH, omL, geomode;  /* geomode = the bits the class reads */
    uint32_t draws;
    int cls, blend, alphaRef, zTest, zWrite, cull, combiner;
    uint32_t failed;                   /* draws whose material create was rejected */
    uint32_t texFail, tileFail;
} CensusRow;

static struct {
    int on;                            /* BT_MODE_CENSUS was set */
    CensusRow row[FRAME_CENSUS_MAX];
    int count;
    uint32_t draws, failed, texFail, tileFail, created, evicted, overflow;
} K;

/* Geometry-mode bits the render class and material_build read. */
#define CENSUS_GEOMODE_MASK 0x00030601u   /* G_ZBUFFER | G_LIGHTING | G_CULL_BACK | G_CULL_FRONT | G_FOG */

/* ------------------------------------------------- DEC-123 TEXRECT census ---
 *
 * BT_TEXRECT_CENSUS=1 records one row per TEXRECT draw, keyed by the reason
 * the material resolved with (BT_TEXREASON_* plus the three pre-decode
 * reasons "no-image", "mat-fail" and "untextured"), and dumps it at exit:
 * the count per reason, then one raw line per draw with the cycle type, tile,
 * fmt/siz, the texture dimensions, the image address found, the TLUT, dsdx,
 * dtdy and the combiner. The row itself keeps the first 10 raw lines of each
 * reason for the report. Dumped by bt_replay through
 * frame_material_texrect_census_dump; recorded only while the environment
 * variable is set. */
#define TEXC_REASON_MAX 16
#define TEXC_DRAW_MAX   4096
#define TEXC_SAMPLE_MAX 10

typedef struct {
    const char *reason;
    uint32_t draws;
    char sample[TEXC_SAMPLE_MAX][256];
    int sampleCount;
} TexCRow;

static struct {
    int on;
    TexCRow row[TEXC_REASON_MAX];
    int count;
    uint32_t total;
    char draw[TEXC_DRAW_MAX][256];
    int drawCount;
} TX;

/* The reason's row, created on first use. Unknown codes are counted as "?" so
 * a census never silently drops a draw. */
static TexCRow *texc_row(const char *reason)
{
    int i;

    for (i = 0; i < TX.count; i++) {
        if (strcmp(TX.row[i].reason, reason) == 0) {
            return &TX.row[i];
        }
    }
    if (TX.count >= TEXC_REASON_MAX) {
        return &TX.row[0];
    }
    i = TX.count++;
    TX.row[i].reason = reason;
    TX.row[i].draws = 0;
    TX.row[i].sampleCount = 0;
    return &TX.row[i];
}

/* One census row: the reason count plus the raw line kept while it fits. */
static void texc_record(const char *reason, const char *line)
{
    TexCRow *r;

    if (!TX.on) {
        return;
    }
    r = texc_row(reason);
    r->draws++;
    TX.total++;
    if (r->sampleCount < TEXC_SAMPLE_MAX) {
        snprintf(r->sample[r->sampleCount++], sizeof(r->sample[0]), "%s", line);
    }
    if (TX.drawCount < TEXC_DRAW_MAX) {
        snprintf(TX.draw[TX.drawCount], sizeof(TX.draw[0]), "%s", line);
        TX.drawCount++;
    }
}

/* ---------------------------------------------------------------- hashing --- */

static uint32_t mix(uint32_t h, uint32_t v)
{
    h ^= v;
    h *= 16777619u;
    h ^= h >> 13;
    return h;
}

static uint32_t key_hash(const BtMatKey *k, uint32_t texHash)
{
    uint32_t h = 2166136261u;
    int i;

    h = mix(h, texHash);
    h = mix(h, k->combine[0]);
    h = mix(h, k->combine[1]);
    h = mix(h, k->omH);
    h = mix(h, k->omL);
    h = mix(h, k->geomode);
    h = mix(h, (uint32_t)k->texOn);
    h = mix(h, (uint32_t)k->fmt);
    h = mix(h, (uint32_t)k->siz);
    h = mix(h, (uint32_t)k->palette);
    h = mix(h, k->texAddr);
    h = mix(h, k->tlutAddr);
    h = mix(h, (uint32_t)k->tlutCount);
    h = mix(h, (uint32_t)k->tlutMode);
    h = mix(h, (uint32_t)k->uls);
    h = mix(h, (uint32_t)k->ult);
    h = mix(h, (uint32_t)k->lrs);
    h = mix(h, (uint32_t)k->lrt);
    h = mix(h, (uint32_t)k->texScaleS);
    h = mix(h, (uint32_t)k->texScaleT);
    h = mix(h, (uint32_t)k->fallbackTile);
    h = mix(h, (uint32_t)k->cms);
    h = mix(h, (uint32_t)k->cmt);
    h = mix(h, (uint32_t)k->maskS);
    h = mix(h, (uint32_t)k->maskT);
    h = mix(h, k->tex1Addr);                  /* DEC-132 */
    h = mix(h, (uint32_t)(k->tex1Fmt | (k->tex1Siz << 4) | (k->tex1On << 8) |
                          (k->tex1Levels << 12)));
    for (i = 0; i < 4; i++) {
        h = mix(h, k->blend[i]);
    }
    return h;
}

/* The key is memset before it is filled, so memcmp sees no padding. */
static int key_equal(const BtMatKey *a, const BtMatKey *b)
{
    return memcmp(a, b, sizeof(*a)) == 0;
}

/* ------------------------------------------------------------------ table --- */

static void cache_clear(FrameCtx *f)
{
    C.owner = f;
    C.ram = f ? f->mem.ram : NULL;
    C.count = 0;
    C.limit = FRAME_MAT_MAX;
    C.tick = 0;
    memset(C.buckets, 0, sizeof(C.buckets));
    C.hits = C.misses = C.created = C.evicted = 0;
    C.overflow = C.errors = C.untextured = C.textured = 0;
}

static void cache_ensure(FrameCtx *f)
{
    if (C.owner != f || C.ram != f->mem.ram) {
        cache_clear(f);
    }
}

/* Add one entry to the open-addressed index. */
static void cache_index_entry(int index)
{
    uint32_t slot = key_hash(&C.entries[index].key, C.entries[index].texHash) &
                    (FRAME_MAT_BUCKETS - 1u);

    while (C.buckets[slot] != 0) {
        slot = (slot + 1u) & (FRAME_MAT_BUCKETS - 1u);
    }
    C.buckets[slot] = (uint32_t)(index + 1);
}

/* Rebuild the open-addressed index from the live entries. Runs on eviction
 * (the table holds at most 512 entries). */
static void cache_reindex(void)
{
    int i;

    memset(C.buckets, 0, sizeof(C.buckets));
    for (i = 0; i < C.count; i++) {
        cache_index_entry(i);
    }
}

static int cache_find(const BtMatKey *k, uint32_t texHash)
{
    uint32_t slot = key_hash(k, texHash) & (FRAME_MAT_BUCKETS - 1u);
    int probes;

    for (probes = 0; probes < FRAME_MAT_BUCKETS; probes++) {
        uint32_t b = C.buckets[slot];
        if (b == 0) {
            return -1;
        }
        if (C.entries[b - 1].texHash == texHash &&
            key_equal(&C.entries[b - 1].key, k)) {
            return (int)(b - 1);
        }
        slot = (slot + 1u) & (FRAME_MAT_BUCKETS - 1u);
    }
    return -1;
}

/* Drop the least recently used entry so its table slot can be reused. The
 * entry's material is destroyed (DEC-92), which returns its backend slot:
 * bt_material_create reuses a destroyed slot, so the 512-material table cannot
 * be exhausted by a long session. The destroy is immediate and safe because a
 * draw command copies the material description when it is recorded. */
static void cache_evict_one(void)
{
    int i, victim = 0;

    if (C.count <= 0) {
        return;
    }
    for (i = 1; i < C.count; i++) {
        if (C.entries[i].used < C.entries[victim].used) {
            victim = i;
        }
    }
    if (C.entries[victim].mat.id != 0) {
        bt_material_destroy(C.entries[victim].mat);
    }
    C.entries[victim] = C.entries[C.count - 1];
    C.count--;
    C.evicted++;
    cache_reindex();
}

/* ------------------------------------------------------------- key building --- */

/* Fill a key from the decoder state, as the viewer's fill_group does, but
 * without prim/env (per-draw in bt_gfx) and with the tile mask bits added.
 * *usable is 0 when even tile 0 has no descriptor: the draw is untextured. */
static void build_key(const GbiState *st, BtMatKey *k, int *usable)
{
    int tile = 0, src = 0, fallback = 0;

    memset(k, 0, sizeof(*k));
    k->combine[0] = st->combine[0];
    k->combine[1] = st->combine[1];
    k->omH = st->othermodeH;
    k->omL = st->othermodeL;
    k->geomode = st->geometryMode;
    k->texScaleS = st->texScaleS;
    k->texScaleT = st->texScaleT;
    k->tlutAddr = st->tlutAddr;
    k->tlutCount = st->tlutCount;
    k->tlutMode = (int)((st->othermodeH >> 14) & 3);
    k->primDepth = st->primDepth;
    memcpy(k->blend, st->blend, 4);

    *usable = 0;
    if (!material_resolve_tile(st, &tile, &src, &fallback)) {
        k->texOn = 0;
        return;
    }
    k->texOn = st->texOn ? 1 : 0;
    k->tile = tile;
    k->fallbackTile = fallback;
    /* adb2459: the format and image address come from the load tile that
     * writes the render tile's tmem (src), so a tile the mip template
     * configured but never loaded samples the data that is actually there. */
    /* DEC-87: fmt/siz/palette come from the render tile, the one the RDP
     * samples with. material_resolve_tile only accepts a load tile whose fmt
     * and siz agree, so this matches the load tile's in practice; taking them
     * from the render tile keeps the two callers of the key identical. */
    k->fmt = st->tile[tile].fmt;
    k->siz = st->tile[tile].siz;
    k->palette = st->tile[tile].palette;
    /* A5: the address resolved through the segment table at the load, not the
     * raw SETTIMG value (which may be segment-relative). */
    k->texAddr = st->texImagePhys[src];
    k->tlutAddr = st->tlutPhys;
    k->uls = st->tile[tile].uls;
    k->ult = st->tile[tile].ult;
    k->lrs = st->tile[tile].lrs;
    k->lrt = st->tile[tile].lrt;
    k->cms = st->tile[tile].cms;
    k->cmt = st->tile[tile].cmt;
    k->maskS = st->tile[tile].maskS;
    k->maskT = st->tile[tile].maskT;
    *usable = 1;
}

/* ------------------------------------------------------------- census --- */

/* The render class a built description implements. material_build maps the
 * class onto the blend, so this reads it back (the class itself is not in
 * BtMaterialDesc). */
static int desc_class(const BtMaterialDesc *d)
{
    switch (d->blend) {
    case BT_BLEND_ALPHA: return RM_XLU;
    case BT_BLEND_DECAL: return RM_DECAL;
    case BT_BLEND_ALPHATEST: return RM_CUTOUT;
    default: return RM_OPAQUE;
    }
}

/* Record one draw. key is the cache key the draw resolved to; the class and
 * material fields are what the draw's material does (from the built
 * description or the cached entry). createFailed/texFail/tileFail are the
 * three reasons a draw reaches the backend's default material. */
static void census_record(const BtMatKey *k, int cls, int blend, int alphaRef,
                          int zTest, int zWrite, int cull, int combiner,
                          int createFailed, int texFail, int tileFail)
{
    uint32_t geomode = k->geomode & CENSUS_GEOMODE_MASK;
    int i;

    if (!K.on) {
        return;
    }
    K.draws++;
    if (createFailed) K.failed++;
    if (texFail) K.texFail++;
    if (tileFail) K.tileFail++;

    for (i = 0; i < K.count; i++) {
        CensusRow *r = &K.row[i];

        if (r->w0 == k->combine[0] && r->w1 == k->combine[1] &&
            r->omH == k->omH && r->omL == k->omL && r->geomode == geomode) {
            break;
        }
    }
    if (i == K.count) {
        if (K.count >= FRAME_CENSUS_MAX) {
            return;
        }
        memset(&K.row[i], 0, sizeof(K.row[i]));
        K.row[i].w0 = k->combine[0];
        K.row[i].w1 = k->combine[1];
        K.row[i].omH = k->omH;
        K.row[i].omL = k->omL;
        K.row[i].geomode = geomode;
        K.count++;
    }
    K.row[i].draws++;
    K.row[i].cls = cls;
    K.row[i].blend = blend;
    K.row[i].alphaRef = alphaRef;
    K.row[i].zTest = zTest;
    K.row[i].zWrite = zWrite;
    K.row[i].cull = cull;
    K.row[i].combiner = combiner;
    if (createFailed) K.row[i].failed++;
    if (texFail) K.row[i].texFail++;
    if (tileFail) K.row[i].tileFail++;
}

static const char *census_class_name(int cls)
{
    switch (cls) {
    case RM_XLU: return "xlx";
    case RM_DECAL: return "decal";
    case RM_CUTOUT: return "cutout";
    default: return "opaque";
    }
}

static const char *census_combiner_name(int cc)
{
    static const char *n[] = {
        "TEX_PRIM_ENV", "SHADE_PRIM_ENV", "MIP_LERP", "TEX_PRIM_ENV_PRIM_A",
        "TEX_PRIM_ENV_ALT", "TEX1_PRIM_LERP", "SHADE_PRIM_ENV_PRIM_A",
        "MIP_LERP_PRIM_A", "CUSTOM"
    };
    return (cc >= 0 && cc <= BT_CC_CUSTOM) ? n[cc] : "?";
}

void frame_material_census_reset(void)
{
    memset(&K, 0, sizeof(K));
    K.on = getenv("BT_MODE_CENSUS") != NULL;
    /* DEC-123: the TEXRECT census is its own switch and its own table. */
    memset(&TX, 0, sizeof(TX));
    TX.on = getenv("BT_TEXRECT_CENSUS") != NULL;
}

int frame_material_census_enabled(void)
{
    return K.on;
}

/* DEC-123: dump the TEXRECT census: the counts per material reason (largest
 * first), then every raw draw line. Silent when BT_TEXRECT_CENSUS is unset. */
void frame_material_texrect_census_dump(FILE *fp)
{
    int i, j;

    if (!TX.on || !fp) {
        return;
    }
    fprintf(fp, "BT_TEXRECT_CENSUS texrects=%u reasons=%d\n", TX.total, TX.count);
    fprintf(fp, "reason draws\n");
    for (i = 0; i < TX.count; i++) {
        int best = i;
        for (j = i + 1; j < TX.count; j++) {
            if (TX.row[j].draws > TX.row[best].draws) best = j;
        }
        if (best != i) {
            TexCRow tmp = TX.row[i];
            TX.row[i] = TX.row[best];
            TX.row[best] = tmp;
        }
        fprintf(fp, "%s %u\n", TX.row[i].reason, TX.row[i].draws);
    }
    for (i = 0; i < TX.count; i++) {
        for (j = 0; j < TX.row[i].sampleCount; j++) {
            fprintf(fp, "SAMPLE reason=%s %s\n", TX.row[i].reason,
                    TX.row[i].sample[j]);
        }
    }
    for (i = 0; i < TX.drawCount; i++) {
        fprintf(fp, "TEXRECT %s\n", TX.draw[i]);
    }
}

/* DEC-123: one census line from the TEXRECT callback (frame.c), where the
 * rectangle's words, tiles and combiner are in hand. */
void frame_material_texrect_census_add(const char *reason, const char *line)
{
    if (!TX.on || !line) {
        return;
    }
    texc_record(reason ? reason : "?", line);
}

/* Dump the census, sorted by draws descending, to fp. Called by bt_replay at
 * exit; the header names the columns. */
void frame_material_census_dump(FILE *fp)
{
    int order[FRAME_CENSUS_MAX];
    int i, j;

    if (!K.on || !fp) {
        return;
    }
    for (i = 0; i < K.count; i++) {
        order[i] = i;
    }
    for (i = 1; i < K.count; i++) {
        int v = order[i];
        for (j = i - 1; j >= 0 && K.row[order[j]].draws < K.row[v].draws; j--) {
            order[j + 1] = order[j];
        }
        order[j + 1] = v;
    }
    fprintf(fp, "BT_MODE_CENSUS draws=%u tuples=%d failed=%u texFail=%u tileFail=%u\n",
            K.draws, K.count, K.failed, K.texFail, K.tileFail);
    fprintf(fp, "draws w0 w1 omH omL geomode class blend alphaRef zTest zWrite cull combiner failed texFail tileFail\n");
    for (i = 0; i < K.count; i++) {
        const CensusRow *r = &K.row[order[i]];

        fprintf(fp, "%u %08X %08X %08X %08X %08X %s %d %d %d %d %d %s %u %u %u\n",
                r->draws, r->w0, r->w1, r->omH, r->omL, r->geomode,
                census_class_name(r->cls), r->blend, r->alphaRef,
                r->zTest, r->zWrite, r->cull, census_combiner_name(r->combiner),
                r->failed, r->texFail, r->tileFail);
    }
}

/* --------------------------------------------------------- DEC-124 stretch ---
 *
 * Some surfaces sample one line of their texture: the S (or T) range the draw
 * covers is under one texel while the texture is larger in that direction, so
 * the whole surface shows a single column (or row) of the image. Others draw a
 * texture that is only one texel in a direction the surface spans, so one row
 * of the image repeats over the whole surface. Both look like "a stretched
 * row/column" in a capture.
 *
 * The trace reports, per draw, the S/T range in texels (after the G_TEXTURE
 * scale, the same product the shader's uv normalisation uses) next to the
 * material state the viewer's MAT line prints, and counts the draws per cause.
 * It is diagnostics only: nothing here changes what is drawn.
 */
#define STRETCH_MAX_PRINTS 64
#define STRETCH_CAUSE_S   1     /* S range under one texel, texture wider */
#define STRETCH_CAUSE_T   2     /* T range under one texel, texture taller */
#define STRETCH_CAUSE_TEXS 4    /* texture one texel wide, draw spans more */
#define STRETCH_CAUSE_TEXT 8    /* texture one texel tall, draw spans more */
#define STRETCH_CAUSE_TGEN 16   /* G_TEXTURE_GEN produced the same ST everywhere */
#define STRETCH_CAUSE_NOTEX 32  /* a textured draw with no decoded texture */

static struct {
    int on;
    int drawTrace;              /* BT_DRAW_TRACE: one line per textured draw */
    uint32_t maxPrints;         /* BT_STRETCH_MAX, default STRETCH_MAX_PRINTS */
    uint32_t draws, prints;
    uint32_t cause[6];          /* s, t, texS, texT, tgen, notex */
    uint32_t byKind[2];         /* triangles, TEXRECTs */
    uint32_t texgenDraws;       /* draws that ran G_TEXTURE_GEN */
    /* DEC-124: draws whose S/T range leaves the tile window, by wrap mode.
     * GLideN64 clamps at the window, then wraps by mask and mirrors by cms/cmt
     * (glsl_CombinerProgramBuilderFast.cpp:1290-1310); bt's sampler does the
     * wrap on the whole image instead, with no window clamp and no mask. */
    uint32_t outS, outT, outBoth;          /* range past the window on S / T */
    uint32_t outByMode[4][4];              /* [cms][cmt] draws past the window */
    uint32_t outMask[16][16];              /* [maskS][maskT] draws past the window */
    uint32_t outShift[16][16];             /* [shiftS][shiftT] draws past the window */
} S;

static void stretch_reset(void)
{
    const char *max = getenv("BT_STRETCH_MAX");

    memset(&S, 0, sizeof(S));
    S.on = getenv("BT_STRETCH_TRACE") != NULL || getenv("BT_DRAW_TRACE") != NULL;
    S.drawTrace = getenv("BT_DRAW_TRACE") != NULL;
    S.maxPrints = STRETCH_MAX_PRINTS;
    if (max) {
        long v = strtol(max, NULL, 10);

        if (v > 0) {
            S.maxPrints = (uint32_t)v;
        }
    }
}

/* The texture size the shader normalises by (texSizeN64 when the material has
 * one, else the decoded image's size, else the tile size). */
static void stretch_tex_size(const GbiState *st, const int texSize[2], int out[2])
{
    int tile, src, fb;

    out[0] = texSize ? texSize[0] : 0;
    out[1] = texSize ? texSize[1] : 0;
    if (out[0] <= 0 || out[1] <= 0) {
        if (material_resolve_tile(st, &tile, &src, &fb)) {
            out[0] = material_texel_dim(st->tile[tile].uls, st->tile[tile].lrs);
            out[1] = material_texel_dim(st->tile[tile].ult, st->tile[tile].lrt);
        }
    }
}

void frame_material_stretch_draw(FrameCtx *f, const GbiState *st, BtMaterial m,
                                 const int texSize[2], const BtStretchInfo *info)
{
    int tw, th, tile, src, fb, causes = 0, kind;
    int size[2] = { 0, 0 };
    float absS, absT, extent;

    if (!S.on || !st || !info) {
        return;
    }
    kind = info->kind;
    extent = info->extent;
    /* DEC-124: BT_DRAW_TRACE=1 prints one line per textured draw with its
     * screen box, so a bad capture region can be traced back to the draws
     * that cover it. Diagnostic only. */
    if (S.drawTrace) {
        int tIdx = 0, tSrc = 0, tFb = 0;
        int sz[2] = { 0, 0 };

        material_resolve_tile(st, &tIdx, &tSrc, &tFb);
        stretch_tex_size(st, texSize, sz);
        fprintf(stderr, "DRAW %s mat=%u box=%.1f,%.1f-%.1f,%.1f "
                "sSpan=%.3f tSpan=%.3f texOn=%d texd=%d tile=%d src=%d "
                "fmt=%d siz=%d tex=%dx%d uls=%d ult=%d lrs=%d lrt=%d "
                "cms=%d cmt=%d maskS=%d maskT=%d shiftS=%d shiftT=%d "
                "line=%d load=%d imageW=%d texScaleS=%d texScaleT=%d "
                "comb=%08X/%08X omH=%08X omL=%08X addr=%08X phys=%08X "
                "st=%d,%d %d,%d %d,%d\n",
                kind == 1 ? "TEXRECT" : "TRI", (unsigned)m.id,
                info->x0, info->y0, info->x1, info->y1,
                info->sSpan, info->tSpan, st->texOn,
                frame_material_textured(m), tIdx, tSrc,
                st->tile[tIdx].fmt, st->tile[tIdx].siz, sz[0], sz[1],
                st->tile[tIdx].uls, st->tile[tIdx].ult,
                st->tile[tIdx].lrs, st->tile[tIdx].lrt,
                st->tile[tIdx].cms, st->tile[tIdx].cmt,
                st->tile[tIdx].maskS, st->tile[tIdx].maskT,
                st->tile[tIdx].shiftS, st->tile[tIdx].shiftT,
                (int)st->tile[tSrc].line, (int)st->loadKind[tSrc],
                (int)st->imageWidth,
                st->texScaleS, st->texScaleT,
                (unsigned)st->combine[0], (unsigned)st->combine[1],
                (unsigned)st->othermodeH, (unsigned)st->othermodeL,
                (unsigned)st->texImageAddr[tSrc], (unsigned)st->texImagePhys[tSrc],
                info->stOut ? info->stOut[0] : 0, info->stOut ? info->stOut[1] : 0,
                info->stOut ? info->stOut[2] : 0, info->stOut ? info->stOut[3] : 0,
                info->stOut ? info->stOut[4] : 0, info->stOut ? info->stOut[5] : 0);
    }
    /* A draw whose combiner reads no texel and whose G_TEXTURE is off samples
     * nothing, so a zero span is not a stretch. Same test as the viewer's
     * group_expects_texture (tools/bt_view.c). */
    if (!st->texOn && !material_combiner_uses_texel(st->combine)) {
        return;
    }
    /* A material the cache built without a texture (texFail above, or a tile
     * that resolved to none) draws white, not a stretched line. */
    if (frame_material_textured(m) == 0) {
        return;
    }
    S.draws++;
    if (kind >= 0 && kind < 2) {
        S.byKind[kind]++;
    }
    if (info->texgen) {
        S.texgenDraws++;
    }
    stretch_tex_size(st, texSize, size);
    tw = size[0];
    th = size[1];
    absS = info->sSpan < 0.0f ? -info->sSpan : info->sSpan;
    absT = info->tSpan < 0.0f ? -info->tSpan : info->tSpan;
    if (!material_resolve_tile(st, &tile, &src, &fb) || tw <= 0 || th <= 0) {
        /* A draw that names a texture but decodes none is a different fault
         * (DEC-87's noTexGroups); the trace only reports the count. */
        if (st->texOn && st->texImagePhys[0] != 0) {
            S.cause[5]++;
        }
        return;
    }
    /* DEC-124: does the draw's S/T range leave the tile window? GLideN64
     * clamps at [uls..lrs]/[ult..lrt] in tile-relative texels (Accurate
     * factory:290-292, vClamp = tileWidth - 1) before it wraps by mask and
     * mirrors by cms/cmt (glsl_CombinerProgramBuilderAccurate.cpp:1119-1134).
     * The vertex S/T is raw S10.5 and the shader's texel is
     * (rawST / 32) * texScale / 65536, so the comparison must apply that
     * scale; comparing raw/32 against the window (as this trace used to)
     * reports every draw as out of window because texScale is 0.5. */
    if (info->stOut != NULL) {
        int wS = material_texel_dim(st->tile[tile].uls, st->tile[tile].lrs);
        int wT = material_texel_dim(st->tile[tile].ult, st->tile[tile].lrt);
        int i2;
        float kS = (st->texScaleS ? (float)st->texScaleS / 65536.0f : 1.0f) / 32.0f;
        float kT = (st->texScaleT ? (float)st->texScaleT / 65536.0f : 1.0f) / 32.0f;
        float loS = (float)st->tile[tile].uls / 4.0f;
        float loT = (float)st->tile[tile].ult / 4.0f;
        float hiS = loS + (float)(wS > 0 ? wS - 1 : 0);
        float hiT = loT + (float)(wT > 0 ? wT - 1 : 0);
        float s0 = (float)info->stOut[0] * kS, s1 = s0;
        float t0 = (float)info->stOut[1] * kT, t1 = t0;

        for (i2 = 1; i2 < 3; i2++) {
            float sv = (float)info->stOut[i2 * 2] * kS;
            float tv = (float)info->stOut[i2 * 2 + 1] * kT;

            if (sv < s0) s0 = sv;
            if (sv > s1) s1 = sv;
            if (tv < t0) t0 = tv;
            if (tv > t1) t1 = tv;
        }
        if (s0 < loS - 0.001f || s1 > hiS + 0.001f ||
            t0 < loT - 0.001f || t1 > hiT + 0.001f) {
            int cms = st->tile[tile].cms, cmt = st->tile[tile].cmt;

            if (s0 < loS - 0.001f || s1 > hiS + 0.001f) S.outS++;
            if (t0 < loT - 0.001f || t1 > hiT + 0.001f) S.outT++;
            if ((s0 < loS - 0.001f || s1 > hiS + 0.001f) &&
                (t0 < loT - 0.001f || t1 > hiT + 0.001f)) S.outBoth++;
            if (cms < 4 && cmt < 4) S.outByMode[cms][cmt]++;
            S.outMask[st->tile[tile].maskS & 15][st->tile[tile].maskT & 15]++;
            S.outShift[st->tile[tile].shiftS & 15][st->tile[tile].shiftT & 15]++;
        }
    }
    /* A stretch of the kind Ward reports is a surface that samples *one line*
     * of a larger image: every vertex carries the same S (or the same T), so
     * the span is exactly 0. A sub-texel but non-zero span is an ordinary
     * small or oblique triangle, which is not what "stretched" means. */
    if (tw > 1 && absS <= 0.001f && extent >= STRETCH_MIN_PIXELS) causes |= STRETCH_CAUSE_S;
    if (th > 1 && absT <= 0.001f && extent >= STRETCH_MIN_PIXELS) causes |= STRETCH_CAUSE_T;
    if (tw == 1 && absS > 1.0f && extent >= STRETCH_MIN_PIXELS) causes |= STRETCH_CAUSE_TEXS;
    if (th == 1 && absT > 1.0f && extent >= STRETCH_MIN_PIXELS) causes |= STRETCH_CAUSE_TEXT;
    /* DEC-124: a generated ST that is the same for every vertex is the texgen
     * fault itself (a zero LookAt axis, or no LookAt decoded), whether or not
     * the surface is large enough to be counted as a stretch. */
    if (info->texgen && absS <= 0.001f && absT <= 0.001f) {
        causes |= STRETCH_CAUSE_TGEN;
    }
    if (causes == 0) {
        return;
    }
    S.cause[0] += (causes & STRETCH_CAUSE_S) ? 1u : 0u;
    S.cause[1] += (causes & STRETCH_CAUSE_T) ? 1u : 0u;
    S.cause[2] += (causes & STRETCH_CAUSE_TEXS) ? 1u : 0u;
    S.cause[3] += (causes & STRETCH_CAUSE_TEXT) ? 1u : 0u;
    S.cause[4] += (causes & STRETCH_CAUSE_TGEN) ? 1u : 0u;
    if (S.prints >= S.maxPrints) {
        return;
    }
    S.prints++;
    if (info->texgen) {
        /* DEC-124: the texgen state at the draw: the LookAt axes the decoder
         * holds (GbiState.lookat, normalized), the normals the vertices carry,
         * and the ST the loaded and generated values give. Compare with
         * GLideN64 gSP.cpp:888-916 (gSPProcessVertex) and gSPUpdateLookatVectors
         * gSP.cpp:461-467. */
        fprintf(stderr, "TGEN task=%d mat=%u lookatEnable=%d "
                "lookatX=%.4f,%.4f,%.4f lookatY=%.4f,%.4f,%.4f "
                "n=%d,%d,%d %d,%d,%d %d,%d,%d "
                "stRaw=%d,%d %d,%d %d,%d stGen=%d,%d %d,%d %d,%d "
                "geomode=%08X\n",
                f ? f->traceTask : -1, (unsigned)m.id, (int)st->lookatEnable,
                st->lookat[0][0], st->lookat[0][1], st->lookat[0][2],
                st->lookat[1][0], st->lookat[1][1], st->lookat[1][2],
                info->normal ? (int)(int8_t)info->normal[0] : 0,
                info->normal ? (int)(int8_t)info->normal[1] : 0,
                info->normal ? (int)(int8_t)info->normal[2] : 0,
                info->normal ? (int)(int8_t)info->normal[3] : 0,
                info->normal ? (int)(int8_t)info->normal[4] : 0,
                info->normal ? (int)(int8_t)info->normal[5] : 0,
                info->normal ? (int)(int8_t)info->normal[6] : 0,
                info->normal ? (int)(int8_t)info->normal[7] : 0,
                info->normal ? (int)(int8_t)info->normal[8] : 0,
                info->stRaw ? info->stRaw[0] : 0, info->stRaw ? info->stRaw[1] : 0,
                info->stRaw ? info->stRaw[2] : 0, info->stRaw ? info->stRaw[3] : 0,
                info->stRaw ? info->stRaw[4] : 0, info->stRaw ? info->stRaw[5] : 0,
                info->stOut ? info->stOut[0] : 0, info->stOut ? info->stOut[1] : 0,
                info->stOut ? info->stOut[2] : 0, info->stOut ? info->stOut[3] : 0,
                info->stOut ? info->stOut[4] : 0, info->stOut ? info->stOut[5] : 0,
                (unsigned)st->geometryMode);
    }
    fprintf(stderr, "STRETCH task=%d %s mat=%u cause=%s%s%s%s%s "
            "sSpan=%.3f tSpan=%.3f extent=%.1f texgen=%d "
            "st=%d,%d %d,%d %d,%d "
            "texOn=%d tile=%d srcTile=%d fb=%d load=%d imageW=%d "
            "addr=0x%08x fmt=%d siz=%d line=%d tmem=%d pal=%d maskS=%d maskT=%d "
            "tex=%dx%d uls=%d ult=%d lrs=%d lrt=%d texScaleS=%d texScaleT=%d "
            "geomode=%08X comb=%08X/%08X omH=%08X omL=%08X\n",
            f ? f->traceTask : -1, kind == 1 ? "TEXRECT" : "TRI",
            (unsigned)m.id,
            (causes & STRETCH_CAUSE_S) ? "s" : "",
            (causes & STRETCH_CAUSE_T) ? "t" : "",
            (causes & STRETCH_CAUSE_TEXS) ? "texS" : "",
            (causes & STRETCH_CAUSE_TEXT) ? "texT" : "",
            (causes & STRETCH_CAUSE_TGEN) ? "tgen" : "",
            absS, absT, extent, info->texgen,
            info->stOut ? info->stOut[0] : 0, info->stOut ? info->stOut[1] : 0,
            info->stOut ? info->stOut[2] : 0, info->stOut ? info->stOut[3] : 0,
            info->stOut ? info->stOut[4] : 0, info->stOut ? info->stOut[5] : 0,
            st->texOn, tile, src, fb, (int)st->loadKind[src], (int)st->imageWidth,
            (unsigned)st->texImagePhys[src], (int)st->tile[tile].fmt,
            (int)st->tile[tile].siz, (int)st->tile[src].line, (int)st->tile[src].tmem,
            (int)st->tile[tile].palette, (int)st->tile[tile].maskS,
            (int)st->tile[tile].maskT, tw, th,
            (int)st->tile[tile].uls, (int)st->tile[tile].ult,
            (int)st->tile[tile].lrs, (int)st->tile[tile].lrt,
            (int)st->texScaleS, (int)st->texScaleT,
            (unsigned)st->geometryMode,
            (unsigned)st->combine[0], (unsigned)st->combine[1],
            (unsigned)st->othermodeH, (unsigned)st->othermodeL);
}

void frame_material_stretch_dump(FILE *fp)
{
    if (!S.on || !fp) {
        return;
    }
    fprintf(fp, "BT_STRETCH_TRACE draws=%u tris=%u texrects=%u texgen=%u "
            "stretched=%u s=%u t=%u texS=%u texT=%u tgen=%u notex=%u printed=%u\n",
            S.draws, S.byKind[0], S.byKind[1], S.texgenDraws,
            S.cause[0] + S.cause[1] + S.cause[2] + S.cause[3] + S.cause[4],
            S.cause[0], S.cause[1], S.cause[2], S.cause[3], S.cause[4],
            S.cause[5], S.prints);
    /* DEC-124: draws whose S/T leaves the tile window, which is where bt's
     * whole-image sampler and GLideN64's clamp-at-window + mask + mirror
     * differ. The per-mode/mask/shift tables are printed only where used. */
    fprintf(fp, "BT_STRETCH_WINDOW outS=%u outT=%u outBoth=%u\n",
            S.outS, S.outT, S.outBoth);
    {
        int a, b;

        for (a = 0; a < 4; a++)
            for (b = 0; b < 4; b++)
                if (S.outByMode[a][b])
                    fprintf(fp, "BT_STRETCH_WINDOW mode cms=%d cmt=%d %u\n",
                            a, b, S.outByMode[a][b]);
        for (a = 0; a < 16; a++)
            for (b = 0; b < 16; b++)
                if (S.outMask[a][b])
                    fprintf(fp, "BT_STRETCH_WINDOW mask maskS=%d maskT=%d %u\n",
                            a, b, S.outMask[a][b]);
        for (a = 0; a < 16; a++)
            for (b = 0; b < 16; b++)
                if (S.outShift[a][b])
                    fprintf(fp, "BT_STRETCH_WINDOW shift shiftS=%d shiftT=%d %u\n",
                            a, b, S.outShift[a][b]);
    }
}

/* -------------------------------------------------------------------- API --- */

/* DEC-86 trace: a local copy of material.c's static map_format, so the trace
 * can decode one texel row without changing the shared code. */
static TdFormat trace_map_format(int fmt, int siz, int *ok)
{
    *ok = 1;
    switch (fmt) {
    case 0:  if (siz == 2) return TD_RGBA16;
             if (siz == 3) return TD_RGBA32; break;
    case 2:  if (siz == 0) return TD_CI4;
             if (siz == 1) return TD_CI8; break;
    case 3:  if (siz == 0) return TD_IA4;
             if (siz == 1) return TD_IA8;
             if (siz == 2) return TD_IA16; break;
    case 4:  if (siz == 0) return TD_I4;
             if (siz == 1) return TD_I8; break;
    default: break;
    }
    *ok = 0;
    return TD_RGBA16;
}

static BtMaterial frame_material_get_impl(FrameCtx *f, const GbiState *st,
                                          int texSize[2], int forceTexture,
                                          int texrectTile, const char **reasonOut,
                                          uint32_t *addrOut)
{
    BtMatSource src;
    BtMatKey key;
    BtMaterialDesc desc;
    BtTex tex = { 0 }, pal = { 0 };
    BtMaterial mat = { 0 };
    uint32_t texHash = 0;
    int cutout = 0;
    int usable = 0;
    int texFail = 0;
    int index;
    /* DEC-123: the name the TEXRECT census files this draw under, and the
     * image address the rect samples (0 = none). */
    const char *rectReason = "ok";
    uint32_t rectAddr = 0;

    texSize[0] = 0;
    texSize[1] = 0;
    if (reasonOut) *reasonOut = "ok";
    if (addrOut) *addrOut = 0;
    if (!f || !st) {
        return (BtMaterial){ 0 };
    }
    cache_ensure(f);

    memset(&src, 0, sizeof(src));
    src.mem = &f->mem;
    src.dataSize = f->mem.ramSize;
    src.addrMode = BT_MAT_ADDR_ABSOLUTE;

    build_key(st, &key, &usable);
    /* DEC-123: COPY and FILL ignore the G_SETCOMBINE words (GLideN64
     * CombinerInfo::update, Combiner.cpp:279-286); rewrite them so the built
     * material, its cache key and the census all carry the mux that is actually
     * drawn. material_combiner below then reports BT_CC_CUSTOM for them. Any
     * other cycle type keeps its words (material_rect_combine returns 0). */
    {
        uint32_t rectWords[2];

        if (material_rect_combine((unsigned)((key.omH >> 20) & 3u), rectWords)) {
            key.combine[0] = rectWords[0];
            key.combine[1] = rectWords[1];
        }
    }
    if (forceTexture) {
        uint32_t fogWords[2], fogOmL;

        /* The fog-colour flash blender (material_rect_fog_blend): draw the
         * rect as an alpha blend of PRIM, which frame_rdp_texrect sets to the
         * fog colour. */
        if (material_rect_fog_blend(key.omH, key.omL, fogWords, &fogOmL)) {
            key.combine[0] = fogWords[0];
            key.combine[1] = fogWords[1];
            key.omL = fogOmL;
        }
    }
    if (forceTexture) {
        GbiState rectState = *st;
        int sourceTile = -1;
        int loadTile = -1;
        int resolvedTile = -1;
        int resolvedSrc = -1;
        int fallback = 0;
        key.texOn = 1;
        key.tile = texrectTile & 7;
        key.fallbackTile = 0;
        key.texAddr = 0;
        /* DEC-123: resolve the rect's own tile with the one rule every other
         * caller of the state uses (build_key, bt_view, bt_texdump):
         * material_resolve_tile. It takes the image address from the load tile
         * that wrote the render tile's TMEM, and falls back to tile 0 - the
         * tile the RDP keeps as its render tile - when nothing did. TEXRECT
         * selects its tile in gDPTextureRectangle (gDP.cpp:886-891) by
         * swapping gSP.textureTile[0] with &gDP.tiles[tile], so the tile field
         * is the render tile here exactly as it is for a triangle. The hand
         * search this replaces ignored texImageAddr[] and could only see
         * texImagePhys[] plus a same-TMEM-same-fmt scan, which reported
         * "no-image" for rects whose tile 0 had an address. */
        rectState.texTile = (uint8_t)(texrectTile & 7);
        if (material_resolve_tile(&rectState, &resolvedTile, &resolvedSrc,
                                  &fallback)) {
            sourceTile = resolvedSrc;
            loadTile = resolvedSrc;
            key.tile = resolvedTile;
            key.fallbackTile = fallback;
        }
        /* DEC-116: a textured rectangle is a screen-space sprite and GLideN64
         * clears culling for every one of them (GraphicsDrawer::drawTexturedRect,
         * GraphicsDrawer.cpp:1326 "Don't update cull mode" and :1342
         * gfxContext.enable(enable::CULL_FACE, false)). A leftover G_CULL_BACK
         * from the geometry task would clip the rect's strip and leave the
         * frame black. Clearing it in the key keeps the material cache honest:
         * material_build derives desc.cull from the key. */
        key.geomode &= ~(G_CULL_BACK | G_CULL_FRONT);
        if (sourceTile >= 0) {
            const int rectTile = key.tile;

            /* build_key above read the tile fields off st->texTile (the RSP
             * texture tile, cleared by gbi_reset_task and unrelated to this
             * rect). The rect samples key.tile, so take the format, size,
             * palette and the sampled window from that descriptor, exactly as
             * build_key does for the render tile of a triangle. */
            key.fmt = rectState.tile[rectTile].fmt;
            key.siz = rectState.tile[rectTile].siz;
            key.palette = rectState.tile[rectTile].palette;
            key.uls = rectState.tile[rectTile].uls;
            key.ult = rectState.tile[rectTile].ult;
            key.lrs = rectState.tile[rectTile].lrs;
            key.lrt = rectState.tile[rectTile].lrt;
            key.cms = rectState.tile[rectTile].cms;
            key.cmt = rectState.tile[rectTile].cmt;
            key.maskS = rectState.tile[rectTile].maskS;
            key.maskT = rectState.tile[rectTile].maskT;
            key.texAddr = rectState.texImagePhys[sourceTile];
            key.fallbackTile = fallback;
        }
        /* The decoder tracks G_SETTIMG image width in texels. For a load tile
         * with nonzero TMEM stride, derive its source row from the loaded tile
         * origin, as GLideN64's gDPLoadTile does. */
        /* DEC-128: G_SETTIMG also stamps its address on tile 0
         * (gbi_decode.c, case 0xFD), so for the usual render tile 0 the
         * resolver names tile 0 as the source although G_LOADTILE ran on the
         * load tile (7): find the G_LOADTILE tile that wrote the same TMEM
         * from the same image, as GLideN64 keeps the load in gDP.loadTile. */
        if (sourceTile >= 0 && st->loadKind[sourceTile] != 2) {
            int s;

            for (s = 0; s < 8; s++) {
                if (st->loadKind[s] == 2 &&
                    st->tile[s].tmem == rectState.tile[key.tile].tmem &&
                    st->texImagePhys[s] == st->texImagePhys[sourceTile]) {
                    loadTile = s;
                    break;
                }
            }
        }
        if (loadTile >= 0 && st->loadKind[loadTile] == 2 &&
            st->tile[loadTile].line != 0 && st->imageWidth != 0) {
            const int shift = st->imageSize;
            const uint32_t stride = (uint32_t)st->imageWidth << shift >> 1;
            key.texAddr += (uint32_t)(st->tile[loadTile].ult >> 2) * stride +
                           ((uint32_t)(st->tile[loadTile].uls >> 2) << shift >> 1);
            /* DEC-128: and each next texel row is one image row (bpl) further
             * on, not one tile row: gDPLoadTile copies row y from
             * address + y * gDP.textureImage.bpl (gDP.cpp:552, :571-582;
             * bpl = width << size >> 1, gDP.cpp:195). The title
             * screen's copyright glyphs are 3..11-texel windows of a 16-texel
             * IA8 image; read packed, every row after the first slid left and
             * the glyphs turned into stripes. */
            key.rowBytes = (int)stride;
        }
        /* DEC-130: the texels are whatever TMEM holds at the rect tile's tmem
         * address, from the newest load that wrote it - GLideN64 keys the
         * texture on gDP.loadInfo[tile->tmem] (Textures.cpp:870, :2147). The
         * tile-0 stamp of G_SETTIMG (gbi_decode.c, case 0xFD) is the address
         * of the LAST image set, which is not always the one in tile 0's
         * TMEM: the intro's fading dialogue line loads its glyph through tile
         * 7 to TMEM 0, then sets and loads an I8 fade mask to TMEM 0x100 for
         * TEXEL1 (tile 1). The rect on tile 0 then sampled the mask as its
         * glyph and the line came out as grey bars (play cap_11600). */
        if (sourceTile >= 0) {
            uint32_t tmPhys = 0, tmRaw = 0;
            int tmRow = 0;

            if (gbi_tmem_source(&rectState, key.tile, &tmPhys, &tmRaw, &tmRow) &&
                tmPhys != 0 && tmPhys != key.texAddr) {
                /* rowBytes: one image row for G_LOADTILE, the tile line for
                 * G_LOADBLOCK (equal to the packed width reads as packed). */
                key.texAddr = tmPhys;
                key.rowBytes = tmRow;
            }
        }
        /* TEXRECT addresses the requested tile's texture directly. A load tile
         * may carry the SETTIMG address while the render tile carries its
         * sampled bounds and format, matching GLideN64's gDPTextureRectangle. */
        rectAddr = key.texAddr;
    }
    if (key.texOn && key.texAddr != 0) {
        uint32_t off = material_texture_offset(&src, &key);

        if (off == 0) {
            /* The decoder named a texture outside RDRAM (or a fmt/siz pair
             * texdec cannot decode): draw untextured and count it (A5 edge
             * case). The census wants the two apart, so ask map_format which
             * one it was - material_texture_offset checks the format first and
             * only then the address range. */
            int fmtOk = 1;

            (void)trace_map_format(key.fmt, key.siz, &fmtOk);
            C.errors++;
            f->stats.errors++;
            texFail = 1;
            rectReason = fmtOk ? "addr" : "format";
            key.texOn = 0;
            key.texAddr = 0;
            key.tlutAddr = 0;
            texHash = 0;
        } else {
            texHash = material_texture_hash(&src, &key);
            texSize[0] = material_texel_dim(key.uls, key.lrs);
            texSize[1] = material_texel_dim(key.ult, key.lrt);
        }
    }
    if (forceTexture && key.texAddr == 0 && strcmp(rectReason, "ok") == 0) {
        /* DEC-123: material_resolve_tile found neither an image for the rect's
         * tile nor a fallback tile 0, so frame_rdp_texrect skips the rect.
         * (A reason already named above - "addr"/"format" from a decode that
         * ran - stays: that path got as far as an address and then lost it.)
         * This is the reason whether or not the census is on (it costs nothing). */
        rectReason = "no-image";
    }
    if (forceTexture && TX.on && key.texAddr != 0) {
        /* The census's material reason for this rect. Nothing here changes the
         * key: the probe below is cache-aware (a live entry is a lookup, a
         * stale or absent one decodes and stores it), exactly what the material
         * built below then does. */
        if (!texFail) {
            BtTex probeTex;
            BtTex probePal;
            int probeCutout = 0;
            int reason = BT_TEXREASON_OK;

            probeTex = material_get_texture_reason(&f->textures, &src, &key,
                                                   &probePal, &probeCutout,
                                                   &reason);
            (void)probeTex;
            rectReason = material_reason_name(reason);
        }
    }

    /* DEC-86 trace: when the texture sits inside a colour image read back this
     * frame, print cache status and full-content hashes, then compare up to 8
     * decoded first-row texels with the RGBA readback. */
    if (f->traceEnabled && f->traceReadRgba && key.texOn && key.texAddr != 0 &&
        f->traceMatPrints < 8) {
        int i;
        for (i = 0; i < f->traceImageCount && i < 32; i++) {
            uint32_t img = f->traceImages[i].addr;
            uint64_t imgBytes = (uint64_t)f->traceImages[i].bytes;
            if (key.texAddr < img || key.texAddr >= img + imgBytes) continue;
            {
                int tw = material_texel_dim(key.uls, key.lrs);
                int th = material_texel_dim(key.ult, key.lrt);
                int okFmt = 1, x, n;
                TdFormat fmt = trace_map_format(key.fmt, key.siz, &okFmt);
                uint32_t byteOff = key.texAddr - img;
                int bpp = f->traceImages[i].siz == 1 ? 1 :
                          (f->traceImages[i].siz == 3 ? 4 : 2);
                int rowBytes = (f->traceReadW > 0 ? f->traceReadW : 1) * bpp;
                int ox = (int)(byteOff % (uint32_t)rowBytes) / bpp;
                int oy = (int)(byteOff / (uint32_t)rowBytes);
                size_t need = okFmt ? td_size_bytes(fmt, tw, th) : 0;
                uint8_t *srcB = (need > 0) ? malloc(need) : NULL;
                uint8_t *dec = NULL;

                f->traceMatPrints++;
                {
                    int cached = cache_find(&key, texHash);
                    fprintf(stderr, "FBTRACE task=%d TEXEL fmt=%d(%d,%d) tex=%dx%d addr=0x%08X image=0x%08X off=(%d,%d) tile=%u line=%u tmem=%u cache=%s fullHash=%08X cachedHash=%08X\n",
                            f->traceTask, (int)fmt, key.fmt, key.siz, tw, th,
                            (unsigned)key.texAddr, (unsigned)img, ox, oy,
                            (unsigned)(st->texTile & 7u),
                            (unsigned)st->tile[st->texTile & 7u].line,
                            (unsigned)st->tile[st->texTile & 7u].tmem,
                            cached >= 0 ? "hit" : "miss", texHash,
                            cached >= 0 ? C.entries[cached].texHash : 0u);
                }
                if (srcB && need <= (size_t)8u * 1024u * 1024u &&
                    gbi_read_bytes(&f->mem, key.texAddr, srcB, need) == 0) {
                    dec = malloc((size_t)tw * (size_t)th * 4u);
                    if (dec && td_decode(fmt, tw, th, srcB, need, NULL, 0, dec) == 0) {
                        n = tw < 8 ? tw : 8;
                        for (x = 0; x < n; x++) {
                            int rx = ox + x, ry = oy;
                            const uint8_t *rp;
                            if (rx >= f->traceReadW) { rx = 0; ry++; }
                            if (ry < 0 || ry >= f->traceReadH || rx >= f->traceReadW)
                                continue;
                            rp = f->traceReadRgba + ((size_t)ry * f->traceReadW + rx) * 4u;
                            fprintf(stderr, "FBTRACE task=%d TEXEL x=%d decode=%02X%02X%02X%02X readback=%02X%02X%02X%02X\n",
                                    f->traceTask, x,
                                    dec[x * 4], dec[x * 4 + 1], dec[x * 4 + 2], dec[x * 4 + 3],
                                    rp[0], rp[1], rp[2], rp[3]);
                        }
                    }
                }
                free(dec);
                free(srcB);
            }
            break;
        }
    }
    if (!key.texOn) {
        C.untextured++;
    }
    /* DEC-132: TEXEL1 is tile (render tile + 1) & 7, as GLideN64 binds it
     * (gSP.textureTile[1] = &gDP.tiles[(tile + 1) & 7], gSP.cpp:1807-1808;
     * the rect's tile for TEXRECT, gDP.cpp:899-900). Its source comes from
     * the decoder's TMEM load map, and its bytes join the content hash so a
     * changed TEXEL1 image is not served from the cache. */
    if (key.texOn && key.texAddr != 0 &&
        material_tex1_key(st, forceTexture ? (texrectTile & 7) : (st->texTile & 7),
                          &key)) {
        uint32_t h1 = material_tex1_hash(&src, &key);

        if (h1 == 0u) {
            material_tex1_key(NULL, 0, &key);     /* unusable: clear tex1 */
        } else {
            texHash = mix(texHash ^ 0x9E3779B9u, h1);
        }
    }

    index = cache_find(&key, texHash);
    if (index >= 0) {
        MatEntry *e = &C.entries[index];

        C.hits++;
        e->used = ++C.tick;
        census_record(&key, e->cls, e->blend, e->alphaRef, e->zTest, e->zWrite,
                      e->cull, e->combiner, 0, texFail, key.fallbackTile);
        if (reasonOut) *reasonOut = rectReason;
        if (addrOut) *addrOut = rectAddr;
        return e->mat;
    }
    C.misses++;

    tex = material_get_texture(&f->textures, &src, &key, &pal, &cutout);
    material_build(&desc, &key, tex, pal, cutout);
    /* DEC-132: decode TEXEL1 (CI expanded to RGBA8) and give it its own
     * coordinate mapping (BtMaterialDesc.tex1Scale). */
    if (key.tex1On && tex.id != 0) {
        BtTex t1 = material_get_tex1(&f->textures, &src, &key);

        if (t1.id != 0) {
            material_tex1_desc(&desc, &key, t1);
        }
    }
    desc.combiner = material_combiner(&key);
    desc.fog = (key.geomode & G_FOG) ? 1 : 0;

    if (C.count >= C.limit) {
        cache_evict_one();
    }
    mat = bt_material_create(&desc);
    /* DEC-92: the backend table can be full before this cache reaches its own
     * limit (another user of bt_gfx holds slots, or the two limits differ), so
     * a rejected create evicts one entry - which destroys its material and
     * returns the slot - and retries. Only when every entry is gone and the
     * backend still refuses is the draw a real fallback. */
    while (mat.id == 0 && C.count > 0) {
        cache_evict_one();
        mat = bt_material_create(&desc);
    }
    if (mat.id == 0) {
        /* The backend is not initialised or its material table is full. Not a
         * frame error (the frame can still draw untextured): counted here. */
        C.overflow++;
        f->stats.matFallbacks++;
        census_record(&key, desc_class(&desc), (int)desc.blend, desc.alphaRef,
                      desc.zTest, desc.zWrite, desc.cull, (int)desc.combiner,
                      1, texFail, key.fallbackTile);
        if (reasonOut) *reasonOut = "mat-fail";
        if (addrOut) *addrOut = rectAddr;
        return mat;
    }
    C.created++;
    /* DEC-118: a created material only samples a texture when the decode
     * actually produced one. key.texOn alone is not enough: a texture address
     * outside RDRAM leaves texOn set (texFail above) and draws untextured. */
    if (tex.id != 0) {
        C.textured++;
    }
    if (C.count < C.limit && C.count < FRAME_MAT_MAX) {
        int at = C.count;

        C.entries[at].key = key;
        C.entries[at].texHash = texHash;
        C.entries[at].used = ++C.tick;
        C.entries[at].mat = mat;
        C.entries[at].cls = desc_class(&desc);
        C.entries[at].blend = (int)desc.blend;
        C.entries[at].alphaRef = desc.alphaRef;
        C.entries[at].zTest = desc.zTest;
        C.entries[at].zWrite = desc.zWrite;
        C.entries[at].cull = desc.cull;
        C.entries[at].combiner = (int)desc.combiner;
        C.count++;
        cache_index_entry(at);
    } else {
        C.overflow++;
    }
    census_record(&key, desc_class(&desc), (int)desc.blend, desc.alphaRef,
                  desc.zTest, desc.zWrite, desc.cull, (int)desc.combiner,
                  0, texFail, key.fallbackTile);
    if (reasonOut) *reasonOut = rectReason;
    if (addrOut) *addrOut = rectAddr;
    return mat;
}

BtMaterial frame_material_get(FrameCtx *f, const GbiState *st, int texSize[2])
{
    return frame_material_get_impl(f, st, texSize, 0, 0, NULL, NULL);
}

BtMaterial frame_material_get_texrect(FrameCtx *f, const GbiState *st, int tile,
                                      int texSize[2], const char **reason,
                                      uint32_t *texAddr)
{
    if (texAddr) *texAddr = 0;
    return frame_material_get_impl(f, st, texSize, 1, tile, reason, texAddr);
}

void frame_material_reset(FrameCtx *f)
{
    cache_clear(f);
    C.purges = 0;
    frame_material_census_reset();
    stretch_reset();
}

/* DEC-130: the frame's texture cache (f->textures) only grows: material.c
 * appends a texture for each new address and content hash and refuses one more
 * at BT_MAT_MAX_TEXTURES (BT_TEXREASON_CACHE), and the draw is then untextured.
 * A replay of one capture uses about 100 textures, but the live page runs for
 * thousands of frames and every new text line, animated texture and scene adds
 * entries: after a few minutes every new texture was dropped, so text drew as
 * white boxes and new objects drew without textures.
 *
 * Called at the start of each task, when the previous task's geometry has been
 * queued. When the cache holds FRAME_TEX_PURGE_MARK textures or more, the queued
 * draws are replayed first (bt_frame_flush: a queued draw keeps texture handles,
 * not texels), then every cached material and texture is destroyed and both
 * tables start again. The textures that the next tasks use are decoded again
 * on their first draw. */
/* FRAME_TEX_PURGE_MARK (frame_internal.h) is half the cache: one task of the
 * intro added more than 64 textures, so three quarters still dropped some. */

void frame_material_trim(FrameCtx *f)
{
    BtTexCache *tc = &f->textures;
    int i;

    if (tc->texCount < FRAME_TEX_PURGE_MARK) {
        return;
    }
    cache_ensure(f);
    bt_frame_flush();
    for (i = 0; i < C.count; i++) {
        if (C.entries[i].mat.id != 0) {
            bt_material_destroy(C.entries[i].mat);
        }
    }
    C.count = 0;
    memset(C.buckets, 0, sizeof(C.buckets));
    for (i = 0; i < tc->texCount; i++) {
        if (tc->tex[i].tex.id != 0) {
            bt_tex_destroy(tc->tex[i].tex);
        }
        if (tc->tex[i].pal.id != 0) {
            bt_tex_destroy(tc->tex[i].pal);
        }
    }
    tc->texCount = 0;
    C.purges++;
}

/* DEC-116: the cull mode of a cached material, for the ctests. */
int frame_material_cull(BtMaterial m)
{
    int i;

    if (m.id == 0) {
        return -1;
    }
    for (i = 0; i < C.count; i++) {
        if (C.entries[i].mat.id == m.id) {
            return C.entries[i].cull;
        }
    }
    return -1;
}

/* DEC-124: does the cached material sample a decoded texture? -1 when the
 * handle is unknown (a draw the cache never built, or a material not ours). */
int frame_material_textured(BtMaterial m)
{
    int i;

    if (m.id == 0) {
        return -1;
    }
    for (i = 0; i < C.count; i++) {
        if (C.entries[i].mat.id == m.id) {
            return C.entries[i].key.texOn && C.entries[i].key.texAddr != 0;
        }
    }
    return -1;
}

void frame_material_set_limit(FrameCtx *f, int limit)
{
    cache_ensure(f);
    if (limit < 1) {
        limit = 1;
    }
    if (limit > FRAME_MAT_MAX) {
        limit = FRAME_MAT_MAX;
    }
    while (C.count > limit) {
        cache_evict_one();
    }
    C.limit = limit;
}

void frame_material_cache_stats(const FrameCtx *f, BtMatCacheStats *out)
{
    if (!out) {
        return;
    }
    memset(out, 0, sizeof(*out));
    if (C.owner != f) {
        return;
    }
    out->entries = C.count;
    out->limit = C.limit;
    out->hits = C.hits;
    out->misses = C.misses;
    out->created = C.created;
    out->textured = C.textured;
    out->evicted = C.evicted;
    out->overflow = C.overflow;
    out->errors = C.errors;
    out->untextured = C.untextured;
    out->purges = C.purges;
}
