#include "common.h"

f32 func_800C6920(s32, f32, f32, s32);
s32 map_getCurrent(void);
f32 ml_vec3f_distance_sq(f32 *, f32 *);
f32 mlAbsF(f32);
s32 func_800C6A7C(f32 *, f32 *, f32 *, s32);
s32 func_800B53A4(s32);
s32 func_800BABB8(s32, void *, void *, f32, void *);
void func_800BAB80(s32, void *);
void func_800BA714(s32, s32, s32);
void func_800BA4D0(s32, s32);
void func_800BA544(s32, s32);
void func_800BA22C(s32, s32);
f32 rand_f(void);
s32 func_8001210C(s32);
extern u8 D_808013D4_chquicksandbaddy[];
extern s32 D_80801394_chquicksandbaddy[];
extern f32 D_80801370_chquicksandbaddy[];
extern u8 D_80801390_chquicksandbaddy[];
void _chquicksandbaddy_entrypoint_0(void);
s32 func_808010A0_chquicksandbaddy(u8 *);
void* actor_getAdditionalMem(Actor*, u32);
s32 ml_vec3f_is_not_zero(f32 *);
void ml_vec3f_copy(f32 *, f32 *);
void ml_vec3f_clear(f32 *);
f32 rand_fBounded(f32, f32);
void func_800FFA88(Unk80132ED0 *);
u32 *func_80100074(Actor *, u32, u32);
s32 _gccubesearch_entrypoint_9(s32, Prop **, s32);
void _gspropctrl_entrypoint_11(Prop *, f32 *);
s32 _subaddieDll_entrypoint_1(Actor *);
f32 func_80800CC0_chquicksandbaddy(Actor *);
s32 func_8010C500(Actor *);
s32 func_800F55D0(s32);
s32 func_800F6E00(s32);
u32 character_getActiveIndex(void);
s32 character_isStable(s32);
void character_getCoords(s32, f32 *);
s32 _subaddiefind_entrypoint_4(s32, Actor **, s32);
f32 ml_vec3f_distance_sq(f32 *, f32 *);
s32 timer_reachedZero_dupe(f32 *);
void func_8010D254(f32 *);
void func_800E3980(f32 *);
f32 func_800F1DF4(f32 *, f32 *);
void func_80102424(Actor *, s32);
s32 func_800F6AA4(s32);
s32 func_800F7B9C(s32, u32);
s32 func_800F7C58(s32, s32, s32);
s32 func_800F7D90(s32, s32, f32 *, s32);
s32 func_800F56AC(s32);
void func_800F4F34(s32, f32 *, f32, f32);
f32 character_getGroundHeight(s32);
s32 activePlayer_getCurrentHealth(void);
void _subaddieaudioquick_entrypoint_2(Actor *, f32 *, s32 *);
s32 _subaddieaudioquick_entrypoint_4(Actor *, f32 *, u32 *, u32 *);
void _subaddieDll_entrypoint_4(Actor *, u32);
f32 *func_800CC63C(s32, s32);
s32 func_800CC338(f32 *, s32, s32);
f32 func_80103EAC(Actor *);
void ml_vec3f_getVecFromYaw(f32 *, f32, f32);
void ml_vec3f_add(f32 *, f32 *);
void ml_vec3f_apply_scale(f32 *, f32);
void ml_getdiff_vec3f(f32 *, f32 *, f32 *);
void func_80103014(Actor *);
s32 func_80101E14(Actor *, f32);
s32 func_80101DDC(Actor *);
void func_80101EE4(Actor *, f32);
f32 func_80101F24(Actor *);
void func_800FC660(s32, f32 *, u32);
void func_800C4140(u32, f32 *, u32);
f32 timer_countUp(f32 *);
s32 _subaddieskeleton_entrypoint_0(Actor *, s32, f32 *);
s32 func_80801154_chquicksandbaddy(Actor *, f32 *);
void func_80800FC8_chquicksandbaddy(Actor *, f32, s32);
void chquicksandbaddy_entrypoint_0(Actor *, s32);
s32 func_80800CFC_chquicksandbaddy(Actor *, f32 *, f32 *);
s32 func_80800DBC_chquicksandbaddy(Actor *);

typedef struct {
    u16 unk0;
    u16 pad2[3];
} ChQuicksandEntry;

