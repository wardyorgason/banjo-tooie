#include "common.h"
#include "core2/1E875C0.h"
#include "core2/1EBA250.h"
#include "core2/1EDCA30.h"

typedef struct {
    /* 0x00 */ u8 *unk0;
    /* 0x04 */ u8 *unk4;
    /* 0x08 */ s16 unk8;
    /* 0x0A */ u8 unkA;
    /* 0x0B */ u8 unkB;
    /* 0x0C */ u8 unkC;
    u8 padD[3];
} SuExpressJoint;

typedef struct {
    u8 pad0[4];
    /* 0x4 */ s16 unk4;
    /* 0x6 */ s16 unk6;
} SuExpressJointObj;

extern s16 D_80801820_suexpressjoint;
extern s16 D_80801830_suexpressjoint;
extern SuExpressJoint D_80801838_suexpressjoint[];
extern u8 D_80801824_suexpressjoint[];
extern s32 func_80800000_suexpressjoint(s32);

typedef struct {
    /* 0x0 */ u8 bone;
    /* 0x1 */ u8 flags;
    u8 pad2[2];
    /* 0x4 */ f32 *weights;
} SuEJRec;

typedef struct {
    /* 0x0 */ SuEJRec *recs;
    /* 0x4 */ u8 *data;
    u8 pad8[2];
    /* 0xA */ u8 unkA;
    /* 0xB */ u8 unkB;
    /* 0xC */ u8 unkC;
    u8 padD[3];
} SuEJEntry;

typedef struct {
    u8 pad0[4];
    /* 0x4 */ s16 unk4;
    /* 0x6 */ s16 unk6;
    /* 0x8 */ u8 unk8;
    u8 pad9[3];
    /* 0xC */ f32 weights[1];
    u8 pad10[0x10];
    /* 0x20 */ u8 unk20[1];
} SuEJObj;

