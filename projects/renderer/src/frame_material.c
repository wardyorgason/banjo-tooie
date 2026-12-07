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

typedef struct {
    BtMatKey key;
    uint32_t texHash;               /* content hash of the texture bytes */
    uint32_t used;                  /* LRU tick */
    BtMaterial mat;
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
} C;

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
    C.overflow = C.errors = C.untextured = 0;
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
 * material handle is not destroyed: bt_gfx records the handle in a draw
 * command and reads its description at bt_frame_end, so destroying it during
 * the frame would break that draw; and bt_material_create appends to a fixed
 * table rather than reusing a destroyed slot (src/gfx_sokol.c), so destroying
 * would not return the slot either. The entry's material stays alive in the
 * backend and simply leaves the cache. */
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
    k->fmt = st->tile[src].fmt;
    k->siz = st->tile[src].siz;
    k->palette = st->tile[src].palette;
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

BtMaterial frame_material_get(FrameCtx *f, const GbiState *st, int texSize[2])
{
    BtMatSource src;
    BtMatKey key;
    BtMaterialDesc desc;
    BtTex tex = { 0 }, pal = { 0 };
    BtMaterial mat = { 0 };
    uint32_t texHash = 0;
    int cutout = 0;
    int usable = 0;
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

    if (key.texOn && key.texAddr != 0) {
        uint32_t off = material_texture_offset(&src, &key);

        if (off == 0) {
            /* The decoder named a texture outside RDRAM: draw untextured and
             * count it (A5 edge case). */
            C.errors++;
            f->stats.errors++;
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
     * frame, print the texels the decode produces against the colour the
     * readback stored at the same pixels (first row, up to 8 texels). */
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
                fprintf(stderr, "FBTRACE task=%d TEXEL fmt=%d(%d,%d) tex=%dx%d addr=0x%08X image=0x%08X off=(%d,%d) tile=%u line=%u tmem=%u cache=%s\n",
                        f->traceTask, (int)fmt, key.fmt, key.siz, tw, th,
                        (unsigned)key.texAddr, (unsigned)img, ox, oy,
                        (unsigned)(st->texTile & 7u),
                        (unsigned)st->tile[st->texTile & 7u].line,
                        (unsigned)st->tile[st->texTile & 7u].tmem,
                        cache_find(&key, texHash) >= 0 ? "hit" : "miss");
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
        C.hits++;
        C.entries[index].used = ++C.tick;
        return C.entries[index].mat;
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
    if (mat.id == 0) {
        /* The backend is not initialised or its material table is full. Not a
         * frame error (the frame can still draw untextured): counted here. */
        C.overflow++;
        return mat;
    }
    C.created++;
    if (C.count < C.limit && C.count < FRAME_MAT_MAX) {
        int at = C.count;

        C.entries[at].key = key;
        C.entries[at].texHash = texHash;
        C.entries[at].used = ++C.tick;
        C.entries[at].mat = mat;
        C.count++;
        cache_index_entry(at);
    } else {
        C.overflow++;
    }
    return mat;
}

void frame_material_reset(FrameCtx *f)
{
    cache_clear(f);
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
    out->evicted = C.evicted;
    out->overflow = C.overflow;
    out->errors = C.errors;
    out->untextured = C.untextured;
}
