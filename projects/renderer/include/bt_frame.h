/* bt_frame: the frame path between gbi_decode and bt_gfx (task A2). C99.
 *
 * The port calls only bt_frame. One graphics task per bt_frame_draw_task,
 * after bt_init. The interface is the one in RENDERER-PHASEA.md, "Interfaces
 * (task A2)". */
#ifndef BTREND_BT_FRAME_H
#define BTREND_BT_FRAME_H

#include <stdint.h>

typedef struct {
    const uint8_t *rdram;  /* byte 0 = 0x80000000 */
    uint32_t rdramSize;
    int wordSwapped;       /* 1 = recomp layout: each 32-bit word is little-endian */
    int width, height;     /* N64 frame size, for example 320x240 */
    int scale;             /* DEC-100: internal resolution scale 1..3; <= 0 = 1.
                            * width/height stay N64-sized: targets, viewport,
                            * scissor, FILLRECT and TEXRECT are drawn s times
                            * larger, and readbacks are downsampled by s (box
                            * filter) back to N64 pixels before they reach RDRAM. */
} BtFrameDesc;

typedef struct {
    uint32_t tasks, commands, tris, texrects, fillrects;
    /* DEC-112: fills drawn from a BT_REC_FILL marker (the host replacement of
     * func_800BC474/func_800BC5B0). With phase B fills on, these replace the
     * GBI FILLRECTs counted in fillrects. */
    uint32_t hostFills;
    uint32_t targetBinds, unknownOps, errors;
    uint32_t lastColorImage; /* last SETCIMG address in this task */
    /* DEC-85: per-vertex load-time matrices. mixedMtxTris = a triangle whose
     * three vertices carry different matrix indices (vertex 0's matrix is
     * drawn); badMtxTris = vertex 0's index is out of range (the live matrix
     * is drawn). */
    uint32_t mixedMtxTris, badMtxTris;
    uint32_t fbReads;
    uint32_t litTris, fogTris, movememLights;
    uint32_t numLights;
    int16_t fogMul, fogOff;
    uint8_t fogColor[4];
    /* DEC-92: draws whose material create was rejected (bt_material_create
     * returned 0), so the backend drew them with its default material. */
    uint32_t matFallbacks;
} BtFrameStats;

int  bt_frame_init(const BtFrameDesc *d);  /* after bt_init */
int  bt_frame_draw_task(uint32_t dlAddr, BtFrameStats *stats);  /* one graphics task */
/* DEC-95: the raw VI_ORIGIN the VI will show. The frame presents the
 * screen target whose [addr, addr + width*height*2) range contains it
 * (GLideN64 findBuffer, FrameBuffer.cpp:700-707), else RDRAM at that address. */
void bt_frame_set_vi_origin(uint32_t addr);
void bt_frame_end_frame(void);             /* at VI: finish and present the selected buffer */
void bt_frame_shutdown(void);

#endif /* BTREND_BT_FRAME_H */
