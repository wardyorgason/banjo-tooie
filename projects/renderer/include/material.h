/*
 * material: the renderer's material model, shared by the model viewer (T7)
 * and bt_frame (A2). C99.
 *
 * The viewer used to keep all of this in tools/bt_view.c. The same code now
 * lives here so the frame path can use it. Behaviour is unchanged.
 *
 * A draw's material is described by BtMatKey: the GbiState fields that a
 * group keeps (everything group_equal compares). The texture cache maps those
 * keys to BtTex handles, decoded through texdec and read from a GbiMemory, so
 * a word-swapped image works as well as a big-endian one.
 */
#ifndef BTREND_MATERIAL_H
#define BTREND_MATERIAL_H

#include <stdint.h>

#include "bt_gfx.h"
#include "gbi_decode.h"

#define BT_MAT_MAX_TEXTURES 256   /* bt_gfx keeps at most 512 alive (CI uses 2) */

/* Render-mode classes, in draw order: opaque, cut-out, decal, translucent. */
enum { RM_OPAQUE, RM_CUTOUT, RM_DECAL, RM_XLU, RM_CLASSES };

/* How BtMatSource resolves a texture address (A5).
 *   BT_MAT_ADDR_SEG2: the viewer. addr is a texture segment address (2, or 13
 *     to 15, which the game also points at the model's texture base); the
 *     offset is segBase + (addr & 0xFFFFFF), as the model asset stores it.
 *   BT_MAT_ADDR_ABSOLUTE: a frame. addr is the RDRAM address the decoder
 *     resolved (0x80xxxxxx KSEG0 or a bare 0x00xxxxxx physical address); the
 *     offset is addr - ramBase when addr >= ramBase, else addr.
 * The value 0 is BT_MAT_ADDR_SEG2, so a zeroed BtMatSource behaves as before. */
enum { BT_MAT_ADDR_SEG2 = 0, BT_MAT_ADDR_ABSOLUTE = 1 };

/* The material state of one draw, as the viewer's Group kept it (minus the
 * triangle count, which is a mesh concern). */
typedef struct {
    uint32_t combine[2], omH, omL, geomode;
    int texOn, tile, fmt, siz;
    int palette;               /* tile palette bank (CI4) */
    uint32_t texAddr, tlutAddr;
    int tlutCount;
    int tlutMode;              /* G_TT_* from othermode_H bits 14-15 (0 none, 2 RGBA16, 3 IA16) */
    int uls, ult, lrs, lrt;
    int texScaleS, texScaleT;  /* G_TEXTURE scale, 0.16 fixed point (65536 = 1.0) */
    int fallbackTile;          /* 1 when the selected tile was unset and tile 0 was used */
    uint8_t prim[4], env[4], blend[4];
    int cms, cmt;
    int maskS, maskT;          /* A5: RDP tile mask; part of the frame cache key */
    /* DEC-125: G_SETPRIMDEPTH's z (GLideN64 gDP.primDepth.z). The constant
     * fragment depth when othermodeL bit 2 selects G_ZS_PRIM, and the
     * LEQUAL/LESS special case when it is exactly 1.0. Part of the key because
     * material_build reads it; every key-fill path memsets the key first, and
     * the viewers' files store no primDepth, so 0.0 (the gDPInfo default) is
     * right for both. */
    float primDepth;
    /* DEC-128: RDRAM bytes from one texel row to the next. 0 means the rows
     * are packed back to back (w texels each), which is how every model
     * texture and every G_LOADBLOCK image is stored. A G_LOADTILE copies each
     * row from the SETTIMG image, whose row is wider than the tile when the
     * tile is a window of it (GLideN64 gDPLoadTile: address +=
     * gDP.textureImage.bpl per row, gDP.cpp:552-583); the frame path sets
     * this to that bpl. */
    int rowBytes;
    /* DEC-132: 1 decodes a CI texture to RGBA8 on the CPU (palette applied)
     * instead of an R8 index texture plus a palette texture. The TEXEL1 unit
     * uses it, so tex1 needs no palette binding of its own. */
    int ciRgba;
    /* DEC-132: the TEXEL1 tile, (render tile + 1) & 7 as GLideN64 picks it
     * (gSP.cpp:1807-1808, gDP.cpp:899-900). tex1On is 0 when the combiner
     * reads no TEXEL1 or no TMEM load covers the tile (tex1 then falls back
     * to tex0, as before). Part of the frame cache key; every key-fill path
     * memsets the key, so the viewers leave all of it 0. */
    int tex1On;
    uint32_t tex1Addr;
    int tex1Fmt, tex1Siz, tex1Palette, tex1RowBytes;
    int tex1Uls, tex1Ult, tex1Lrs, tex1Lrt;
    int tex1Cms, tex1Cmt, tex1MaskS, tex1MaskT, tex1ShiftS, tex1ShiftT;
    /* DEC-132: LOD. tex1Lod is 1 when the combiner reads LOD_FRACTION in a
     * cycle it runs (GLideN64 then builds mipmap(),
     * glsl_CombinerProgramBuilderAccurate.cpp:738-790); tex1MaxTile is
     * gSP.texture.level (uMaxTile) and tex1TileLod is 1 for G_TL_LOD with
     * G_TD_CLAMP, which selects TEXEL0/TEXEL1 by LOD. tex1Levels is how many
     * tiles tex1 chains (tile+1, tile+2, ...; GLideN64's mip atlas,
     * Textures.cpp:1607-1740), as GL mip levels; tex1LvAddr/tex1LvRow hold
     * levels 1.. (level 0 is tex1Addr/tex1RowBytes). */
    int tex1Lod, tex1MaxTile, tex1TileLod, tex1Levels;
    uint32_t tex1LvAddr[7];
    int tex1LvRow[7];
} BtMatKey;

