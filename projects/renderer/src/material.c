/*
 * material: the shared material model (see material.h). C99.
 *
 * Moved out of tools/bt_view.c unchanged in behaviour. Texture data is read
 * through the gbi_decode accessors, so a word-swapped RAM image decodes the
 * same as a big-endian one.
 */
#include "material.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#include "texdec.h"
#include "texkey.h"
#include "texpack.h"

#define G_LIGHTING  0x00020000u
#define G_CULL_BACK 0x00000400u
#define G_CULL_FRONT 0x00000200u
#define G_ZBUFFER   0x00000001u         /* GLideN64 GBI.h:78 */
#define OM_ZSRCSEL  0x00000004u         /* othermodeL bit 2: G_MDSFT_ZSRCSEL,
                                           G_ZS_PRIM when set (GBI.h:273,358) */

/* othermode_L bits (gbi.h: G_MDSFT_RENDERMODE = 3, so these are absolute). */
#define OM_Z_CMP         0x00000010u
#define OM_Z_UPD         0x00000020u
#define OM_ZMODE_MASK    0x00000C00u
#define OM_ZMODE_XLU     0x00000800u
#define OM_ZMODE_DEC     0x00000C00u
#define OM_CVG_X_ALPHA   0x00001000u
#define OM_ALPHA_CVG_SEL 0x00002000u
#define OM_FORCE_BL      0x00004000u

/* Pick the tile a draw actually samples. The game's mip template (see
 * run_mip_template) configures the render tiles 2..6 but not their image
 * addresses: those are recorded on the load tile (G_LOADBLOCK/G_LOADTILE),
 * which writes tmem at its own tmem address. So when the render tile has no
 * image address, use the load tile that shares its tmem address for the image
 * address, and keep the render tile for the format, size and sampled window.
 *
 * Only fmt must agree. The game loads CI textures through a 16-bit load tile
 * (siz 2), and the real siz is on the render tile, which is used for decoding
 * (DEC-87).
 *
 * A tile with no such source falls back to tile 0 (the RDP keeps tile 0 as the
 * render tile), and the caller counts it. Returns 0 when even that is unset. */
int material_resolve_tile(const GbiState *st, int *tileOut, int *srcOut, int *fallback)
{
    unsigned tile = st->texTile & 7;
    int s;

    *fallback = 0;
    *srcOut = (int)tile;
    if (st->texImageAddr[tile] == 0) {
        for (s = 0; s < 8; s++) {
            if (st->texImageAddr[s] == 0 || st->tile[s].tmem != st->tile[tile].tmem) {
                continue;
            }
            /* Only fmt must agree: the render tile supplies the siz used for
             * decoding, so a load tile's different siz is expected (DEC-87). */
            if (st->tile[s].fmt == st->tile[tile].fmt) {
                *srcOut = s;
                *tileOut = (int)tile;
                return st->tile[tile].lrs != 0 || st->tile[tile].lrt != 0;
            }
        }
        if (tile != 0) {
            *tileOut = 0;
            *srcOut = 0;
            *fallback = 1;
            return st->tile[0].lrs != 0 || st->tile[0].lrt != 0 ||
                   st->texImageAddr[0] != 0;
        }
        *tileOut = 0;
        return st->tile[0].lrs != 0 || st->tile[0].lrt != 0;
    }
    *tileOut = (int)tile;
    return 1;
}

static TdFormat map_format(int fmt, int siz, int *ok)
{
    *ok = 1;
    switch (fmt) {
    case 0:  /* RGBA */
        if (siz == 2) return TD_RGBA16;
        if (siz == 3) return TD_RGBA32;
        break;
    case 2:  /* CI */
        if (siz == 0) return TD_CI4;
        if (siz == 1) return TD_CI8;
        break;
    case 3:  /* IA */
        if (siz == 0) return TD_IA4;
        if (siz == 1) return TD_IA8;
        if (siz == 2) return TD_IA16;
        break;
    case 4:  /* I */
        if (siz == 0) return TD_I4;
        if (siz == 1) return TD_I8;
        break;
    default:
        break;
    }
    *ok = 0;
    return TD_RGBA16;
}

/* DEC-130: the format a key's texels decode as. With the TLUT off (othermode_H
 * G_TT_NONE) the RDP has no palette to look an 8-bit CI index up in: GLideN64
 * picks its loader from tlp[textureLUT][size][format] (Textures.cpp:1627), and
 * the G_TT_NONE row reads 8-bit CI as intensity, GetI8_RGBA8888 ("CI without
 * palette", Textures.cpp:533). The intro's silhouette mask is such a texture:
 * a CI8 colour image (0x003AB540) filled with 0xFF, drawn back by TEXRECTs with
 * the TLUT off and alpha (1 - TEXEL0) * PRIM. Decoded through whatever palette
 * was last loaded, the 0xFF texels came out with alpha 0 and the panel drew a
 * dark box; as I8 they are alpha 1 and the panel is clear.
 * 4-bit CI without a TLUT is (palette << 4 | index) as intensity
 * (GetCI4_RGBA8888, Textures.cpp:39), which no TdFormat expresses; it keeps
 * the palette decode. */
static TdFormat key_format(const BtMatKey *k, int *ok)
{
    TdFormat fmt = map_format(k->fmt, k->siz, ok);
    if (*ok && fmt == TD_CI8 && k->tlutMode == 0) {
        return TD_I8;
    }
    return fmt;
}

/* DEC-130: exposed for the ctests (material.h). */
int material_key_format(const BtMatKey *k, int *ok)
{
    return (int)key_format(k, ok);
}

/* Tile bounds are 10.2 fixed point texel coordinates: (hi - lo) >> 2 + 1. */
int material_texel_dim(int lo, int hi)
{
    int d;

    if (hi < lo) {
        return 1;
    }
    d = ((hi - lo) >> 2) + 1;
    if (d < 1) d = 1;
    if (d > 1024) d = 1024;
    return d;
}

/* Resolve a texture address to an absolute byte offset in the image, or 0 when
 * out of range. The offset is what the cache keys on: the viewer keyed on the
 * asset offset (segBase + low 24 bits of a texture address); a frame keys on
 * the RDRAM address the decoder resolved, as the model viewer's segment rule
 * does not apply to a frame. A5 added addrMode.
 *
 * DEC-118: the game installs the model's texture table in segments 13, 14 and
 * 15 as well as 2 (func_800DE498 writes gSPSegment for 0xDB060034/38/3C), all
 * at the same base, texBase. 2190 uses only 0xD/0xE/0xF, so accepting segment
 * 2 alone reported every one of its textures as "addr". Any other segment is
 * still rejected: it names something else in the asset (vertices in 1,
 * display lists in 3/6/7), not texels. */
static int is_texture_segment(uint32_t addr)
{
    unsigned seg = (addr >> 24) & 0xFu;

    return seg == 0x2u || seg == 0xDu || seg == 0xEu || seg == 0xFu;
}

static uint32_t mat_offset(const BtMatSource *s, uint32_t addr)
{
    uint32_t off;

    if (addr == 0) {
        return 0;
    }
    if (s->addrMode == BT_MAT_ADDR_ABSOLUTE) {
        off = (addr >= s->mem->ramBase) ? (addr - s->mem->ramBase) : addr;
    } else {
        if (!is_texture_segment(addr)) {
            return 0;
        }
        off = s->segBase + (addr & 0xFFFFFFu);
    }
    if ((uint64_t)off + 8 > s->dataSize) {
        return 0;
    }
    return off;
}

/* Read n bytes from the image at an absolute offset. */
static int read_at(const BtMatSource *s, uint32_t off, void *out, size_t n)
{
    return gbi_read_bytes(s->mem, s->mem->ramBase + off, out, n);
}

/* DEC-128: is the key's row stride different from a packed row? */
static int tex_strided(const BtMatKey *k, TdFormat fmt, int w)
{
    return k->rowBytes > 0 && (size_t)k->rowBytes != td_size_bytes(fmt, w, 1);
}

/* DEC-128: the RDRAM bytes a w x h texture covers: the packed size, or with a
 * row stride every row but the last at rowBytes plus the last row itself. */
static size_t tex_span_bytes(const BtMatKey *k, TdFormat fmt, int w, int h)
{
    if (!tex_strided(k, fmt, w) || h < 1) {
        return td_size_bytes(fmt, w, h);
    }
    return (size_t)k->rowBytes * (size_t)(h - 1) + td_size_bytes(fmt, w, 1);
}

/* DEC-128: read a w x h texture's texels into out as one packed stream of
 * n = td_size_bytes(fmt, w, h) bytes, the layout td_decode expects. With a row
 * stride each row is read from off + y * rowBytes (GLideN64 gDPLoadTile,
 * gDP.cpp:571-582, copies the rows that way into TMEM, and the texture is
 * then read back from TMEM row by row). A 4-bit row of odd width ends inside
 * a byte, so 4-bit rows are joined texel by texel. */
