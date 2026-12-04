#include "common.h"

void ml_vec3f_copy(f32[3], f32[3]);
void ml_vec3f_sum(f32[3], f32[3], f32[3]);
void ml_vec3f_apply_scale(f32 *, s32);
f32 ml_map_f(f32, f32, f32, f32, f32);
void func_800F1988(f32 *, f32 *, f32 *);
f32 func_800F554C(s32);
void func_800F5680(s32, f32 *);
void *asset_load(s32);
void *func_800DE448(f32 *, f32 *, f32, f32 *, s32);
void func_800DF830(s32);

extern f32 D_801255D0;
extern s32 D_8011A2F8;
extern s32 D_8011A350;
extern s16 D_8011A2E0[];

s32 map_getCurrent(void);
void func_8010A800(Actor *, s32);
s32 func_800A9C98(void);
u8 func_800A9CD0(void);
u8 func_800BCC84(void);
s32 func_800D3948(void);
s32 func_800A946C(void);
s32 func_800F6438(u32);
s32 func_800F6640(s32);
s32 func_800F6E80(s32);
s32 func_800F55FC(s32);
s32 func_800F65D0(s32);
s32 bs_getSplitStatus();
s32 character_getTransform(s32);
s32 _character_findCharOfTransform(s32);
void character_getCoords(s32, f32 *);
f32 character_getGroundHeight(s32);
void func_800A5DB0(Actor *);
void func_800A6B24(Actor *);
f32 func_800F5BC4(s32, f32 *);
void ml_vec3f_add(f32[3], f32[3]);
void ml_vec3f_clear(f32[3]);
void ml_vec3f_assign_value(f32[3], f32, f32, f32);
void ml_getdiff_vec3f(f32 *, f32 *, f32 *);
s32 func_800C8760(s32, s32);
s32 func_800C878C(s32, s32, s32);
u8 func_800C89A8(s32);
void func_800C8800(s32, f32 *);
void func_800C8898(s32, f32 *);
s32 func_800A69F0(Actor *, f32 *, f32 *, s32);
f32 sqrtf(f32);

