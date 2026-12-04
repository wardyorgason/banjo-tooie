#include "common.h"
#include "core2/1EC1AD0.h"
#include "core2/1EB5980.h"
#include "core2/1EC8070.h"
#include "su/baddieDll.h"
#include "core2/1EE5DF0.h"
#include "core2/1EB3750.h"
#include "core1/1E2B200.h"
#include "ch/electricfence.h"

u32 character_getActiveIndex(void);
s32 func_800F6478(s32);
f32 func_800F57F0(s32, f32*);
s32 func_800F7B9C(s32, u32);
s32 func_800F1884(f32*, f32*);
s32 func_800F0008(f32*, f32, f32*, f32);
void func_80103014(Actor*);
void func_800E3980(f32*);
s32 func_800BEF00(f32[3], f32[3], f32[3], s32);

extern ActorData D_80800B88_chcablespark;
s32 func_80800828_chcablespark(Actor* arg0);
void func_808008BC_chcablespark(Actor* arg0);
void func_80800A48_chcablespark(Actor* arg0);
void func_80101010(f32*);
void func_800DF830(s32);
void func_800DF744(s32, s32);
void* asset_load(s32);
void* func_800DE448(f32*, f32*, f32, f32*, s32);
s32 func_800DF350(void);
void func_800DF47C(s32 (*)(Actor*), Actor*);
s32 func_8010347C(Unk80132ED0*);
s32 func_800E88E4(u8);
void func_800E3A58(Vec3f*);
s32 func_801015D0(Actor*);
s32 rand_iBounded(s32, s32);
void func_80800590_chcablespark(Actor* arg0, f32* arg1);
s32 func_800C8A98(void);
void func_800C8CB8(s32, f32[3]);
void func_800C8D4C(s32, f32*);
void func_800C8F64(s32, s32);
extern f32 D_80800B70_chcablespark[];

typedef struct {
    f32 x;
    f32 y;
} ChCablesparkPair;

extern ChCablesparkPair D_80800BDC_chcablespark;

ActorData* chcablespark_entrypoint_0()
{
    return &D_80800B88_chcablespark;
}
#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/cablespark/func_8080000C_chcablespark.s")
#else
extern u32 D_80800BD0_chcablespark;
s32 timer_reachedZero_dupe(f32*);
void func_80101FDC(Actor*, u32);
s32 _subaddiejoy_entrypoint_6(Actor*, s32);
s32 _subaddieaudioloop_entrypoint_4(Actor*, f32*, u32, u32*);
s32 func_808007B8_chcablespark(Actor* arg0);
void func_80800668_chcablespark(Actor* arg0);
s32 func_80800970_chcablespark(Actor* arg0);