static int read_texels(const BtMatSource *s, uint32_t off, const BtMatKey *k,
                       TdFormat fmt, int w, int h, uint8_t *out, size_t n)
{
    size_t row = td_size_bytes(fmt, w, 1);
    int nibbles = (fmt == TD_CI4 || fmt == TD_IA4 || fmt == TD_I4);
    uint8_t *tmp;
    int x, y;

    if (!tex_strided(k, fmt, w)) {
        return read_at(s, off, out, n);
    }
    if (row == 0 || n < td_size_bytes(fmt, w, h)) {
        return -1;
    }
    tmp = (uint8_t *)malloc(row);
    if (!tmp) {
        return -1;
    }
    memset(out, 0, n);
    for (y = 0; y < h; y++) {
        if (read_at(s, off + (uint32_t)((size_t)y * (size_t)k->rowBytes), tmp,
                    row) != 0) {
            free(tmp);
            return -1;
        }
        if (!nibbles) {
            memcpy(out + (size_t)y * row, tmp, row);
            continue;
        }
        for (x = 0; x < w; x++) {
            size_t i = (size_t)y * (size_t)w + (size_t)x;
            unsigned v = (x & 1) ? (tmp[x >> 1] & 0x0Fu) : (unsigned)(tmp[x >> 1] >> 4);

            out[i >> 1] |= (uint8_t)((i & 1u) ? v : (v << 4));
        }
    }
    free(tmp);
    return 0;
}

/* Hash every source byte the decoder will consume (texels and, for CI, the
 * palette). Edge-only sampling is unsafe for framebuffer textures: interior
 * pixels can change while the first and last 64 bytes remain identical. */
uint32_t material_source_hash(const BtMatSource *s, uint32_t off, size_t n,
                              uint32_t tlutOff, size_t tlutBytes)
{
    uint8_t bytes[1024];
    uint32_t h = 2166136261u;   /* FNV-1a 32 */
    size_t pos = 0, i;

    if (n == 0) {
        return 0;
    }
    h = (h ^ (uint32_t)n) * 16777619u;
    while (pos < n) {
        size_t chunk = n - pos < sizeof(bytes) ? n - pos : sizeof(bytes);
        if (read_at(s, off + (uint32_t)pos, bytes, chunk) != 0) {
            return 0;
        }
        for (i = 0; i < chunk; i++) {
            h = (h ^ bytes[i]) * 16777619u;
        }
        pos += chunk;
    }
    if (tlutBytes > 0) {
        pos = 0;
        h = (h ^ (uint32_t)tlutBytes) * 16777619u;
        while (pos < tlutBytes) {
            size_t chunk = tlutBytes - pos < sizeof(bytes) ? tlutBytes - pos : sizeof(bytes);
            if (read_at(s, tlutOff + (uint32_t)pos, bytes, chunk) != 0) {
                return 0;
            }
            for (i = 0; i < chunk; i++) {
                h = (h ^ bytes[i]) * 16777619u;
            }
            pos += chunk;
        }
    }
    return h ? h : 1u;
}

/* Resolve a key's texture address and (for CI) palette to image offsets.
 * Returns the texel offset, or 0 when the key is unusable. */
uint32_t material_texture_offset(const BtMatSource *s, const BtMatKey *k)
{
    TdFormat fmt;
    int ok;

    if (!k->texOn || k->texAddr == 0) {
        return 0;
    }
    fmt = key_format(k, &ok);
    if (!ok) {
        return 0;
    }
    return mat_offset(s, k->texAddr);
}

uint32_t material_texture_hash(const BtMatSource *s, const BtMatKey *k)
{
    TdFormat fmt;
    int ok, w, h;
    uint32_t off;
    size_t texelBytes, tlutBytes = 0;
    uint32_t tlutOff = 0;

    if (!k->texOn || k->texAddr == 0) {
        return 0;
    }
    off = mat_offset(s, k->texAddr);
    if (off == 0) {
        return 0;
    }
    fmt = key_format(k, &ok);
    if (!ok) {
        return 0;
    }
    w = material_texel_dim(k->uls, k->lrs);
    h = material_texel_dim(k->ult, k->lrt);
    if (w < 1 || h < 1) {
        return 0;
    }
    if (fmt == TD_CI4 || fmt == TD_CI8) {
        int n = (fmt == TD_CI4) ? 16 : 256;
        if (k->tlutAddr == 0) {
            return 0;
        }
        tlutOff = mat_offset(s, k->tlutAddr);
        if (tlutOff == 0) {
            return 0;
        }
        tlutBytes = (size_t)(k->tlutCount > 0 ? k->tlutCount : n) * 2u;
    }
    texelBytes = tex_span_bytes(k, fmt, w, h);
    if (texelBytes == 0) {
        return 0;
    }
    return material_source_hash(s, off, texelBytes, tlutOff, tlutBytes);
}

/* Does the decoded texture use alpha as a cut-out mask? True only when it has
 * both texels below the 0.5 threshold and texels at or above it. A texture
 * that is alpha 255 everywhere has nothing to cut, and one that is alpha 0
 * everywhere would be erased completely - many BT textures are RGBA16 5551
 * with the alpha bit cleared, used as plain opaque art, so treating those as
 * cut-out masks would blank whole models. GUESS: the game selects the cut-out
 * entry per model, not per texture, so this heuristic stands in for that. */
int material_texture_is_cutout_mask(const uint8_t *rgba, int w, int h)
{
    int i, lo = 0, hi = 0;
    for (i = 0; i < w * h; i++) {
        if (rgba[i * 4 + 3] < 128) {
            lo = 1;
        } else {
            hi = 1;
        }
        if (lo && hi) {
            return 1;
        }
    }
    return 0;
}

/* DEC-87: the name of a BT_TEXREASON_* code, for the viewer's trace and census. */
const char *material_reason_name(int reason)
{
    static const char *const names[BT_TEXREASON_COUNT] = {
        "ok", "off", "addr", "format", "dim", "ci-no-tlut", "tlut-addr",
        "read", "decode", "cache", "gpu"
    };
    if (reason < 0 || reason >= BT_TEXREASON_COUNT) {
        return "?";
    }
    return names[reason];
}

/* DEC-87: the palette offset for a CI key (0 when absent or out of range). */
uint32_t material_palette_offset(const BtMatSource *s, const BtMatKey *k)
{
    if (k->tlutAddr == 0) {
        return 0;
    }
    return mat_offset(s, k->tlutAddr);
}

/* DEC-87: does a combiner word pair read a texel? F3DEX2 splits G_SETCOMBINE
 * across both words: the colour muxes are A=w0[20:23], B=w1[28:31],
 * C=w0[15:17], D=w1[15:17]; the alpha muxes Aa=w0[12:14], Ab=w1[12:14],
 * Ac=w0[9:11], Ad=w1[9:11]; cycle 2 puts A1=w0[5:8], B1=w1[24:27],
 * C1=w0[0:2], D1=w1[6:8] with its alpha muxes at w1[21:23], w1[18:20],
 * w1[3:5]. A mux value of 1 (TEXEL0) or 2 (TEXEL1) samples the texel unit;
 * in a colour field 9/10 (TEXEL0_ALPHA/TEXEL1_ALPHA) do too. This matches all
 * eight named model combiners in material_combiner (tests/test_material_reason.c
 * checks it). */
int material_combiner_uses_texel(const uint32_t combine[2])
{
    static const struct { unsigned char word, shift, bits, alpha; } f[] = {
        /* colour */
        { 0, 20, 4, 0 }, { 1, 28, 4, 0 }, { 0, 15, 3, 0 }, { 1, 15, 3, 0 },
        { 0,  5, 4, 0 }, { 1, 24, 4, 0 }, { 0,  0, 3, 0 }, { 1,  6, 3, 0 },
        /* alpha */
        { 0, 12, 3, 1 }, { 1, 12, 3, 1 }, { 0,  9, 3, 1 }, { 1,  9, 3, 1 },
        { 1, 21, 3, 1 }, { 1, 18, 3, 1 }, { 1,  3, 3, 1 }
    };
    size_t i;

    for (i = 0; i < sizeof(f) / sizeof(f[0]); i++) {
        unsigned v = (combine[f[i].word] >> f[i].shift) & ((1u << f[i].bits) - 1u);
        if (v == 1u || v == 2u || (!f[i].alpha && (v == 9u || v == 10u))) {
            return 1;
        }
    }
    return 0;
}

/* DEC-132: field layout as material_combiner_uses_texel documents it. Cycle 1
 * fields come first (index 0..3 colour, 4..7 alpha), then cycle 2. In a
 * colour C field TEXEL1_ALPHA (9) also reads TEXEL1. */
int material_combiner_uses_texel1(const uint32_t combine[2], unsigned cycleType)
{
    static const struct { unsigned char word, shift, bits, c, cyc; } f[] = {
        { 0, 20, 4, 0, 0 }, { 1, 28, 4, 0, 0 }, { 0, 15, 5, 1, 0 }, { 1, 15, 3, 0, 0 },
        { 0, 12, 3, 0, 0 }, { 1, 12, 3, 0, 0 }, { 0,  9, 3, 0, 0 }, { 1,  9, 3, 0, 0 },
        { 0,  5, 4, 0, 1 }, { 1, 24, 4, 0, 1 }, { 0,  0, 5, 1, 1 }, { 1,  6, 3, 0, 1 },
        { 1, 21, 3, 0, 1 }, { 1, 18, 3, 0, 1 }, { 1,  3, 3, 0, 1 }, { 1,  0, 3, 0, 1 }
    };
    size_t i;

    if (cycleType > 1u) {
        return 0;
    }
    for (i = 0; i < sizeof(f) / sizeof(f[0]); i++) {
        unsigned v = (combine[f[i].word] >> f[i].shift) & ((1u << f[i].bits) - 1u);
        if (cycleType == 0u && f[i].cyc == 0) {
            continue;       /* 1-cycle: only the second cycle's fields run */
        }
        if (v == 2u || (f[i].c && v == 9u)) {
            return 1;
        }
    }
    return 0;
}