/* A material group: its key plus how many triangles it holds. */
typedef struct {
    BtMatKey key;
    int triCount;
} BtMatGroup;

/* One decoded texture, cached by its source address and format. */
typedef struct {
    uint32_t addr;
    int fmt, siz, w, h;
    uint32_t tlutAddr;
    int tlutCount;
    int tlutMode;              /* G_TT_* the palette was decoded as */
    int cutoutMask;            /* 1 = the texture has both transparent and opaque texels */
    int palette;               /* tile palette bank */
    uint32_t srcHash;          /* A5: hash of the source texel bytes when decoded */
    int rowBytes;              /* DEC-128: the key's row stride (0 = packed) */
    int ciRgba;                /* DEC-132: CI decoded to RGBA8 (no palette texture) */
    int levels;                /* DEC-132: mip levels (tex1 chain); 0/1 = one */
    BtTex tex;
    BtTex pal;
} BtTexEntry;

typedef struct {
    BtTexEntry tex[BT_MAT_MAX_TEXTURES];
    int texCount;
    int droppedTextures;
} BtTexCache;

/* Where the material code reads texture data from.  addr is a segment-2
 * address: segBase + (addr & 0xFFFFFF) is the byte offset in the image.  Data
 * past dataSize is refused, as the viewer refused asset offsets past its
 * asset size. */
typedef struct {
    const GbiMemory *mem;      /* RAM image (wordSwapped honoured) */
    uint32_t segBase;          /* segment 2 base */
    uint32_t dataSize;         /* valid data bytes in the image */
    int addrMode;              /* BT_MAT_ADDR_SEG2 (viewer) or BT_MAT_ADDR_ABSOLUTE */
} BtMatSource;

/* Pick the tile a draw actually samples. The game's mip template (see the
 * viewer's run_mip_template, adb2459) configures the render tiles 2..6 but not
 * their image addresses: those are recorded on the load tile
 * (G_LOADBLOCK/G_LOADTILE), which writes tmem at its own tmem address. So when
 * the render tile has no image address, use the load tile that shares its tmem
 * address for the image address (its fmt and siz must agree with the render
 * tile's, DEC-87: a load of another format decodes the bytes wrongly), and
 * keep the render tile for the sampled window. A tile with no such source
 * falls back to tile 0 (the RDP keeps tile 0 as the render tile), and the
 * caller counts it. Returns 0 when even that is unset. *srcOut is the tile the
 * image address comes from (the render tile itself when it has an address, or
 * the fallback). */
int material_resolve_tile(const GbiState *st, int *tileOut, int *srcOut, int *fallback);

/* Tile bounds are 10.2 fixed point texel coordinates: (hi - lo) >> 2 + 1. */
int material_texel_dim(int lo, int hi);

/* DEC-130: the TdFormat (texdec.h) a key's texels decode as: its G_IM_FMT /
 * G_IM_SIZ, except 8-bit CI with the TLUT off (tlutMode 0), which the RDP reads
 * as I8. Sets *ok to 0 for a format bt cannot decode. */
int material_key_format(const BtMatKey *k, int *ok);

/* Does the decoded texture use alpha as a cut-out mask? */
int material_texture_is_cutout_mask(const uint8_t *rgba, int w, int h);

/* Why material_get_texture produced no texture (DEC-87). One per early return,
 * in the order the function tests them. */
