/* gbi_decode: F3DEX2 display-list subset decoder. C99. */
#ifndef BTREND_GBI_DECODE_H
#define BTREND_GBI_DECODE_H

#include <stdint.h>
#include <stddef.h>

/* RAM image: big-endian bytes, the address space the display list sees.
 *
 * wordSwapped = 0: the image is big-endian throughout, byte a at ram[a-base].
 * wordSwapped = 1: recomp layout, each 32-bit word is stored little-endian, so
 * byte a lives at ram[(a-base) ^ 3].  gbi_read* hide the difference and always
 * return the big-endian value the N64 would see. */
typedef struct {
    const uint8_t *ram; uint32_t ramBase; uint32_t ramSize;  /* KSEG0 base, e.g. 0x80000000 */
    uint32_t segment[16];                                    /* physical/virtual base per segment */
    int wordSwapped;                                         /* 1 = recomp layout */
} GbiMemory;

/* RAM accessors: the big-endian value at an N64 address.  Out-of-range
 * addresses read as 0; use gbi_read_bytes to detect that. */
uint8_t  gbi_read8(const GbiMemory *mem, uint32_t addr);
uint16_t gbi_read16(const GbiMemory *mem, uint32_t addr);
uint32_t gbi_read32(const GbiMemory *mem, uint32_t addr);
/* Copy n bytes (big-endian order) from an address.  Returns 0, or -1 when the
 * whole range is outside the image; nothing is written then. */
int      gbi_read_bytes(const GbiMemory *mem, uint32_t addr, void *out, size_t n);

typedef struct {               /* one vertex, after the vertex cache */
    int16_t pos[3];            /* object space, as loaded */
    int16_t st[2];             /* S10.5 texture coords, as loaded */
    uint8_t rgba[4];           /* colour, or normal xyz + alpha when lighting is on */
    uint16_t mtx;              /* index into the decoder's matrix table at load time (DEC-85: gbi_matrix_mvp gives the combined MV*P in force then) */
    uint32_t src;              /* added by T7: RAM offset of the 16 source bytes */
    /* DEC-70 triangle accounting: what the cache held when the triangle that
     * used this vertex was decoded. */
    uint8_t opcode;            /* G_TRI1 0x05 / G_TRI2 0x06 / G_TRI4 0x07 */
    uint8_t loaded;            /* 1 if the slot held a vertex loaded since reset */
    uint8_t v0off;             /* 1 if the slot was loaded by a G_VTX with v0 != 0 */
    uint8_t pad2;
} GbiVtx;