// NONMATCHING: registers, and float constants from .rodata instead of the late_rodata R_ labels
void func_8080000C_chcablespark(Actor* arg0)
{
    s32 timer;
    s32 b;
    s32 c;

    *(u8*)((u8*)arg0 + 0x64) &= 0xFFFE;
    if (func_80800828_chcablespark(arg0) == 0) {
        return;
    }
    *(u8*)((u8*)arg0 + 0x64) |= 1;
    _subaddieaudioloop_entrypoint_4(arg0, arg0->position, ((u32)*(u16*)((u8*)arg0 + 0x72) >> 10) == 3, &D_80800BD0_chcablespark);
    timer = timer_reachedZero_dupe(&arg0->unk58);
    switch ((u32)*(u16*)((u8*)arg0 + 0x72) >> 10) {
    case 1:
        if (arg0->unk64_29 != 0) {
            if (timer != 0) {
                if (_subaddiejoy_entrypoint_6(arg0, 1) == 1) {
                    func_80101FDC(arg0, 2);
                    arg0->unk58 = 0.25f;
                }
            }
        } else {
            if (timer != 0) {
                if (func_808007B8_chcablespark(arg0) == 0) {
                    func_80101FDC(arg0, 3);
                    arg0->unk58 = rand_fBounded(0.8f, 1.2f);
                    func_80800668_chcablespark(arg0);
                    func_800C8FE0(*(s32*)((u8*)arg0 + 0x30), 1);
                }
            }
        }
        break;
    case 2:
        if (timer != 0) {
            func_80101FDC(arg0, 3);
            arg0->unk58 = 1.0f;
            func_80800668_chcablespark(arg0);
            func_800C8FE0(*(s32*)((u8*)arg0 + 0x30), 1);
        }
        break;
    case 3:
        b = (arg0->unk64_29 != 0) ? 0 : func_808007B8_chcablespark(arg0);
        c =func_80800970_chcablespark(arg0);
        func_800C8E84(*(s32*)((u8*)arg0 + 0x30), (u32*)D_80800B70_chcablespark + rand_percentChance(0.35f) * 3);
        if (timer != 0 || b != 0 || c != 0) {
            func_80101FDC(arg0, 1);
            if (arg0->unk64_29 != 0) {
                arg0->unk58 = rand_fBounded(1.2f, 1.4f);
            } else {
                arg0->unk58 = 2.0f;
            }
            func_800C8FE0(*(s32*)((u8*)arg0 + 0x30), 0);
        }
        break;
    }
}
#endif