enum {
    BT_TEXREASON_OK = 0,     /* a texture was decoded */
    BT_TEXREASON_OFF,        /* G_TEXTURE off, or no image address on the tile */
    BT_TEXREASON_ADDR,       /* texture address outside the image, or not segment 2 */
    BT_TEXREASON_FORMAT,     /* fmt/siz is not a pair texdec can decode */
    BT_TEXREASON_DIM,        /* tile bounds give no texels */
    BT_TEXREASON_CI_TLUT,    /* CI texture with no palette (G_TLUTLOAD not run) */
    BT_TEXREASON_TLUT_ADDR,  /* palette address outside the image */
    BT_TEXREASON_READ,       /* the texel or palette bytes are outside the image */
    BT_TEXREASON_DECODE,     /* texdec rejected the texels or the palette */
    BT_TEXREASON_CACHE,      /* texture cache full */
    BT_TEXREASON_GPU,        /* bt_tex_create failed */
    BT_TEXREASON_COUNT
};
const char *material_reason_name(int reason);

/* Decode (or find cached) the texture for a key.  Returns the BtTex (id 0 when
 * there is none) and sets *palOut and *cutoutOut. */
BtTex material_get_texture(BtTexCache *cache, const BtMatSource *src,
                           const BtMatKey *k, BtTex *palOut, int *cutoutOut);

/* DEC-87: the same, also reporting the reason the texture is missing in
 * *reasonOut (BT_TEXREASON_*). material_get_texture is this with a NULL. */
BtTex material_get_texture_reason(BtTexCache *cache, const BtMatSource *src,
                                  const BtMatKey *k, BtTex *palOut,
                                  int *cutoutOut, int *reasonOut);

/* DEC-87: resolve a key's palette address to an image offset (0 when the key
 * has no palette or it is outside the image). The trace prints it. */
uint32_t material_palette_offset(const BtMatSource *s, const BtMatKey *k);

/* DEC-87: does the combiner read a texel (TEXEL0/TEXEL1 in any colour or
 * alpha field)? A group with this set expects a texture even when G_TEXTURE
 * is off, which is the class the viewer census counts. */
int material_combiner_uses_texel(const uint32_t combine[2]);

/* DEC-132: does the combiner read TEXEL1 (colour or alpha, in a cycle the
 * cycle type runs)? cycleType is othermode_H bits 20-21: 1-cycle runs the
 * second cycle's fields only (GLideN64 Combiner.cpp:214-216), 2-cycle runs
 * both, COPY/FILL none. */
int material_combiner_uses_texel1(const uint32_t combine[2], unsigned cycleType);

/* DEC-132: does the combiner read LOD_FRACTION (colour C 13, alpha C 0) in a
 * cycle the cycle type runs? */
int material_combiner_uses_lod(const uint32_t combine[2], unsigned cycleType);

/* DEC-132: the TEXEL1 key for a draw whose render tile is `tile`: tile
 * (tile + 1) & 7, resolved through the decoder's TMEM load map
 * (gbi_tmem_source). Fills the tex1* fields of *k and returns 1, or clears
 * them and returns 0 when the combiner reads no TEXEL1 or nothing loaded the
 * tile. */
int material_tex1_key(const GbiState *st, int tile, BtMatKey *k);

/* DEC-132: the key that decodes k's TEXEL1 texture with
 * material_get_texture (k's tex1* fields moved into the tex0 slots, CI
 * decoded to RGBA8). */
void material_tex1_decode_key(const BtMatKey *k, BtMatKey *out);

/* DEC-132: GLideN64's per-tile shift scale (calcShiftScale,
 * glsl_CombinerProgramUniformFactoryAccurate.cpp): shift 1..10 halves the
 * coordinate per step, 11..15 doubles it by 2^(16 - shift), 0 is 1. */
float material_shift_scale(int shift);

/* DEC-132: put the TEXEL1 texture tex1 and k's tile-1 mapping into *d
 * (tex1Scale/Offset/Size, clamp/mirror/mask and the sampler wrap), after
 * material_build filled *d from k. size0 is the tile-0 window, which is what
 * the backend divides v_uv by (texSizeN64), so v_uv * size0 is the texel S/T
 * both tiles start from (GLideN64 texCoord). */
void material_tex1_desc(BtMaterialDesc *d, const BtMatKey *k, BtTex tex1);

/* DEC-132: decode k's TEXEL1 texture: one RGBA8 level (material_get_texture
 * on material_tex1_decode_key), or, when k->tex1Levels > 1, an RGBA8 mip
 * chain of tex1Levels levels, cached like any other texture. */
BtTex material_get_tex1(BtTexCache *cache, const BtMatSource *src,
                        const BtMatKey *k);

/* DEC-132: the content hash of k's TEXEL1 bytes (every chained level); 0
 * when a level is unusable. */
uint32_t material_tex1_hash(const BtMatSource *src, const BtMatKey *k);

/* Hash every source texel and palette byte consumed by a texture. Returns 0 on
 * a bad read. The frame cache keys on it so changed pixels at a fixed address
 * cannot reuse stale decoded texture data. */
