#include "common.h"

s32 _gsproplookup_entrypoint_0(Prop *);
s32 _gsproplookup_entrypoint_1(Prop *);
s32 func_800BFC34(s32);
s32 func_800BFC94(s32);
s32 func_800B0CFC(s32);
s32 func_800B2840(void *);
f32 func_800B2354(s32);

typedef struct {
    u32 unk0;
    s16 pos[3];
    u8 unkA;
    u8 unkB;
    u32 unkC;
} PropPos;

void gspropprop_entrypoint_0(PropPos *arg0, s32 *arg1) {
    arg1[0] = arg0->pos[0];
    arg1[1] = arg0->pos[1];
    arg1[2] = arg0->pos[2];
}

f32 func_8080001C_gspropprop(PropPos *arg0) {
    return func_800B0CFC(func_800BFC94(_gsproplookup_entrypoint_1(arg0)));
}

f32 func_80800050_gspropprop(PropPos *arg0) {
    return func_800B2354(func_800B2840((void *)func_800BFC34(_gsproplookup_entrypoint_0(arg0))));
}

typedef struct {
    u8 pad[8];
    u32 unk8;
} PropFlags;

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/gs/propprop/gspropprop_entrypoint_1.s")
#else
// NONMATCHING: same code; temporary registers one lower (t7 not t8) and the 0.01f constants land in .rodata instead of the R_ labels
f32 gspropprop_entrypoint_1(PropPos *arg0) {
    if ((s32)((PropFlags *)arg0)->unk8 << 30 < 0) {
        return func_80800050_gspropprop(arg0) * 0.5f * (f32)(u32)arg0->unkA * 0.01f;
    }
    return func_8080001C_gspropprop(arg0) * 0.5f * (f32)(u32)((arg0->unk0 << 22) >> 24) * 0.01f;
}
#endif

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/gs/propprop/gspropprop_entrypoint_2.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/gs/propprop/gspropprop_entrypoint_3.s")