extern ChQuicksandEntry D_808012A4_chquicksandbaddy[];
extern s32 D_808012E0_chquicksandbaddy[];
extern s32 D_808012F0_chquicksandbaddy[];
extern u32 D_80801300_chquicksandbaddy[];
extern u32 D_80801310_chquicksandbaddy[];
extern f32 D_80801320_chquicksandbaddy[];

#define CQ_F32(a, o) (*(f32 *)((u8 *)(a) + (o)))

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/quicksandbaddy/func_80800000_chquicksandbaddy.s")
#else
// NONMATCHING: register allocation, frame size, delay slots, rodata label
void func_80800000_chquicksandbaddy(Actor *arg0)
{
    Prop *props[3];
    u32 *mem;
    s32 count;
    s32 i;

    count = _gccubesearch_entrypoint_9(0x510, props, 3);
    if (count != 0) {
        mem = func_80100074(arg0, 1, 0x24);
        for (i = 0; i < count; i++) {
            _gspropctrl_entrypoint_11(props[i], (f32 *)mem + i * 3);
        }
        for (; i < 3; i++) {
            ml_vec3f_clear((f32 *)mem + i * 3);
        }
    }
    if (_subaddieDll_entrypoint_1(arg0) == 0) {
        func_800FFA88(arg0->unk0);
        return;
    }
    *(f32 *)((u8 *)arg0 + 0x34) = *(f32 *)((u8 *)arg0 + 8);
    *(f32 *)((u8 *)arg0 + 0x24) = 0.0f;
    arg0->unk54 = 0.0f;
    arg0->unk58 = 0.2f;
    arg0->unk54 = *(f32 *)((u8 *)arg0 + 8) - func_80800CC0_chquicksandbaddy(arg0);
    *(f32 *)((u8 *)arg0 + 0x28) = rand_fBounded(20.0f, 30.0f);
    *(u8 *)((u8 *)arg0 + 0x65) &= ~1;
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/quicksandbaddy/func_80800140_chquicksandbaddy.s")
#else
// NONMATCHING: stack slots/frame size (184 vs 192), jtbl/rodata labels, loop rotation, scheduling
void func_80800140_chquicksandbaddy(Actor *arg0)
{
    f32 spB4[3];
    f32 spA8[3];
    f32 sp9C[3];
    f32 sp90[3];
    s32 i;
    f32 sp7C[3];
    f32 sp70[3];
    f32 sp64[3];
    f32 sp58[3];
    f32 dist;
    f32 height;
    f32 sp3C[3];
    f32 yaw;
    f32 *p;

    switch (arg0->unk70_10) {
    case 1:
        func_8010D254(spB4);
        if (timer_reachedZero_dupe(&CQ_F32(arg0, 0x28))) {
            func_800E3980(spA8);
            arg0->rotation[1] = func_800F1DF4(arg0->position, spA8);
            func_80102424(arg0, 6);
        }
        if (func_80800DBC_chquicksandbaddy(arg0)) {
            if (func_800F6AA4(character_getActiveIndex())) {
                arg0->actorData[5] = 1;
            } else {
                arg0->actorData[5] = 0;
            }
            if (func_800F7B9C(character_getActiveIndex(), 0x34)) {
                ml_vec3f_copy(arg0->position, spB4);
                _subaddieaudioquick_entrypoint_2(arg0, arg0->position, D_808012E0_chquicksandbaddy);
                _subaddieDll_entrypoint_4(arg0, 1);
                character_getCoords(character_getActiveIndex(), arg0->position);
                arg0->position[1] = character_getGroundHeight(character_getActiveIndex()) + arg0->unk54;
                if (activePlayer_getCurrentHealth() == 1) {
                    func_80102424(arg0, 5);
                    arg0->unk58 = 0.0f;
                    CQ_F32(arg0, 0x28) = 0.0f;
                } else {
                    func_80102424(arg0, 2);
                    arg0->unk58 = 0.5f;
                }
            }
        } else if (CQ_F32(arg0, 0x34) < spB4[1]) {
            arg0->unk58 = 0.2f;
            if (timer_reachedZero_dupe(&CQ_F32(arg0, 0x24))) {
                CQ_F32(arg0, 0x24) = 0.5f;
                if (func_800F56AC(character_getActiveIndex()) != 0x14) {
                    if (character_isStable(character_getActiveIndex())) {
                        spB4[1] = character_getGroundHeight(character_getActiveIndex());
                        ml_vec3f_copy((f32 *)&arg0->actorData[0], spB4);
                        arg0->unk64_20 = 1;
                    }
                }
            }
        } else {
            arg0->unk58 = 0.2f;
        }
        break;
    case 2:
        if (timer_reachedZero_dupe(&arg0->unk58)) {
            _subaddieaudioquick_entrypoint_2(arg0, arg0->position, D_808012F0_chquicksandbaddy);
            if ((map_getCurrent() == 0xB9 || map_getCurrent() == 0xC4)
                && func_80800CFC_chquicksandbaddy(arg0, arg0->position, (f32 *)&arg0->actorData[0])) {
                func_800F7D90(character_getActiveIndex(), 0x52, (f32 *)&arg0->actorData[0],
                              arg0->actorData[5] ? 0 : 1);
                arg0->unk64_19 = 1;
            } else if (func_80801154_chquicksandbaddy(arg0, sp9C) != -1) {
                func_800F7D90(character_getActiveIndex(), 0x52, sp9C, arg0->actorData[5] ? 0 : 1);
                arg0->unk64_19 = 1;
            } else {
                func_800F7C58(character_getActiveIndex(), 0x6A, arg0->actorData[5] ? 0 : 1);
                arg0->unk64_19 = 0;
            }
            arg0->unk74_30 = 0;
            arg0->unk79_4 = 0;
            arg0->unk50 = 0.0f;
            arg0->unk58 = 1.0f;
            func_80102424(arg0, 3);
        }
        break;
    case 3:
        if (timer_reachedZero_dupe(&arg0->unk58)) {
            if (arg0->unk64_19) {
                character_getCoords(character_getActiveIndex(), sp90);
            } else {
                func_800E3980(sp90);
            }
            arg0->rotation[1] = func_800F1DF4(arg0->position, sp90);
            func_80102424(arg0, 4);
            if (!arg0->unk74_30 || arg0->unk79_4 < 6) {
                ml_vec3f_copy(arg0->position, func_800CC63C(arg0->unk70_25 - 1, arg0->unk70_4 - 1));
                arg0->position[1] = func_80800CC0_chquicksandbaddy(arg0);
            }
        } else if (!arg0->unk74_30 || arg0->unk79_4 < 6) {
            arg0->unk74_30 = 1;
            for (i = 0; i < 3; i++) {
                dist = (f32)(u32)arg0->unk79_4 * 60.0f;
                ml_vec3f_copy(sp7C, arg0->position);
                sp7C[1] += 60.0f;
                ml_vec3f_getVecFromYaw(sp70, dist, func_80103EAC(arg0));
                ml_vec3f_add(sp70, sp7C);
                ml_vec3f_copy(sp58, sp70);
                if (func_800C6A7C(sp7C, sp70, sp64, 0)) {
                    ml_vec3f_apply_scale(sp64, 300.0f);
                    ml_vec3f_add(sp64, sp70);
                    ml_getdiff_vec3f(sp58, sp70, sp58);
                    ml_vec3f_add(arg0->position, sp58);
                    arg0->position[1] = func_80800CC0_chquicksandbaddy(arg0);
                    arg0->unk74_30 = 0;
                    arg0->unk79_4 = 0;
                    break;
                }
                if (func_800CC338(sp70, arg0->unk70_25 - 1, arg0->unk70_4 - 1) == -1) {
                    yaw = func_800F1DF4(arg0->position, func_800CC63C(arg0->unk70_25 - 1, arg0->unk70_4 - 1));
                    ml_vec3f_getVecFromYaw(sp64, yaw, func_80103EAC(arg0));
                    ml_vec3f_add(arg0->position, sp64);
                    arg0->position[1] = func_80800CC0_chquicksandbaddy(arg0);
                    arg0->unk74_30 = 0;
                    arg0->unk79_4 = 0;
                    break;
                }
                arg0->unk79_4 = arg0->unk79_4 + 1;
                arg0->unk74_30 = arg0->unk74_30;
            }
        }
        func_80103014(arg0);
        break;
    case 4:
        func_800F4F34(character_getActiveIndex(), arg0->position, arg0->scale * 50.0f, arg0->scale * 150.0f);
        _subaddieaudioquick_entrypoint_4(arg0, arg0->position, D_80801300_chquicksandbaddy,
                                         D_80801310_chquicksandbaddy);
        if (func_80101E14(arg0, 0.6f)) {
            func_800C4140(0x7FFB5DB2, arg0->position, 0xBB80190);
        } else if (func_80101E14(arg0, 0.69f)) {
            func_800C4140(0x797B5DB2, arg0->position, 0xBB80190);
        } else if (func_80101E14(arg0, 0.78f)) {
            func_800C4140(0x731B5DB2, arg0->position, 0xBB80190);
        } else if (func_80101E14(arg0, 0.87f)) {
            func_800C4140(0x6CBB5DB2, arg0->position, 0xBB80190);
        }
        if (func_80101DDC(arg0)) {
            CQ_F32(arg0, 0x28) = rand_fBounded(20.0f, 30.0f);
            func_80102424(arg0, 1);
            _subaddieDll_entrypoint_4(arg0, 0);
            arg0->unk58 = 0.2f;
        }
        break;
    case 5:
        CQ_F32(arg0, 0x28) = arg0->unk58;
        timer_countUp(&arg0->unk58);
        for (p = D_80801320_chquicksandbaddy; p != D_80801370_chquicksandbaddy; p += 2) {
            if (p[0] < arg0->unk58 && CQ_F32(arg0, 0x28) <= p[0]) {
                if (p[1] == -1.0f) {
                    func_800F7B9C(character_getActiveIndex(), 0x26);
                } else if (p[1] == -2.0f) {
                    func_800FC660(0xB, arg0->position, 0xBB80190);
                } else {
                    func_800C4140(((u32)(p[1] * 1023.0f) << 21) + 0x1B5DB2, arg0->position, 0xBB80190);
                }
                break;
            }
        }
        break;
    case 6:
        if (func_80101E14(arg0, 0.09f)) {
            func_80101EE4(arg0, 0.91f);
            func_80102424(arg0, 7);
        }
        break;
    case 7:
        if (func_80101DDC(arg0)) {
            CQ_F32(arg0, 0x28) = rand_fBounded(20.0f, 30.0f);
            func_80102424(arg0, 1);
        }
        break;
    }
    if (D_808012A4_chquicksandbaddy[arg0->unk70_10].unk0 == 0x1E4) {
        arg0->unk64_16 = 1;
        if (func_80101E14(arg0, 0.07f) || func_80101E14(arg0, 0.92f)) {
            height = func_800C6920((s32)arg0->position, 500.0f, -500.0f, 0) + arg0->unk54;
            func_80800FC8_chquicksandbaddy((Actor *)arg0->position, height, 5);
            arg0->position[1] = height;
            chquicksandbaddy_entrypoint_0(NULL, (s32)arg0->position);
        } else if (0.2f < func_80101F24(arg0) && func_80101F24(arg0) < 0.55f) {
            if (rand_f() < 0.5f) {
                _subaddieskeleton_entrypoint_0(arg0, 0x4D, sp3C);
                func_80800FC8_chquicksandbaddy((Actor *)sp3C,
                                               func_800C6920((s32)sp3C, 500.0f, -500.0f, 0) + arg0->unk54, 1);
            }
        }
    } else {
        arg0->unk64_16 = 0;
    }
}
#endif

f32 func_80800CC0_chquicksandbaddy(Actor *arg0)
{
    f32 ret;

    ret = func_800C6920((s32)arg0->position, 500.0f, -500.0f, 0) + arg0->unk54;
    return ret;
}

s32 func_80800CFC_chquicksandbaddy(Actor *arg0, f32 *arg1, f32 *arg2)
{
    f32 sp1C[3];

    if (!arg0->unk64_20) {
        return 0;
    }
    if (4000000.0f < ml_vec3f_distance_sq(arg1, arg2)) {
        return 0;
    }
    if (500.0f < mlAbsF(arg2[1] - arg1[1])) {
        return 0;
    }
    if (func_800C6A7C(arg1, arg2, sp1C, 0)) {
        return 0;
    }
    return 1;
}

s32 func_80800DBC_chquicksandbaddy(Actor *arg0)
{
    f32 coords[3];
    Actor *arr[0x14];
    s32 count;
    s32 i;
    f32 d1;

    if (!func_8010C500(arg0)) {
        return 0;
    }
    if (func_800F55D0(character_getActiveIndex()) != 0) {
        return 0;
    }
    if (!func_800F6E00(character_getActiveIndex())) {
        return 0;
    }
    if (!character_isStable(character_getActiveIndex())) {
        return 0;
    }
    count = _subaddiefind_entrypoint_4(0x1EF, arr, 0x14);
    character_getCoords(character_getActiveIndex(), coords);
    for (i = 0; i < count; i++) {
        if (arg0 == arr[i]) {
            continue;
        }
        if (arg0->unk70_25 != arr[i]->unk70_25) {
            continue;
        }
        d1 = ml_vec3f_distance_sq(coords, arg0->position);
        if (ml_vec3f_distance_sq(coords, arr[i]->position) < d1) {
            return 0;
        }
    }
    return (u32)timer_reachedZero_dupe(&arg0->unk58) < 1;
}

void chquicksandbaddy_entrypoint_0(Actor *arg0, s32 arg1)
{
    void *sp24;

    if (rand_f() < 0.75f) {
        if (func_808010A0_chquicksandbaddy(D_80801390_chquicksandbaddy)) {
            if (func_8001210C(3)) {
                sp24 = (void *)func_800B53A4(1);
                func_800BABB8((s32)sp24, (void *)arg1, NULL, 2.0f, D_80801370_chquicksandbaddy);
                func_800BAB80((s32)sp24, D_80801390_chquicksandbaddy);
                func_800BA22C((s32)sp24, 1);
            }
        }
    }
}

void func_80800FC8_chquicksandbaddy(Actor *arg0, f32 arg1, s32 arg2)
{
    s32 temp;

    if (func_808010A0_chquicksandbaddy(D_808013D4_chquicksandbaddy)) {
        temp = func_800B53A4(arg2);
        func_800BABB8(temp, arg0, arg0, 1.0f, D_80801394_chquicksandbaddy);
        if (arg2 >= 2) {
            func_800BA714(temp, 0x32, 0x64);
        }
        func_800BAB80(temp, D_808013D4_chquicksandbaddy);
        func_800BA4D0(temp, (s16)(s32)arg1);
        func_800BA544(temp, (s32)&_chquicksandbaddy_entrypoint_0);
        func_800BA22C(temp, arg2);
    }
}

s32 func_808010A0_chquicksandbaddy(u8 *arg0)
{
    switch (map_getCurrent()) {
    case 0xB9:
    case 0xC4:
        arg0[0] = 0xC8;
        arg0[1] = 0xA0;
        arg0[2] = 0x32;
        return 1;
    case 0x100:
    case 0x10F:
    case 0x15C:
        arg0[0] = 0xB4;
        arg0[1] = 0xB4;
        arg0[2] = 0xB4;
        return 1;
    case 0x106:
        arg0[0] = 0x32;
        arg0[1] = 0xA0;
        arg0[2] = 0x32;
        return 1;
    }
    return 0;
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/quicksandbaddy/func_80801154_chquicksandbaddy.s")
#else
// NONMATCHING: register allocation, one stack slot, delay-slot filling
s32 func_80801154_chquicksandbaddy(Actor *arg0, f32 *arg1)
{
    f32 *mem;
    f32 *base;
    s32 best;
    s32 i;
    f32 bestDist;
    f32 dist;

    mem = actor_getAdditionalMem(arg0, 1);
    if (mem == NULL) {
        return -1;
    }
    base = mem;
    best = -1;
    bestDist = 0.0f;
    for (i = 0; i < 3; i++) {
        if (ml_vec3f_is_not_zero(mem)) {
            if (best != -1) {
                dist = ml_vec3f_distance_sq(arg0->position, mem);
                if (dist < bestDist) {
                    bestDist = dist;
                    best = i;
                }
            } else {
                bestDist = ml_vec3f_distance_sq(arg0->position, mem);
                best = i;
            }
        }
        mem += 3;
    }
    if (best != -1) {
        ml_vec3f_copy(arg1, (f32 *)((u8 *)base + best * 12));
    }
    return best;
}
#endif

extern ActorData D_808013D8_chquicksandbaddy;
ActorData* chquicksandbaddy_entrypoint_1()
{
    return &D_808013D8_chquicksandbaddy;
}