int material_combiner_uses_lod(const uint32_t combine[2], unsigned cycleType)
{
    unsigned c0 = (combine[0] >> 15) & 31u, c1 = combine[0] & 31u;
    unsigned ac0 = (combine[0] >> 9) & 7u, ac1 = (combine[1] >> 18) & 7u;

    if (cycleType > 1u) {
        return 0;
    }
    if (c1 == 13u || ac1 == 0u) {
        return 1;
    }
    return cycleType == 1u && (c0 == 13u || ac0 == 0u);
}

float material_shift_scale(int shift)
{
    shift &= 15;
    if (shift == 0) return 1.0f;
    if (shift <= 10) return 1.0f / (float)(1 << shift);
    return (float)(1 << (16 - shift));
}

int material_tex1_key(const GbiState *st, int tile, BtMatKey *k)
{
    int t1, rowBytes = 0;
    uint32_t phys = 0, raw = 0;

    k->tex1On = 0;
    k->tex1Addr = 0;
    k->tex1Fmt = k->tex1Siz = k->tex1Palette = k->tex1RowBytes = 0;
    k->tex1Uls = k->tex1Ult = k->tex1Lrs = k->tex1Lrt = 0;
    k->tex1Cms = k->tex1Cmt = k->tex1MaskS = k->tex1MaskT = 0;
    k->tex1ShiftS = k->tex1ShiftT = 0;
    k->tex1Lod = k->tex1MaxTile = k->tex1TileLod = k->tex1Levels = 0;
    memset(k->tex1LvAddr, 0, sizeof(k->tex1LvAddr));
    memset(k->tex1LvRow, 0, sizeof(k->tex1LvRow));
    if (!st || !k->texOn ||
        !material_combiner_uses_texel1(k->combine, (k->omH >> 20) & 3u)) {
        return 0;
    }
    t1 = (tile + 1) & 7;
    if (!gbi_tmem_source(st, t1, &phys, &raw, &rowBytes) || phys == 0) {
        return 0;
    }
    (void)raw;
    k->tex1On = 1;
    k->tex1Addr = phys;
    k->tex1Fmt = st->tile[t1].fmt;
    k->tex1Siz = st->tile[t1].siz;
    k->tex1Palette = st->tile[t1].palette;
    k->tex1Uls = st->tile[t1].uls;
    k->tex1Ult = st->tile[t1].ult;
    k->tex1Lrs = st->tile[t1].lrs;
    k->tex1Lrt = st->tile[t1].lrt;
    k->tex1Cms = st->tile[t1].cms;
    k->tex1Cmt = st->tile[t1].cmt;
    k->tex1MaskS = st->tile[t1].maskS;
    k->tex1MaskT = st->tile[t1].maskT;
    k->tex1ShiftS = st->tile[t1].shiftS;
    k->tex1ShiftT = st->tile[t1].shiftT;
    /* A row stride equal to the packed row is no stride (DEC-128 keys use 0
     * for packed rows, so the texture cache shares the entry). */
    {
        int w = material_texel_dim(k->tex1Uls, k->tex1Lrs);
        int bytes = (w << k->tex1Siz) >> 1;
        k->tex1RowBytes = (rowBytes == bytes) ? 0 : rowBytes;
    }
    k->tex1Levels = 1;
    /* LOD (GLideN64 mipmap()): uMaxTile = gSP.texture.level; tile selection
     * needs G_TL_LOD (othermode_H bit 16). Only G_TD_CLAMP (bits 17-18 = 0)
     * is modelled: sharpen and detail need uMinLod (prim LOD min), which bt
     * does not track. */
    if (material_combiner_uses_lod(k->combine, (k->omH >> 20) & 3u) &&
        ((k->omH >> 17) & 3u) == 0u) {
        int levels = st->texLevels, l;
        int w0 = material_texel_dim(k->tex1Uls, k->tex1Lrs);
        int h0 = material_texel_dim(k->tex1Ult, k->tex1Lrt);

        k->tex1Lod = 1;
        k->tex1MaxTile = levels;
        k->tex1TileLod = (k->omH >> 16) & 1u ? 1 : 0;
        /* The atlas holds tiles tile+1 .. tile+level when level > 1
         * (Textures.cpp:1607-1740: max_level = level - 1). bt keeps the
         * levels that halve exactly, so GL can sample them as mip levels. */
        for (l = 1; k->tex1TileLod && l < levels && l < 7; l++) {
            int tl = (t1 + l) & 7, rb = 0;
            uint32_t p = 0, r = 0;
            int w = material_texel_dim(st->tile[tl].uls, st->tile[tl].lrs);
            int h = material_texel_dim(st->tile[tl].ult, st->tile[tl].lrt);
            int ew = (w0 >> l) > 0 ? (w0 >> l) : 1;
            int eh = (h0 >> l) > 0 ? (h0 >> l) : 1;

            if (st->tile[tl].fmt != k->tex1Fmt || st->tile[tl].siz != k->tex1Siz ||
                w != ew || h != eh ||
                !gbi_tmem_source(st, tl, &p, &r, &rb) || p == 0) {
                break;
            }
            k->tex1LvAddr[l - 1] = p;
            k->tex1LvRow[l - 1] = (rb == ((w << k->tex1Siz) >> 1)) ? 0 : rb;
            k->tex1Levels = l + 1;
        }
    }
    return 1;
}

/* Level l (0 = the tex1 tile itself) of k's TEXEL1 chain as a decode key. */
static void tex1_level_key(const BtMatKey *k, int l, BtMatKey *out)
{
    material_tex1_decode_key(k, out);
    if (l > 0) {
        int w = material_texel_dim(k->tex1Uls, k->tex1Lrs) >> l;
        int h = material_texel_dim(k->tex1Ult, k->tex1Lrt) >> l;

        out->texAddr = k->tex1LvAddr[l - 1];
        out->rowBytes = k->tex1LvRow[l - 1];
        out->uls = 0;
        out->ult = 0;
        out->lrs = ((w > 0 ? w : 1) - 1) << 2;
        out->lrt = ((h > 0 ? h : 1) - 1) << 2;
    }
}

static int decode_rgba(const BtMatSource *src, const BtMatKey *k, int w, int h,
                       uint8_t *rgba);

uint32_t material_tex1_hash(const BtMatSource *src, const BtMatKey *k)
{
    uint32_t h = 0;
    int l;

    for (l = 0; l < (k->tex1Levels > 1 ? k->tex1Levels : 1); l++) {
        BtMatKey kl;
        uint32_t hl;

        tex1_level_key(k, l, &kl);
        if (material_texture_offset(src, &kl) == 0) {
            return 0;
        }
        hl = material_texture_hash(src, &kl);
        if (hl == 0) {
            return 0;
        }
        h = (h ^ hl) * 16777619u + (uint32_t)l;
    }
    return h ? h : 1u;
}

BtTex material_get_tex1(BtTexCache *cache, const BtMatSource *src,
                        const BtMatKey *k)
{
    BtMatKey k1;
    BtTex pal, out = { 0 };
    int cut = 0, l, w, h, i;
    size_t total = 0, at = 0;
    uint32_t off, hash;
    uint8_t *px;

    tex1_level_key(k, 0, &k1);
    if (k->tex1Levels <= 1) {
        return material_get_texture(cache, src, &k1, &pal, &cut);
    }
    off = material_texture_offset(src, &k1);
    hash = material_tex1_hash(src, k);
    if (off == 0 || hash == 0) {
        return out;
    }
    w = material_texel_dim(k1.uls, k1.lrs);
    h = material_texel_dim(k1.ult, k1.lrt);
    for (i = 0; i < cache->texCount; i++) {
        BtTexEntry *e = &cache->tex[i];
        if (e->levels == k->tex1Levels && e->addr == off && e->siz == k1.siz &&
            e->w == w && e->h == h && e->ciRgba == 1 &&
            e->tlutAddr == material_palette_offset(src, &k1) &&
            e->tlutCount == k1.tlutCount && e->tlutMode == k1.tlutMode &&
            e->srcHash == hash) {
            return e->tex;
        }
    }
    if (cache->texCount >= BT_MAT_MAX_TEXTURES) {
        cache->droppedTextures++;
        return out;
    }
    for (l = 0; l < k->tex1Levels; l++) {
        int lw = (w >> l) > 0 ? (w >> l) : 1, lh = (h >> l) > 0 ? (h >> l) : 1;
        total += (size_t)lw * (size_t)lh * 4u;
    }
    px = (uint8_t *)malloc(total);
    if (!px) {
        return out;
    }
    for (l = 0; l < k->tex1Levels; l++) {
        BtMatKey kl;
        int lw = (w >> l) > 0 ? (w >> l) : 1, lh = (h >> l) > 0 ? (h >> l) : 1;

        tex1_level_key(k, l, &kl);
        if (decode_rgba(src, &kl, lw, lh, px + at) != 0) {
            free(px);
            return out;
        }
        at += (size_t)lw * (size_t)lh * 4u;
    }
    out = bt_tex_create(w, h, BT_FMT_RGBA8, px, k->tex1Levels);
    free(px);
    if (out.id == 0) {
        return out;
    }
    memset(&cache->tex[cache->texCount], 0, sizeof(cache->tex[0]));
    cache->tex[cache->texCount].addr = off;
    cache->tex[cache->texCount].fmt = -1;      /* never matches a one-level lookup */
    cache->tex[cache->texCount].siz = k1.siz;
    cache->tex[cache->texCount].w = w;
    cache->tex[cache->texCount].h = h;
    cache->tex[cache->texCount].tlutAddr = material_palette_offset(src, &k1);
    cache->tex[cache->texCount].tlutCount = k1.tlutCount;
    cache->tex[cache->texCount].tlutMode = k1.tlutMode;
    cache->tex[cache->texCount].srcHash = hash;
    cache->tex[cache->texCount].ciRgba = 1;
    cache->tex[cache->texCount].levels = k->tex1Levels;
    cache->tex[cache->texCount].tex = out;
    cache->texCount++;
    return out;
}

