#include "common.h"

f32 time_getDelta(void);
void func_80016068(s32, f32*);
f32 mlAbsF(f32);
void _glglobalsettings_entrypoint_6(s32, s32);
void _glglobalsettings_entrypoint_5(s32*, s32*);

typedef struct {
    u8 pad0[0x18];
    f32 unk18;
    f32 unk1C;
} ChScreenAdjustLocal;

void func_80800000_chscreenadjust(Actor* arg0)
{
    f32 sp28[2];
    f32 delta;

    delta = time_getDelta();
    func_80016068(0, sp28);
    if (mlAbsF(sp28[0]) > 0.05f) {
        ((ChScreenAdjustLocal*)arg0)->unk18 += sp28[0] * delta * 64.0f;
    }
    if (((ChScreenAdjustLocal*)arg0)->unk18 < -32.0f) {
        ((ChScreenAdjustLocal*)arg0)->unk18 = -32.0f;
    }
    else if (((ChScreenAdjustLocal*)arg0)->unk18 > 32.0f) {
        ((ChScreenAdjustLocal*)arg0)->unk18 = 32.0f;
    }
    if (mlAbsF(sp28[1]) > 0.05f) {
        ((ChScreenAdjustLocal*)arg0)->unk1C += sp28[1] * delta * -64.0f;
    }
    if (((ChScreenAdjustLocal*)arg0)->unk1C < -40.0f) {
        ((ChScreenAdjustLocal*)arg0)->unk1C = -40.0f;
    }
    else if (((ChScreenAdjustLocal*)arg0)->unk1C > 24.0f) {
        ((ChScreenAdjustLocal*)arg0)->unk1C = 24.0f;
    }
    _glglobalsettings_entrypoint_6(((ChScreenAdjustLocal*)arg0)->unk18, ((ChScreenAdjustLocal*)arg0)->unk1C);
}

s32 func_8080016C_chscreenadjust(Actor* arg0, s32 arg1, s32 arg2)
{
    s32 sp1C;
    s32 sp18;

    if (arg1 == 0x95) {
        _glglobalsettings_entrypoint_5(&sp1C, &sp18);
        *(f32*)((u8*)arg0 + 0x18) = sp1C;
        *(f32*)((u8*)arg0 + 0x1C) = sp18;
        return 1;
    }
    return 0;
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/screenadjust/func_808001E0_chscreenadjust.s")
#else
// NONMATCHING: only the frame is 16 bytes too big and the args are spilled 16 bytes higher
void func_800BC474(s32, s32, s32, s32, s32, s32, s32, s32);
void func_808001E0_chscreenadjust(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6, s32 arg7, s32 arg8, s32 arg9)
{
    s32 w;
    s32 h;
    s32 hw;
    s32 hh;

    func_800BC474(arg0, arg1, arg2, arg5, arg6, arg7, arg8, arg9);
    func_800BC474(arg0, arg1, arg2, arg6, arg5, arg7, arg8, arg9);
    w = arg3 - arg5;
    func_800BC474(arg0, w, arg2, arg5, arg6, arg7, arg8, arg9);
    h = arg3 - arg6;
    func_800BC474(arg0, h, arg2, arg6, arg5, arg7, arg8, arg9);
    hw = arg4 - arg6;
    func_800BC474(arg0, arg1, hw, arg5, arg6, arg7, arg8, arg9);
    hh = arg4 - arg5;
    func_800BC474(arg0, arg1, hh, arg6, arg5, arg7, arg8, arg9);
    func_800BC474(arg0, w, hw, arg5, arg6, arg7, arg8, arg9);
    func_800BC474(arg0, h, hh, arg6, arg5, arg7, arg8, arg9);
}
#endif

void func_8080037C_chscreenadjust(Actor* arg0, s32 arg1)
{
    func_808001E0_chscreenadjust(arg1, 0, 0, 0x130, 0xE4, 0x40, 0xA, 0xFF, 0, 0);
    func_808001E0_chscreenadjust(arg1, 0x20, 0x20, 0x110, 0xC4, 0x20, 5, 0xFF, 0, 0);
}

extern ActorData D_80800430_chscreenadjust;
ActorData* chscreenadjust_entrypoint_0()
{
    return &D_80800430_chscreenadjust;
}
