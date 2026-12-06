#include "ch/factory/workerdirty.h"
#include "su/baddieaudioquick.h"
#include "su/baddielink.h"
#include "su/expression.h"
#include "su/baddiedialog.h"
#include "core2/1E691A0.h"
#include "core2/1EA9160.h"
#include "gl/cutDll.h"
#include "gc/dialogcamera.h"

typedef struct {
    Unk80132ED0 *unk0;
    u8 pad4[4];
    f32 unk8;
    f32 unkC;
    u8 unk10;
} WorkerDirtyMem;

extern s32 D_80800F90_chfactoryworkerdirty;
extern u32 D_80800FA0_chfactoryworkerdirty[];
extern u32 D_80800FB0_chfactoryworkerdirty[];
extern s32 D_80800FC0_chfactoryworkerdirty[];
void _sudeflect_entrypoint_1(f32*, f32, s32, f32, s32);
extern s32 D_80800F40_chfactoryworkerdirty;
void func_80800C98_chfactoryworkerdirty(Actor *arg0);
void func_8080036C_chfactoryworkerdirty(Actor *arg0);
void func_8080061C_chfactoryworkerdirty(Actor *arg0);
void func_80800994_chfactoryworkerdirty(Actor *arg0);
void func_80800700_chfactoryworkerdirty(Actor *arg0);
s32 timer_reachedZero(f32*);
extern s32 D_80800F80_chfactoryworkerdirty;
void func_80800AF8_chfactoryworkerdirty(Actor *arg0);
extern f32 D_80801024_chfactoryworkerdirty[];
extern f32 D_80801034_chfactoryworkerdirty[];
void func_80800D48_chfactoryworkerdirty(Actor *arg0);
s32 func_80800A04_chfactoryworkerdirty(Actor *arg0);
void func_80102BF8(Actor*, f32, f32, f32);
s32 func_80800A54_chfactoryworkerdirty(void);
s32 func_808009E4_chfactoryworkerdirty();
void func_80800068_chfactoryworkerdirty(WorkerDirtyMem *arg0, s32 arg1, s32 arg2);
void func_8010105C(f32);
void func_80800B40_chfactoryworkerdirty(Actor *arg0);
void func_80090734(s32, f32[3]);
void func_808000AC_chfactoryworkerdirty(Actor *arg0, s32 arg1);
extern s32 D_80801008_chfactoryworkerdirty;
extern s16 D_8080100C_chfactoryworkerdirty;
extern s32 D_80800FD0_chfactoryworkerdirty;
extern u16 D_80800FD4_chfactoryworkerdirty;
extern u16 D_80800FD6_chfactoryworkerdirty;
extern s32 D_80800FEC_chfactoryworkerdirty;
s32 func_80800A14_chfactoryworkerdirty(Actor *arg0);
s32 func_80800AB4_chfactoryworkerdirty(Actor *arg0);
s32 func_808009C0_chfactoryworkerdirty();

extern ActorData D_80800EF8_chfactoryworkerdirty;
ActorData* chfactoryworkerdirty_entrypoint_0()
{
    return &D_80800EF8_chfactoryworkerdirty;
}
void func_8080000C_chfactoryworkerdirty(Actor* arg0)
{
    func_80108B04(arg0,1);
}

void func_8080002C_chfactoryworkerdirty(Actor *arg0)
{
    WorkerDirtyMem *mem = actor_getAdditionalMem(arg0, 0);

    func_8010114C(mem->unk0, 0x2C, 0);
    mem->unk0 = NULL;
}