void func_8080024C_chcablespark(Actor* arg0)
{
    ((u8*)arg0)[0x18] = 0;
    arg0->unk58 = rand_fBounded(0.0f, 2.0f);
    if (arg0->unk74_7 == 0x35) {
        if (func_80800828_chcablespark(arg0)) {
            _subaddieDll_entrypoint_4(arg0, 1);
        }
    }
    func_808008BC_chcablespark(arg0);
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/cablespark/func_808002BC_chcablespark.s")
#else
// NONMATCHING: the u8 is loaded into v0 instead of a1 (otherwise identical)
void func_808002BC_chcablespark(Actor* arg0)
{
    u8 v = *(u8*)((u8*)arg0 + 0x18);
    if (v != 0) {
        func_800E87E0(v);
    }
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/cablespark/func_808002E8_chcablespark.s")
#else
// NONMATCHING: register numbers only (t6/t7/t8/t9/t1/t3 vs t7/t8/t9/t0/t2/t4)
s32 func_808002E8_chcablespark(Actor* arg0, s32 arg1, s32 arg2)
{
    f32 sp24[3];
    f32 inv;

    switch (arg1) {
    case 10:
        *(u8*)((u8*)arg0 + 0x64) = (*(u8*)((u8*)arg0 + 0x64) & 0xFFFE) | (func_80800828_chcablespark(arg0) & 1);
        if (arg0->unk74_7 == 0x35) {
            *(u8*)((u8*)arg0 + 0x64) &= 0xFE;
            if (func_80800828_chcablespark(arg0)) {
                _subaddieDll_entrypoint_4(arg0, 1);
            }
        }
        break;
    case 0x95:
        func_80800A48_chcablespark(arg0);
        return 1;
    case 0x97:
        inv = 1.0f / arg0->scale;
        ml_vec3f_getVecFromYaw(sp24, arg0->rotation[1], 150.0f * inv);
        sp24[1] += 175.0f * inv;
        func_80101010(sp24);
        return 1;
    default:
        return 0;
    }
    return 1;
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/cablespark/func_8080040C_chcablespark.s")
#else
// NONMATCHING: registers and stack slot offsets (pos at 0x28 vs 0x2C, sp34 at 0x30 vs 0x34) only
void func_8080040C_chcablespark(Actor* arg0, s32 arg1)
{
    f32* pos;
    f32 sp34[3];

    *(u8*)((u8*)arg0 + 0x65) = (*(u8*)((u8*)arg0 + 0x65) & 0xFFEF) | (((arg0->unk64_20 ^ 1) << 4) & 0x10);
    func_800DF830(1);
    if (func_80800828_chcablespark(arg0)) {
        arg1 = 1;
    } else {
        arg1 = 2;
    }
    func_800DF744(4, arg1);
    pos = arg0->position;
    func_800DE448(pos, arg0->rotation, arg0->scale, NULL, (s32)asset_load(0x6BC));
    *(u8*)((u8*)arg0 + 0x7E) = (*(u8*)((u8*)arg0 + 0x7E) & 0xFFEF) | ((func_800DF350() << 4) & 0x10);
    if (((u32)*(u16*)((u8*)arg0 + 0x72) >> 10) != 3) {
        return;
    }
    func_80800590_chcablespark(arg0, sp34);
    func_800DF744(1, rand_iBounded(0, 4));
    func_800DF47C(func_801015D0, arg0);
    func_800DE448(pos, sp34, arg0->scale, NULL, func_8010347C(arg0->unk0));
    if (func_800E88E4(*(u8*)((u8*)arg0 + 0x18)) != 1) {
        return;
    }
    if (arg0->unk64_20 == 0) {
        return;
    }
    if (arg0->unk7C_12 == 0) {
        return;
    }
    func_800E3A58((Vec3f*)sp34);
    func_800DF830(0);
    func_800DE448(pos, sp34, arg0->scale, NULL, (s32)asset_load(0x6BB));
}
#endif

void func_80800590_chcablespark(Actor* arg0, f32* arg1)
{
    f32 sp4C[3];
    f32 sp40[3];
    f32 sp34[3];
    f32 sp28[3];
    f32 sp24;

    sp24 = 0.0f;
    func_800E3980(sp4C);
    ml_getdiff_vec3f(sp40, arg0->position, sp4C);
    func_800EEC30(sp34, *(f32*)((u8*)arg0 + 0x2C), *(f32*)((u8*)arg0 + 0x28), 100.0f);
    if (arg0->position[1] < sp4C[1]) {
        ml_vec3f_cross_product(sp28, sp34, sp40);
    } else {
        ml_vec3f_cross_product(sp28, sp40, sp34);
    }
    func_800F1884(sp28, &sp24);
    arg1[0] = *(f32*)((u8*)arg0 + 0x2C);
    arg1[1] = *(f32*)((u8*)arg0 + 0x28);
    arg1[2] = ml_normalizeAngle_f(sp24 - 90.0f);
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/cablespark/func_80800668_chcablespark.s")
#else
// NONMATCHING: param spilled to sp+0x38 vs kept in s0 (frame 0x38 vs 0x40), stack slot offsets and float temp order only
void func_80800668_chcablespark(Actor* arg0)
{
    f32 sp2C[3];
    f32 sp24[3];
    f32 yaw;
    f32 pitch;

    func_800E3980(sp2C);
    func_800F18FC(arg0->position, sp2C, sp24);
    sp24[1] = func_800F1DCC(arg0->rotation[1], sp24[1]);
    sp24[0] = -sp24[0];
    if (mlAbsF(sp24[1]) > 45.0f) {
        yaw = 0.0f;
    } else if (sp24[1] > 0.0f) {
        yaw = 15.0f;
    } else {
        yaw = -15.0f;
    }
    if (mlAbsF(sp24[0]) > 45.0f) {
        pitch = 0.0f;
    } else if (sp24[0] < 0.0f) {
        pitch = 15.0f;
    } else {
        pitch = -15.0f;
    }
    *(f32*)((u8*)arg0 + 0x28) = ml_normalizeAngle_f(arg0->rotation[1] + yaw);
    *(f32*)((u8*)arg0 + 0x2C) = ml_normalizeAngle_f(pitch);
}
#endif

s32 func_808007B8_chcablespark(Actor* arg0)
{
    f32 sp1C[3];

    if (arg0->unk74_7 == 0x35) {
        return 0;
    }
    func_8010D254(sp1C);
    return 1000000.0f < ml_vec3f_distance_sq(arg0->position, sp1C);
}

s32 func_80800828_chcablespark(Actor* arg0)
{
    switch (arg0->unk74_7 - 0x32) {
    case 1:
        if (!flag_getValue(0xEB)) {
            return 0;
        }
        break;
    case 2:
        if (!flag_getValue(0xEC)) {
            return 0;
        }
        break;
    case 3:
        if (!flag_getValue(0x18C)) {
            return 0;
        }
        break;
    }
    return 1;
}

void func_808008BC_chcablespark(Actor* arg0)
{
    f32 sp3C[3];
    f32 sp30[3];
    f32 sp24[3];

    ml_vec3f_copy(sp3C, arg0->position);
    ml_translateAngleDist(sp3C, arg0->rotation[1], 100.0f);
    ml_vec3f_copy(sp30, arg0->position);
    ml_translateAngleDist(sp30, arg0->rotation[1], -50.0f);
    if (func_800BEF00(sp3C, sp30, sp24, arg0->unk14) != 0) {
        ml_vec3f_copy(arg0->position, sp30);
        ml_translateAngleDist(arg0->position, arg0->rotation[1], arg0->scale * 5.0f);
        func_80103014(arg0);
    }
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/cablespark/func_80800970_chcablespark.s")
#else
// NONMATCHING: stack slot offsets, frame size (0x40 vs 0x48), instruction order and register numbers only
s32 func_80800970_chcablespark(Actor* arg0)
{
    u32 active;
    f32 sp3C[3];
    f32 sp2C[3];
    f32 sp28;

    active = character_getActiveIndex();
    if (func_800F6478(active) == 0) {
        return 0;
    }
    sp28 = func_800F57F0(active, sp2C);
    ml_vec3f_copy(sp3C, arg0->position);
    ml_translateAngleDist(sp3C, arg0->rotation[1], arg0->scale * 40.0f);
    if (func_800F0008(sp3C, arg0->scale * 50.0f, sp2C, sp28) != 0) {
        if (func_800F7B9C(active, 0x51) == 2) {
            _chelectricfence_entrypoint_1(arg0, sp2C);
            return 1;
        }
    }
    return 0;
}
#endif
#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/cablespark/func_80800A48_chcablespark.s")
#else
// NONMATCHING: register numbers only in the final flag update (t4/t8/t3/t5/t9/t6/t0 vs t5/t6/t4/t9/t8/t7/t1)
void func_80800A48_chcablespark(Actor* arg0)
{
    f32 sp28[2];

    *(ChCablesparkPair*)sp28 = D_80800BDC_chcablespark;
    sp28[0] *= arg0->scale;
    sp28[1] *= arg0->scale;
    *(s32*)((u8*)arg0 + 0x30) = func_800C8A98();
    func_800C8E84(*(s32*)((u8*)arg0 + 0x30), (u32*)D_80800B70_chcablespark);
    func_800C8CB8(*(s32*)((u8*)arg0 + 0x30), arg0->position);
    func_800C8F64(*(s32*)((u8*)arg0 + 0x30), 0xB);
    func_800C8D4C(*(s32*)((u8*)arg0 + 0x30), sp28);
    func_800C8FE0(*(s32*)((u8*)arg0 + 0x30), ((u32)*(u16*)((u8*)arg0 + 0x72) >> 10) == 3);
    *(u8*)((u8*)arg0 + 0x18) = func_800E8714(1);
    func_800E8830(*(u8*)((u8*)arg0 + 0x18), arg0->position);
    *(u8*)((u8*)arg0 + 0x64) = (*(u8*)((u8*)arg0 + 0x64) & 0xFFFE) | (func_80800828_chcablespark(arg0) & 1);
    if (arg0->unk74_7 == 0x35) {
        *(u8*)((u8*)arg0 + 0x64) &= 0xFE;
    }
}
#endif
