/*
 * bt_uidump: export the UI's non-model textures - sprite frames and font glyph
 * sheets - with the same stable keys bt_texdump uses. C99, native only.
 *
 *   bt_uidump <rom> <outdir>
 *
 * DEC-103 extends DEC-88 (docs/texture-export.md) from model textures to the
 * HUD, font and sprite textures so upscaler models can be compared on text
 * readability. Like bt_texdump this is found from the ROM alone - no GPU, no
 * game - and it writes
 *
 *   <outdir>/tex/<key>_<fmt><siz>_<w>x<h>.png   once per key
 *   <outdir>/manifest.json                      one row per key, "class":"ui"
 *
 * Formats, keying, decode and output shape follow tools/bt_texdump.c exactly
 * (src/texkey.c bt_texkey, src/texdump.c helpers); only the way a texture is
 * *found* differs, because these assets are not model display lists.
 *
 * ---------------------------------------------------------------- sprites ---
 * Sprites are asset type 7, not type 6 (the plan's §2.4 guess, docs/plans/
 * RENDERER-PLAN.md:304): every ASSET_*_SPRITE_* id (include/ba/assets.h:91,
 * 108-117) and every asset_load fed to draw_2D_Image / func_800AF614
 * (overlays/gc/newpause.c:777-791, src/core2/1E91790.c:71) is type 7; the
 * type-6 ids are ASSET_*_ANIM_*. Header validation passes 237/245 type-7
 * assets (8 invalid, below) against 0/1231 type-6.
 *
 * The asset starts with an ImageStruct (projects/decomp/include/
 * AssetStructs.h:5-19; accessors src/core2/1E88E90.c):
 *   unk0  s16 @0   frame count (func_800AF5A0 :3)
 *   unk2  s16 @2   texel format flag, exactly one bit; the load chain
 *                  func_800AF614 (:41-100) branches on it:
 *                  0x1 CI4 (pal16), 0x4 CI8 (pal256), 0x20 I4, 0x40 I8,
 *                  0x80 IA4, 0x100 IA8, 0x200 IA16, 0x400 RGBA16, 0x800 RGBA32
 *   unk12 s16 @12  texel base (func_800AF5D8 :21-23); installed as segment 2
 *                  by func_800E2180 (1EBB4F0.c:207-225, MOVEWORD 0xDB060008)
 *                  and func_800E3220 (:717-730)
 *   unk14 s32 @14  vertex offset -> segment 1 (0xDB060004)
 *   unk18 s32 @18  frame display-list base
 *   frame table @0x1C, 6 x s16 (12 bytes) per frame: [2] is the DL index in
 *   8-byte units (1EBB4F0.c:224), the s32 at row+8 is the frame texture's
 *   segment-2 address (func_800AF614 :50: timg = unk12 + *(s32*)(frameInfo+4)).
 *
 * Each frame's display list is run through gbi_decode with segment 2 = unk12
 * (segment 1 = unk14 for G_VTX). SETTIMG addresses are segment-2 (0x02xxxxxx),
 * so a load's image offset is unk12 + low 24 bits, validated against
 * unk12 + row.tex. fmt/siz for decoding and the texel window come from the
 * render tile - the G_SETTILESIZE'd tile the draw samples - not the load tile,
 * which carries siz=2 for 16-bit loads (DEC-87, src/material.c:53-54); that
 * reproduces each asset's header flag exactly (0x1 -> (2,0), 0x4 -> (2,1),
 * 0x40 -> (4,1), 0x800 -> (0,3), ...). The palette comes from G_LOADTLUT:
 * abs = unk12 + rel, 16 entries for flag 0x1, 256 for 0x4.
 *
 * A frame may issue several loads (117 of 1537 ROM frames do, up to 3). The
 * lead's decision: export each load as its own texture, no stitching - the
 * uses entry carries "part": i and "parts": n for its frame. A walk runs each
 * frame twice: pass A counts the frame's loads, pass B exports them with that
 * count in hand. Every ROM load is followed by its G_SETTILESIZE (1690 loads,
 * 0 unsized), so a load is exported at the next G_SETTILESIZE; a load that
 * never arrives at one is counted "no-tile-size", never guessed at.
 *
 * Assets 3109-3116 are the invalid sprites: unk14 = unk18 = 0, no display
 * lists to run - skipped and counted (uid_sprite_parse returns
 * UID_ERR_NODL). A sprite whose flag is not one of the nine texel formats is
 * skipped and counted under unknown-format.
 *
 * ------------------------------------------------------------------ fonts ---
 * The ROM's only type-8 assets are the font sheets 3105, 3106, 3107 (0x0C21-
 * 0x0C23; 0x0C20 is empty). Source chain: graphics_drawChar
 * (src/core2/1E91790.c:398) -> func_800B81CC (:181-264), which reads a glyph
 * {u8 w, u8 yoff, u8 tw, u8 th, s32 off} (:167-173) from the table at
 * func_800B0D6C = base + 0xC + idx*8 (src/core2/1E8A640.c:16-18, struct
 * include/core2/1E8A640.h:6-12: unk0@0, unk2@2 = format flags, unk8@8 =
 * pixel base) and the pixels at (asset + unk8) + gl->off (func_800B0D60
 * returns asset+unk8 as `data`, func_800B81CC:219 adds gl->off). unk0 is the
 * glyph count - 88, 51 and 13 on the three sheets, NOT (unk8-0xC)/8, which
 * leaves four spare bytes on every sheet. Row stride is ((rowBytes+7)>>3)*8
 * - GLYPH_LINE (1E91790.c:175) - verified gapless end to end on all three
 * sheets; all three ROM sheets are 0x100 = IA8. The CI path (unused in the
 * ROM) reads its TLUT from the pixel base, 16 entries if unk2&1 else 256
 * (1E8F430.c:500-525). Each glyph is exported as its own texture.
 *
 * Guesses (labelled as in bt_texdump):
 *   - GUESS: a frame's texel bounds are its render tile's SETTILESIZE window,
 *     exactly as material.c sizes a texture for a draw.
 *   - GUESS: textures larger than 4 KB are exported whole: the bytes are read
 *     from the asset, not from TMEM, and gDPLoadMultiBlock splits a large
 *     texture across TMEM halves itself.
 *
 * Output goes only under <outdir>; nothing here is committed (.gitignore
 * covers *.png, and the run writes outside the repository).
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#include <errno.h>
#include <sys/stat.h>

#include "btasset.h"
#include "gbi_decode.h"
#include "material.h"
#include "texdec.h"
#include "texdump.h"
#include "texkey.h"
#include "uidump.h"

#define STB_IMAGE_WRITE_IMPLEMENTATION
#include "stb_image_write.h"

#define MAX_USES 16          /* uses recorded per key, then "and more" */
#define MAX_TEXELS (1024u * 1024u)
#define PAD_BYTES 4096       /* 0xDF fill past the asset: ENDDL ends the run */
#define OUT_BASE "/home/ward/source/bt-bench/tmp/render"