extern SuEJEntry D_80801818_suexpressjoint[];
void suexpressjoint_entrypoint_1(SuExpressJointObj *arg0, s16 arg1);

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/su/expressjoint/func_80800000_suexpressjoint.s")
#else
// NONMATCHING: register allocation only (limit in $a2 instead of $a1, extra move a1,v0)
s32 func_80800000_suexpressjoint(s32 arg0) {
    SuExpressJoint *e;
    s32 i;
    s32 j;

    if (arg0 == D_80801820_suexpressjoint) {
        return 0;
    }
    if (arg0 == D_80801830_suexpressjoint) {
        return 1;
    }
    e = D_80801838_suexpressjoint;
    for (i = 2; i != 0x16; i += 4, e += 4) {
        for (j = 0; j < 4; j++) {
            if (arg0 == e[j].unk8) {
                return i + j;
            }
        }
    }
    return -1;
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/su/expressjoint/suexpressjoint_entrypoint_0.s")
#else
// NONMATCHING: register allocation only (index in $v1, load result in $v0)
s32 suexpressjoint_entrypoint_0(s16 arg0) {
    s32 idx;

    idx = func_80800000_suexpressjoint(arg0);
    if (idx == -1) {
        return 0;
    }
    return D_80801824_suexpressjoint[idx * 16] + 0x20;
}
#endif

void suexpressjoint_entrypoint_1(SuExpressJointObj *arg0, s16 arg1) {
    arg0->unk4 = arg1;
    arg0->unk6 = func_80800000_suexpressjoint(arg0->unk4);
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/su/expressjoint/suexpressjoint_entrypoint_2.s")
#else
// NONMATCHING: register allocation and stack slots only
void suexpressjoint_entrypoint_2(SuEJObj *arg0, s16 arg1) {
    s32 i;
    u8 *dst;

    dst = arg0->unk20;
    suexpressjoint_entrypoint_1((SuExpressJointObj *)arg0, arg1);
    arg0->unk8 = 0;
    for (i = 0; i < D_80801818_suexpressjoint[arg0->unk6].unkC; i++) {
        *dst++ = D_80801818_suexpressjoint[arg0->unk6].data[D_80801818_suexpressjoint[arg0->unk6].unkA * 4 + i];
    }
}
#endif

typedef struct {
    /* 0x00 */ f32 unk0;
    /* 0x04 */ s16 unk4;
    /* 0x06 */ s16 unk6;
    /* 0x08 */ u8 unk8;
    u8 pad9[3];
    /* 0x0C */ f32 weights[4];
    /* 0x1C */ f32 sum;
    /* 0x20 */ u8 unk20[4];
} SuEJObj3;

extern s32 func_800D52F4(s32);
extern s32 func_800D52A4(void);
extern s32 func_800D5298(void);
extern f32 time_getDelta(void);
extern f32 func_800F15F8(f32, f32, f32);

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/su/expressjoint/suexpressjoint_entrypoint_3.s")
#else
// NONMATCHING: register allocation (s0 vs temp regs spilled around calls), frame size, pointer walk vs indexed unk20, add.s operand order, .rodata labels
void suexpressjoint_entrypoint_3(s32 arg0, SuEJObj3* obj, s32 arg2)
{
    f32 tmp[4];
    f32 f0;
    f32 f;
    s32 i;
    s32 t2;

    t2 = D_80801818_suexpressjoint[obj->unk6].unkA;
    obj->sum = 0.0f;
    if (arg2 != 0 && func_800D52F4(arg0) == obj->unk4) {
        t2 = func_800D52A4() - 1;
        if (t2 < 0) {
            t2 = D_80801818_suexpressjoint[obj->unk6].unkA;
        }
        if (func_800D5298() != 0) {
            obj->unk0 = 0.05f;
        }
        if (obj->unk0 > 0.0f) {
            obj->unk0 = obj->unk0 - time_getDelta();
        } else if (obj->unk0 < 0.0f) {
            t2 = D_80801818_suexpressjoint[obj->unk6].unkA;
            obj->unk0 = 0.0f;
        }
        f0 = (f32)(100 - obj->unk8) * 0.2f;
        if (f0 < 2.0f) {
            f0 = 2.0f;
        }
        obj->unk8 = (u32)func_800F15F8((f32)(u32)obj->unk8, 100.0f, f0);
    } else {
        f = (f32)(u32)obj->unk8;
        obj->unk8 = (u32)(f - f * 0.2f);
    }
    for (i = 0; i < D_80801818_suexpressjoint[obj->unk6].unkC; i++) {
        tmp[i] = (f32)(u32)D_80801818_suexpressjoint[obj->unk6].data[t2 * 4 + i];
        f = (f32)(u32)obj->unk20[i];
        obj->unk20[i] = (u32)(f + (tmp[i] - f) * 0.15f);
        obj->weights[i] = (f32)(u32)obj->unk20[i] * 0.01f;
        obj->sum += obj->weights[i];
    }
    if (obj->sum != 0.0f) {
        for (i = 0; i < D_80801818_suexpressjoint[obj->unk6].unkC; i++) {
            obj->weights[i] = obj->weights[i] / obj->sum;
        }
    }
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/su/expressjoint/suexpressjoint_entrypoint_4.s")
#else
// NONMATCHING: register allocation, frame size, strength reduction of i*36 only
void suexpressjoint_entrypoint_4(SuEJObj *arg0, Actor *arg1) {
    f32 sp88[3];
    f32 sp7C[3];
    f32 sp70[3];
    f32 scale;
    s32 bone;
    s32 k;
    s32 off;
    s32 i;
    s32 joff;
    f32 *pa;
    f32 *pb;
    f32 *pc;
    SuEJRec *rec;

    scale = (f32)(u32)arg0->unk8 * 0.01f;
    bone = func_800AE6BC(func_801040A8(arg1));
    off = 0;
    for (k = 0; k < D_80801818_suexpressjoint[arg0->unk6].unkB; k++) {
        joff = 0;
        pa = sp7C;
        pb = sp88;
        for (pc = sp70; pc != sp7C; pc++) {
            *pa = 0.0f;
            *pb = 0.0f;
            *pc = 0.0f;
            for (i = 0; i < D_80801818_suexpressjoint[arg0->unk6].unkC; i++) {
                *pa += *(f32 *)((u8 *)((SuEJRec *)((u8 *)D_80801818_suexpressjoint[arg0->unk6].recs + off))->weights + i * 36 + joff) * arg0->weights[i];
                *pb += *(f32 *)((u8 *)((SuEJRec *)((u8 *)D_80801818_suexpressjoint[arg0->unk6].recs + off))->weights + i * 36 + joff + 0xC) * arg0->weights[i];
                *pc += *(f32 *)((u8 *)((SuEJRec *)((u8 *)D_80801818_suexpressjoint[arg0->unk6].recs + off))->weights + i * 36 + joff + 0x18) * arg0->weights[i];
            }
            pa++;
            pb++;
            joff += 4;
        }
        rec = (SuEJRec *)((u8 *)D_80801818_suexpressjoint[arg0->unk6].recs + off);
        if (rec->flags & 1) {
            func_800E0AFC((Unkfunc_800E0960_1 *)bone, rec->bone, scale, sp88[0], sp88[1], sp88[2]);
        } else {
            func_800E0AFC((Unkfunc_800E0960_1 *)bone, rec->bone, -scale, sp88[0], sp88[1], sp88[2]);
        }
        rec = (SuEJRec *)((u8 *)D_80801818_suexpressjoint[arg0->unk6].recs + off);
        if (rec->flags & 2) {
            func_800E0C20((Unkfunc_800E0960_1 *)bone, rec->bone, scale, sp7C[0], sp7C[1], sp7C[2]);
        } else {
            func_800E0C20((Unkfunc_800E0960_1 *)bone, rec->bone, -scale, sp7C[0], sp7C[1], sp7C[2]);
        }
        rec = (SuEJRec *)((u8 *)D_80801818_suexpressjoint[arg0->unk6].recs + off);
        if (rec->flags & 4) {
            func_800E0B8C((Unkfunc_800E0960_1 *)bone, rec->bone, scale, sp70[0], sp70[1], sp70[2]);
        } else {
            func_800E0B8C((Unkfunc_800E0960_1 *)bone, rec->bone, -scale, sp70[0], sp70[1], sp70[2]);
        }
        off += 8;
    }
}
#endif