void func_80800068_chfactoryworkerdirty(WorkerDirtyMem *arg0, s32 arg1, s32 arg2)
{
    s16 sp1C[2];

    if (arg0->unk0) {
        sp1C[0] = arg1;
        sp1C[1] = arg2;
        func_8010114C(arg0->unk0, 0x21, *(s32 *)sp1C);
    }
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/factory/workerdirty/func_808000AC_chfactoryworkerdirty.s")
#else
// NONMATCHING: register v0 vs v1, jtbl label
void func_808000AC_chfactoryworkerdirty(Actor *arg0, s32 arg1)
{
    WorkerDirtyMem *mem = actor_getAdditionalMem(arg0, 0);

    switch (arg1) {
        case 3:
            func_8080000C_chfactoryworkerdirty(arg0);
            func_801032B0(arg0, 0x83B, arg0->unk0->unk16);
            func_80102424(arg0, 2);
            _subaddieaudioquick_entrypoint_2(arg0, arg0->position, &D_80800F80_chfactoryworkerdirty);
            break;
        case 4:
            func_80800068_chfactoryworkerdirty(mem, 1, 1);
            break;
        case 5:
            func_80800068_chfactoryworkerdirty(mem, 1, 2);
            break;
        case 6:
            func_80800068_chfactoryworkerdirty(mem, 1, 3);
            break;
        case 7:
        case 8:
            func_80102424(arg0, 4);
            func_801032B0(arg0, 0x803, arg0->unk0->unk16);
            switch (mem->unk10) {
                case 6:
                    func_8080002C_chfactoryworkerdirty(arg0);
                    mem->unk8 = 8.0f;
                    mem->unkC = 0.0f;
                    func_80800AF8_chfactoryworkerdirty(arg0);
                    arg0->unk74_30 = 0;
                    break;
                case 1:
                    if (_glcutDll_entrypoint_20()) {
                        mem->unkC = 0.0f;
                        mem->unk8 = 8.0f;
                    } else {
                        mem->unk8 = 0.0f;
                    }
                    arg0->unk74_30 = 1;
                    func_801032B0(arg0, 0x803, arg0->unk0->unk16);
                    break;
            }
            break;
    }
    mem->unk10 = arg1;
}
#endif

void func_8080025C_chfactoryworkerdirty(Actor *arg0)
{
    WorkerDirtyMem *mem;
    f32 sp28[3];

    mem = actor_getAdditionalMem(arg0, 0);
    mem->unk10 = 1;
    mem->unk0 = NULL;
    if (func_808009E4_chfactoryworkerdirty() && func_80800A14_chfactoryworkerdirty(arg0) && !_glcutDll_entrypoint_20() && !collectable_isCollected(0x36, 1)) {
        ml_vec3f_getVecFromYaw(sp28, arg0->rotation[1], 100.0f);
        ml_vec3f_add(sp28, arg0->position);
        collectable_spawnItem(0x36, 1, sp28, 3, NULL);
    }
    if (_glcutDll_entrypoint_20()) {
        func_808000AC_chfactoryworkerdirty(arg0, 8);
    } else if (func_80800AB4_chfactoryworkerdirty(arg0)) {
        func_808000AC_chfactoryworkerdirty(arg0, 7);
    }
    arg0->unk54 = arg0->rotation[1];
}

void func_80800340_chfactoryworkerdirty(Actor* arg0)
{
    actor_getAdditionalMem(arg0,0);
    func_80800DB4_chfactoryworkerdirty(arg0);
}

void func_8080036C_chfactoryworkerdirty(Actor *arg0)
{
    _subaddieaudioquick_entrypoint_2(arg0, arg0->position, &D_80800F90_chfactoryworkerdirty);
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/factory/workerdirty/func_80800394_chfactoryworkerdirty.s")
#else
// NONMATCHING: frame size/stack slots, scheduling, jtbl label
void func_80800394_chfactoryworkerdirty(Actor *arg0)
{
    WorkerDirtyMem *mem = actor_getAdditionalMem(arg0, 0);
    f32 *pos;
    s32 sp30;

    func_80800C98_chfactoryworkerdirty(arg0);
    if (arg0->unk70_10 == 2) {
        _subaddieaudioquick_entrypoint_3(arg0, arg0->position, D_80800FA0_chfactoryworkerdirty, 0.5f);
        if (func_80101DDC(arg0)) {
            func_80102424(arg0, 3);
        }
    }
    switch (mem->unk10) {
        case 1:
            pos = arg0->position;
            if (!func_800C0638()) {
                if (func_80101E14(arg0, 0.13f) || func_80101E14(arg0, 0.215f) || func_80101E14(arg0, 0.27f) || func_80101E14(arg0, 0.34f)) {
                    func_8080036C_chfactoryworkerdirty(arg0);
                }
                _subaddieaudioquick_entrypoint_3(arg0, pos, D_80800FB0_chfactoryworkerdirty, 0.4f);
            }
            _sudeflect_entrypoint_1(pos, 120.0f, 0, 70.0f, 10);
            func_8080061C_chfactoryworkerdirty(arg0);
            break;
        case 2:
            _sudeflect_entrypoint_1(arg0->position, 120.0f, 0, 70.0f, 10);
            break;
        case 3:
            func_808000AC_chfactoryworkerdirty(arg0, 4);
            break;
        case 4:
        case 5:
        case 6:
            break;
        case 7:
        case 8:
            pos = arg0->position;
            if (!func_800C0638() && func_80101E14(arg0, 0.46f)) {
                _subaddieaudioquick_entrypoint_2(arg0, pos, D_80800FC0_chfactoryworkerdirty);
            }
            if (mem->unk8 > 0.0f) {
                mem->unkC += ml_map_f(mem->unk8, 0.0f, 8.0f, 0.0f, 5.0f);
                sp30 = mem->unkC;
                func_800BBCB8(pos, 0, 1.0f, sp30, &D_80800F40_chfactoryworkerdirty);
                mem->unkC -= sp30;
                timer_reachedZero(&mem->unk8);
            }
            _sudeflect_entrypoint_1(pos, 120.0f, 0, 70.0f, 10);
            func_80800994_chfactoryworkerdirty(arg0);
            func_80800700_chfactoryworkerdirty(arg0);
            break;
    }
}
#endif

void func_8080061C_chfactoryworkerdirty(Actor *arg0)
{
    s32 *dialog;

    if (activePlayer_includedInTransformMask(0x40)) {
        dialog = &D_80800FD0_chfactoryworkerdirty;
        if (func_808009C0_chfactoryworkerdirty()) {
            D_80800FD4_chfactoryworkerdirty = D_80800FD6_chfactoryworkerdirty;
        }
        arg0->unk74_30 = 0;
    } else {
        dialog = &D_80800FEC_chfactoryworkerdirty;
    }
    switch (_subaddiedialog_entrypoint_7(arg0, (s32)arg0->position, dialog)) {
        case 0:
            break;
        case 0x134C:
            func_80090734(1, arg0->position);
            func_808000AC_chfactoryworkerdirty(arg0, 2);
            break;
        case 0x134D:
            func_80090734(1, arg0->position);
            func_808000AC_chfactoryworkerdirty(arg0, 2);
            break;
        default:
            func_80090734(1, arg0->position);
            break;
    }
}

void func_80800700_chfactoryworkerdirty(Actor *arg0)
{
    if (func_808009E4_chfactoryworkerdirty()) {
        D_8080100C_chfactoryworkerdirty = 0x1350;
    } else if (func_80800A54_chfactoryworkerdirty() == 1) {
        D_8080100C_chfactoryworkerdirty = 0x134F;
    } else {
        D_8080100C_chfactoryworkerdirty = 0x134E;
    }
    if (_subaddiedialog_entrypoint_7(arg0, (s32)arg0->position, &D_80801008_chfactoryworkerdirty)) {
        func_80090734(1, arg0->position);
    }
}

void func_80800788_chfactoryworkerdirty(Actor *arg0, s32 arg1, s32 arg2)
{
    switch (arg1) {
        case 0x134C:
        case 0x134D:
            func_80090708(0);
            func_800904F4(0x65, arg0->unk0);
            break;
        case 0x1350:
            func_80800B40_chfactoryworkerdirty(arg0);
            func_80090708(0);
            collectable_spawnItem(0x36, 1, arg0->position, 0, NULL);
            break;
        default:
            func_80090708(0);
            break;
    }
}

s32 func_80800828_chfactoryworkerdirty(Actor *arg0, s32 arg1, s32 arg2)
{
    if (arg1 == 0x134E) {
        return func_80800A54_chfactoryworkerdirty();
    }
    return 0;
}

void func_80800864_chfactoryworkerdirty(Actor *arg0)
{
    s32 *mem = actor_getAdditionalMem(arg0, 0);

    _subaddielink_entrypoint_1(mem, (s32)func_801084B0(0x239, &arg0)->unk0);
}

s32 func_808008A4_chfactoryworkerdirty(Actor *arg0, s32 arg1, s32 arg2)
{
    switch (arg1) {
        case 0x3D:
            func_80800864_chfactoryworkerdirty(arg0);
            return 0;
        case 0x52:
            if (func_801022E4(arg0) == 0x35E) {
                _gcdialogcamera_entrypoint_3(D_80801024_chfactoryworkerdirty, arg0->scale);
                return 1;
            }
            _gcdialogcamera_entrypoint_3(D_80801034_chfactoryworkerdirty, arg0->scale);
            return 1;
        case 0x2E:
            func_80800788_chfactoryworkerdirty(arg0, *(s16 *)&arg2, *((s16 *)&arg2 + 1));
            return 1;
        case 0x30:
            return func_80800828_chfactoryworkerdirty(arg0, *(s16 *)&arg2, *((s16 *)&arg2 + 1));
        case 0x29:
            func_80800D48_chfactoryworkerdirty(arg0);
            return 1;
        case 0x2A:
            func_80800DB4_chfactoryworkerdirty(arg0);
            return 1;
        case 0x2B:
        case 0x2C:
        case 0x2D:
        case 0x2F:
        default:
            return 0;
    }
}

void func_80800994_chfactoryworkerdirty(Actor *arg0)
{
    func_80102BF8(arg0, 0.3f, 3.0f, 300.0f);
}

s32 func_808009C0_chfactoryworkerdirty()
{
    return flag_getMultipleValue(FLAG_42D_PROGRESS_GI_SKIVVY_WASHED_OUTSIDE, 6);
}

s32 func_808009E4_chfactoryworkerdirty()
{
    return flag_getValue(FLAG_433_UNK);
}

s32 func_80800A04_chfactoryworkerdirty(Actor *arg0)
{
    return arg0->unk74_7 - 0x32;
}

s32 func_80800A14_chfactoryworkerdirty(Actor *arg0)
{
    return flag_getMultipleValue(FLAG_42D_PROGRESS_GI_SKIVVY_WASHED_OUTSIDE, 6) == func_80800A04_chfactoryworkerdirty(arg0) + 1;
}

s32 func_80800A54_chfactoryworkerdirty(void)
{
    s32 count = 0;
    s32 i;

    for (i = 0; i < 6; i++) {
        count += (flag_getValue(FLAG_42D_PROGRESS_GI_SKIVVY_WASHED_OUTSIDE + i) == 0) ? 1 : 0;
    }
    return count;
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/factory/workerdirty/func_80800AB4_chfactoryworkerdirty.s")
#else
// NONMATCHING: register numbers (a0 vs t6/t7), branch-likely vs bnez, final move v0 placement
s32 func_80800AB4_chfactoryworkerdirty(Actor *arg0)
{
    s32 r;

    r = func_808009E4_chfactoryworkerdirty() != 0;
    if (!r) {
        r = flag_getValue(func_80800A04_chfactoryworkerdirty(arg0) + FLAG_42D_PROGRESS_GI_SKIVVY_WASHED_OUTSIDE) != 0;
    }
    return r;
}
#endif

void func_80800AF8_chfactoryworkerdirty(Actor *arg0)
{
    flag_setValueTrue(func_80800A04_chfactoryworkerdirty(arg0) + FLAG_42D_PROGRESS_GI_SKIVVY_WASHED_OUTSIDE);
    if (flag_getMultipleValue(FLAG_42D_PROGRESS_GI_SKIVVY_WASHED_OUTSIDE, 6) == 0x3F) {
        flag_setValueTrue(FLAG_433_UNK);
    }
}

void func_80800B40_chfactoryworkerdirty(Actor *arg0)
{
    flag_setMultipleValue(FLAG_42D_PROGRESS_GI_SKIVVY_WASHED_OUTSIDE, func_80800A04_chfactoryworkerdirty(arg0) + 1, 6);
}

void chfactoryworkerdirty_entrypoint_1(s32 arg0, s32 arg1)
{
    Actor *actor = func_80106790(arg0);

    switch (arg1) {
        case 1:
            func_808000AC_chfactoryworkerdirty(actor, 3);
            break;
        case 2:
            func_808000AC_chfactoryworkerdirty(actor, 5);
            break;
        case 3:
            func_808000AC_chfactoryworkerdirty(actor, 6);
            break;
        case 4:
            func_808000AC_chfactoryworkerdirty(actor, 7);
            break;
    }
}

void chfactoryworkerdirty_entrypoint_2(s32 arg0, f32 *arg1, f32 arg2)
{
    Actor *actor = func_80106790(arg0);
    WorkerDirtyMem *mem = actor_getAdditionalMem(actor, 0);

    func_80101010(arg1);
    func_8010105C(arg2);
    func_80800068_chfactoryworkerdirty(mem, 3, 0);
}

void chfactoryworkerdirty_entrypoint_3(s32 arg0, f32 arg1)
{
    Actor *actor = func_80106790(arg0);
    WorkerDirtyMem *mem = actor_getAdditionalMem(actor, 0);

    func_8010105C(arg1);
    func_80800068_chfactoryworkerdirty(mem, 2, 0);
}

void func_80800C98_chfactoryworkerdirty(Actor *arg0)
{
    if (actor_getAdditionalMem(arg0, 1)) {
        if (func_801022E4(arg0) == 0x35D) {
            if (func_80102320(arg0, 0.4f, 0.75f)) {
                _suexpression_entrypoint_18((s32)actor_getAdditionalMem(arg0, 1), 1);
            }
        } else {
            _suexpression_entrypoint_18((s32)actor_getAdditionalMem(arg0, 1), 1);
        }
        _suexpression_entrypoint_10(actor_getAdditionalMem(arg0, 1), arg0->unk0, 0);
    }
}

void func_80800D48_chfactoryworkerdirty(Actor *arg0)
{
    if (!actor_getAdditionalMem(arg0, 1)) {
        _suexpression_entrypoint_7(arg0, 1, 0x8F);
        _suexpression_entrypoint_12(actor_getAdditionalMem(arg0, 1), 60.0f, 15.0f);
        _suexpression_entrypoint_17((s32)actor_getAdditionalMem(arg0, 1), 0x4B0);
    }
}

void func_80800DB4_chfactoryworkerdirty(Actor *arg0)
{
    if (actor_getAdditionalMem(arg0, 1)) {
        _suexpression_entrypoint_8(arg0, 1);
    }
}