/* ---------------------------------------------------------------- records --- */

/* One use of a key. For a sprite, index is the frame the load ran in and
 * part/parts are the load's position among the frame's loads (a frame may
 * issue several loads; each is exported separately, no stitching). For a font,
 * index is the glyph and part/parts are 0/1. */
typedef struct {
    int asset;
    int index;
    int part;
    int parts;
    uint32_t dlOffset;       /* frame display-list byte offset (0 for fonts) */
} Use;

typedef struct {
    uint64_t key;
    int fmt, siz, w, h;
    int greyscale;
    int cms, cmt, maskS, maskT, shiftS, shiftT;
    uint64_t palKey;         /* key of the palette bytes for CI, else 0 */
    char alpha[8];           /* none | binary | full */
    int isFont;              /* 1 = a type-8 glyph, 0 = a type-7 sprite frame */
    Use uses[MAX_USES];
    int useCount;
    long long useTotal;
    uint64_t firstOrder;     /* when it was first exported: stable manifest order */
} Entry;

typedef struct {
    Entry *v;
    int n, cap;
    int dupMerged;
} Table;

typedef struct {
    long long sprites, spriteInvalid, frames, frameFailed, loads;
    long long fonts, fontInvalid, glyphs, glyphFailed;
    long long byReason[UID_R_REASONS];
    long long fmtEntries[8][4];          /* unique exports per fmt/siz */
    long long classEntries[2];           /* unique exports: 0 sprite, 1 font */
    long long classUses[2];
} Census;

/* Per display list: what the walk is doing while commands stream past. Pass A
 * (counting) only counts the frame's loads; pass B exports them. */
typedef struct {
    Table *table;
    const GbiMemory *mem;
    uint32_t dataSize, texBase;
    int counting;      /* 1 = pass A: just count the frame's loads */
    int pending;       /* pass B: a load has not been accounted for yet */
    int loadTile;      /* the tile the pending load wrote */
    int part;          /* loads seen so far in this frame (0-based) */
    int parts;         /* total loads in this frame (pass A's count) */
} WalkCtx;