typedef struct {
    u8 pad0[0x76];
    u16 unk76_7 : 9;
    u16 unk76_0 : 7;
} ActorHalf76;

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core2/1E7F6A0/func_800A5DB0.s")
#else
// NONMATCHING: only stack slot offsets / frame size differ (0x68 vs 0x60) plus `li` vs `move` for 0
void func_800A5DB0(Actor *arg0)
{
    f32 *pos;
    f32 sp34;
    f32 sp38[3];
    f32 sp44;
    f32 scale;
    f32 sp4C[3];
    f32 sp58[3];

    pos = arg0->position;
    ml_vec3f_copy(sp58, pos);
    sp44 = *(f32 *)&arg0->actorData[3];
    sp34 = ml_map_f(sp58[1] - sp44, 0.0f, 300.0f, 0.43f, D_801255D0);
    sp58[1] = sp44;
    scale = func_800F554C(((ActorHalf76 *)arg0)->unk76_7) * (sp34 * arg0->unk58);
    func_800F5680(((ActorHalf76 *)arg0)->unk76_7, sp38);
    func_800F1988(sp38, &arg0->rotation[0], &arg0->rotation[1]);
    sp4C[0] = arg0->rotation[0];
    sp4C[1] = arg0->rotation[1];
    sp4C[2] = 0.0f;
    ml_vec3f_apply_scale(sp38, 0);
    ml_vec3f_sum(pos, sp58, sp38);
    func_800DF830(3);
    func_800DE448(pos, sp4C, scale, NULL, asset_load(0x637));
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core2/1E7F6A0/func_800A5EC4.s")
#else
// NONMATCHING: register allocation, scheduling and frame size only; same instructions and constants
void func_800A5EC4(Gfx **arg0, void *arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6)
{
    Gfx *gfx;
    Gfx *p;
    s32 width;
    s32 limit;
    s32 row;
    s32 end;
    s32 next;
    s32 xhi;
    s32 whi;
    s32 tile;

    gfx = *arg0;
    if (arg4 == 0) {
        return;
    }
    width = (arg4 + 0xF) & 0xFFF0;
    if (arg5 == 0) {
        return;
    }
    limit = 0x1000 / width;
    p = gfx++;
    p->words.w0 = 0xDE000000;
    p->words.w1 = (u32)(&D_8011A2F8 - 0x80000000);
    p = gfx++;
    p->words.w0 = 0xF9000000;
    p->words.w1 = 1;
    p = gfx++;
    p->words.w0 = 0xFA000000;
    p->words.w1 = ((arg6 << 7) / 0xFF) & 0xFF;
    p = gfx++;
    p->words.w0 = 0xFD48012F;
    p->words.w1 = osVirtualToPhysical(arg1);
    tile = 0xF5480000 | ((((width + 7) >> 3) & 0x1FF) << 9);
    p = gfx++;
    p->words.w0 = tile;
    p->words.w1 = 0x07080200;
    p = gfx++;
    p->words.w0 = tile;
    p->words.w1 = 0x00080200;
    xhi = ((arg2 * 4) & 0xFFF) << 12;
    whi = (((arg2 + width - 1) * 4) & 0xFFF) << 12;
    row = arg3;
    end = arg3 + arg5;
    while (row < end) {
        if (end - row < limit) {
            limit = end - row;
        }
        next = row + limit;
        p = gfx++;
        p->words.w0 = 0xE6000000;
        p->words.w1 = 0;
        p = gfx++;
        p->words.w0 = 0xF4000000 | xhi | ((row * 4) & 0xFFF);
        p->words.w1 = 0x07000000 | whi | (((next - 1) * 4) & 0xFFF);
        p = gfx++;
        p->words.w0 = 0xF2000000 | xhi | ((row * 4) & 0xFFF);
        p->words.w1 = whi | (((next - 1) * 4) & 0xFFF);
        p = gfx++;
        p->words.w0 = 0xE4000000 | (((arg2 + width) * 4 & 0xFFF) << 12) | ((next * 4) & 0xFFF);
        p->words.w1 = 0xE4000000 | xhi | ((row * 4) & 0xFFF);
        p = gfx++;
        p->words.w0 = 0xE1000000;
        p->words.w1 = (arg2 << 21) | ((row << 5) & 0xFFFF);
        p = gfx++;
        p->words.w0 = 0xF1000000;
        p->words.w1 = 0x04000400;
        row = next;
    }
    p = gfx++;
    p->words.w0 = 0xDE000000;
    p->words.w1 = (u32)(&D_8011A350 - 0x80000000);
    *arg0 = gfx;
}
#endif

typedef struct {
    s32 unk0;
    s32 unk4;
    s32 unk8;
    s32 unkC;
} Struct4_8011A380;

extern Struct4_8011A380 D_8011A380;
extern Struct4_8011A380 D_8011A390;
void func_800DF580(s32 *, s32 *);

void func_800A61D4(void)
{
    Struct4_8011A380 sp28;
    Struct4_8011A380 sp18;

    sp28 = D_8011A380;
    sp18 = D_8011A390;
    func_800DF580((s32 *)&sp28, (s32 *)&sp18);
    func_800DF830(3);
}

#pragma GLOBAL_ASM("asm/nonmatchings/core2/1E7F6A0/func_800A6250.s")

extern f32 D_801255DC;
extern f32 D_801255E0;
f32 mlAbsF(f32);
void ml_vec3f_translate_scale(f32 *, f32 *, f32);
s32 func_800C6A7C(f32 *, f32 *, f32 *, s32);
void func_800A6250(Actor *, f32 *, f32 *, f32 *, s32);
#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core2/1E7F6A0/func_800A69F0.s")
#else
// NONMATCHING: flag byte temp register t0/t1 vs t1/t2 only
s32 func_800A69F0(Actor *arg0, f32 *arg1, f32 *arg2, s32 arg3)
{
    f32 sp3C[3];
    f32 sp38;
    f32 sp2C[3];

    ml_vec3f_copy(arg1, arg0->position);
    sp38 = *(f32 *)((u8 *)arg0 + 0x24);
    if ((mlAbsF(arg1[1] - sp38) < D_801255DC) || (D_801255E0 < arg2[1])) {
        func_800F5680(((ActorHalf76 *)arg0)->unk76_7, sp3C);
        arg1[1] = sp38;
        func_800A6250(arg0, arg1, sp3C, arg2, arg3);
    } else {
        ml_vec3f_copy(sp2C, arg1);
        ml_vec3f_translate_scale(arg1, arg2, -2000.0f);
        if (func_800C6A7C(sp2C, arg1, sp3C, 0x20020) == 0) {
            return 1;
        }
        func_800A6250(arg0, arg1, sp3C, arg2, arg3);
    }
    ((u8 *)arg0)[0x7E] |= 0x10;
    return 1;
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core2/1E7F6A0/func_800A6B24.s")
#else
// NONMATCHING: logic matches; last build had stack layout of vec temps, f-reg order and s-reg count different (last edit unbuilt)
void func_800A6B24(Actor *arg0)
{
    f32 spBC[3];
    f32 sp98[3];
    f32 sp8C[3];
    f32 spA4[6];
    f32 sp78[5];
    f32 sp6C[3];
    s32 iter;
    s32 count;
    f32 radius;
    f32 dist;
    f32 scale;
    s32 color;

    if (2000.0f < arg0->position[1] - *(f32 *)&arg0->actorData[3]) {
        return;
    }
    radius = func_800F5BC4(((ActorHalf76 *)arg0)->unk76_7, spBC);
    ml_vec3f_add(spBC, arg0->position);
    count = 0;
    iter = func_800C8760(0, 1);
    if (iter != 0) {
    do {
        color = 0xFF;
        if (!(func_800C89A8(iter) & 8)) {
            func_800C8800(iter, sp98);
            func_800C8898(iter, sp8C);
            ml_getdiff_vec3f(spA4, sp98, spBC);
            dist = sqrtf(spA4[0] * spA4[0] + spA4[1] * spA4[1] + spA4[2] * spA4[2]);
            if (dist != 0.0f && !(sp8C[1] + radius <= dist)) {
                scale = -1.0f / dist;
                spA4[0] = -(spA4[0] * scale);
                spA4[2] = -(spA4[2] * scale);
                spA4[1] = spA4[1] * -scale;
                dist -= radius;
                if (sp8C[0] < dist) {
                    color = (s32)((1.0f - (dist - sp8C[0]) * sp8C[2]) * 255.0f);
                }
                func_800A69F0(arg0, sp98, spA4, color);
                count++;
            }
        }
        iter = func_800C878C(iter, 0, 1);
    } while (iter != 0 && count < 2);
    }
    if (count == 0) {
        ml_vec3f_clear(sp78);
        ml_vec3f_assign_value(sp6C, 0.0f, 0.0f, 1.0f);
        func_800A69F0(arg0, sp78, sp6C, 0xFF);
    }
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core2/1E7F6A0/func_800A6DAC.s")
#else
// NONMATCHING: one branch-likely delay slot (lw ra vs lhu a0) only
void func_800A6DAC(Actor *arg0, s32 arg1)
{
    if (!func_800F6438(((ActorHalf76 *)arg0)->unk76_7)) {
        return;
    }
    if (!func_800F6640(((ActorHalf76 *)arg0)->unk76_7)) {
        return;
    }
    if (!func_800F6E80(((ActorHalf76 *)arg0)->unk76_7)) {
        return;
    }
    if (func_800F55FC(((ActorHalf76 *)arg0)->unk76_7) & 0x80000000) {
        return;
    }
    if (func_800F65D0(((ActorHalf76 *)arg0)->unk76_7) != 0) {
        goto tail;
    }
    if (!arg0->unk74_30) {
        return;
    }
    if (bs_getSplitStatus() < 2) {
        goto tail;
    }
    if (character_getTransform(((ActorHalf76 *)arg0)->unk76_7) != 0xB) {
        goto tail;
    }
    if (_character_findCharOfTransform(0x11) == -1) {
        return;
    }
tail:
    character_getCoords(((ActorHalf76 *)arg0)->unk76_7, arg0->position);
    *(f32 *)&arg0->actorData[3] = character_getGroundHeight(((ActorHalf76 *)arg0)->unk76_7);
    if (arg0->unk64_20) {
        func_800A5DB0(arg0);
    } else {
        func_800A6B24(arg0);
    }
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core2/1E7F6A0/func_800A6EF4.s")
#else
// NONMATCHING: only t-register numbers and one stack slot (32 vs 36) differ
void func_800A6EF4(Actor *arg0)
{
    s32 map;
    s32 i;

    map = map_getCurrent();
    func_8010A800(arg0, 5);
    ((u8 *)arg0)[0x74] &= ~0x20;
    arg0->unk58 = 1.0f;
    i = 0;
    while (D_8011A2E0[i] != -1) {
        if (D_8011A2E0[i] == map) {
            ((u8 *)arg0)[0x74] |= 0x20;
            break;
        }
        i++;
    }
    if (!(func_800A9C98() != 0 && func_800A9CD0() != 2) && func_800BCC84() == 0 && func_800D3948() == 0 && func_800A946C() < 2) {
        return;
    }
    ((u8 *)arg0)[0x74] |= 0x20;
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core2/1E7F6A0/func_800A6FF0.s")
#else
// NONMATCHING: only t-register numbers and the placement of the two `sb` stores differ
typedef struct {
    u8 pad0[0x65];
    u8 unk65_0 : 3;
    u8 unk65_4 : 1;
} ActorBytes65;

typedef struct {
    u8 pad0[0x74];
    u8 unk74_7 : 1;
    u8 unk74_6 : 1;
} ActorBytes74;

typedef struct {
    u8 pad0[0x74];
    u32 unk74_31 : 1;
    u32 unk74_30 : 1;
    u32 unk74_29 : 1;
} ActorBit74;

void character_getCoords(s32, f32 *);
f32 character_getGroundHeight(s32);
s32 func_800F8874(s32);

void func_800A6FF0(Actor *arg0)
{
    f32 temp_f0;
    s32 idx;

    character_getCoords(arg0->unk74_7, arg0->position);
    temp_f0 = character_getGroundHeight(arg0->unk74_7);
    idx = arg0->unk74_7;
    *(f32 *)((u8 *)arg0 + 0x24) = temp_f0;
    ((ActorBytes65 *)arg0)->unk65_4 = ((ActorBit74 *)arg0)->unk74_29;
    ((ActorBytes74 *)arg0)->unk74_6 = func_800F8874(idx);
}
#endif

void func_800F7364(s32);

void func_800A7088(Actor *arg0)
{
    func_800F7364(arg0->unk74_7);
}

void func_800A70B0()
{
    func_800FFA88();
}

Actor *func_80106790(Unk80132ED0 *);

void func_800A70D0(s32 arg0, s32 arg1)
{
    Actor *temp_v0;

    temp_v0 = func_80106790((Unk80132ED0 *)arg0);
    temp_v0->unk74_7 = arg1;
}

void func_800A7108(s32 arg0, f32 arg1)
{
    Actor *temp_v0;

    temp_v0 = func_80106790((Unk80132ED0 *)arg0);
    temp_v0->unk58 = arg1;
}

void func_800A7130(s32 arg0, s32 arg1)
{
    Actor *temp_v0;

    temp_v0 = func_80106790((Unk80132ED0 *)arg0);
    temp_v0->unk64_16 = arg1;
}

extern ActorData D_8011A3A0;

ActorData* func_800A7168(void)
{
    return &D_8011A3A0;
}
