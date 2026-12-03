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

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/gs/propprop/gspropprop_entrypoint_1.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/gs/propprop/gspropprop_entrypoint_2.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/gs/propprop/gspropprop_entrypoint_3.s")
