#include "common.h"

extern u32* func_80100074(Actor*, u32, u32);
extern void func_80102B6C(Actor*, f32);
extern void func_80102B2C(Actor*, f32);
extern s32 func_8010B990(Actor*, s32);
extern void func_800EEC30(f32*, f32, f32, f32);
extern void ml_vec3f_add(f32*, f32*);
extern s32 func_800CC338(f32*, s32, s32);
extern f32* func_800CC63C(s32, s32);
extern void ml_vec3f_copy(f32[3], f32[3]);
extern f32 rand_fBounded(f32, f32);

extern s32 rand_iBounded(s32, s32);
extern void ml_translateAngleDist_3D(f32[3], f32, f32, f32);
extern void* actor_getAdditionalMem(Actor*, u32);

extern void func_800F18FC(f32*, f32*, f32*);
extern f32 func_800F1DCC(f32, f32);
extern f32 func_800F1DF4(f32*, f32*);
extern f32 func_800F1828(f32*, f32*);
extern f32 mlAbsF(f32);
extern void activePlayer_getCoords(f32*);
extern void func_8008FFBC(f32*);
extern f32 time_getDelta(void);
extern s32 func_8001210C(s32);
extern void ml_vec3f_sum(f32*, f32*, f32*);
extern s32 position_isWithinRangeOf(f32*, f32, f32*);
extern f32 rand_f(void);

typedef struct {
    /* 0x00 */ f32 pos[3];
    /* 0x0C */ f32 rot[3];
    /* 0x18 */ f32 unk18;
    /* 0x1C */ f32 unk1C;
    /* 0x20 */ f32 unk20;
    /* 0x24 */ f32 unk24;
    /* 0x28 */ f32 unk28;
    /* 0x2C */ u8 unk2C;
    /* 0x2D */ u8 pad2D[3];
} Fish_80800000;

void func_80800000_chlagoonfish(Actor* arg0)
{
    Fish_80800000* p;
    s32 i;

    func_80100074(arg0, 0, arg0->unk6C_0 * 0x30);
    p = actor_getAdditionalMem(arg0, 0);
    for (i = 0; i < arg0->unk6C_0; i++) {
        ml_vec3f_copy(p->pos, arg0->position);
        ml_translateAngleDist_3D(p->pos, rand_fBounded(-45.0f, 45.0f), rand_fBounded(180.0f, 360.0f), rand_fBounded(50.0f, 250.0f));
        p->unk24 = rand_fBounded(arg0->scale * 0.4f, arg0->scale);
        p->unk2C = rand_iBounded(0, 3);
        p->unk18 = rand_fBounded(-400.0f, 400.0f);
        p->unk1C = rand_fBounded(-400.0f, 400.0f);
        p->unk20 = rand_fBounded(-400.0f, 400.0f);
        p->unk28 = 400.0f;
        p++;
    }
}

void func_80800A44_chlagoonfish(Actor*, s32);

void func_808001A0_chlagoonfish(Actor* arg0)
{
    s32 idx;

    idx = arg0->unk74_7;
    if (idx < 0x33) {
        actor_mark_delete(arg0);
        return;
    }
    arg0->unk6C_0 = idx - 0x32;
    func_80800000_chlagoonfish(arg0);
    func_80800A44_chlagoonfish(arg0, 1);
    *(f32 *)((u8 *)arg0 + 0x24) = arg0->scale * 600.0f;
    *(f32 *)((u8 *)arg0 + 0x34) = (f32)_subaddiesect_entrypoint_1(arg0);
}


void func_80800240_chlagoonfish(arg0) Actor* arg0;
{
    func_80100074(arg0, 0, 0);
}

void func_80800264_chlagoonfish()
{
    func_80800240_chlagoonfish();
}

void func_80800284_chlagoonfish(Actor* arg0)
{
    func_80102B6C(arg0, 2.0f);
    func_80102B2C(arg0, 2.0f);
    if (func_8010B990(arg0, 0x500106) & 0x24) {
        if (arg0->unk70_10 != 2) {
            func_80800A44_chlagoonfish(arg0, 2);
        }
    }
}