static Census g_census;
static Table g_table;
static const char *g_outdir;
static long long g_order;
static int g_curAsset;
static uint32_t g_curDl;     /* byte offset of the display list being run */
static int g_curIndex;       /* frame (sprites) or glyph (fonts) */
static int g_curPart, g_curParts;

/* --------------------------------------------------------------- utilities --- */

static void ensure_dir(const char *path)
{
    char tmp[512];
    size_t i;

    snprintf(tmp, sizeof(tmp), "%s", path);
    for (i = 1; tmp[i] != '\0'; i++) {
        if (tmp[i] == '/') {
            tmp[i] = '\0';
            mkdir(tmp, 0755);
            tmp[i] = '/';
        }
    }
    mkdir(tmp, 0755);
}

/* The format map, the wrap names, the RGBA8 decode and the alpha class live in
 * src/texdump.c (include/texdump.h), shared with tests/test_texdump.c. */

/* --------------------------------------------------------------- the table --- */

static Entry *table_find(Table *t, uint64_t key)
{
    int i;

    for (i = 0; i < t->n; i++) {
        if (t->v[i].key == key) {
            return &t->v[i];
        }
    }
    return NULL;
}

static Entry *table_add(Table *t, uint64_t key)
{
    Entry *e;

    if (t->n == t->cap) {
        int cap = t->cap ? t->cap * 2 : 1024;
        Entry *v = (Entry *)realloc(t->v, (size_t)cap * sizeof(Entry));
        if (!v) {
            return NULL;
        }
        t->v = v;
        t->cap = cap;
    }
    e = &t->v[t->n++];
    memset(e, 0, sizeof(*e));
    e->key = key;
    e->firstOrder = (uint64_t)g_order++;
    return e;
}

static void entry_add_use(Entry *e, int asset, int index, int part, int parts,
                          uint32_t dlOffset)
{
    e->useTotal++;
    if (e->useCount < MAX_USES) {
        e->uses[e->useCount].asset = asset;
        e->uses[e->useCount].index = index;
        e->uses[e->useCount].part = part;
        e->uses[e->useCount].parts = parts;
        e->uses[e->useCount].dlOffset = dlOffset;
        e->useCount++;
    }
}

/* ----------------------------------------------------------- one texture --- */

/* The tile record the decoder keeps, named: gbi_decode.h declares it inline. */
typedef struct {
    uint8_t fmt, siz, line, cms, cmt, maskS, maskT, shiftS, shiftT, palette;
    uint16_t tmem, uls, ult, lrs, lrt;
} Tile;

/* Read n bytes at an image offset (absolute in the RAM image). */
static int read_at(const GbiMemory *mem, uint32_t off, void *out, size_t n)
{
    return gbi_read_bytes(mem, mem->ramBase + off, out, n);
}

/* A segment-2 image address to an image offset: texBase + low 24 bits, as
 * material.c resolves it for the viewer, or 0 when it is unusable. */
static uint32_t resolve_offset(uint32_t addr, uint32_t texBase, uint32_t dataSize)
{
    uint32_t off;

    if (addr == 0 || (addr >> 24) != 0x02) {
        return 0;
    }
    off = texBase + (addr & 0x00FFFFFFu);
    if (off >= dataSize) {
        return 0;
    }
    return off;
}

/* Export one (source tile, geometry tile) pairing - bt_texdump's export_pair,
 * with the decode format from the render tile (DEC-87: the load tile carries
 * siz=2 for 16-bit loads, never the size the texels decode at). The split is
 * material.c's: image address from `src` (the tile whose image address is
 * set), texel window, wrap, mask and shift from `render` (the window the draw
 * samples). Returns -1 when the texture is accounted for (written, or merged
 * into an existing key), or the UID_R_* reason it could not be. The reason is
 * NOT counted here: one load counts at most one reason. */
