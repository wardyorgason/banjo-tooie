#include "common.h"
#include "core2/1ECE0B0.h"
#include "core2/1E77A20.h"

typedef struct {
    /* 0x0 */ u32 unk0[4];
} RadarItem;

typedef struct {
    /* 0x00 */ u8 unk0[8];
    /* 0x08 */ u8 unk8;
    /* 0x09 */ u8 unk9;
    /* 0x0A */ s16 unkA;
    /* 0x0C */ s16 unkC;
    /* 0x0E */ s16 unkE;
    /* 0x10 */ RadarItem unk10[6];
    /* 0x70 */ RadarItem unk70[6];
    /* 0xD0 */ u8 unkD0[0x20];
} RadarEntry;

extern RadarEntry B_80800E50_scradar[];
extern void func_800B9990(GraphicsBuffers*);
extern void func_80800000_scradar(GraphicsBuffers*, RadarEntry*, void*);

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/sc/radar/func_80800000_scradar.s")

void func_8080074C_scradar(void* arg0, u8 arg1, u8 arg2, u8 arg3)
{
    ((u8*)arg0)[0] = arg1;
    ((u8*)arg0)[1] = arg2;
    ((u8*)arg0)[2] = arg3;
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/sc/radar/func_80800768_scradar.s")
#else
// NONMATCHING: bnel vs beq for the transform==6 test and the order of the li constants
s32 func_80800768_scradar(s32 arg0)
{
    s32 t;

    t = character_getTransform(arg0);
    if (t == 6) {
        return 4;
    }
    if (t == 12) {
        return 3;
    }
    if (func_8009E674(character_getPlayerState(arg0), 0x20)) {
        return 2;
    }
    return 1;
}
#endif

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/sc/radar/func_808007D4_scradar.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/sc/radar/scradar_entrypoint_0.s")

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/sc/radar/scradar_entrypoint_1.s")
#else
// NONMATCHING: register allocation/frame size and inner index strength-reduction only
void scradar_entrypoint_1(GraphicsBuffers* arg0)
{
    s32 count;
    s32 i;
    s32 j;
    RadarEntry* cur;
    GraphicsBuffers* buf;
    Gfx* g;

    count = func_800A946C();
    for (i = 0; i < count; i++) {
        cur = &B_80800E50_scradar[i];
        if (cur->unkC != 0) {
            func_800E253C(1.25f);
            func_800E257C(cur->unk8);
            func_800E2434(1);
            buf = graphics_getGraphicsBuffer();
            draw_2D_Image(buf, asset_load(cur->unkA), 0, (s32*)cur);
        }
    }

    func_800B9990(arg0);

    for (i = 0; i < count; i++) {
        cur = &B_80800E50_scradar[i];
        if (cur->unkC != 0) {
            for (j = 0; j < cur->unkC; j++) {
                func_80800000_scradar(arg0, cur, &cur->unk10[j]);
            }
            for (j = 0; j < cur->unkE; j++) {
                func_80800000_scradar(arg0, cur, &cur->unk70[j]);
            }
        }
    }

    g = arg0->gfx++;
    g->words.w0 = 0xE7000000;
    g->words.w1 = 0;
    g = arg0->gfx++;
    g->words.w0 = 0xE3000A01;
    g->words.w1 = 0x100000;
}
#endif