typedef struct {               /* material state at the time of a draw */
    uint32_t combine[2];       /* G_SETCOMBINE words */
    uint32_t othermodeH, othermodeL, geometryMode;
    uint8_t prim[4], env[4], fog[4], blend[4], fill[4];
    uint8_t primLodFrac;
    struct { uint8_t fmt, siz, line, cms, cmt, maskS, maskT, shiftS, shiftT, palette;
             uint16_t tmem, uls, ult, lrs, lrt; } tile[8];
    uint32_t texImageAddr[8];  /* RDRAM address each tile's data was loaded from (0 if unknown) */
    uint32_t tlutAddr; uint16_t tlutCount;
    /* A5: the same addresses resolved through the segment table in force when
     * the load ran (segments 1-15 map to segment[s] + low 24 bits, exactly as
     * G_DL, G_VTX and G_MTX resolve their targets). The raw fields stay as they
     * were, because the model viewer's segment-2 mode uses them. */
    uint32_t texImagePhys[8];
    uint32_t tlutPhys;
    /* DEC-87: what the last G_SETTIMG said (width in texels) and, per tile,
     * which load wrote its tmem (0 none, 1 G_LOADBLOCK, 2 G_LOADTILE). The
     * material trace prints them; the TEXRECT path reads imageWidth/imageSize
     * to derive a LOADTILE source address (GLideN64 gDPLoadTile:552). */
    uint16_t imageWidth;
    uint8_t imageSize;         /* DEC-116: G_SETTIMG G_IM_SIZ_* of the image */
    uint8_t loadKind[8];
    uint8_t texOn, texTile, texLevels; uint16_t texScaleS, texScaleT;
    /* F3DEX2 MOVEWORD state captured for consumers that need these RSP values. */
    uint32_t clipRatio[4], numLights;
    uint16_t perspNorm;
    int16_t fogMul, fogOff;   /* F3DEX2 MOVEWORD G_MW_FOG, signed 8.8 */
    uint32_t lightMoveCount;  /* MOVEMEM light records accepted */
    struct { float color[3], color2[3], dir[3]; uint8_t valid; } lights[12];
    /* DEC-96: the two LookAt records (F3DEX2 MoveMem G_MV_LIGHT with
     * G_MVO_LOOKATX = 0 and G_MVO_LOOKATY = 24; GLideN64
     * uCodes/F3DEX2.cpp:35-43 dispatches n = offset/24 with n < 2 to
     * gSPLookAt), stored normalized as gSPLookAt does (gSP.cpp:446).
     * lookat[0] is the S axis, lookat[1] the T axis of the look-at frame;
     * lookatEnable follows gSP.cpp:444. Defaults match GLideN64's
     * RSP_SetDefaultState (RSP.cpp:214-215: xyz[0] = (0,1,0),
     * xyz[1] = (1,0,0), enabled). */
    float lookat[2][3];
    uint8_t lookatEnable;
    /* DEC-125: G_SETPRIMDEPTH (0xEE) state, RDP half (survives gbi_reset_task
     * like the other gDP registers). GLideN64's gDPSetPrimDepth stores
     * _FIXED2FLOAT(z,15) = (w1>>16) * 3.0517578125e-05 (gDP.cpp:114, RDP.cpp:
     * 169-173); the default is 0.0 (gDPInfo zero-init). It is the fragment depth
     * when othermodeL bit 2 (G_MDSFT_ZSRCSEL) selects G_ZS_PRIM. */
    float primDepth;
    /* DEC-132: which RDRAM image each TMEM range holds. texImageAddr[] keeps
     * one address per LOAD tile, so two loads through tile 7 (the game loads
     * a glyph and its colour gradient that way) leave only the last one, and
     * a tile+1 the combiner reads as TEXEL1 cannot find its data. Each
     * G_LOADBLOCK / G_LOADTILE records the words it writes here (a newer load
     * drops every older record it overlaps; G_LOADTLUT drops them too), the
     * way GLideN64 reads tile+1 straight out of TMEM (gSP.textureTile[1] =
     * &gDP.tiles[(tile + 1) & 7], gSP.cpp:1807-1808, gDP.cpp:900).
     * gbi_tmem_source() resolves a tile through it. */
    struct {
        uint32_t addr, phys;       /* SETTIMG address (raw / segment-resolved) */
        uint16_t tmem, words;      /* TMEM range written, in 64-bit words */
        uint16_t uls, ult;         /* the load's origin (10.2 texels) */
        uint16_t imageWidth;       /* SETTIMG width in texels */
        uint8_t imageSize;         /* SETTIMG G_IM_SIZ_* */
        uint8_t kind;              /* 1 G_LOADBLOCK, 2 G_LOADTILE, 0 unused */
        uint8_t line;              /* the load tile's line (words per row) */
    } tmemLoad[8];
} GbiState;

/* DEC-132: where tile t's texels come from, by TMEM address (see
 * GbiState.tmemLoad). Returns 1 and fills *phys (the RDRAM address of the
 * tile's first texel, segment-resolved), *raw (the same before segment
 * resolution) and *rowBytes (RDRAM bytes from one texel row to the next; 0 =
 * packed rows of the tile's width) when a recorded load covers the tile's
 * tmem; 0 when none does. A G_LOADBLOCK writes TMEM linearly, so a tile at
 * tmem T inside it starts (T - load tmem) * 8 bytes after the load's image
 * address and its rows are line * 8 bytes apart (the game's mip template packs
 * levels 1..4 into the 2-word rows of one 32x32 CI4 block). A G_LOADTILE
 * copies one image row (SETTIMG width) per TMEM row (GLideN64 gDPLoadTile,
 * gDP.cpp:552-583). */
int gbi_tmem_source(const GbiState *st, int t, uint32_t *phys, uint32_t *raw,
                    int *rowBytes);

/* DEC-96: N64 texture-coordinate generation (G_TEXTURE_GEN), following
 * GLideN64 gSPProcessVertex (src/gSP.cpp:888-916): the normal dotted with
 * the (modelview-inverse-transformed) LookAt axes, then
 *   G_TEXTURE_GEN_LINEAR: st = acosf(-d) * 325.94931f   (gSP.cpp:910)
 *   otherwise:             st = (d + 1) * 512            (gSP.cpp:913)
 * The result is converted to the raw S11.5 units a vertex's st field holds
 * (x32; gSP.cpp's values are in texels, and bt's shader normalises raw/32 by
 * the texture size, so raw = 32 * texels matches before the texture scale).
 * modelview may be NULL (identity). Implemented in src/gbi_decode.c; the
 * callers (frame_geom.c and the viewer) gate on G_TEXTURE_GEN | G_LIGHTING,
 * because GLideN64 nests texgen inside its lighting block (gSP.cpp:872, 888)
 * and the normal only exists with lighting on. */
void gbi_texgen_st(const GbiState *st, const float *modelview,
                   const GbiVtx *v, int16_t out[2]);