/* DEC-132: decode one texture to RGBA8 on the CPU (CI through its palette). */
static int decode_rgba(const BtMatSource *src, const BtMatKey *k, int w, int h,
                       uint8_t *rgba)
{
    TdFormat fmt;
    int ok;
    uint32_t off;
    size_t need;
    uint8_t *bytes;
    uint8_t tlut[256 * 2];
    int rc;

    off = mat_offset(src, k->texAddr);
    fmt = key_format(k, &ok);
    if (off == 0 || !ok) {
        return -1;
    }
    memset(tlut, 0, sizeof(tlut));
    if (fmt == TD_CI4 || fmt == TD_CI8) {
        int n = (fmt == TD_CI4) ? 16 : 256;
        int tb = (k->tlutCount > 0 ? k->tlutCount : n) * 2;
        uint32_t toff = k->tlutAddr ? mat_offset(src, k->tlutAddr) : 0;

        if (toff == 0) {
            return -1;
        }
        if (tb > (int)sizeof(tlut)) tb = (int)sizeof(tlut);
        if ((uint64_t)toff + (uint64_t)tb > src->dataSize) {
            tb = (int)(src->dataSize - toff);
        }
        if (tb <= 0 || read_at(src, toff, tlut, (size_t)tb) != 0) {
            return -1;
        }
    }
    need = td_size_bytes(fmt, w, h);
    bytes = (uint8_t *)malloc(need > 0 ? need : 1);
    if (!bytes) {
        return -1;
    }
    if (read_texels(src, off, k, fmt, w, h, bytes, need) != 0) {
        free(bytes);
        return -1;
    }
    rc = td_decode(fmt, w, h, bytes, need, tlut, k->tlutMode == 3, rgba);
    free(bytes);
    return rc;
}

void material_tex1_decode_key(const BtMatKey *k, BtMatKey *out)
{
    *out = *k;
    out->tex1On = 0;
    out->texAddr = k->tex1Addr;
    out->fmt = k->tex1Fmt;
    out->siz = k->tex1Siz;
    out->palette = k->tex1Palette;
    out->rowBytes = k->tex1RowBytes;
    out->uls = k->tex1Uls;
    out->ult = k->tex1Ult;
    out->lrs = k->tex1Lrs;
    out->lrt = k->tex1Lrt;
    out->cms = k->tex1Cms;
    out->cmt = k->tex1Cmt;
    out->maskS = k->tex1MaskS;
    out->maskT = k->tex1MaskT;
    out->ciRgba = 1;
}

void material_tex1_desc(BtMaterialDesc *d, const BtMatKey *k, BtTex tex1)
{
    int size0[2], cm[2], mask[2], i;

    size0[0] = material_texel_dim(k->uls, k->lrs);
    size0[1] = material_texel_dim(k->ult, k->lrt);
    d->tex1 = tex1;
    d->tex1Size[0] = material_texel_dim(k->tex1Uls, k->tex1Lrs);
    d->tex1Size[1] = material_texel_dim(k->tex1Ult, k->tex1Lrt);
    d->tex1Scale[0] = (float)size0[0] * material_shift_scale(k->tex1ShiftS);
    d->tex1Scale[1] = (float)size0[1] * material_shift_scale(k->tex1ShiftT);
    d->tex1Offset[0] = -(float)k->tex1Uls / 4.0f;
    d->tex1Offset[1] = -(float)k->tex1Ult / 4.0f;
    cm[0] = k->tex1Cms; cm[1] = k->tex1Cmt;
    mask[0] = k->tex1MaskS; mask[1] = k->tex1MaskT;
    for (i = 0; i < 2; i++) {
        BtWrap w;

        /* GLideN64 UTextureEngine (UniformFactoryAccurate.cpp:296-302):
         * clamp = mask == 0 ? 1 : clamp bit (G_TX_CLAMP = 2); mirror needs a
         * mask (G_TX_MIRROR = 1); wrap at 1 << mask. */
        d->tex1Mask[i] = (uint8_t)(mask[i] & 15);
        d->tex1Clamp[i] = (uint8_t)((mask[i] == 0 || (cm[i] & 2)) ? 1 : 0);
        d->tex1Mirror[i] = (uint8_t)((mask[i] != 0 && (cm[i] & 1)) ? 1 : 0);
        /* The shader has mapped the coordinate into the tile already; the
         * sampler only decides what the bilinear taps at its edge read. */
        w = d->tex1Clamp[i] ? BT_WRAP_CLAMP
                            : (d->tex1Mirror[i] ? BT_WRAP_MIRROR : BT_WRAP_REPEAT);
        if (i == 0) d->tex1WrapS = w; else d->tex1WrapT = w;
    }
    d->tex1Lod = (uint8_t)(k->tex1Lod ? 1 : 0);
    d->tex1TileLod = (uint8_t)(k->tex1TileLod ? 1 : 0);
    d->tex1MaxTile = (uint8_t)k->tex1MaxTile;
}