static int export_pair(const GbiMemory *mem, uint32_t dataSize, uint32_t texBase,
                       const GbiState *st, int src, int render, Table *t)
{
    const Tile *srcTile = (const Tile *)&st->tile[src];
    const Tile *geo = (const Tile *)&st->tile[render];
    TdFormat fmt;
    int ok, w, h;
    uint32_t off, tlutOff = 0;
    size_t texelBytes, tlutBytes = 0;
    uint8_t *srcBytes = NULL, *tlut = NULL, *rgba = NULL;
    uint64_t key = 0, palKey = 0;
    Entry *e;
    int reason = UID_R_OK;
    size_t n;

    fmt = btd_map_format(geo->fmt, geo->siz, &ok);
    if (!ok || srcTile->fmt != geo->fmt) {
        return UID_R_UNKNOWN_FORMAT;   /* material.c refuses a mismatch too */
    }
    /* Tile bounds are 10.2 fixed point texel coordinates. */
    w = material_texel_dim((int)geo->uls, (int)geo->lrs);
    h = material_texel_dim((int)geo->ult, (int)geo->lrt);
    if (w < 1 || h < 1) {
        return UID_R_NO_TILE;
    }
    if ((size_t)w * (size_t)h > MAX_TEXELS) {
        return UID_R_OVER_LIMIT;
    }
    texelBytes = td_size_bytes(fmt, w, h);
    if (texelBytes == 0) {
        return UID_R_OVER_LIMIT;
    }
    off = resolve_offset(st->texImageAddr[src], texBase, dataSize);
    if (off == 0) {
        return UID_R_BAD_ADDR;
    }
    if ((uint64_t)off + (uint64_t)texelBytes > (uint64_t)dataSize) {
        return UID_R_SHORT_READ;
    }
    srcBytes = (uint8_t *)malloc(texelBytes);
    if (!srcBytes) {
        return UID_R_SHORT_READ;
    }
    if (read_at(mem, off, srcBytes, texelBytes) != 0) {
        reason = UID_R_SHORT_READ;
        goto out;
    }

    if (fmt == TD_CI4 || fmt == TD_CI8) {
        int entries = (fmt == TD_CI4) ? 16 : 256;

        if (st->tlutAddr == 0) {
            reason = UID_R_NO_TLUT;
            goto out;
        }
        tlutOff = resolve_offset(st->tlutAddr, texBase, dataSize);
        if (tlutOff == 0) {
            reason = UID_R_BAD_ADDR;
            goto out;
        }
        tlutBytes = (size_t)(st->tlutCount > 0 ? st->tlutCount : entries) * 2u;
        if ((uint64_t)tlutOff + (uint64_t)tlutBytes > (uint64_t)dataSize) {
            reason = UID_R_SHORT_READ;
            goto out;
        }
        tlut = (uint8_t *)malloc(tlutBytes);
        if (!tlut || read_at(mem, tlutOff, tlut, tlutBytes) != 0) {
            reason = UID_R_SHORT_READ;
            goto out;
        }
        palKey = bt_texkey(0, 0, 0, 0, tlut, tlutBytes, NULL, 0);
    }

    /* Key first: a load that repeats a texture merges without decoding. */
    key = bt_texkey((uint8_t)geo->fmt, (uint8_t)geo->siz,
                    (uint16_t)w, (uint16_t)h,
                    srcBytes, texelBytes, tlut, tlutBytes);
    e = table_find(t, key);
    if (e != NULL) {
        t->dupMerged++;
        entry_add_use(e, g_curAsset, g_curIndex, g_curPart, g_curParts,
                      g_curDl);
        reason = UID_R_OK;
        goto out;
    }

    n = (size_t)w * (size_t)h;
    rgba = (uint8_t *)malloc(n * 4u);
    if (!rgba) {
        reason = UID_R_SHORT_READ;
        goto out;
    }
    if (btd_decode_rgba(fmt, w, h, srcBytes, texelBytes, tlut,
                        (int)((st->othermodeH >> 14) & 3) == 3, rgba) != 0) {
        reason = UID_R_DECODE;
        goto out;
    }
    e = table_add(t, key);
    if (e == NULL) {
        reason = UID_R_WRITE;
        goto out;
    }
    e->fmt = geo->fmt;
    e->siz = geo->siz;
    e->w = w;
    e->h = h;
    e->greyscale = (fmt == TD_I4 || fmt == TD_I8 || fmt == TD_IA4 ||
                    fmt == TD_IA8 || fmt == TD_IA16);
    e->cms = geo->cms;
    e->cmt = geo->cmt;
    e->maskS = geo->maskS;
    e->maskT = geo->maskT;
    e->shiftS = geo->shiftS;
    e->shiftT = geo->shiftT;
    e->palKey = palKey;
    btd_alpha_class(rgba, n, e->alpha, sizeof(e->alpha));
    {
        char keyStr[24], path[512];

        bt_texkey_format(key, keyStr);
        snprintf(path, sizeof(path), "%s/tex/%s_%d%d_%dx%d.png",
                 g_outdir, keyStr, geo->fmt, geo->siz, w, h);
        if (!stbi_write_png(path, w, h, 4, rgba, w * 4)) {
            reason = UID_R_WRITE;   /* the row describes it; PNG is missing */
        }
    }
    /* The frame's first use of this key: the merge path above records the rest. */
    entry_add_use(e, g_curAsset, g_curIndex, g_curPart, g_curParts, g_curDl);
    g_census.fmtEntries[geo->fmt & 7][geo->siz & 3]++;
    g_census.classEntries[0]++;

out:
    free(srcBytes);
    free(tlut);
    free(rgba);
    return reason == UID_R_OK ? -1 : reason;
}