uint32_t material_source_hash(const BtMatSource *s, uint32_t off, size_t n,
                              uint32_t tlutOff, size_t tlutBytes);

/* A5: resolve a key's texture address to an image offset; 0 when the key is
 * untextured or the address is outside the image. */
uint32_t material_texture_offset(const BtMatSource *s, const BtMatKey *k);

/* A5: material_source_hash for a key (resolves the address, format, size and
 * palette). 0 when the texture is unusable or outside the image. */
uint32_t material_texture_hash(const BtMatSource *s, const BtMatKey *k);

/* A5: the BtCombiner for a G_SETCOMBINE word pair (RENDERER-PLAN.md 4.1).
 * Anything not one of the 8 named pairs is BT_CC_CUSTOM. DEC-123: the COPY
 * and FILL cycle types do not use the word pair at all (GLideN64
 * Combiner.cpp:279-286) and always come back BT_CC_CUSTOM. */
BtCombiner material_combiner(const BtMatKey *k);

/* DEC-123: the combine words a COPY (2) or FILL (3) cycle type actually draws
 * with, which material_combiner then reports as BT_CC_CUSTOM. Returns 1 and
 * fills words[] for those two cycle types, 0 (words[] cleared) for any other. */
int material_rect_combine(unsigned cycleType, uint32_t words[2]);

/* A TEXRECT whose blender lays the fog colour over the frame at the fog alpha
 * (FOG_RGB * FOG_A + MEM * (1 - FOG_A), the intro's lightning flash). Returns 1
 * and fills the combine words and render mode that draw it as an alpha blend
 * of PRIM; the caller passes the fog colour as PRIM. 0 otherwise. */
int material_rect_fog_blend(uint32_t omH, uint32_t omL, uint32_t words[2],
                            uint32_t *omLOut);

/* A5: the render-mode class for a state, using the texture's cut-out mask
 * (a cut-out class with a texture that has no holes is demoted to opaque).
 * *alphaRef and *blender are filled in. */
int material_class_for(const BtMatKey *k, int cutoutMask, int *alphaRef, int *blender);

/* Render-mode class from othermode_L; *alphaRef and *blender are filled in. */
int material_render_class(const BtMatKey *k, int *alphaRef, int *blender);

/* DEC-126: does this draw run the depth test, exactly as GLideN64's
 * isDepthCompareEnabled (gDP.cpp:41-45) decides it: cycle type 1-2 cycles,
 * Z_CMP set, and G_ZBUFFER or a G_ZS_PRIM depth source. material_build
 * derives zTest/zWrite from this. */
int material_z_compare(const BtMatKey *k);

/* DEC-129: 1 when the depth test is GL_LESS (ZMODE_OPA/XLU), 0 for GL_LEQUAL
 * (ZMODE_INTER/DEC, or G_ZS_PRIM at prim depth 1.0), as GLideN64's
 * _updateDepthCompare (GraphicsDrawer.cpp:118-138). */
int material_z_less(const BtMatKey *k);

/* Fill a BtMaterialDesc from a key and its decoded textures. */
void material_build(BtMaterialDesc *d, const BtMatKey *k, BtTex tex, BtTex pal,
                    int cutoutMask);

/* DEC-70 accounting: decode a key's texture and report how many of its texels
 * have alpha below `ref` (the cut-out threshold), out of *total. Used by the
 * viewer's opt-in triangle accounting. Returns 0 on success, -1 if unusable. */
int material_texture_alpha_stats(const BtMatSource *s, const BtMatKey *k, int ref,
                                 int *below, int *total);

/* DEC-124: per-axis tile wrap, as GLideN64's clampWrapMirror does it
 * (glsl_CombinerProgramBuilderFast.cpp:1290-1310). bt used to bind one sampler
 * from wrapS to both axes, so a cms=0/cmt=2 tile (S wrap, T clamp) wrapped T
 * where GLideN64 clamps it - the "row smeared across the surface" fault.
 *
 * material_tile_wrap fills the tile window in TEXELS ({uls/4, ult/4, lrs/4,
 * lrt/4}) and, per axis, the clamp/mirror flags (from the cm bits G_TX_CLAMP
 * = 2 and G_TX_MIRROR = 1) and the mask. */
void material_tile_wrap(const BtMatKey *k, float window[4], uint8_t clamp[2],
                        uint8_t mirror[2], uint8_t mask[2]);
/* material_wrap_texel maps one texel coordinate through the window: clamp on a
 * clamp axis, else wrap by 1 << mask (the window size when mask is 0), then
 * mirror. This is the CPU twin of the shader's math; the ctest checks it. */
float material_wrap_texel(float coord, float lo, float hi, int clamp,
                          int mirror, int mask);

#endif /* BTREND_MATERIAL_H */
