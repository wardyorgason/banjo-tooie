#include "common.h"

typedef struct {
    s32 unk0;
    s32 unk4;
    s32 unk8;
    s32 unkC;
    u8 unk10;
    u8 unk11;
    u8 pad12[2];
    void* unk14;
    void* unk18;
    void* unk1C;
} Unk1EE7960;

typedef struct {
    f32 unk0[3];
    s32 unkC[3];
    f32 unk18;
} Unk800B3310Elem;

extern Unk1EE7960 D_80137060;

extern s32 D_80137064;
extern s32 D_80137078;
extern s32 D_8013707C;
extern s32 D_80137074;

s32 func_800B3310(s32);
void func_800B3370(s32);
s32 func_800DF8D4(void*);
void func_800B37E4(void*, void*);
s32 func_800DF8B4(s32*);
f32 func_800DF8C4(f32*);
void func_800B388C(s32, s32);
void func_800B3748(s32);
void func_800B38C8(s32);
void func_800B237C(s32, f32*, f32*);
void func_80019224(f32*, f32*);
void func_800192FC(f32*, f32*);
void func_800B3494(s32, f32*, f32);
s32 func_800B3784(s32);
void func_800B37A4(s32, s32*, s32*);
void func_800B37B8(s32, s32*);
void ml_vec3f_set_length(f32*, f32);
void func_8010E204(s32, s32, s32);

void func_8010E070(void)
{
    Unk800B3310Elem* elem;
    f32 scale;

    D_80137060.unk11 = func_800B3784((s32)D_80137060.unk14);
    func_800B37A4((s32)D_80137060.unk14, &D_80137078, &D_8013707C);
    if (D_80137060.unk10 == 0) {
        for (elem = (Unk800B3310Elem*)D_80137060.unk18; elem < (Unk800B3310Elem*)D_80137060.unk1C; elem++) {
            func_800192FC(elem->unk0, elem->unk0);
            ml_vec3f_set_length(elem->unk0, 256.0f);
        }
    }
    if (D_80137060.unk11 >= 2) {
        scale = 0.0f;
        for (elem = (Unk800B3310Elem*)D_80137060.unk18; elem < (Unk800B3310Elem*)D_80137060.unk1C; elem++) {
            scale += elem->unk18;
        }
        scale = 1.0f / scale;
        for (elem = (Unk800B3310Elem*)D_80137060.unk18; elem < (Unk800B3310Elem*)D_80137060.unk1C; elem++) {
            elem->unkC[0] = (s32)((f32)elem->unkC[0] * (1.0f - elem->unk18 * scale));
            elem->unkC[1] = (s32)((f32)elem->unkC[1] * (1.0f - elem->unk18 * scale));
            elem->unkC[2] = (s32)((f32)elem->unkC[2] * (1.0f - elem->unk18 * scale));
        }
    }
    func_800B37B8((s32)D_80137060.unk14, &D_80137064);
}

void func_8010E204(s32 arg0, s32 arg1, s32 arg2)
{
    f32 sp24[3];
    f32 sp20;
    f32 sp1C;

    func_800B388C(D_80137074, (arg1 < 0) ? -arg1 : arg1);
    func_800B237C(func_800DF8B4((s32*)arg0), sp24, &sp20);
    sp1C = func_800DF8C4((f32*)arg0);
    func_80019224(sp24, sp24);
    sp20 = sp20 * sp1C;
    func_800B3494(D_80137074, sp24, sp20);
    if (arg1 < 0) {
        func_800B3748(D_80137074);
    }
    func_800B38C8(D_80137074);
}

void func_8010E2C4(void* arg0, s32 arg1, s32 arg2, s32 arg3)
{
    D_80137060.unk0 = (s32)arg0;
    D_80137060.unk10 = (u8)func_800DF8D4(arg0);
    if (arg2 != 0) {
        func_800B37E4((void*)D_80137060.unk14, (void*)arg2);
    } else {
        func_8010E204(arg0, arg1, arg3);
    }
    func_8010E070();
}

void func_8010E334(void)
{
    D_80137074 = func_800B3310(4);
}

void func_8010E358()
{
    if(D_80137074)
    {
       D_80137074 = func_800B38E8(D_80137074);
    }
}

void func_8010E390(void)
{
    func_800B3370(D_80137074);
    D_80137074 = 0;
}

s32 func_8010E3B8()
{
    return D_80137074;
}

f32 sqrtf(f32);

