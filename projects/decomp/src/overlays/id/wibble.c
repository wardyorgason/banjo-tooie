/* 1E2B200.h declares ml_cos2f() without a prototype; the original passes an f32 in $f12. */
#define ml_cos2f ml_cos2f_header_proto
#include "common.h"
#include "gl/id.h"
#include "core2/1EB2840.h"
#undef ml_cos2f

/* --- prototypes and data used by this overlay --- */
typedef struct {
    f32 unk0;       /* 0x00 */
    f32 unk4;       /* 0x04 */
    f32 unk8;       /* 0x08 */
    u8 unkC;        /* 0x0C */
    u8 unkD;        /* 0x0D */
    s16 unkE;       /* 0x0E */
} IdWibbleEntry;

extern IdWibbleEntry D_80800770_idwibble[];
extern IdWibbleEntry D_80800780_idwibble[];
extern s16 D_8080077E_idwibble;
extern s16 D_8080078E_idwibble;

typedef struct {
    f32 unk0;       /* 0x00 */
    f32 unk4;       /* 0x04 */
    f32 unk8;       /* 0x08 */
    f32 unkC[3];    /* 0x0C */
    s16 unk18;      /* 0x18 */
    s16 unk1A;      /* 0x1A */
    f32 unk1C;      /* 0x1C */
    f32 unk20;      /* 0x20 */
    f32 unk24;      /* 0x24 */
    f32 unk28;      /* 0x28 */
    f32 unk2C;      /* 0x2C */
    u8 unk30;       /* 0x30 */
    u8 unk31;       /* 0x31 */
    u8 unk32;       /* 0x32 */
    u8 unk33;       /* 0x33 */
    s16 unk34;      /* 0x34 */
    u8 unk36;       /* 0x36 */
    u8 unk37;       /* 0x37 */
} IdWibble;

typedef struct {
    s16 unk0;       /* 0x00 */
    s16 unk2;       /* 0x02 */
    s16 unk4;       /* 0x04 */
    s16 unk6;       /* 0x06 */
    s16 unk8;       /* 0x08 */
    s16 unkA;       /* 0x0A */
    u8 unkC;        /* 0x0C */
    u8 unkD;        /* 0x0D */
    u8 unkE;        /* 0x0E */
    u8 padF;        /* 0x0F */
} WibbleIn;

typedef struct {
    s16 unk0;       /* 0x00 */
    s16 unk2;       /* 0x02 */
    s16 unk4;       /* 0x04 */
    s16 unk6;       /* 0x06 */
    s16 unk8;       /* 0x08 */
    s16 unkA;       /* 0x0A */
    u8 unkC;        /* 0x0C */
    u8 unkD;        /* 0x0D */
    u8 unkE;        /* 0x0E */
    u8 padF;        /* 0x0F */
} WibbleOut;

void _idwibble_entrypoint_0();
void idwibble_entrypoint_0(s32, WibbleIn*, WibbleOut*, s32, IdWibble*);
void idwibble_entrypoint_2(IdWibble*, s32, s32, s32, s32);
void idwibble_entrypoint_3(IdWibble*, s32, s32);
void idwibble_entrypoint_4(IdWibble*, s32, s32);
void idwibble_entrypoint_5(IdWibble*, s16);
IdWibbleEntry *func_80800324_idwibble(s32);
f32 func_80800000_idwibble(IdWibble*, s16*, f32*);
s32 func_800E3D0C(f32 *, f32 *);

f32 func_800136D0(f32);
f32 func_800137D4(f32);

f32 ml_vec3f_magnitude(f32 *);
f32 ml_cos2f(f32);