/* Has this tile ever been G_SETTILESIZE'd? The decoder zeroes its state on
 * reset, and a SETTILESIZE at the origin still writes lrs/lrt = 3 (10.2 for
 * one texel), so lrs == 0 && lrt == 0 means only "never set". material.c makes
 * the same test in material_resolve_tile. */
static int tile_sized(const GbiState *st, int tile)
{
    if (tile < 0 || tile > 7) {
        return 0;
    }
    return st->tile[tile].lrs != 0 || st->tile[tile].lrt != 0;
}

/* The frame walk's command callback. A sprite frame issues its texture as
 * independent commands - G_SETTIMG, G_SETTILE (load tile), G_LOADBLOCK,
 * G_SETTILE (render tile), G_SETTILESIZE - in either order. The export waits
 * for the size: a load is accounted for at the G_SETTILESIZE that pairs with
 * it, and a load that never arrives at one is counted "no-tile-size" at the
 * next load or at the end of the display list - never guessed at, and counted
 * once. Unlike bt_texdump this walk does not try to export at SETTIMG/SETTILE
 * time: the render tile still carries the previous load's bounds until its own
 * G_SETTILESIZE arrives (all 1690 ROM loads pair 1:1 load->size). Pass A
 * (ctx->counting) counts only. */
static void on_command(void *user, uint8_t opcode, uint32_t w0, uint32_t w1,
                       const GbiState *st)
{
    WalkCtx *ctx = (WalkCtx *)user;
    int r;

    if (opcode == 0xF3 || opcode == 0xF4) {
        if (ctx->counting) {
            ctx->parts++;
            return;
        }
        g_census.loads++;
        if (ctx->pending) {
            /* The previous load never received a size: not exported. */
            g_census.byReason[UID_R_NO_TILE]++;
            ctx->pending = 0;
        }
        ctx->pending = 1;
        ctx->loadTile = (int)((w1 >> 24) & 7);
        g_curPart = ctx->part++;
        g_curParts = ctx->parts;
    } else if (!ctx->counting && opcode == 0xF2 && ctx->pending) {
        int render = 0, src = 0, fallback = 0, failed = 0, reason = 0;

        if (material_resolve_tile(st, &render, &src, &fallback) &&
            tile_sized(st, render)) {
            r = export_pair(ctx->mem, ctx->dataSize, ctx->texBase, st, src,
                            render, ctx->table);
            if (r < 0) {
                ctx->pending = 0;
                return;
            }
            failed = 1;
            reason = r;
        }
        if (ctx->loadTile >= 0 && ctx->loadTile < 8 &&
            tile_sized(st, ctx->loadTile)) {
            r = export_pair(ctx->mem, ctx->dataSize, ctx->texBase, st,
                            ctx->loadTile, ctx->loadTile, ctx->table);
            if (r < 0) {
                ctx->pending = 0;
                return;
            }
            if (!failed) {
                failed = 1;
                reason = r;
            }
        }
        if (failed) {
            g_census.byReason[reason]++;
            ctx->pending = 0;
        }
        /* else: still waiting for a size that has not arrived. */
    }
    (void)w0;
}

/* ---------------------------------------------------------- one sprite --- */

/* Export every load of one sprite asset, one pass per frame (pass A counts
 * the frame's loads so each use can record its part, pass B exports). */
