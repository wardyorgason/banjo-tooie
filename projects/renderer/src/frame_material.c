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
#define CENSUS_GEOMODE_MASK 0x00030600u   /* G_LIGHTING | G_CULL_BACK | G_CULL_FRONT | G_FOG */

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
}

int frame_material_census_enabled(void)
{
    return K.on;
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
                                          int texrectTile)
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

    texSize[0] = 0;
    texSize[1] = 0;
    if (!f || !st) {
        return (BtMaterial){ 0 };
    }
    cache_ensure(f);

    memset(&src, 0, sizeof(src));
    src.mem = &f->mem;
    src.dataSize = f->mem.ramSize;
    src.addrMode = BT_MAT_ADDR_ABSOLUTE;

    build_key(st, &key, &usable);
    (void)usable;
    if (forceTexture) {
        int sourceTile = -1;
        int fallback = 0;
        key.texOn = 1;
        key.tile = texrectTile & 7;
        key.fallbackTile = 0;
        key.texAddr = 0;
        /* DEC-116: a textured rectangle is a screen-space sprite and GLideN64
         * clears culling for every one of them (GraphicsDrawer::drawTexturedRect,
         * GraphicsDrawer.cpp:1326 "Don't update cull mode" and :1342
         * gfxContext.enable(enable::CULL_FACE, false)). A leftover G_CULL_BACK
         * from the geometry task would clip the rect's strip and leave the
         * frame black. Clearing it in the key keeps the material cache honest:
         * material_build derives desc.cull from the key. */
        key.geomode &= ~(G_CULL_BACK | G_CULL_FRONT);
        if (st->texImagePhys[key.tile] != 0) {
            sourceTile = key.tile;
        } else {
            int i;
            for (i = 0; i < 8; i++) {
                if (st->texImagePhys[i] != 0 &&
                    st->tile[i].tmem == st->tile[key.tile].tmem &&
                    st->tile[i].fmt == st->tile[key.tile].fmt) {
                    sourceTile = i;
                    break;
                }
            }
        }
        if (sourceTile < 0 && key.tile != 0 && st->texImagePhys[0] != 0) {
            sourceTile = 0;
            fallback = 1;
        }
        if (sourceTile >= 0) {
            key.texAddr = st->texImagePhys[sourceTile];
            key.fallbackTile = fallback;
        }
        /* The decoder tracks G_SETTIMG image width in texels. For a load tile
         * with nonzero TMEM stride, derive its source row from the loaded tile
         * origin, as GLideN64's gDPLoadTile does. */
        if (sourceTile >= 0 && st->loadKind[sourceTile] == 2 &&
            st->tile[sourceTile].line != 0 && st->imageWidth != 0) {
            const int shift = st->imageSize;
            const uint32_t stride = (uint32_t)st->imageWidth << shift >> 1;
            key.texAddr += (uint32_t)(st->tile[sourceTile].ult >> 2) * stride +
                           ((uint32_t)(st->tile[sourceTile].uls >> 2) << shift >> 1);
        }
        /* TEXRECT addresses the requested tile's texture directly. A load tile
         * may carry the SETTIMG address while the render tile carries its
         * sampled bounds and format, matching GLideN64's gDPTextureRectangle. */
    }
    if (key.texOn && key.texAddr != 0) {
        uint32_t off = material_texture_offset(&src, &key);

        if (off == 0) {
            /* The decoder named a texture outside RDRAM: draw untextured and
             * count it (A5 edge case). */
            C.errors++;
            f->stats.errors++;
            texFail = 1;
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

    index = cache_find(&key, texHash);
    if (index >= 0) {
        MatEntry *e = &C.entries[index];

        C.hits++;
        e->used = ++C.tick;
        census_record(&key, e->cls, e->blend, e->alphaRef, e->zTest, e->zWrite,
                      e->cull, e->combiner, 0, texFail, key.fallbackTile);
        return e->mat;
    }
    C.misses++;

    tex = material_get_texture(&f->textures, &src, &key, &pal, &cutout);
    material_build(&desc, &key, tex, pal, cutout);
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
    return mat;
}

BtMaterial frame_material_get(FrameCtx *f, const GbiState *st, int texSize[2])
{
    return frame_material_get_impl(f, st, texSize, 0, 0);
}

BtMaterial frame_material_get_texrect(FrameCtx *f, const GbiState *st, int tile,
                                      int texSize[2])
{
    return frame_material_get_impl(f, st, texSize, 1, tile);
}

void frame_material_reset(FrameCtx *f)
{
    cache_clear(f);
    frame_material_census_reset();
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
}
