#include "common.h"
#include "ca/pod.h"
#include "core2/1E97EF0.h"
#include "core2/1EB3750.h"
#include "id/worldmake.h"
#include "gl/cutDll.h"
#include "core2/1EA1DA0.h"
#include "core2/1ED8C80.h"
#include "core1/1E29B60.h"
#include "core2/1EB5980.h"
#include "su/baddieaudioquick.h"

extern s32 _idworld_entrypoint_3(s32);
extern void func_800EDDDC(s32, f32*, f32*, f32);
extern s32 D_80800688_chminelight[];
extern s32 D_80800660_chminelight;
extern s32 D_80800674_chminelight;
extern void func_800C8800(s32, f32*);
extern void func_800C8E84(s32, u32*);
extern ActorData D_808006AC_chminelight;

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

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/mine/light/func_8080011C_chminelight.s")
#else
// NONMATCHING: register allocation (loop counter in $v1 spilled, $s0/$s2 swapped), mul.s operand order, spill slots
void func_8080011C_chminelight(Actor* arg0)
{
    u8* p;
    f32 f20;
    s32 i;
    u32 col[3];
    f32 vec[4];
    s32 id;

    p = actor_getAdditionalMem(arg0, 0);
    switch (arg0->unk70_10) {
    case 2:
        if (*(f32*)((u8*)arg0 + 0x30) <= 0.975f) {
            if (func_8001210C(3) != 0) {
                *(f32*)((u8*)arg0 + 0x30) += 0.025f;
            }
        } else {
            arg0->unk70_10 = 3;
        }
        break;
    case 4:
        f20 = 0.02f;
        if (f20 <= *(f32*)((u8*)arg0 + 0x30)) {
            if (func_8001210C(3) != 0) {
                *(f32*)((u8*)arg0 + 0x30) -= f20;
            }
        } else {
            arg0->unk70_10 = 1;
        }
        break;
    }
    if (arg0->unk54 != *(f32*)((u8*)arg0 + 0x30)) {
        f20 = *(f32*)((u8*)arg0 + 0x30);
        i = 0;
        if (f20 < 0.9f) {
            if (rand_f() < 0.8f) {
                f20 = f20 * rand_fBounded(0.25f, 0.5f);
                func_800C8800(D_80800688_chminelight[arg0->unk6C_0], (f32*)&arg0->actorData[0]);
                if (arg0->unk70_10 == 2) {
                    if (rand_f() < 0.3f) {
                        _subaddieaudioquick_entrypoint_2(arg0, arg0->position, &D_80800660_chminelight);
                    }
                } else {
                    if (rand_f() < 0.15f) {
                        _subaddieaudioquick_entrypoint_2(arg0, arg0->position, &D_80800674_chminelight);
                    }
                }
            }
        }
        do {
            col[0] = (s32)((f32)(u32)p[arg0->unk6C_0 * 3] * f20);
            col[1] = (s32)((f32)(u32)p[arg0->unk6C_0 * 3 + 1] * f20);
            col[2] = (s32)((f32)(u32)p[arg0->unk6C_0 * 3 + 2] * f20);
            func_800C8E84(D_80800688_chminelight[arg0->unk6C_0], col);
            if (arg0->unk6C_0 >= 8) {
                arg0->unk6C_0 = 0;
                arg0->unk54 = *(f32*)((u8*)arg0 + 0x30);
            } else {
                arg0->unk6C_0 = arg0->unk6C_0 + 1;
            }
            i++;
        } while (i != 2);
    }
    id = _idworld_entrypoint_3(0x1AA);
    if (id != 0) {
        vec[0] = *(f32*)((u8*)arg0 + 0x30);
        vec[1] = *(f32*)((u8*)arg0 + 0x30);
        vec[2] = *(f32*)((u8*)arg0 + 0x30);
        vec[3] = *(f32*)((u8*)arg0 + 0x30);
        func_800EDDDC(id, vec, vec, 0.0f);
    }
}
#endif

void func_808004CC_chminelight(s32 arg0) 
{
}
#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/mine/light/func_808004D4_chminelight.s")
#else
// NONMATCHING: stack frame 8 bytes smaller (vec slot), scheduling of loop setup
void func_808004D4_chminelight(Actor* arg0)
{
    u8* p;
    s32* q;
    s32 vec[3];

    p = actor_getAdditionalMem(arg0, 0);
    q = D_80800688_chminelight;
    do {
        func_800C8900(*q, vec);
        q++;
        p += 3;
        p[-3] = vec[0];
        p[-2] = vec[1];
        p[-1] = vec[2];
    } while (q != (s32*)&D_808006AC_chminelight);
    if (flag_getValue(0x9E0) != 0) {
        if (arg0->unk70_10 != 3) {
            arg0->unk70_10 = 2;
            arg0->unk54 = -1.0f;
            if (_glcutDll_entrypoint_19(0x15) == 0) {
                *(f32*)((u8*)arg0 + 0x30) = 1.0f;
            } else {
                *(f32*)((u8*)arg0 + 0x30) = 0.0f;
            }
        }
    } else {
        if (arg0->unk70_10 != 1) {
            arg0->unk70_10 = 4;
            arg0->unk54 = -1.0f;
            if (_glcutDll_entrypoint_19(0x15) == 0) {
                *(f32*)((u8*)arg0 + 0x30) = 0.0f;
            } else {
                *(f32*)((u8*)arg0 + 0x30) = 1.0f;
            }
        }
    }
    func_8080011C_chminelight(arg0);
}
#endif

ActorData* chminelight_entrypoint_0()
{
    return &D_808006AC_chminelight;
}
