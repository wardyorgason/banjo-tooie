#include "common.h"

/* --- prototypes and data used by this overlay --- */
typedef struct {
    /* 0x00 */ f32 unk0;
    /* 0x04 */ f32 unk4;
    /* 0x08 */ f32 unk8;
    /* 0x0C */ u8 unkC;
    /* 0x0D */ u8 unkD;
    /* 0x0E */ s16 unkE;
} VpWibbleEntry;

typedef struct {
    /* 0x00 */ f32 unk0;
    /* 0x04 */ f32 unk4;
    /* 0x08 */ f32 unk8;
    /* 0x0C */ f32 unkC;
    /* 0x10 */ f32 unk10;
    /* 0x14 */ f32 unk14;
    /* 0x18 */ s16 unk18;
    /* 0x1A */ s16 unk1A;
    /* 0x1C */ f32 unk1C;
    /* 0x20 */ f32 unk20;
    /* 0x24 */ f32 unk24;
    /* 0x28 */ f32 unk28;
    /* 0x2C */ f32 unk2C;
    /* 0x30 */ u8 unk30;
    /* 0x31 */ u8 unk31;
    /* 0x32 */ u8 unk32;
    /* 0x33 */ u8 unk33;
    /* 0x34 */ s32 unk34;
    /* 0x38 */ s16 unk38[1];
} VpWibble;

typedef struct {
    /* 0x00 */ u8 pad0[0x14];
    /* 0x14 */ s32 unk14;
} VpWibbleArg;

typedef struct {
    /* 0x00 */ u8 pad0[0x1C];
    /* 0x1C */ s32 unk1C;
} VpWibbleArg2;

typedef struct {
    /* 0x00 */ s16 unk0;
    /* 0x02 */ s16 unk2;
    /* 0x04 */ s16 unk4;
    /* 0x06 */ s16 unk6;
    /* 0x08 */ s16 unk8;
    /* 0x0A */ s16 unkA;
    /* 0x0C */ u8 unkC;
    /* 0x0D */ u8 unkD;
    /* 0x0E */ u8 unkE;
    /* 0x0F */ u8 padF;
} VpWibbleOut;

extern VpWibbleEntry D_80800700_vpwibble[];
extern VpWibbleEntry D_80800710_vpwibble[];
extern s16 D_8080070E_vpwibble;
extern s16 D_8080071E_vpwibble;

extern void *heap_alloc(s32);
extern f32 time_getDelta(void);
extern void ml_vec3s_to_vec3f(f32 *, s16 *);
extern f32 ml_vec3f_magnitude(f32 *);
extern f32 ml_cos2f(f32);
extern f32 func_800136D0(f32);
extern f32 func_800137D4(f32);
extern void func_808000B0_vpwibble(VpWibble *, s32);
extern f32 func_808003F0_vpwibble(VpWibble *, s16 *, f32 *);

VpWibbleEntry *func_80800000_vpwibble(s32 arg0) {
    s32 i;

    arg0 -= arg0 % 100;
    for (i = 0; i < 6; i++) {
        if (arg0 == D_80800700_vpwibble[i].unkE) {
            return &D_80800700_vpwibble[i];
        }
    }
    return D_80800700_vpwibble;
}

extern VpWibbleEntry *func_80800000_vpwibble(s32);

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/vp/wibble/func_808000B0_vpwibble.s")
#else
// NONMATCHING: register choice, scheduling, branch-likely vs plain branch; 6.283185482f from .rodata
void func_808000B0_vpwibble(VpWibble *arg0, s32 arg1) {
    VpWibbleEntry *e;
    f32 two;
    s32 idx;

    e = func_80800000_vpwibble(arg1);
    idx = arg1 % 100;
    two = 2.0f;
    arg0->unk1C = (f32)(e->unkD << 6);
    if (e->unkD != 0) {
        arg0->unk33 = 1;
    } else {
        arg0->unk33 = 0;
    }
    arg0->unk18 = (s16)((arg0->unk10 + arg0->unk4) / two);
    if (e->unk4 < 0.0f) {
        arg0->unk31 = 2;
        arg0->unk1A = -e->unk4;
    } else if (e->unk4 > 0.0f) {
        arg0->unk31 = 0;
        arg0->unk1A = e->unk4;
    } else {
        arg0->unk31 = 1;
        arg0->unk1A = (arg0->unk10 - arg0->unk4) * 0.5f;
    }
    arg0->unk20 = (f32)e->unkC / (f32)arg0->unk1A;
    arg0->unk30 = 0xFF - e->unkC;
    if (e->unkC != 0) {
        arg0->unk32 = 1;
    } else {
        arg0->unk32 = 0;
    }
    arg0->unk24 = 0.0f;
    arg0->unk28 = 6.283185482f / e->unk0;
    if (e->unk8 < 0.0f) {
        arg0->unk2C = -e->unk8;
    } else {
        arg0->unk2C = (f32)idx * e->unk8;
    }
}
#endif