static void export_sprite(int id, const uint8_t *asset, size_t size)
{
    UidSprite sp;
    int r, f;
    uint8_t *ram;
    GbiMemory mem;
    GbiDecoder *dec;
    GbiCallbacks cb;
    WalkCtx ctx;

    r = uid_sprite_parse(asset, size, &sp);
    if (r != UID_OK) {
        g_census.spriteInvalid++;   /* the 3109-3116 pattern */
        return;
    }
    if (uid_flag_texel(sp.flags, NULL, NULL) != 0) {
        g_census.byReason[UID_R_UNKNOWN_FORMAT]++;
        return;
    }
    g_census.sprites++;

    ram = (uint8_t *)calloc(1, size + PAD_BYTES);
    dec = gbi_create();
    if (!ram || !dec) {
        g_census.frameFailed += sp.frames;
        free(ram);
        gbi_destroy(dec);
        return;
    }
    memcpy(ram, asset, size);
    memset(ram + size, 0xDF, PAD_BYTES);   /* ENDDL fills the past-asset tail */
    memset(&mem, 0, sizeof(mem));
    mem.ram = ram;
    mem.ramSize = (uint32_t)(size + PAD_BYTES);
    mem.segment[1] = sp.vertBase;
    mem.segment[2] = (uint32_t)(int32_t)sp.texBase;

    memset(&cb, 0, sizeof(cb));
    memset(&ctx, 0, sizeof(ctx));
    ctx.table = &g_table;
    ctx.mem = &mem;
    ctx.dataSize = (uint32_t)size;
    ctx.texBase = (uint32_t)(int32_t)sp.texBase;
    cb.user = &ctx;
    cb.command = on_command;

    g_curAsset = id;
    for (f = 0; f < sp.frames; f++) {
        long dlOff = uid_sprite_frame_dl(asset, size, &sp, f);

        if (dlOff < 0) {
            g_census.frameFailed++;
            continue;
        }
        g_curDl = (uint32_t)dlOff;
        g_curIndex = f;

        /* Pass A: how many loads does this frame issue? */
        ctx.counting = 1;
        ctx.parts = 0;
        ctx.pending = 0;
        gbi_reset(dec);
        if (gbi_run(dec, &mem, (uint32_t)dlOff, &cb) < 0) {
            g_census.frameFailed++;
            continue;
        }
        g_census.frames++;

        /* Pass B: export each load as its own texture. */
        ctx.counting = 0;
        ctx.part = 0;
        ctx.pending = 0;
        gbi_reset(dec);
        if (gbi_run(dec, &mem, (uint32_t)dlOff, &cb) < 0) {
            g_census.frameFailed++;
            continue;
        }
        if (ctx.pending) {
            /* A load this frame never sized: no size to export, no guess. */
            g_census.byReason[UID_R_NO_TILE]++;
            ctx.pending = 0;
        }
    }
    gbi_destroy(dec);
    free(ram);
}

/* ------------------------------------------------------------ one font --- */

