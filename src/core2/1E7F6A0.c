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

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core2/1E7F6A0/func_800A6250.s")
#else
// NONMATCHING: arg0 kept in s1 (frame 0x260 vs 0x250), f-reg/operand order and scheduling differ; same calls, offsets and constants
typedef struct {
    f32 m[4][4];
} Local800A6250Mtx;

typedef struct {
    s32 flag;
    s32 pad4;
    s32 maxX;
    s32 maxY;
    s32 minX;
    s32 minY;
    s32 pad18[3];
    f32 fmaxX;
    f32 fmaxY;
    f32 fminX;
    f32 fminY;
} Local800A6250Rect;

extern f32 D_801255D4;
extern f32 D_801255D8;
void *character_getPlayerState(s32);
s32 _bapreload_entrypoint_1(s32, s32 *);
void *func_80092B04(void *, s32);
void func_800F274C(Local800A6250Mtx *);
f32 ml_vec3f_dot_product(f32 *, f32 *);
f32 func_80013A7C(f32);
void ml_vec3f_cross_product(f32 *, f32 *, f32 *);
void func_800F254C(Local800A6250Mtx *, f32 *, f32);
void func_800F23D0(Local800A6250Mtx *, f32 *, f32 *);
void func_80019CD4(void);
f32 func_80092BE8(void *);
f32 func_8009BFCC(void *);
f32 baroll_get(void *);
void mlMtxRotYaw(f32);
void mlMtxRotPitch(f32);
void mlMtxRotRoll(f32);
void mlMtxGet(Local800A6250Mtx *);
void func_800F27D4(Local800A6250Mtx *, Local800A6250Mtx *, Local800A6250Mtx *);
s32 func_8008CA74(void *);
void func_800DF41C(s32);
s32 *func_800DF330(void);
void *func_800B27E0(void *);
s32 func_80092E80(void *);
s32 func_800AE708(s32, void *, s32 *, void *);
void func_800DF72C(s32);
void func_800A06E8(void *);
void func_800DF540(Local800A6250Mtx *);
void *func_8001575C(void);
f32 func_80092BDC(void *);
s32 func_80092738(void *);
void _babackpack_entrypoint_2(void *);
f32 _babackpack_get_scale(void *);
s32 _babackpack_entrypoint_1(void *);
GraphicsBuffers *graphics_getGraphicsBuffer(void);
void func_800E7CF4(Gfx **);
s32 func_800B2840(void *);
f32 func_800B2354(s32);
void func_800E4190(f32 *, f32 *, s32 *);
void func_800A5EC4(Gfx **, void *, s32, s32, s32, s32, s32);

