#include "common.h"

extern ActorData D_80800240_chmineproplight;

void func_800DF830(s32);
void func_800DF7E8(u8);
s32 func_800EB854();
u8 func_800D731C(u16);
void *asset_load(s32);
void func_80101870(Actor *, void *);
void *func_800DE498(void *, f32 *, f32 *, f32, s32, void *);

ActorData* chmineproplight_entrypoint_0()
{
    return &D_80800240_chmineproplight;
}
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/mine/proplight/func_8080000C_chmineproplight.s")

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/mine/proplight/func_80800168_chmineproplight.s")
#else
// NONMATCHING: frame size 0x40 vs 0x38, spill slots and scheduling only
void func_80800168_chmineproplight(Actor *arg0, void *arg1) {
    s32 ret;

    ret = func_800EB854();
    if (ret == 0) {
        return;
    }
    if (ret != 2) {
        return;
    }
    func_800DF830(1);
    func_800DE498(arg1, arg0->position, arg0->rotation, arg0->scale, 0, asset_load(0x695));
    func_800DF7E8(func_800D731C(0x696));
    func_800DF830(1);
    func_800DE498(arg1, arg0->position, arg0->rotation, arg0->scale, 0, asset_load(0x696));

    func_80101870(arg0, arg1);
}
#endif

void func_80800228_chmineproplight(s32 arg0) 
{
}