/* Export every glyph of one font sheet as its own texture. */
static void export_font(int id, const uint8_t *asset, size_t size)
{
    UidFont f;
    int g;
    uint8_t *buf;
    const size_t bufSize = 255u * 255u * 4u;

    if (uid_font_parse(asset, size, &f) != UID_OK) {
        g_census.fontInvalid++;
        return;
    }
    g_census.fonts++;

    buf = (uint8_t *)malloc(bufSize);
    if (!buf) {
        g_census.glyphFailed += f.glyphCount;
        return;
    }
    for (g = 0; g < f.glyphCount; g++) {
        int fmt = 0, siz = 0, w = 0, h = 0, ok = 0, tlutEntries = 0;
        uint32_t tlutOff = 0;
        TdFormat td;
        size_t texelBytes;
        const uint8_t *tlut = NULL;
        size_t tlutBytes = 0;
        uint64_t key, palKey = 0;
        Entry *e;
        int reason = UID_R_OK;
        uint8_t *rgba;

        if (uid_font_glyph(asset, size, &f, g, &fmt, &siz, &w, &h, buf,
                           bufSize, &tlutOff, &tlutEntries) != UID_OK) {
            g_census.byReason[UID_R_GLYPH]++;
            g_census.glyphFailed++;
            continue;
        }
        td = btd_map_format(fmt, siz, &ok);
        texelBytes = ok ? td_size_bytes(td, w, h) : 0;
        if (!ok || texelBytes == 0) {
            g_census.byReason[UID_R_UNKNOWN_FORMAT]++;
            g_census.glyphFailed++;
            continue;
        }
        g_census.glyphs++;
        if (tlutOff != 0) {
            tlutBytes = (size_t)tlutEntries * 2u;
            if ((uint64_t)tlutOff + (uint64_t)tlutBytes > (uint64_t)size) {
                g_census.byReason[UID_R_SHORT_READ]++;
                g_census.glyphFailed++;
                g_census.glyphs--;
                continue;
            }
            tlut = asset + tlutOff;
            palKey = bt_texkey(0, 0, 0, 0, tlut, tlutBytes, NULL, 0);
        }
        key = bt_texkey((uint8_t)fmt, (uint8_t)siz, (uint16_t)w, (uint16_t)h,
                        buf, texelBytes, tlut, tlutBytes);
        e = table_find(&g_table, key);
        if (e != NULL) {
            g_table.dupMerged++;
            entry_add_use(e, id, g, 0, 1, 0);
            continue;
        }
        rgba = (uint8_t *)malloc((size_t)w * (size_t)h * 4u);
        if (!rgba) {
            g_census.byReason[UID_R_SHORT_READ]++;
            g_census.glyphFailed++;
            continue;
        }
        if (btd_decode_rgba(td, w, h, buf, texelBytes, tlut, 0, rgba) != 0) {
            reason = UID_R_DECODE;
        } else {
            char keyStr[24], path[512];

            bt_texkey_format(key, keyStr);
            snprintf(path, sizeof(path), "%s/tex/%s_%d%d_%dx%d.png",
                     g_outdir, keyStr, fmt, siz, w, h);
            if (!stbi_write_png(path, w, h, 4, rgba, w * 4)) {
                reason = UID_R_WRITE;
            }
        }
        if (reason != UID_R_OK) {
            g_census.byReason[reason]++;
            g_census.glyphFailed++;
            free(rgba);
            continue;
        }
        e = table_add(&g_table, key);
        if (e == NULL) {
            g_census.byReason[UID_R_WRITE]++;
            g_census.glyphFailed++;
            free(rgba);
            continue;
        }
        e->fmt = fmt;
        e->siz = siz;
        e->w = w;
        e->h = h;
        e->greyscale = (td == TD_I4 || td == TD_I8 || td == TD_IA4 ||
                        td == TD_IA8 || td == TD_IA16);
        e->isFont = 1;
        e->palKey = palKey;
        btd_alpha_class(rgba, (size_t)w * (size_t)h, e->alpha, sizeof(e->alpha));
        g_census.fmtEntries[fmt & 7][siz & 3]++;
        g_census.classEntries[1]++;
        entry_add_use(e, id, g, 0, 1, 0);
        free(rgba);
    }
    free(buf);
}

/* ---------------------------------------------------------------- manifest --- */

/* One row per key, in first-export order (the walk order), so two runs write
 * the same bytes. JSON: the columns the upscaler needs (bt_texdump's rows plus
 * "class":"ui"), then every use with its frame/glyph index and, for sprites,
 * the load's part among its frame's loads. */
static int write_manifest(const Table *t, const char *outdir)
{
    char path[512];
    FILE *f;
    int i, j;

    snprintf(path, sizeof(path), "%s/manifest.json", outdir);
    f = fopen(path, "w");
    if (!f) {
        fprintf(stderr, "bt_uidump: cannot write %s\n", path);
        return -1;
    }
    fprintf(f, "{\n \"textures\": [\n");
    for (i = 0; i < t->n; i++) {
        const Entry *e = &t->v[i];
        char keyStr[24];

        bt_texkey_format(e->key, keyStr);
        fprintf(f, "  {\"key\":\"%s\",\"fmt\":%d,\"siz\":%d,\"w\":%d,\"h\":%d,",
                keyStr, e->fmt, e->siz, e->w, e->h);
        if (e->palKey != 0) {
            char palStr[24];
            bt_texkey_format(e->palKey, palStr);
            fprintf(f, "\"palette\":\"%s\",", palStr);
        } else {
            fprintf(f, "\"palette\":null,");
        }
        fprintf(f, "\"greyscale\":%s,", e->greyscale ? "true" : "false");
        fprintf(f, "\"wrapS\":\"%s\",\"wrapT\":\"%s\",",
                btd_wrap_name(e->cms), btd_wrap_name(e->cmt));
        fprintf(f, "\"maskS\":%d,\"maskT\":%d,\"shiftS\":%d,\"shiftT\":%d,",
                e->maskS, e->maskT, e->shiftS, e->shiftT);
        fprintf(f, "\"alpha\":\"%s\",", e->alpha);
        fprintf(f, "\"class\":\"ui\",");
        fprintf(f, "\"file\":\"tex/%s_%d%d_%dx%d.png\",",
                keyStr, e->fmt, e->siz, e->w, e->h);
        fprintf(f, "\"uses\":[");
        for (j = 0; j < e->useCount; j++) {
            fprintf(f,
                    "%s{\"asset\":%d,\"dl\":\"0x%08x\",\"index\":%d,\"part\":%d,\"parts\":%d}",
                    j ? "," : "", e->uses[j].asset, e->uses[j].dlOffset,
                    e->uses[j].index, e->uses[j].part, e->uses[j].parts);
        }
        fprintf(f, "],\"useCount\":%lld}%s\n",
                e->useTotal, (i + 1 < t->n) ? "," : "");
    }
    fprintf(f, " ]\n}\n");
    if (fclose(f) != 0) {
        fprintf(stderr, "bt_uidump: failed writing %s\n", path);
        return -1;
    }
    printf("bt_uidump: wrote %s (%d textures)\n", path, t->n);
    return 0;
}