f32 func_80800000_idwibble(IdWibble *arg0, s16 *arg1, f32 *arg2) {
    f32 mag;
    f32 ang;
    f32 scale;
    f32 vec[3];

    vec[0] = arg1[0];
    vec[1] = arg1[1];
    vec[2] = arg1[2];
    mag = ml_vec3f_magnitude(vec);
    ang = func_800137D4(func_800136D0(arg0->unk28 * (mag - arg0->unk24))) * (f32)arg0->unk1A;
    if (arg0->unk33 != 0) {
        scale = ml_cos2f(ang) * (f32)arg0->unk1A * arg0->unk28;
        if (0.0001f < mag) {
            arg2[0] = vec[0] * (scale / mag);
            arg2[1] = vec[2] * (scale / mag);
        } else {
            arg2[0] = vec[0] * scale;
            arg2[1] = vec[2] * scale;
        }
    }
    return ang;
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/id/wibble/idwibble_entrypoint_0.s")
#else
// NONMATCHING: the local f32 vec[2] sits at sp+0x44 instead of sp+0x40 (one extra 4-byte slot)
void idwibble_entrypoint_0(s32 arg0, WibbleIn *in, WibbleOut *out, s32 count, IdWibble *wibble)
{
    WibbleIn *end;
    f32 vec[2];
    f32 ang;

    for (end = in + count; in < end; in++, out++) {
        ang = func_80800000_idwibble(wibble, (s16 *)in, vec);
        if (wibble->unk31 == 1) {
            out->unk2 = (s16)((f32)wibble->unk18 + ang + (f32)wibble->unk34);
        } else if (wibble->unk31 == 2) {
            out->unk2 = (s16)((f32)in->unk2 + ang + (f32)wibble->unk34);
        }
        if (wibble->unk32 == 1) {
            s32 s = (s32)((f32)wibble->unk30 + ang * wibble->unk20);

            out->unkC = (in->unkC * s) >> 8;
            out->unkD = (in->unkD * s) >> 8;
            out->unkE = (in->unkE * s) >> 8;
        }
        if (wibble->unk33 != 0) {
            out->unk8 = (s16)(vec[0] * wibble->unk1C + (f32)in->unk8);
            out->unkA = (s16)(vec[1] * wibble->unk1C + (f32)in->unkA);
        }
    }
}
#endif
void idwibble_entrypoint_1(s32 arg0) 
{
}
IdWibbleEntry *func_80800324_idwibble(s32 arg0) {
    s32 i;

    arg0 -= arg0 % 100;
    for (i = 0; i < 6; i++) {
        if (arg0 == D_80800770_idwibble[i].unkE) {
            return &D_80800770_idwibble[i];
        }
    }
    return D_80800770_idwibble;
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/id/wibble/idwibble_entrypoint_2.s")
#else
// NONMATCHING: frame 64 vs 56 (one spare 4-byte local), .rodata vs R_80800764_idwibble, t5/t7 allocation, arg4 branch polarity
void _glidmake_entrypoint_2(s32, s32, s16*, s16*);

void idwibble_entrypoint_2(IdWibble* arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4)
{
    IdWibbleEntry* entry;
    s16 v[4];
    s16 w[4];
    f32 f0;

    entry = func_80800324_idwibble(arg1);
    arg1 = arg1 % 100;
    _glidmake_entrypoint_2(arg2, arg3, v, w);
    arg0->unk18 = (s16)((v[1] + w[1]) / 2);
    ml_vec3s_to_vec3f((f32*)arg0, v);
    ml_vec3s_to_vec3f((f32*)((u8*)arg0 + 0xC), w);
    arg0->unk1C = (f32)(entry->unkD << 6);
    if (entry->unkD != 0) {
        arg0->unk33 = 1;
    } else {
        arg0->unk33 = 0;
    }
    f0 = entry->unk4;
    if (f0 < 0.0f) {
        arg0->unk31 = 2;
        arg0->unk1A = (s16)-f0;
    } else if (0.0f < f0) {
        arg0->unk31 = 0;
        arg0->unk1A = (s16)f0;
    } else {
        arg0->unk31 = 1;
        arg0->unk1A = (s16)((arg0->unkC[1] - arg0->unk4) * 0.5f);
    }
    f0 = (f32)arg0->unk1A;
    if (0.0f == f0) {
        arg0->unk1A = 1;
        f0 = (f32)arg0->unk1A;
    }
    arg0->unk20 = (f32)entry->unkC / f0;
    arg0->unk30 = 0xFF - entry->unkC;
    if (entry->unkC != 0) {
        arg0->unk32 = 1;
    } else {
        arg0->unk32 = 0;
    }
    arg0->unk24 = 0.0f;
    arg0->unk28 = 6.283185482f / entry->unk0;
    f0 = entry->unk8;
    if (f0 < 0.0f) {
        arg0->unk2C = -f0;
    } else {
        arg0->unk2C = (f32)arg1 * f0;
    }
    arg0->unk34 = 0;
    if (arg4 == 1 || arg4 == 2) {
        arg0->unk37 = 0;
    } else {
        arg0->unk37 = 1;
    }
}
#endif

void idwibble_entrypoint_3(IdWibble *arg0, s32 arg1, s32 arg2)
{
    f32 sp34[3];
    f32 sp28[3];

    arg0->unk24 += time_getDelta() * arg0->unk2C;
    ml_vec3f_copy(sp34, (f32 *)arg0);
    ml_vec3f_copy(sp28, (f32 *)((u8 *)arg0 + 0xC));
    sp34[1] += (f32)arg0->unk34;
    sp28[1] += (f32)arg0->unk34;
    if (arg0->unk37 != 0 || func_800E3D0C((f32 *)arg0, (f32 *)((u8 *)arg0 + 0xC))) {
        _glid_entrypoint_0(arg1, arg2, _idwibble_entrypoint_0, (Unk80132ED0 *)arg0);
    }
}

void idwibble_entrypoint_4(IdWibble *arg0, s32 arg1, s32 arg2)
{
    arg0->unk24 += time_getDelta() * arg0->unk2C;
    _glid_entrypoint_0(arg1, arg2, _idwibble_entrypoint_0, (Unk80132ED0 *)arg0);
}

void idwibble_entrypoint_5(IdWibble *arg0, s16 arg1)
{
    arg0->unk34 = arg1;
}