void func_800A6250(Actor *arg0, f32 *arg1, f32 *arg2, f32 *arg3, s32 arg4)
{
    Local800A6250Mtx sp210;
    Local800A6250Mtx sp168;
    Local800A6250Mtx sp1D0;
    f32 sp1AC[3];
    f32 vecs[8][3];
    f32 sp88[16];
    Local800A6250Rect rect;
    void *player;
    void *asset;
    void *asset2;
    s32 sp1BC;
    s32 *s0p;
    void *v160;
    void *v15C;
    GraphicsBuffers *gb;
    Gfx *p;
    Gfx **gfxp;
    f32 dot;
    f32 inv;
    f32 f20;
    f32 scale;
    f32 minX;
    f32 maxX;
    f32 minY;
    f32 maxY;
    f32 x;
    f32 y;
    f32 *q;
    f32 *v;
    f32 *vend;
    s32 i;
    s32 j;
    s32 k;
    s32 idx;

    player = character_getPlayerState(((ActorHalf76 *)arg0)->unk76_7);
    asset = asset_load(_bapreload_entrypoint_1(character_getTransform(((ActorHalf76 *)arg0)->unk76_7), &sp1BC));
    asset2 = func_80092B04(player, 0);
    func_800F274C(&sp210);
    dot = ml_vec3f_dot_product(arg3, arg2);
    if (dot < D_801255D4) {
        return;
    }
    if (dot < D_801255D8) {
        f20 = func_80013A7C(D_801255D8);
        ml_vec3f_cross_product(sp1AC, arg2, arg3);
        func_800F254C(&sp168, sp1AC, f20);
        func_800F23D0(&sp168, arg3, arg2);
        dot = ml_vec3f_dot_product(arg3, arg2);
    }
    inv = 1.0f / dot;
    sp210.m[0][0] = 1.0f - arg3[0] * arg2[0] * inv;
    sp210.m[0][1] = arg3[1] * -arg2[0] * inv;
    sp210.m[0][2] = arg3[2] * -arg2[0] * inv;
    sp210.m[1][0] = arg3[0] * -arg2[1] * inv;
    sp210.m[1][1] = 1.0f - arg3[1] * arg2[1] * inv;
    sp210.m[1][2] = arg3[2] * -arg2[1] * inv;
    sp210.m[2][0] = arg3[0] * -arg2[2] * inv;
    sp210.m[2][1] = arg3[1] * -arg2[2] * inv;
    sp210.m[2][2] = 1.0f - arg3[2] * arg2[2] * inv;
    func_80019CD4();
    mlMtxRotYaw(func_80092BE8(player));
    mlMtxRotPitch(func_8009BFCC(player));
    mlMtxRotRoll(baroll_get(player));
    mlMtxGet(&sp1D0);
    func_800F27D4(&sp1D0, &sp210, &sp210);
    if (asset != asset2) {
        if (sp1BC != 0) {
            func_800DF41C(func_8008CA74(player));
        } else {
            s0p = func_800DF330();
            v160 = func_800B27E0(asset2);
            v15C = func_800B27E0(asset);
            if (*s0p != 0) {
                func_800AE708(func_80092E80(player), v160, s0p, v15C);
                func_800DF72C(*s0p);
            }
        }
    } else {
        func_800DF72C(func_80092E80(player));
    }
    func_800A06E8(player);
    func_800DF540(&sp210);
    func_800A61D4();
    gb = graphics_getGraphicsBuffer();
    p = gb->gfx++;
    p->words.w0 = 0xE7000000;
    p->words.w1 = 0;
    p = gb->gfx++;
    p->words.w0 = 0xFF48012F;
    p->words.w1 = (u32)func_8001575C() + 0x80000000;
    p = gb->gfx++;
    p->words.w0 = 0xE3000800;
    p->words.w1 = 0;
    p = gb->gfx++;
    p->words.w0 = 0xE3000A01;
    p->words.w1 = 0x300000;
    p = gb->gfx++;
    p->words.w0 = 0xF7000000;
    p->words.w1 = 0xFFFEFFFE;
    p = gb->gfx++;
    p->words.w0 = 0xE200001C;
    p->words.w1 = 0;
    p = gb->gfx++;
    p->words.w0 = 0xF64BC38C;
    p->words.w1 = 0;
    func_800DE448(arg1, 0, func_80092BDC(player), 0, (s32)asset);
    if (func_80092738(player) != 0) {
        _babackpack_entrypoint_2(player);
        func_800DF540(&sp210);
        func_800A61D4();
        scale = _babackpack_get_scale(player);
        func_800DE448(arg1, 0, scale, 0, _babackpack_entrypoint_1(player));
    }
    gb = graphics_getGraphicsBuffer();
    gfxp = (Gfx **)gb;
    p = gb->gfx++;
    p->words.w0 = 0xE7000000;
    p->words.w1 = 0;
    func_800E7CF4((Gfx **)gb);
    scale = func_800B2354(func_800B2840(asset));
    scale = func_80092BDC(player) * scale;
    for (i = 0; i < 2; i++) {
        for (j = 0; j < 2; j++) {
            for (k = 0; k < 2; k++) {
                idx = i * 4 + j * 2 + k;
                vecs[idx][0] = (i ? -1.0f : 1.0f) * scale;
                vecs[idx][1] = (j ? 0.0f : 1.0f) * scale;
                vecs[idx][2] = (k ? -1.0f : 1.0f) * scale;
            }
        }
    }
    for (v = vecs[0], vend = vecs[8]; v < vend; v += 3) {
        func_800F23D0(&sp210, v, v);
        ml_vec3f_add(v, arg1);
    }
    q = sp88;
    for (v = vecs[0]; q < (f32 *)vecs; v += 3, q += 2) {
        func_800E4190(v, q, &rect.flag);
        if (rect.flag == 0) {
            return;
        }
    }
    minX = sp88[0];
    minY = sp88[1];
    maxX = minX;
    maxY = minY;
    for (q = sp88 + 2; q != sp88 + 16; q += 2) {
        x = q[0];
        if (x < minX) {
            minX = x;
        } else if (maxX < x) {
            maxX = x;
        }
        y = q[1];
        if (y < minY) {
            minY = y;
        } else if (maxY < y) {
            maxY = y;
        }
    }
    if (minX < 0.0f) {
        minX = 0.0f;
    }
    if (304.0f < minX) {
        minX = 304.0f;
    }
    rect.minX = (s32)minX;
    if (maxX < 0.0f) {
        maxX = 0.0f;
    }
    if (304.0f < maxX) {
        maxX = 304.0f;
    }
    rect.maxX = (s32)maxX;
    if (minY < 0.0f) {
        minY = 0.0f;
    }
    if (228.0f < minY) {
        minY = 228.0f;
    }
    rect.minY = (s32)minY;
    if (maxY < 0.0f) {
        maxY = 0.0f;
    }
    if (228.0f < maxY) {
        maxY = 228.0f;
    }
    rect.maxY = (s32)maxY;
    rect.fmaxX = maxX;
    rect.fminX = minX;
    rect.fmaxY = maxY;
    rect.fminY = minY;
    func_800A5EC4(gfxp, func_8001575C(), rect.minX, rect.minY, rect.maxX - rect.minX, rect.maxY - rect.minY, arg4);
}
#endif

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
        ml_vec3f_assign_value(sp6C, 0.0f, 1.0f, 0.0f);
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