/* -------------------------------------------------------------- reporting --- */

static void print_census(const Table *t)
{
    long long skipped = 0;
    int i, j;

    for (i = 0; i < t->n; i++) {
        g_census.classUses[t->v[i].isFont ? 1 : 0] += t->v[i].useTotal;
    }
    for (i = UID_R_NO_TILE; i < UID_R_REASONS; i++) {
        skipped += g_census.byReason[i];
    }
    printf("bt_uidump: sprites=%lld sprite-invalid=%lld frames=%lld "
           "frame-failed=%lld loads=%lld "
           "fonts=%lld font-invalid=%lld glyphs=%lld glyph-failed=%lld "
           "exported=%lld duplicates-merged=%lld skipped=%lld\n",
           g_census.sprites, g_census.spriteInvalid, g_census.frames,
           g_census.frameFailed, g_census.loads,
           g_census.fonts, g_census.fontInvalid, g_census.glyphs,
           g_census.glyphFailed, (long long)t->n, (long long)t->dupMerged,
           skipped);
    printf("bt_uidump: by class:");
    for (i = 0; i < 2; i++) {
        printf(" %s=%lld uses=%lld", i ? "font" : "sprite",
               g_census.classEntries[i], g_census.classUses[i]);
    }
    printf("\n");
    printf("bt_uidump: by format:");
    for (i = 0; i < 8; i++) {
        for (j = 0; j < 4; j++) {
            if (g_census.fmtEntries[i][j] > 0) {
                printf(" (%d,%d)=%lld", i, j, g_census.fmtEntries[i][j]);
            }
        }
    }
    printf("\n");
    printf("bt_uidump: skipped by reason:");
    for (i = UID_R_NO_TILE; i < UID_R_REASONS; i++) {
        printf(" %s=%lld", uid_reason_name(i), g_census.byReason[i]);
    }
    printf("\n");
}

/* ------------------------------------------------------------------ driver --- */

int main(int argc, char **argv)
{
    BtAssetRom *rom;
    const char *romPath, *outdir;
    char texdir[512];
    int total, id;
    int rc = 0;

    memset(&g_census, 0, sizeof(g_census));
    memset(&g_table, 0, sizeof(g_table));
    if (argc != 3) {
        fprintf(stderr, "usage: bt_uidump <rom> <outdir>\n");
        return 2;
    }
    romPath = argv[1];
    outdir = argv[2];
    if (strncmp(outdir, OUT_BASE, strlen(OUT_BASE)) != 0) {
        fprintf(stderr, "bt_uidump: outdir must be under %s\n", OUT_BASE);
        return 2;
    }
    rom = bta_open(romPath);
    if (!rom) {
        fprintf(stderr, "bt_uidump: cannot open ROM %s\n", romPath);
        return 2;
    }
    g_outdir = outdir;
    ensure_dir(outdir);
    snprintf(texdir, sizeof(texdir), "%s/tex", outdir);
    ensure_dir(texdir);

    total = bta_count(rom);
    for (id = 0; id < total; id++) {
        int type = -1;
        uint32_t comp = 0;
        uint8_t *asset = NULL;
        size_t size = 0;

        if (bta_info(rom, id, &type, NULL, NULL, &comp) != 0) {
            continue;
        }
        if ((type != 7 && type != 8) || comp == 0) {
            continue;
        }
        asset = bta_load(rom, id, &size);
        if (asset == NULL) {
            continue;
        }
        if (type == 7) {
            export_sprite(id, asset, size);
        } else {
            export_font(id, asset, size);
        }
        free(asset);
    }

    if (write_manifest(&g_table, outdir) != 0) {
        rc = 1;
    }
    print_census(&g_table);
    bta_close(rom);
    free(g_table.v);
    return rc;
}