BtTex material_get_texture_reason(BtTexCache *cache, const BtMatSource *src,
                                  const BtMatKey *k, BtTex *palOut,
                                  int *cutoutOut, int *reasonOut)
{
    TdFormat fmt;
    int ok, w, h;
    int cutout = 0;
    uint32_t off, tlutOff = 0;
    uint32_t srcHash = 0;
    size_t texelBytes = 0, tlutBytes = 0;
    uint8_t *rgba = NULL;
    BtTex out = { 0 };
    BtTex palTex = { 0 };
    int i;
    int reason = BT_TEXREASON_OK;

    *palOut = (BtTex){ 0 };
    *cutoutOut = 0;
    if (reasonOut) *reasonOut = BT_TEXREASON_OK;
    if (!k->texOn || k->texAddr == 0) {
        reason = BT_TEXREASON_OFF;
        goto done;
    }
    off = mat_offset(src, k->texAddr);
    if (off == 0) {
        reason = BT_TEXREASON_ADDR;
        goto done;
    }
    fmt = key_format(k, &ok);
    if (!ok) {
        reason = BT_TEXREASON_FORMAT;
        goto done;
    }
    w = material_texel_dim(k->uls, k->lrs);
    h = material_texel_dim(k->ult, k->lrt);
    if (w < 1 || h < 1 || (size_t)w * (size_t)h > 1024u * 1024u) {
        reason = BT_TEXREASON_DIM;
        goto done;
    }
    if (fmt == TD_CI4 || fmt == TD_CI8) {
        int n = (fmt == TD_CI4) ? 16 : 256;
        if (k->tlutAddr == 0) {
            reason = BT_TEXREASON_CI_TLUT;
            goto done;
        }
        tlutOff = mat_offset(src, k->tlutAddr);
        if (tlutOff == 0) {
            reason = BT_TEXREASON_TLUT_ADDR;
            goto done;
        }
        /* DEC-87: a palette cannot live in the model header. The first 0x40
         * bytes of a model asset are the ModelBin header (0x50 bytes in the
         * decomp's AssetStructs.h), so an address that resolves there is not
         * a palette: the game supplies it at run time. Decoding header bytes
         * as colours turns a model black. */
        if (tlutOff < 0x50u) {
            reason = BT_TEXREASON_TLUT_ADDR;
            goto done;
        }
        tlutBytes = (size_t)(k->tlutCount > 0 ? k->tlutCount : n) * 2u;
    }
    texelBytes = td_size_bytes(fmt, w, h);

    /* A5: RDRAM can change at a fixed address between frames. Hash the bytes
     * the decode will read so a changed texture is not served from the cache. */
    srcHash = material_source_hash(src, off, tex_span_bytes(k, fmt, w, h),
                                   tlutOff, tlutBytes);

    for (i = 0; i < cache->texCount; i++) {
        BtTexEntry *e = &cache->tex[i];
        if (e->addr == off && e->fmt == (int)fmt && e->siz == k->siz &&
            e->w == w && e->h == h && e->tlutAddr == tlutOff &&
            e->tlutCount == k->tlutCount && e->tlutMode == k->tlutMode &&
            e->rowBytes == k->rowBytes && e->ciRgba == k->ciRgba &&
            e->levels <= 1 &&
            (srcHash == 0 || e->srcHash == srcHash)) {
            *palOut = e->pal;
            *cutoutOut = e->cutoutMask;
            return e->tex;
        }
    }
    if (cache->texCount >= BT_MAT_MAX_TEXTURES) {
        cache->droppedTextures++;
        reason = BT_TEXREASON_CACHE;
        goto done;
    }

    /* ------------------------------------------------------------- DEC-107 ---
     * With a pack loaded, look the texture's bt_texkey up before decoding: a
     * hit uploads the replacement PNG as RGBA8 and this texture is done - CI
     * palette path and all, which the cache entry then records (pal stays
     * empty, so the shader skips the palette lookup). The key is exactly what
     * bt_texdump writes (bt_texkey_compute, texkey.h), so a hit can only be
     * this texture. A miss - no entry, or one whose PNG was missing or
     * corrupt (logged once by texpack) - falls through to the normal decode.
     * With no pack loaded this block never runs. */
    if (bt_texpack_active()) {
        uint8_t *srcBytes;
        uint8_t *tlutBuf = NULL;
        uint64_t texKey = 0;
        BtTexpackPng png;
        int haveKey = 1;

        srcBytes = (uint8_t *)malloc(texelBytes > 0 ? texelBytes : 1);
        if (srcBytes == NULL ||
            read_texels(src, off, k, fmt, w, h, srcBytes, texelBytes) != 0) {
            haveKey = 0;   /* fall through: the normal path decides the reason */
        }
        if (haveKey && (fmt == TD_CI4 || fmt == TD_CI8)) {
            tlutBuf = (uint8_t *)malloc(tlutBytes);
            if (tlutBuf == NULL ||
                read_at(src, tlutOff, tlutBuf, tlutBytes) != 0) {
                haveKey = 0;
            }
        }
        if (haveKey) {
            texKey = bt_texkey_compute(k->fmt, k->siz, (uint16_t)w, (uint16_t)h,
                                       srcBytes, texelBytes, tlutBuf, tlutBytes,
                                       NULL);
        }
        free(srcBytes);
        free(tlutBuf);
        if (haveKey && bt_texpack_lookup(texKey, &png)) {
            /* Keep the N64 w/h: the uv scale divides by the tile size, so
             * wrap/mask/shift maths is unaffected by the larger image, and GL
             * simply samples the bigger image at the same coordinates. */
            out = bt_tex_create(png.w, png.h, BT_FMT_RGBA8, png.rgba, 1);
            if (out.id == 0) {
                reason = BT_TEXREASON_GPU;
                goto done;
            }
            /* A replacement carries its own alpha: compute the cut-out mask
             * from it, as the non-CI path does. */
            cutout = material_texture_is_cutout_mask(png.rgba, png.w, png.h);
            goto cache;
        } else if (haveKey) {
            /* DEC-107 diagnosis: BT_TEXPACK_TRACE=1 names every key no pack
             * row answered, so a gate miss can be matched against the export's
             * census. Off by default; no output without it. */
            static int trace = -1;

            if (trace < 0) {
                trace = getenv("BT_TEXPACK_TRACE") != NULL;
            }
            if (trace) {
                fprintf(stderr,
                        "TEXPACK-MISS key=%016llx off=%u fmt=%d siz=%d w=%d h=%d tlut=%u\n",
                        (unsigned long long)texKey, off, k->fmt, k->siz, w, h,
                        (unsigned)tlutBytes);
            }
        }
    }

    rgba = (uint8_t *)malloc((size_t)w * (size_t)h * 4u);
    if (!rgba) {
        reason = BT_TEXREASON_CACHE;
        goto done;
    }
    if (fmt == TD_CI4 || fmt == TD_CI8) {
        int n = (fmt == TD_CI4) ? 16 : 256;
        int tlutBytes = (k->tlutCount > 0 ? k->tlutCount : n) * 2;
        uint8_t *tlut;
        uint8_t palRGBA[256 * 4];
        uint8_t *index;
        uint8_t *srcBytes;
        size_t srcBytesLen;

        if ((uint64_t)tlutOff + (uint64_t)tlutBytes > src->dataSize) {
            tlutBytes = (int)(src->dataSize - tlutOff);
        }
        if (tlutBytes <= 0) {
            reason = BT_TEXREASON_TLUT_ADDR;
            free(rgba);
            goto done;
        }
        tlut = (uint8_t *)malloc((size_t)tlutBytes);
        index = (uint8_t *)malloc((size_t)w * (size_t)h);
        srcBytesLen = td_size_bytes(fmt, w, h);
        srcBytes = (uint8_t *)malloc(srcBytesLen > 0 ? srcBytesLen : 1);
        if (!tlut || !index || !srcBytes) {
            free(tlut);
            free(index);
            free(srcBytes);
            free(rgba);
            reason = BT_TEXREASON_CACHE;
            goto done;
        }
        if (read_at(src, tlutOff, tlut, (size_t)tlutBytes) != 0 ||
            read_texels(src, off, k, fmt, w, h, srcBytes, srcBytesLen) != 0) {
            free(tlut);
            free(index);
            free(srcBytes);
            free(rgba);
            reason = BT_TEXREASON_READ;
            goto done;
        }
        /* DEC-132: the TEXEL1 unit has no palette binding, so its CI texture
         * is decoded to RGBA8 here with the same palette tex0 uses. */
        if (k->ciRgba) {
            uint8_t tlutFull[256 * 2];

            memset(tlutFull, 0, sizeof(tlutFull));
            memcpy(tlutFull, tlut, (size_t)(tlutBytes < (int)sizeof(tlutFull)
                                            ? tlutBytes : (int)sizeof(tlutFull)));
            free(tlut);
            free(index);
            if (td_decode(fmt, w, h, srcBytes, srcBytesLen, tlutFull,
                          k->tlutMode == 3, rgba) != 0) {
                free(srcBytes);
                free(rgba);
                reason = BT_TEXREASON_DECODE;
                goto done;
            }
            free(srcBytes);
            cutout = material_texture_is_cutout_mask(rgba, w, h);
            out = bt_tex_create(w, h, BT_FMT_RGBA8, rgba, 1);
            goto made;
        }
        /* T7 fix: the CI texture is the index stream, one byte per texel. It
         * used to upload the decoded RGBA buffer as R8, so the shader read the
         * red channel of each palette colour as an index. */
        if (td_decode_index(fmt, w, h, srcBytes, srcBytesLen, index) != 0) {
            free(tlut);
            free(index);
            free(srcBytes);
            free(rgba);
            reason = BT_TEXREASON_DECODE;
            goto done;
        }
        free(srcBytes);
        memset(palRGBA, 0, sizeof(palRGBA));
        /* G_TT_IA16 (3): palette entries are IA16 (alpha is the low byte, which
         * is what carries the transparency of a glow/sprite palette). Any other
         * mode is RGBA16 5551. The old code always used RGBA16, so an IA16
         * palette lost its alpha and every transparent entry became a solid
         * white or black texel. */
        td_palette_rgba8(tlut, n < tlutBytes / 2 ? n : tlutBytes / 2,
                         k->tlutMode == 3, palRGBA);
        free(tlut);
        /* DEC-126 trace (BT_PAL_TRACE): the palette the shader will use. */
        {
            static int palTrace = -1;
            int i3;
            if (palTrace < 0) palTrace = getenv("BT_PAL_TRACE") != NULL;
            if (palTrace) {
                fprintf(stderr, "PALTRACE tex=0x%08x fmt=%d siz=%d %dx%d "
                        "tlutMode=%d n=%d entries:",
                        (unsigned)k->texAddr, k->fmt, k->siz, w, h,
                        k->tlutMode, n);
                for (i3 = 0; i3 < n && i3 < 256; i3++) {
                    fprintf(stderr, " %02X%02X%02X%02X", palRGBA[i3 * 4],
                            palRGBA[i3 * 4 + 1], palRGBA[i3 * 4 + 2],
                            palRGBA[i3 * 4 + 3]);
                }
                fprintf(stderr, "\n");
            }
        }
        /* Decide the cut-out mask from the palette entries the texture uses. */
        {
            int i2, used[256];
            memset(used, 0, sizeof(used));
            for (i2 = 0; i2 < w * h; i2++) {
                used[index[i2]] = 1;
            }
            cutout = 0;
            for (i2 = 0; i2 < 256; i2++) {
                if (used[i2] && palRGBA[i2 * 4 + 3] < 128) {
                    cutout = 1;
                }
            }
            /* A palette where every used entry is transparent is opaque art
             * with the alpha bit cleared; do not cut it all away. */
            {
                int anyOpaque = 0;
                for (i2 = 0; i2 < 256; i2++) {
                    if (used[i2] && palRGBA[i2 * 4 + 3] >= 128) {
                        anyOpaque = 1;
                    }
                }
                cutout = cutout && anyOpaque;
            }
        }
        out = bt_tex_create(w, h, BT_FMT_R8_INDEX, index, 1);
        palTex = bt_tex_create(256, 1, BT_FMT_PALETTE_RGBA8, palRGBA, 1);
        free(index);
        if (out.id == 0 || palTex.id == 0) {
            if (out.id != 0) bt_tex_destroy(out);
            if (palTex.id != 0) bt_tex_destroy(palTex);
            free(rgba);
            out = (BtTex){ 0 };
            reason = BT_TEXREASON_GPU;
            goto done;
        }
    } else {
        size_t need = td_size_bytes(fmt, w, h);
        uint8_t *srcBytes = (uint8_t *)malloc(need > 0 ? need : 1);

        if (!srcBytes) {
            free(rgba);
            reason = BT_TEXREASON_CACHE;
            goto done;
        }
        if (read_texels(src, off, k, fmt, w, h, srcBytes, need) != 0) {
            free(srcBytes);
            free(rgba);
            reason = BT_TEXREASON_READ;
            goto done;
        }
        if (td_decode(fmt, w, h, srcBytes, need, NULL, 0, rgba) != 0) {
            free(srcBytes);
            free(rgba);
            reason = BT_TEXREASON_DECODE;
            goto done;
        }
        free(srcBytes);
        cutout = material_texture_is_cutout_mask(rgba, w, h);
        out = bt_tex_create(w, h, BT_FMT_RGBA8, rgba, 1);
    }
made:
    free(rgba);
    rgba = NULL;
    if (out.id == 0) {
        if (palTex.id != 0) bt_tex_destroy(palTex);
        out = (BtTex){ 0 };
        reason = BT_TEXREASON_GPU;
        goto done;
    }

cache:  /* both the pack-hit and the decoded path record their texture here */
    cache->tex[cache->texCount].addr = off;
    cache->tex[cache->texCount].fmt = (int)fmt;
    cache->tex[cache->texCount].siz = k->siz;
    cache->tex[cache->texCount].w = w;
    cache->tex[cache->texCount].h = h;
    cache->tex[cache->texCount].tlutAddr = tlutOff;
    cache->tex[cache->texCount].tlutCount = k->tlutCount;
    cache->tex[cache->texCount].tlutMode = k->tlutMode;
    cache->tex[cache->texCount].cutoutMask = cutout;
    cache->tex[cache->texCount].palette = k->palette;
    cache->tex[cache->texCount].srcHash = srcHash;
    cache->tex[cache->texCount].rowBytes = k->rowBytes;
    cache->tex[cache->texCount].ciRgba = k->ciRgba;
    cache->tex[cache->texCount].levels = 0;
    cache->tex[cache->texCount].tex = out;
    cache->tex[cache->texCount].pal = palTex;
    cache->texCount++;
    *palOut = palTex;
    *cutoutOut = cutout;

done:
    if (reasonOut) *reasonOut = reason;
    return out;
}