VpWibble *vpwibble_entrypoint_0(VpWibbleArg *arg0, u8 *arg1) {
    VpWibble *v;
    u8 *base;
    u8 *end;
    u8 *p;

    v = heap_alloc(arg0->unk14 * 2 + 0x38);
    base = arg1 + 0x14;
    end = arg1 + arg0->unk14 * 4 + 0x14;
    v->unk34 = 0;
    p = base;
    if (p < end) {
        do {
            if (*(u16 *)(p + 2) != 0) {
                v->unk38[v->unk34] = (p - base) >> 2;
                v->unk34++;
            }
            p += 4;
        } while (p < end);
    }
    ml_vec3s_to_vec3f(&v->unk0, (s16 *)(arg1 + 8));
    ml_vec3s_to_vec3f(&v->unkC, (s16 *)(arg1 + 0xE));
    func_808000B0_vpwibble(v, *(s32 *)arg1);
    return v;
}

void vpwibble_entrypoint_1(void* arg0) 
{
    heap_free(arg0);
}
void vpwibble_entrypoint_2(VpWibble *arg0, VpWibbleArg2 *arg1) {
    f32 d;
    s32 i;
    u8 *p;
    s16 *q;

    d = time_getDelta();
    arg0->unk24 = arg0->unk24 + d * arg0->unk2C;
    p = (u8 *)arg1 + arg1->unk1C;
    q = arg0->unk38;
    for (i = 0; i < arg0->unk34; i++) {
        p[q[i] * 0x14 + 3] = 1;
    }
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/vp/wibble/func_808003F0_vpwibble.s")
#else
// NONMATCHING: vec[] 0x0C higher on the stack, quotient in $f2 not $f0, 0.0001f from .rodata
f32 func_808003F0_vpwibble(VpWibble *arg0, s16 *arg1, f32 *arg2) {
    f32 sp28[3];
    f32 sp34;
    f32 sp38;
    f32 sp3C;
    f32 k;

    sp28[0] = (f32)arg1[0];
    sp28[1] = (f32)arg1[1];
    sp28[2] = (f32)arg1[2];
    sp3C = ml_vec3f_magnitude(sp28);
    sp38 = func_800137D4(func_800136D0(arg0->unk28 * (sp3C - arg0->unk24))) * (f32)arg0->unk1A;
    if (arg0->unk33 != 0) {
        k = ml_cos2f(sp38) * (f32)arg0->unk1A * arg0->unk28;
        if (0.0001f < sp3C) {
            k = k / sp3C;
            arg2[0] = sp28[0] * k;
            arg2[1] = sp28[2] * k;
        } else {
            arg2[0] = sp28[0] * k;
            arg2[1] = sp28[2] * k;
        }
    }
    return sp38;
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/vp/wibble/vpwibble_entrypoint_3.s")
#else
// NONMATCHING: the returned angle spills to the stack (frame 0x50 not 0x48), vec[] at 0x3C not 0x38
void vpwibble_entrypoint_3(VpWibble *arg0, s32 arg1, VpWibbleOut *arg2, s32 arg3) {
    VpWibbleOut *end;
    VpWibbleOut *p;
    f32 ang;
    f32 sp38[2];

    end = arg2 + arg3;
    for (p = arg2; p < end; p++) {
        ang = func_808003F0_vpwibble(arg0, (s16 *)p, sp38);
        if (arg0->unk31 == 1) {
            p->unk2 = (s16)((f32)arg0->unk18 + ang);
        } else if (arg0->unk31 == 2) {
            p->unk2 = (s16)((f32)p->unk2 + ang);
        }
        if (arg0->unk32 != 0) {
            s32 s = (s32)((f32)arg0->unk30 + ang * arg0->unk20);

            p->unkC = (p->unkC * s) >> 8;
            p->unkD = (p->unkD * s) >> 8;
            p->unkE = (p->unkE * s) >> 8;
        }
        if (arg0->unk33 != 0) {
            p->unk8 = (s16)(sp38[0] * arg0->unk1C + (f32)p->unk8);
            p->unkA = (s16)(sp38[1] * arg0->unk1C + (f32)p->unkA);
        }
    }
}
#endif