typedef struct {
    void *user;
    void (*tri)(void *user, const GbiVtx v[3], const GbiState *st);
    void (*texrect)(void *user, int ulx, int uly, int lrx, int lry, int tile,
                    int s, int t, int dsdx, int dtdy, int flip, const GbiState *st); /* 10.2 coords */
    void (*fillrect)(void *user, int ulx, int uly, int lrx, int lry, const GbiState *st);
    void (*setcimg)(void *user, uint32_t addr, int fmt, int siz, int width);
    void (*setzimg)(void *user, uint32_t addr);
    void (*scissor)(void *user, int ulx, int uly, int lrx, int lry);
    void (*viewport)(void *user, const int16_t vscale[4], const int16_t vtrans[4]);
    void (*unknown)(void *user, uint32_t w0, uint32_t w1);  /* opcode not handled */
    void (*command)(void *user, uint8_t opcode, uint32_t w0, uint32_t w1,
                    const GbiState *st); /* optional post-decode trace */
} GbiCallbacks;

typedef struct GbiDecoder GbiDecoder;
GbiDecoder *gbi_create(void);
void        gbi_destroy(GbiDecoder *d);
void        gbi_reset(GbiDecoder *d);            /* matrices, vertex cache, state */
/* DEC-116: reset the RSP half of the state for a new graphics task, keeping the
 * RDP's (gDP) half, as GLideN64's RSP_ProcessDList does. See the definition. */
void        gbi_reset_task(GbiDecoder *d);
/* Run one display list. Returns 0, or a negative error (bad address, stack overflow, step limit). */
int         gbi_run(GbiDecoder *d, const GbiMemory *mem, uint32_t dlAddr, const GbiCallbacks *cb);
/* Phase C: skip the next G_DL (0xDE) command once, then clear the flag. */
void gbi_skip_next_dl(GbiDecoder *d);
/* Phase C (C3b): the matrix table index a G_VTX executed now would give its
 * vertices (the same expression G_VTX stores in GbiVtx.mtx), so a mesh drawn at
 * a marker uses exactly the matrix a vertex loaded at that point would. */
int  gbi_current_matrix_index(const GbiDecoder *d);
/* The last gbi_run result (0 when the last run succeeded) and the number of
 * runs that returned an error, since reset. */
int          gbi_last_error(const GbiDecoder *d);
uint32_t     gbi_error_count(const GbiDecoder *d);
/* Matrix table: every G_MTX load appends the resulting modelview (float 4x4, column-major). */
int          gbi_matrix_count(const GbiDecoder *d);
/* DEC-85: the combined modelview*projection in force after the i-th G_MTX
 * (same indexing as gbi_matrix, N64 element order like the rest of the decoder:
 * M[r][c] = arr[c*4+r]). A vertex's GbiVtx.mtx indexes this: F3DEX2 transforms
 * a vertex with the matrix in force when G_VTX loaded it, not at triangle
 * time. NULL when the index is out of range; the caller then falls back to the
 * live matrix and counts an error. */
const float *gbi_matrix_mvp(const GbiDecoder *d, int index);
/* Modelview snapshot at the matching G_MTX, stored N64 element order. */
const float *gbi_matrix_modelview(const GbiDecoder *d, int index);
/* Number of G_POPMTX underflows since reset; an invalid pop leaves depth unchanged. */
uint32_t     gbi_matrix_underflows(const GbiDecoder *d);
/* Number of G_MTX pushes skipped because the modelview stack was full. */
uint32_t     gbi_matrix_overflows(const GbiDecoder *d);
uint64_t     gbi_vertex_load_count(const GbiDecoder *d);
uint64_t     gbi_opcode_count(const GbiDecoder *d, uint8_t opcode);
/* Commands executed since reset (one per 8-byte command word pair). */
uint64_t     gbi_command_count(const GbiDecoder *d);
const float *gbi_modelview(const GbiDecoder *d);
const float *gbi_matrix(const GbiDecoder *d, int index);
const float *gbi_projection(const GbiDecoder *d);

/* DEC-129: the corner (0-2) a triangle is drawn from: its lowest vertex by
 * object x, then y, then z, then matrix index. The same three vertices in any
 * order start at the same one, so a face drawn twice (the front and back of a
 * two-sided billboard, 1819 and 1946) gets bit-identical depth both times and
 * the second draw fails a strict depth test everywhere. The RSP gets the same
 * effect by sorting each triangle's vertices by y before the RDP edge setup;
 * the RDP's ZMODE_OPA and ZMODE_XLU compares are strict (sz < oz) on a fully
 * covered pixel (angrylion n64video/rdp/zbuffer.c, z_compare). Rotating keeps
 * the winding. */
int gbi_tri_first_corner(const GbiVtx v[3]);

#endif /* BTREND_GBI_DECODE_H */