BtTex material_get_texture(BtTexCache *cache, const BtMatSource *src,
                           const BtMatKey *k, BtTex *palOut, int *cutoutOut)
{
    return material_get_texture_reason(cache, src, k, palOut, cutoutOut, NULL);
}

/* DEC-70 accounting: decode a key's texture to CPU RGBA and report how many of
 * its texels are below the alpha reference (the cut-out test threshold). Used by
 * the viewer's opt-in triangle accounting to say how much of a surface the
 * cut-out class would discard. Returns 0 and fills the below/total outputs on success;
 * -1 when there is no usable texture. */
int material_texture_alpha_stats(const BtMatSource *s, const BtMatKey *k, int ref,
                                 int *below, int *total)
{
    TdFormat fmt;
    int ok, w, h, i;
    uint32_t off, tlutOff = 0;
    size_t texelBytes, tlutBytes = 0;
    uint8_t *rgba = NULL, *srcBytes = NULL, *tlut = NULL;

    *below = 0;
    *total = 0;
    if (!k->texOn || k->texAddr == 0) {
        return -1;
    }
    off = mat_offset(s, k->texAddr);
    if (off == 0) {
        return -1;
    }
    fmt = key_format(k, &ok);
    if (!ok) {
        return -1;
    }
    w = material_texel_dim(k->uls, k->lrs);
    h = material_texel_dim(k->ult, k->lrt);
    if (w < 1 || h < 1 || (size_t)w * (size_t)h > 1024u * 1024u) {
        return -1;
    }
    if (fmt == TD_CI4 || fmt == TD_CI8) {
        int n = (fmt == TD_CI4) ? 16 : 256;
        int tlutLen;
        uint8_t palRGBA[256 * 4];
        uint8_t *index = NULL;
        size_t idxLen;
        if (k->tlutAddr == 0) {
            return -1;
        }
        tlutOff = mat_offset(s, k->tlutAddr);
        if (tlutOff == 0) {
            return -1;
        }
        tlutLen = (k->tlutCount > 0 ? k->tlutCount : n) * 2;
        if ((uint64_t)tlutOff + (uint64_t)tlutLen > s->dataSize) {
            tlutLen = (int)(s->dataSize - tlutOff);
        }
        if (tlutLen <= 0) {
            return -1;
        }
        tlut = (uint8_t *)malloc((size_t)tlutLen);
        idxLen = td_size_bytes(fmt, w, h);
        index = (uint8_t *)malloc((size_t)w * (size_t)h);
        srcBytes = (uint8_t *)malloc(idxLen > 0 ? idxLen : 1);
        if (!tlut || !index || !srcBytes ||
            read_at(s, tlutOff, tlut, (size_t)tlutLen) != 0 ||
            read_texels(s, off, k, fmt, w, h, srcBytes, idxLen) != 0 ||
            td_decode_index(fmt, w, h, srcBytes, idxLen, index) != 0) {
            free(tlut); free(index); free(srcBytes);
            return -1;
        }
        memset(palRGBA, 0, sizeof(palRGBA));
        td_palette_rgba8(tlut, n < tlutLen / 2 ? n : tlutLen / 2,
                         k->tlutMode == 3, palRGBA);
        free(tlut);
        free(srcBytes);
        /* Count the actual texels whose palette entry alpha is below the
         * reference: the share of the surface the cut-out test would discard. */
        for (i = 0; i < w * h; i++) {
            if (palRGBA[(int)index[i] * 4 + 3] < ref) {
                (*below)++;
            }
        }
        *total = w * h;
        free(index);
        return 0;
    }
    texelBytes = td_size_bytes(fmt, w, h);
    rgba = (uint8_t *)malloc((size_t)w * (size_t)h * 4u);
    srcBytes = (uint8_t *)malloc(texelBytes > 0 ? texelBytes : 1);
    if (!rgba || !srcBytes ||
        read_texels(s, off, k, fmt, w, h, srcBytes, texelBytes) != 0 ||
        td_decode(fmt, w, h, srcBytes, texelBytes, NULL, 0, rgba) != 0) {
        free(rgba);
        free(srcBytes);
        return -1;
    }
    free(srcBytes);
    for (i = 0; i < w * h; i++) {
        if (rgba[i * 4 + 3] < ref) {
            (*below)++;
        }
    }
    *total = w * h;
    free(rgba);
    return 0;
}

static BtWrap map_wrap(int cm)
{
    if (cm == 1) return BT_WRAP_MIRROR;
    if (cm == 2) return BT_WRAP_CLAMP;
    return BT_WRAP_REPEAT;
}

/* DEC-124: GLideN64's per-axis texel mapping, on one axis, in TEXELS. This is
 * the same arithmetic as the shader's clampWrapMirror, written in texels so
 * the ctest can check it directly. The reference build runs the Accurate
 * builder (Config.cpp:52 keeps enableInaccurateTextureCoordinates = 0), so
 * this is glsl_CombinerProgramBuilderAccurate.cpp:1119-1134 with the enables
 * from glsl_CombinerProgramUniformFactoryAccurate.cpp:296-302:
 *
 *   local = coord - lo                            // tile-relative texels
 *   if (clamp || mask == 0) local = clamp(local, 0, hi - lo)   // = width - 1
 *   if (mask > 0) {
 *       if (mirror && mod(local, 2*size) >= size) local = mod(-local - 1, size)
 *       local = mod(local, size)
 *   }
 *   return lo + local
 *
 * The clamp is on when the tile has no mask at all (aTexClampEn = masks == 0
 * ? 1 : clamps) and the wrap and mirror need a mask (aTexWrapEn = masks != 0,
 * aTexMirrorEn = masks != 0 ? mirrors : 0). The coordinate is relative to the
 * tile origin (GLideN64 subtracts uTexOffset = fuls, factory:214-227), so a
 * masked tile whose origin is not a multiple of the mask size wraps at its
 * own origin, not at the image origin. */
float material_wrap_texel(float coord, float lo, float hi, int clamp,
                          int mirror, int mask)
{
    float local = coord - lo;
    float span = hi - lo;

    if (span < 0.0f) {
        span = 0.0f;
    }
    if (clamp || mask <= 0) {
        local = (local < 0.0f) ? 0.0f : (local > span) ? span : local;
    }
    if (mask > 0) {
        float size = (float)(1 << (mask > 15 ? 15 : mask));

        if (mirror && (local - 2.0f * size * floorf(local / (2.0f * size))) >= size) {
            local = -local - 1.0f;
        }
        local = local - size * floorf(local / size);
    }
    return lo + local;
}

/* DEC-124: the per-axis wrap state of a tile, from its cms/cmt, mask and 10.2
 * window. GLideN64 reads the cm bits as G_TX_CLAMP (2) and G_TX_MIRROR (1),
 * and applies mask/mirror after the clamp
 * (glsl_CombinerProgramBuilderFast.cpp:1153-1181, ShaderClampWrapMirror). */
void material_tile_wrap(const BtMatKey *k, float window[4], uint8_t clamp[2],
                        uint8_t mirror[2], uint8_t mask[2])
{
    int uls = 0, ult = 0, lrs = 0, lrt = 0, cms = 0, cmt = 0;

    if (k) {
        uls = k->uls; ult = k->ult; lrs = k->lrs; lrt = k->lrt;
        cms = k->cms; cmt = k->cmt;
    }
    window[0] = (float)uls / 4.0f;
    window[1] = (float)ult / 4.0f;
    window[2] = (float)lrs / 4.0f;
    window[3] = (float)lrt / 4.0f;
    clamp[0] = (uint8_t)((cms & 2) ? 1 : 0);
    clamp[1] = (uint8_t)((cmt & 2) ? 1 : 0);
    mirror[0] = (uint8_t)((cms & 1) ? 1 : 0);
    mirror[1] = (uint8_t)((cmt & 1) ? 1 : 0);
    mask[0] = (uint8_t)(k ? (k->maskS & 15) : 0);
    mask[1] = (uint8_t)(k ? (k->maskT & 15) : 0);
}

