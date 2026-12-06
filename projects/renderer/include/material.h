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
 *   BT_MAT_ADDR_SEG2: the viewer. addr is a segment-2 address; the offset is
 *     segBase + (addr & 0xFFFFFF), as the model asset stores it.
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

/* Pick the tile a draw actually samples: a tile the game never configured has
 * no size and no image address, so fall back to tile 0's descriptor.  Returns
 * 0 when even tile 0 is unset. */
int material_resolve_tile(const GbiState *st, int *tileOut, int *fallback);

/* Tile bounds are 10.2 fixed point texel coordinates: (hi - lo) >> 2 + 1. */
int material_texel_dim(int lo, int hi);

/* Does the decoded texture use alpha as a cut-out mask? */
int material_texture_is_cutout_mask(const uint8_t *rgba, int w, int h);

/* Decode (or find cached) the texture for a key.  Returns the BtTex (id 0 when
 * there is none) and sets *palOut and *cutoutOut. */
BtTex material_get_texture(BtTexCache *cache, const BtMatSource *src,
                           const BtMatKey *k, BtTex *palOut, int *cutoutOut);

/* A5: a cheap content hash of the source bytes a texture will read (first and
 * last 64 bytes, the length, and the palette head for CI). Returns 0 on a bad
 * read. The frame cache keys on it so a changed texture at a fixed address is
 * not reused. */
uint32_t material_source_hash(const BtMatSource *s, uint32_t off, size_t n,
                              uint32_t tlutOff, size_t tlutBytes);

/* A5: resolve a key's texture address to an image offset; 0 when the key is
 * untextured or the address is outside the image. */
uint32_t material_texture_offset(const BtMatSource *s, const BtMatKey *k);

/* A5: material_source_hash for a key (resolves the address, format, size and
 * palette). 0 when the texture is unusable or outside the image. */
uint32_t material_texture_hash(const BtMatSource *s, const BtMatKey *k);

/* A5: the BtCombiner for a G_SETCOMBINE word pair (RENDERER-PLAN.md 4.1).
 * Anything not one of the 8 named pairs is BT_CC_CUSTOM. */
BtCombiner material_combiner(const BtMatKey *k);

/* A5: the render-mode class for a state, using the texture's cut-out mask
 * (a cut-out class with a texture that has no holes is demoted to opaque).
 * *alphaRef and *blender are filled in. */
int material_class_for(const BtMatKey *k, int cutoutMask, int *alphaRef, int *blender);

/* Render-mode class from othermode_L; *alphaRef and *blender are filled in. */
int material_render_class(const BtMatKey *k, int *alphaRef, int *blender);

/* Fill a BtMaterialDesc from a key and its decoded textures. */
void material_build(BtMaterialDesc *d, const BtMatKey *k, BtTex tex, BtTex pal,
                    int cutoutMask);

#endif /* BTREND_MATERIAL_H */
