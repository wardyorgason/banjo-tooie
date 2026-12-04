#include "common.h"
#include "ca/pod.h"
#include "core2/1E97EF0.h"
#include "core2/1EB3750.h"
#include "id/worldmake.h"
#include "gl/cutDll.h"

extern s32 _idworld_entrypoint_3(s32);
extern void func_800EDDDC(s32, f32*, f32*, f32);

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/mine/light/func_80800000_chminelight.s")
#else
// NONMATCHING: branch-likely vs plain branch and epilogue scheduling
s32 func_80800000_chminelight(Actor* arg0, s32 arg1, s32 arg2)
{
    s32 sp34;
    f32 sp24[4];
    s32 id;

    if (arg1 == 0x95) {
        sp34 = _idworld_entrypoint_3(0x1AA);
        if (sp34 != 0) {
            sp24[0] = *(f32*)((u8*)arg0 + 0x30);
            sp24[1] = *(f32*)((u8*)arg0 + 0x30);
            sp24[2] = *(f32*)((u8*)arg0 + 0x30);
            sp24[3] = *(f32*)((u8*)arg0 + 0x30);
            id = func_800BEA88(0);
            if (id != 0) {
                _idworldmake_entrypoint_1(id, 0x69, 0x1AA, 1);
            }
            id = func_800BEA88(1);
            if (id != 0) {
                _idworldmake_entrypoint_1(id, 0x69, 0x1AA, 1);
            }
            func_800EDDDC(sp34, sp24, sp24, 0.0f);
        }
        if (_glcutDll_entrypoint_19(0x15) != 0) {
            if (flag_getValue(0x9E0) != 0) {
                _capod_entrypoint_13(arg0->unk0, 0, 0, 0x6910);
            } else {
                _capod_entrypoint_13(arg0->unk0, 0, 2, 0x6910);
            }
            arg0->unk64_20 = 1;
        }
        return 1;
    }
    return 0;
}
#endif

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/mine/light/func_8080011C_chminelight.s")

void func_808004CC_chminelight(s32 arg0) 
{
}
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/mine/light/func_808004D4_chminelight.s")

extern ActorData D_808006AC_chminelight;
ActorData* chminelight_entrypoint_0()
{
    return &D_808006AC_chminelight;
}