/* Render-mode class from othermode_L. The render mode is the 29 bits above
 * G_MDSFT_RENDERMODE (3), so AA_EN/Z_CMP/... read directly; the blender words
 * are bits 16-31. The N64 decides here whether a texel is cut out, blended or
 * written opaque, and that is what the faults on 1517/1547/1549 need.
 *   ZMODE_XLU or FORCE_BL with a real blender -> translucent (alpha blend,
 *     depth test, no depth write, drawn last);
 *   ZMODE_DEC -> decal (depth test, no depth write);
 *   CVG_X_ALPHA + ALPHA_CVG_SEL -> cut-out (alpha test at 0.125, as GLideN64);
 *   otherwise opaque.
 * The blend-colour alpha is the alpha-compare threshold when G_AC_THRESHOLD
 * is set (othermode_L bits 0-1). */
int material_render_class(const BtMatKey *k, int *alphaRef, int *blender)
{
    uint32_t L = k->omL;
    int ac = (int)(L & 3);
    int cyc = (int)((k->omH >> 20) & 3);     /* G_MDSFT_CYCLETYPE */
    /* The blender is four 2-bit fields per cycle: P=31:30, A=29:26,
     * M=25:22, B=21:18; cycle 2 sits four bits lower. A real alpha blend is
     * (CLR_IN, A_IN, CLR_MEM, 1MA) = (0, 0, 1, 0). With G_CYC_2CYCLE the
     * second word is the one that runs, so test that one. */
    int blend1 = ((L >> 30) & 3) == 0 && ((L >> 26) & 3) == 0 &&
                 ((L >> 22) & 3) == 1 && ((L >> 18) & 3) == 0;
    int blend2 = ((L >> 28) & 3) == 0 && ((L >> 24) & 3) == 0 &&
                 ((L >> 20) & 3) == 1 && ((L >> 16) & 3) == 0;
    int alphaBlend = (cyc == 1) ? blend2 : blend1;

    *alphaRef = 0;
    *blender = (int)((L >> 16) & 0xFFFF);
    if (ac == 1) {
        /* threshold: the reference is the blend colour's alpha */
        *alphaRef = k->blend[3];
    }
    if ((L & OM_ZMODE_MASK) == OM_ZMODE_XLU ||
        ((L & OM_FORCE_BL) && alphaBlend)) {
        return RM_XLU;
    }
    if ((L & OM_ZMODE_MASK) == OM_ZMODE_DEC) {
        return RM_DECAL;
    }
    if ((L & OM_ALPHA_CVG_SEL) && (L & OM_CVG_X_ALPHA)) {
        /* CVG_X_ALPHA + ALPHA_CVG_SEL: the texel alpha drives coverage, so a
         * texel below 0.125 is cut out. ALPHA_CVG_SEL alone only blends the
         * coverage into the framebuffer's coverage (GLideN64's cvgXAlpha test),
         * it does not discard. */
        return RM_CUTOUT;
    }
    return RM_OPAQUE;
}

/* DEC-123: the COPY and FILL cycle types do not use the G_SETCOMBINE words at
 * all. GLideN64's CombinerInfo::update (Combiner.cpp:279-286) replaces the mux
 * for both, every draw:
 *
 *   G_CYC_COPY (2) -> (0,0,0,TEXEL0) x2   "texture passthrough"
 *   G_CYC_FILL (3) -> (0,0,0,SHADE)  x2   "flat shade colour"
 *
 * without it a FILL-mode rectangle keeps its previous combiner and a COPY-mode
 * one blends, so file-select frames and menus come out tinted or untextured.
 * The words below are the G_SETCOMBINE packing of those two muxes (word layout
 * is the one buildFsParams reads, gfx_sokol.c:453-468), minus the cycle-2 stage
 * bt cannot express: its alpha multiplier has no "1" source (alphaFieldM,
 * gfx_sokol.c:391), so cycle 2 is written to pass cycle 1's colour through and
 * to output the same flat source for alpha.
 *
 *   COPY 0x00000006/0x073C83F9  colour (C-C)*C+TEXEL0 then (C-0)*1+0,
 *                               alpha (0-0)*m+TEXEL0_A then TEXEL0_A
 *   FILL 0x00000006/0x079E09FC  colour (C-C)*C+SHADE  then (C-0)*1+0,
 *                               alpha (0-0)*m+SHADE_A then SHADE_A
 *
 * Both land as BT_CC_CUSTOM, so the backend already evaluates them: no shader
 * regeneration. */
BtCombiner material_combiner(const BtMatKey *k)
{
    static const struct { uint32_t w0, w1; BtCombiner cc; } table[] = {
        { 0xFC129804u, 0x3F15FFFFu, BT_CC_TEX_PRIM_ENV },
        { 0xFC62FE04u, 0x3F15F9FFu, BT_CC_SHADE_PRIM_ENV },
        { 0xFC269804u, 0x1F14FFFFu, BT_CC_MIP_LERP },
        { 0xFC129604u, 0x3F15FFFFu, BT_CC_TEX_PRIM_ENV_PRIM_A },
        { 0xFC1299FFu, 0x3F15FE3Fu, BT_CC_TEX_PRIM_ENV_ALT },
        { 0xFC219804u, 0x1F14FFFFu, BT_CC_TEX1_PRIM_LERP },
        { 0xFC62FE04u, 0x3F15F7FFu, BT_CC_SHADE_PRIM_ENV_PRIM_A },
        { 0xFC269604u, 0x1F14FFFFu, BT_CC_MIP_LERP_PRIM_A },
    };
    size_t i;
    unsigned cycle = (unsigned)((k->omH >> 20) & 3u);

    /* The override is keyed on the cycle type alone, like CombinerInfo::update:
     * it runs for every draw, triangles included. */
    if (cycle == 2u || cycle == 3u) {
        return BT_CC_CUSTOM;
    }
    for (i = 0; i < sizeof(table) / sizeof(table[0]); i++) {
        if (k->combine[0] == table[i].w0 && k->combine[1] == table[i].w1) {
            return table[i].cc;
        }
    }
    return BT_CC_CUSTOM;
}

/* DEC-123: the combine words material_combiner's override above implies for the
 * COPY and FILL cycle types (see the comment there). 0 for any other cycle
 * type, so the caller keeps the G_SETCOMBINE words. Exposed for the ctests. */
int material_rect_combine(unsigned cycleType, uint32_t words[2])
{
    if (cycleType == 2u) {
        words[0] = 0x00000006u;
        words[1] = 0x073C83F9u;
        return 1;
    }
    if (cycleType == 3u) {
        words[0] = 0x00000006u;
        words[1] = 0x079E09FCu;
        return 1;
    }
    words[0] = 0;
    words[1] = 0;
    return 0;
}

/* The intro's lightning flash is a full-screen TEXRECT whose combiner outputs
 * 0 and whose blender (othermodeL 0xF5504340, FORCE_BL) is
 * FOG_RGB * FOG_A + MEM * (1 - FOG_A): the fog colour laid over the frame at
 * the fog colour's alpha. GLideN64 draws it with src ONE and dst
 * ONE_MINUS_CONSTANT_ALPHA (fog alpha) and the shader's blender writes
 * FOG_RGB * FOG_A (_ordinaryBlending, GraphicsDrawer.cpp:430-510, muxA 1 =
 * fog alpha). bt has no blender stage, so it drew the combiner's black,
 * opaque, over the whole sky. The same result is an alpha blend of the
 * constant (FOG_RGB, FOG_A). This returns 1 for that blender in the cycle
 * that runs (1-cycle reads the cycle-1 fields, 2-cycle the cycle-2 fields):
 * P = G_BL_CLR_FOG (3), A = G_BL_A_FOG (1), M = G_BL_CLR_MEM (1),
 * B = G_BL_1MA (0), with FORCE_BL and a cycle type below COPY. It then fills
 * words[] with the combine words (0-0)*0+PRIM / PRIM_A for both cycles and
 * *omL with the render mode rewritten to the standard blend
 * (CLR_IN * A_IN + CLR_MEM * (1-A), 0x0050), which material_render_class
 * reads as translucent. The caller draws with PRIM = the fog colour. */
int material_rect_fog_blend(uint32_t omH, uint32_t omL, uint32_t words[2],
                            uint32_t *omLOut)
{
    unsigned cyc = (unsigned)((omH >> 20) & 3u);
    unsigned p, a, m, b;

    if (cyc > 1u || !(omL & OM_FORCE_BL)) {
        return 0;
    }
    if (cyc == 1u) {
        p = (omL >> 28) & 3u; a = (omL >> 24) & 3u;
        m = (omL >> 20) & 3u; b = (omL >> 16) & 3u;
    } else {
        p = (omL >> 30) & 3u; a = (omL >> 26) & 3u;
        m = (omL >> 22) & 3u; b = (omL >> 18) & 3u;
    }
    if (p != 3u || a != 1u || m != 1u || b != 0u) {
        return 0;
    }
    if (words) {
        words[0] = 0xFCFFFFFFu;
        words[1] = 0xFFFDF6FBu;
    }
    if (omLOut) {
        *omLOut = (omL & 0x0000FFFFu) | 0x00500000u;
    }
    return 1;
}

/* The render class after the cut-out demotion: ALPHA_CVG_SEL only cuts where
 * the texture has holes. A fully opaque texture is left opaque, and a fully
 * transparent one is opaque art with the 5551 alpha bit cleared. */