void func_8010E3C4(f32* arg0, s32* arg1, f32* arg2)
{
    f32 len;
    f32 scale;
    f32 sp24[3];
    s32 i;

    for (i = 0; i < 3; i++) {
        sp24[i] = arg2[0] * arg0[i * 4 + 0]
                + arg2[1] * arg0[i * 4 + 1]
                + arg2[2] * arg0[i * 4 + 2];
    }
    len = sqrtf(sp24[0] * sp24[0] + sp24[1] * sp24[1] + sp24[2] * sp24[2]);
    if (len > 0.0f) {
        scale = 256.0f / len;
        arg1[0] = (s32)(sp24[0] * scale);
        arg1[1] = (s32)(sp24[1] * scale);
        arg1[2] = (s32)(sp24[2] * scale);
    } else {
        arg1[2] = 0;
        arg1[1] = 0;
        arg1[0] = 0;
    }
}

typedef struct {
    s16 x;
    s16 y;
    s16 z;
    u8 unk6;
    u8 unk7;
    u8 unk8;
    u8 pad9;
} Unk1EE7960Vert;

typedef struct {
    s16 ob[3];
    u16 flag;
    s16 tc[2];
    u8 cn[4];
} Unk1EE7960Vtx;

typedef struct {
    u8 pad0[0x18];
    Unk1EE7960Vtx vtx[1];
} Unk1EE7960VtxBuf;

typedef struct {
    s8 x;
    s8 y;
    s8 z;
    s8 pad3;
} Unk1EE7960Norm;

s32 func_800DF8BC(s32);
s32 func_800DF8CC(s32);

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EE7960/func_8010E4C4.s")
#else
// NONMATCHING: IDO spills vert/end/v/n around func_8010E3C4 instead of s3-s8 (orig 0xB0 frame); clamp ternary order
void func_8010E4C4(f32* arg0, s32* arg1, s32 arg2)
{
    Unk1EE7960Vtx* col;
    Unk1EE7960Norm* norm;
    Unk1EE7960Vert* vert;
    Unk1EE7960Vert* end;
    Unk1EE7960Vert* v;
    Unk1EE7960Norm* n;
    Unk800B3310Elem* elem;
    s32 sp64[3];
    s32 x;
    s32 y;
    s32 z;
    s32 c0;
    s32 c1;
    s32 c2;
    s32 dot;
    s32 t;
    s32 dx;
    s32 dy;
    s32 dz;

    col = *arg1 + ((Unk1EE7960VtxBuf*)func_800DF8B4((s32*)D_80137060.unk0))->vtx;
    norm = (Unk1EE7960Norm*)func_800DF8CC(D_80137060.unk0) + *arg1;
    vert = (Unk1EE7960Vert*)func_800DF8BC(D_80137060.unk0) + *arg1;
    *arg1 += arg2;
    end = vert + arg2;
    if (D_80137060.unk11 != 0) {
        dx = D_80137060.unk4;
        dy = D_80137060.unk8;
        dz = D_80137060.unkC;
        for (v = vert; v < end; v++) {
            v->x = dx;
            v->y = dy;
            v->z = dz;
        }
        for (elem = (Unk800B3310Elem*)D_80137060.unk18; elem < (Unk800B3310Elem*)D_80137060.unk1C; elem++) {
            if (D_80137060.unk10 != 0) {
                func_8010E3C4(arg0, sp64, elem->unk0);
                x = sp64[0];
                y = sp64[1];
                z = sp64[2];
            } else {
                x = (s32)elem->unk0[0];
                y = (s32)elem->unk0[1];
                z = (s32)elem->unk0[2];
            }
            c0 = elem->unkC[0];
            c1 = elem->unkC[1];
            c2 = elem->unkC[2];
            for (v = vert, n = norm; v < end; v++, n++) {
                dot = n->z * z + x * n->x + y * n->y;
                if (dot > 0) {
                    v->x += (dot * c0) >> 15;
                    v->y += (dot * c1) >> 15;
                    v->z += (dot * c2) >> 15;
                }
            }
        }
        for (; vert < end; vert++, col++) {
            t = (vert->unk6 * vert->x) >> 8;
            dot = (t < 0x100) ? t : 0xFF;
            col->cn[0] = dot;
            t = (vert->unk7 * vert->y) >> 8;
            dot = (t < 0x100) ? t : 0xFF;
            col->cn[1] = dot;
            t = (vert->unk8 * vert->z) >> 8;
            dot = (t < 0x100) ? t : 0xFF;
            col->cn[2] = dot;
        }
    } else {
        dx = D_80137060.unk4;
        dy = D_80137060.unk8;
        dz = D_80137060.unkC;
        for (; vert < end; vert++, col++) {
            col->cn[0] = (vert->unk6 * dx) >> 8;
            col->cn[1] = (vert->unk7 * dy) >> 8;
            col->cn[2] = (vert->unk8 * dz) >> 8;
        }
    }
}
#endif

void func_8010E7F4(void)
{
    D_80137060.unk0 = 0;
    D_80137060.unk18 = NULL;
    D_80137060.unk1C = NULL;
}
