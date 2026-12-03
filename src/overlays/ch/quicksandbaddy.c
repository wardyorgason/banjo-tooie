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

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/quicksandbaddy/func_80800140_chquicksandbaddy.s")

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