int material_class_for(const BtMatKey *k, int cutoutMask, int *alphaRef, int *blender)
{
    int cls = material_render_class(k, alphaRef, blender);

    if (cls == RM_CUTOUT && !cutoutMask) {
        cls = RM_OPAQUE;
    }
    return cls;
}

/* DEC-126: does this draw run the depth test, as GLideN64's
 * isDepthCompareEnabled (gDP.cpp:41-45) decides it?
 *
 *   cycleType <= G_CYC_2CYCLE   othermodeH bits 20-21 != 3 (FILL) and != 2
 *                               (COPY): G_CYC_1CYCLE(0)/G_CYC_2CYCLE(1) only
 *   depthCompare                othermodeL Z_CMP
 *   G_ZBUFFER || depthSource    geometryMode bit 0 set, or othermodeL bit 2
 *                               (G_MDSFT_ZSRCSEL) = G_ZS_PRIM
 *
 * cycle type 3 (FILL) has its own path (frame_rdp fill), and COPY (2) is a
 * 1:1 blit that never depth-tests either; GLideN64's <= G_CYC_2CYCLE covers
 * both. Exposed through material.h so the ctest can check the gate directly. */
int material_z_compare(const BtMatKey *k)
{
    unsigned cycle;

    if (!k) {
        return 0;
    }
    cycle = (k->omH >> 20) & 3u;
    if (cycle > 1u) {
        return 0;
    }
    if (!(k->omL & OM_Z_CMP)) {
        return 0;
    }
    return (k->geomode & G_ZBUFFER) || (k->omL & OM_ZSRCSEL) ? 1 : 0;
}

/* DEC-129: the depth compare function, as GLideN64's _updateDepthCompare
 * (GraphicsDrawer.cpp:118-138) picks it:
 *
 *   ZMODE_INTER, ZMODE_DEC        GL_LEQUAL
 *   ZMODE_OPA, ZMODE_XLU          GL_LESS ("Infront"), except GL_LEQUAL
 *                                 ("Max") when the depth source is G_ZS_PRIM
 *                                 and the prim depth is exactly 1.0
 *
 * 1 = LESS. Only meaningful when material_z_compare() holds. */
int material_z_less(const BtMatKey *k)
{
    unsigned zmode;

    if (!k) {
        return 0;
    }
    zmode = k->omL & OM_ZMODE_MASK;
    if (zmode == 0x00000400u || zmode == OM_ZMODE_DEC) {
        return 0;
    }
    if ((k->omL & OM_ZSRCSEL) && k->primDepth == 1.0f) {
        return 0;
    }
    return 1;
}

void material_build(BtMaterialDesc *d, const BtMatKey *k, BtTex tex, BtTex pal,
                    int cutoutMask)
{
    int ref, bl, cls;

    memset(d, 0, sizeof(*d));
    /* The viewer keeps BT_CC_CUSTOM so its output is byte-identical to T7; the
     * frame path names the 8 model combiners (frame_material.c). */
    d->combiner = BT_CC_CUSTOM;
    d->combineWords[0] = k->combine[0];
    d->combineWords[1] = k->combine[1];

    cls = material_class_for(k, cutoutMask, &ref, &bl);
    switch (cls) {
    case RM_XLU:
        d->blend = BT_BLEND_ALPHA;
        /* DEC-125: G_AC_THRESHOLD still discards below the blend-colour alpha
         * on a blended draw (glsl_CombinerProgramUniformFactoryCommon.cpp:
         * 446-448 sets the alpha test for every non-FILL/COPY cycle, whatever
         * the blend). The intro's lattice (othermodeL 0x0C184271, blend
         * colour alpha 0x80) drops its clear texels this way on side A. */
        d->alphaRef = ref;
        break;
    case RM_DECAL:
        d->blend = BT_BLEND_DECAL;
        break;
    case RM_CUTOUT:
        /* CVG_X_ALPHA + ALPHA_CVG_SEL: the texel alpha drives coverage, so a
         * texel below 0.125 is cut out. G_AC_THRESHOLD (ac == 1) uses the blend
         * colour's alpha; with G_AC_NONE GLideN64 discards below 0.125. */
        d->blend = BT_BLEND_ALPHATEST;
        d->alphaRef = ref ? ref : 0x20;
        break;
    default:
        d->blend = BT_BLEND_OPAQUE;
        if (ref) {
            /* G_AC_THRESHOLD on an otherwise opaque surface: the alpha test
             * still discards below the blend-colour alpha. */
            d->alphaRef = ref;
        }
        break;
    }
    /* DEC-126: GLideN64 runs the depth test only when isDepthCompareEnabled()
     * (gDP.cpp:41-45) holds: cycleType <= G_CYC_2CYCLE, depthCompare
     * (othermodeL Z_CMP), and G_ZBUFFER set or the depth source is G_ZS_PRIM.
     * GraphicsDrawer.cpp:118-151 disables DEPTH_TEST entirely otherwise, so a
     * draw with Z_CMP but G_ZBUFFER clear both tests and writes in pure draw
     * order. Checking Z_CMP alone made every model group depth-arbitrate in bt
     * while side A kept the display list's order (1702 group 0's white faces
     * held pixels side A painted over). Z_UPD only matters when the test runs,
     * so both flags carry the gate. */
    d->zTest = material_z_compare(k);
    d->zWrite = d->zTest && (k->omL & OM_Z_UPD) ? 1 : 0;
    /* DEC-125: a translucent draw writes depth when its render mode has Z_UPD:
     * GLideN64 sets the depth mask from depthUpdate alone
     * (GraphicsDrawer.cpp:106-109), whatever the blend. The N64 logo fade
     * (othermodeL 0x0C1841F8: Z_CMP|Z_UPD, IN*A + MEM*(1-A)) relies on it:
     * the nearer faces of the fading N hide the farther ones drawn after
     * them. With the write dropped every back face blended through. */
    if (cls == RM_DECAL) {
        d->zWrite = 0;      /* decal never writes depth */
    }
    /* DEC-125 limit: a translucent draw with an alpha compare keeps the old
     * rule (no depth write). GLideN64 alpha-tests these draws on the cycle-1
     * alpha, and for the intro's lattice (combiner FC269804/1F14FFFF) that is
     * TEXEL1 alpha, the next mip tile, which bt does not bind. Writing depth
     * from TEXEL0 alpha instead hid the bushes side A shows through the
     * lattice (cap_1500 Bcrop 15.99 -> 16.03).
     * DEC-132: the cycle-1 alpha of FC269804/1F14FFFF is TEXEL0 * SHADE, not
     * TEXEL1; under G_TL_LOD GLideN64's TEXEL0 is the LOD-selected tile, which
     * bt now models. With that in place, dropping this rule is still mixed
     * (cap_1500 Bcrop G/B +0.04, play cap_11600 R/G +0.37/+0.46; ward
     * cap_44068 R -0.60, play cap_12200 R -0.29; medians unchanged), so it
     * stays. */
    if (cls == RM_XLU && (k->omL & 3u) != 0u) {
        d->zWrite = 0;
    }
    if (k->geomode & G_CULL_BACK) {
        d->cull = 2;
    } else if (k->geomode & G_CULL_FRONT) {
        d->cull = 1;
    } else {
        d->cull = 0;
    }
    d->fog = 0;
    d->tex0 = tex;
    d->palette = pal;
    d->wrapS = map_wrap(k->cms);
    d->wrapT = map_wrap(k->cmt);
    /* DEC-124: the RDP filter field is otherModeH bits 12-13
     * (G_MDSFT_TEXTFILT, GBI.h:286); G_TF_POINT (0) samples the nearest
     * texel, G_TF_BILERP (2) the four around the sample. GLideN64 binds
     * FILTER_NEAREST for G_TF_POINT (Textures.cpp:1888-1889). bt records the
     * flag; the backend still samples linearly, because a NEAREST sampler
     * measured worse on every set (see BtMaterialDesc.pointFilter). */
    d->pointFilter = (uint8_t)(((k->omH >> 12) & 3u) == 0u ? 1 : 0);
    d->zDecal = (uint8_t)((k->omL & OM_ZMODE_MASK) == OM_ZMODE_DEC ? 1 : 0);
    d->zLess = (uint8_t)material_z_less(k);
    /* DEC-124: per-axis window, clamp, mirror and mask, applied in the shader
     * in raw texel units (GLideN64 glsl_CombinerProgramBuilderFast.cpp:1290-1310). */
    material_tile_wrap(k, d->texWindow, d->uvClamp, d->uvMirror, d->uvMask);
    /* T7 fix: G_TEXTURE scale is a 0.16 fixed-point multiplier on the S10.5
     * texture coordinates. It was decoded into GbiState (src/gbi_decode.c:109)
     * but never applied, so every UV was too large by 1/scale (2x here, since
     * every model in the ROM sets 0x8000 = 0.5) and textures repeated twice as
     * often as intended. */
    d->uvScale[0] = k->texScaleS ? (float)k->texScaleS / 65536.0f : 1.0f;
    d->uvScale[1] = k->texScaleT ? (float)k->texScaleT / 65536.0f : 1.0f;
    d->lodFrac = 0.0f;
    /* DEC-107: name the N64 tile size so the backend normalises mesh uv by it
     * even when tex0 is a larger pack replacement. When there is no texture
     * the field stays 0 and the backend derives the size as before. */
    if (tex.id != 0) {
        d->texSizeN64[0] = material_texel_dim(k->uls, k->lrs);
        d->texSizeN64[1] = material_texel_dim(k->ult, k->lrt);
    }
}
