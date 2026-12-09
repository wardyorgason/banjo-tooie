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
    /* Phase C (C3b): BT_REC_MESH markers seen (meshMarkers), drawn from the
     * resident mesh (meshDraws), and left to the G_DL because no mesh or no
     * entry for the display-list index was cached (meshMisses). */
    uint32_t meshMarkers, meshDraws, meshMisses;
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
/* Replay a VI/task presentation checkpoint without ending the bt_frame. */
void bt_frame_present_task(void);
void bt_frame_end_frame(void);             /* at VI: finish and present the selected buffer */
void bt_frame_shutdown(void);

/* DEC-117: fine-grained end-frame phase hook (codes from 100, so they cannot
 * collide with the harness's btlog phases 0..9). bt_frame_end_frame, the
 * frame_rdp/frame_geom steps behind it, the bt_gfx flush/replay/present and
 * every sg_* call on that path report before and after each step through the
 * hook, so a stall names the exact call the main thread is inside instead of
 * the whole FRAME_END_FRAME window.
 *
 *   - set once (the harness sets it to btlog_set_phase's thunk; NULL, the
 *     default, does nothing);
 *   - arg is 0 except at BT_PHASE_REPLAY_CMD, where it is
 *     (command index << 8) | command type (DrawCmd.kind: 0 draw, 1 clear,
 *     2 fill, 3 texrect), so the worker prints the stuck command;
 *   - called only on the thread that runs bt_frame_end_frame (the main
 *     thread on the web), never from another one. */
typedef void (*BtPhaseHook)(int code, uint32_t arg);

enum BtPhaseCode {
    BT_PHASE_END_FRAME_BEGIN   = 100,   /* bt_frame_end_frame: entered */
    BT_PHASE_GEOM_END_BEGIN    = 101,
    BT_PHASE_GEOM_END_END      = 102,   /* frame_geom_end returned */
    BT_PHASE_FLUSH_TASK_BEGIN  = 103,
    BT_PHASE_FLUSH_TASK_END    = 104,
    BT_PHASE_RDP_PRESENT_BEGIN = 105,
    BT_PHASE_TARGET_PRESENT    = 106,   /* frame_rdp_present picked a target */
    BT_PHASE_FRAME_FLUSH_BEGIN = 107,
    BT_PHASE_FRAME_FLUSH_END   = 108,   /* bt_frame_flush returned */
    BT_PHASE_FLUSHQ_BEGIN      = 109,
    BT_PHASE_FLUSHQ_WRITE_V    = 110,   /* before the dynamic vertex upload */
    BT_PHASE_FLUSHQ_WRITE_I    = 111,   /* before the dynamic index upload */
    BT_PHASE_FLUSHQ_REPLAY     = 112,   /* before replay() */
    BT_PHASE_FLUSHQ_END        = 113,   /* flush_queued returned */
    BT_PHASE_FRAME_END_END     = 114,   /* bt_frame_end returned */
    BT_PHASE_END_FRAME_END     = 115,   /* bt_frame_end_frame returned */
    BT_PHASE_REPLAY_CMD        = 116,   /* about to replay a command */
    BT_PHASE_SG_BEGIN_PASS     = 117,   /* about to call sg_begin_pass */
    BT_PHASE_SG_BEGIN_PASS_OK  = 118,   /* sg_begin_pass returned */
    BT_PHASE_SG_APPLY          = 119,   /* about to call sg_apply_* */
    BT_PHASE_SG_APPLY_OK       = 120,   /* sg_apply_* returned */
    BT_PHASE_SG_DRAW           = 121,   /* about to call sg_draw */
    BT_PHASE_SG_DRAW_OK        = 122,   /* sg_draw returned */
    BT_PHASE_SG_END_PASS       = 123,   /* about to call sg_end_pass */
    BT_PHASE_SG_END_PASS_OK    = 124,   /* sg_end_pass returned */
    BT_PHASE_SG_COMMIT         = 125,   /* about to call sg_commit */
    BT_PHASE_SG_COMMIT_OK      = 126,   /* sg_commit returned */
    BT_PHASE_SG_UPDATE         = 127,   /* about to call sg_update_* */
    BT_PHASE_SG_UPDATE_OK      = 128,   /* sg_update_* returned */
    BT_PHASE_GL_READ_BEGIN     = 129,   /* about to call a GL readback */
    BT_PHASE_GL_READ_END       = 130    /* GL readback returned */
};

void bt_frame_set_phase_hook(BtPhaseHook h);

/* Emit one phase code through the hook (a no-op while no hook is set). This
 * is what the end-frame steps call; it lives in gfx_sokol.c so every consumer
 * of bt_frame.h gets it without an extra library. */
void bt_phase(int code, uint32_t arg);

/* The code's name, for logs; "BT_PHASE_?" for an unknown code. */
const char *bt_phase_name(int code);

#endif /* BTREND_BT_FRAME_H */