s32 func_808002F8_chlagoonfish(Actor* arg0)
{
    f32 sp24[3];
    s32 ret;

    func_800EEC30(sp24, arg0->rotation[0], arg0->rotation[1], 200.0f);
    ml_vec3f_add(sp24, arg0->position);
    ret = func_800CC338(sp24, arg0->unk70_25 - 1, arg0->unk70_4 - 1);
    if (ret != -1) {
        arg0->unk70_4 = ret + 1;
        return 1;
    }
    return 0;
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/lagoon/fish/func_8080038C_chlagoonfish.s")
#else
// NONMATCHING: floats from .rodata not R_80800B54..B60 (earlier float fn still a pragma); stack slots off by 4-8; commutative add.s/mul.s order
void func_8080038C_chlagoonfish(Actor* arg0)
{
    Fish_80800000* p;
    f32 vec[3];
    f32 sum;
    f32 dt;
    s32 q;
    f32 ang[3];
    f32 tmp[3];
    f32 f;
    s32 i;

    if (actor_getAdditionalMem(arg0, 0) == NULL) {
        func_80800000_chlagoonfish(arg0);
    }
    switch (arg0->unk70_10) {
    case 1:
        func_80800284_chlagoonfish(arg0);
        if (!func_808002F8_chlagoonfish(arg0)) {
            func_80800A44_chlagoonfish(arg0, 2);
        } else if (600.0f * arg0->scale < *(f32*)((u8*)arg0 + 0x24)) {
            *(f32*)((u8*)arg0 + 0x24) = *(f32*)((u8*)arg0 + 0x24) - 5.0f * arg0->scale;
        }
        if (rand_f() < 0.2f) {
            arg0->unk50 = arg0->unk50 + rand_fBounded(-15.0f, 15.0f);
        }
        if (rand_f() < 0.2f) {
            arg0->unk54 = arg0->unk54 + rand_fBounded(-15.0f, 15.0f);
        }
        break;
    case 2:
        arg0->unk54 = func_800F1DF4(arg0->position, (f32*)arg0->actorData);
        arg0->unk50 = func_800F1828(arg0->position, (f32*)arg0->actorData);
        func_80800284_chlagoonfish(arg0);
        if (position_isWithinRangeOf((f32*)arg0->actorData, 200.0f, arg0->position)) {
            if (func_808002F8_chlagoonfish(arg0)) {
                func_80800A44_chlagoonfish(arg0, 1);
            }
        } else if (600.0f * arg0->scale < *(f32*)((u8*)arg0 + 0x24)) {
            *(f32*)((u8*)arg0 + 0x24) = *(f32*)((u8*)arg0 + 0x24) - 15.0f * arg0->scale;
        }
        break;
    }

    dt = time_getDelta();
    q = func_8001210C(1);
    p = actor_getAdditionalMem(arg0, 0);
    func_8008FFBC(vec);
    sum = mlAbsF(vec[1]) + mlAbsF(vec[0]) + mlAbsF(vec[2]);
    activePlayer_getCoords(vec);

    for (i = 0; i < arg0->unk6C_0; i++) {
        ml_translateAngleDist_3D(p->pos, p->rot[0], p->rot[1], p->unk28 * dt);
        if ((q != 0 && (i & 1) != 0) || (q == 0 && (i & 1) == 0)) {
            if (position_isWithinRangeOf(p->pos, sum * 0.5f, vec)) {
                func_800F18FC(vec, p->pos, ang);
                if (p->unk28 < 400.0f * arg0->scale) {
                    p->unk28 = p->unk28 + 50.0f * arg0->scale;
                }
            } else {
                ml_vec3f_sum(tmp, arg0->position, &p->unk18);
                func_800F18FC(p->pos, tmp, ang);
                if (400.0f * arg0->scale < p->unk28) {
                    p->unk28 = p->unk28 - 50.0f * arg0->scale;
                }
            }
        }
        if (rand_f() < 0.02f) {
            p->unk18 = rand_fBounded(-400.0f, 400.0f);
            p->unk1C = rand_fBounded(-400.0f, 400.0f);
            p->unk20 = rand_fBounded(-400.0f, 400.0f);
        }
        f = func_800F1DCC(ang[1], p->rot[1]);
        if (1.0f < f) {
            if (p->rot[2] < 8.0f) {
                p->rot[2] = p->rot[2] + 2.0f;
            }
            p->rot[1] = p->rot[1] + p->rot[2] * 0.5f;
            p->rot[2] = p->rot[2] * 0.9f;
        } else if (f < -1.0f) {
            if (-8.0f < p->rot[2]) {
                p->rot[2] = p->rot[2] - 2.0f;
            }
            p->rot[1] = p->rot[1] + p->rot[2] * 0.5f;
            p->rot[2] = p->rot[2] * 0.9f;
        }
        f = func_800F1DCC(ang[0], p->rot[0]);
        if (1.0f < f) {
            if (p->rot[0] < 10.0f) {
                p->rot[0] = p->rot[0] + 1.0f;
            }
        } else if (f < -1.0f) {
            if (-10.0f < p->rot[0]) {
                p->rot[0] = p->rot[0] - 1.0f;
            }
        }
        p++;
    }
}
#endif

extern void* asset_load(s32);
extern void func_800DF830(s32);
extern void* func_800DE448(f32*, f32*, f32, f32*, s32);

void func_80800908_chlagoonfish(Actor* arg0, s32 arg1)
{
    s32 i;
    Fish_80800000* p;
    void* assets[3];

    p = actor_getAdditionalMem(arg0, 0);
    if (p != NULL) {
        for (i = 0; i < 3; i++) {
            assets[i] = asset_load(arg0->unk0->unk14 + i);
        }
        for (i = 0; i < arg0->unk6C_0; i++) {
            if (assets[p->unk2C] != NULL) {
                func_800DF830(1);
                func_800DE448(p->pos, p->rot, p->unk24, NULL, (s32)assets[p->unk2C]);
            }
            p++;
        }
    }
}

void func_808009FC_chlagoonfish(Actor* arg0)
{
    s32 set = arg0->unk70_25 - 1;
    s32 idx = arg0->unk70_4 - 1;

    ml_vec3f_copy((f32*)arg0->actorData, func_800CC63C(set, idx));
}


void func_80800A44_chlagoonfish(Actor* arg0, s32 arg1)
{
    func_80101FDC(arg0, arg1);
    switch (arg1) {
    case 1:
        arg0->unk54 = arg0->rotation[1] + rand_fBounded(-90.0f, 90.0f);
        arg0->unk50 = arg0->rotation[0] + rand_fBounded(-90.0f, 90.0f);
        break;
    case 2:
        func_808009FC_chlagoonfish(arg0);
        break;
    }
}

extern void func_80103140(Actor*, u16, u16);
extern u8 D_8012762C;

s32 func_80800AE0_chlagoonfish(Actor* arg0, s32 arg1, s32 arg2)
{
    if (arg1 == 0x95) {
        if (D_8012762C == 0x15) {
            func_80103140(arg0, 0x698, arg0->unk0->unk16);
        }
    } else {
        return 0;
    }
    return 1;
}

extern ActorData D_80800B70_chlagoonfish;
ActorData* chlagoonfish_entrypoint_0()
{
    return &D_80800B70_chlagoonfish;
}
