/* gbi_decode: F3DEX2 display-list subset decoder. C99. */
#ifndef BTREND_GBI_DECODE_H
#define BTREND_GBI_DECODE_H

#include <stdint.h>

/* RAM image: big-endian bytes, the address space the display list sees. */
typedef struct {
    const uint8_t *ram; uint32_t ramBase; uint32_t ramSize;  /* KSEG0 base, e.g. 0x80000000 */
    uint32_t segment[16];                                    /* physical/virtual base per segment */
} GbiMemory;

typedef struct {               /* one vertex, after the vertex cache */
    int16_t pos[3];            /* object space, as loaded */
    int16_t st[2];             /* S10.5 texture coords, as loaded */
    uint8_t rgba[4];           /* colour, or normal xyz + alpha when lighting is on */
    uint16_t mtx;              /* index into the decoder's matrix table at load time */
    uint32_t src;              /* added by T7: RAM offset of the 16 source bytes */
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
    uint8_t texOn, texTile, texLevels; uint16_t texScaleS, texScaleT;
} GbiState;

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
} GbiCallbacks;

typedef struct GbiDecoder GbiDecoder;
GbiDecoder *gbi_create(void);
void        gbi_destroy(GbiDecoder *d);
void        gbi_reset(GbiDecoder *d);            /* matrices, vertex cache, state */
/* Run one display list. Returns 0, or a negative error (bad address, stack overflow, step limit). */
int         gbi_run(GbiDecoder *d, const GbiMemory *mem, uint32_t dlAddr, const GbiCallbacks *cb);
/* Matrix table: every G_MTX load appends the resulting modelview (float 4x4, column-major). */
int          gbi_matrix_count(const GbiDecoder *d);
/* Number of G_POPMTX underflows since reset; underflow keeps depth at one. */
uint32_t     gbi_matrix_underflows(const GbiDecoder *d);
uint64_t     gbi_vertex_load_count(const GbiDecoder *d);
uint64_t     gbi_opcode_count(const GbiDecoder *d, uint8_t opcode);
const float *gbi_modelview(const GbiDecoder *d);
const float *gbi_matrix(const GbiDecoder *d, int index);
const float *gbi_projection(const GbiDecoder *d);

#endif /* BTREND_GBI_DECODE_H */
