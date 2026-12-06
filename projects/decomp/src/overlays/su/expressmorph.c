#include "common.h"

typedef struct {
    /* 0x00 */ s16 unk0;
    /* 0x02 */ s16 unk2;
    /* 0x04 */ u8 unk4;
    /* 0x05 */ u8 unk5;
    /* 0x06 */ u8 unk6;
    /* 0x07 */ u8 unk7;
    /* 0x08 */ f32 unk8[1];
} SuExpressMorph;

typedef struct {
    /* 0x00 */ s32 *unk0;
    /* 0x04 */ s16 unk4;
    /* 0x06 */ u8 unk6;
    /* 0x07 */ u8 unk7;
    /* 0x08 */ u8 unk8;
    /* 0x09 */ u8 pad9[3];
} SuExpressMorphData;

/* the id table at D_8080132C is a 12-byte record per morph (the original steps 4, 0x10, 0x1C, 0x28) */
typedef struct {
    /* 0x00 */ u8 pad0[0x04];
    /* 0x04 */ s16 unk4;
    /* 0x06 */ u8 pad6[0x06];
} SuExpressMorphIdEntry;

extern SuExpressMorphData D_80801320_suexpressmorph[];
extern SuExpressMorphIdEntry D_8080132C_suexpressmorph[];
extern s16 D_80801324_suexpressmorph;
extern u8 D_80801327_suexpressmorph[];
extern u8 D_80801328_suexpressmorph[];

void func_808000EC_suexpressmorph(f32 *, SuExpressMorph *);
void func_808002BC_suexpressmorph(f32 *, SuExpressMorph *);

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/su/expressmorph/func_80800000_suexpressmorph.s")
#else
// NONMATCHING: loop counter increments only three of four unrolled returns
s32 func_80800000_suexpressmorph(s32 arg0) {
    s32 i;

    if (arg0 == D_80801324_suexpressmorph) {
        return 0;
    }
    for (i = 0; i < 0x10; i++) {
        s16 id = *(s16 *)((u8 *)D_8080132C_suexpressmorph + i * 12 + 4);

        if (arg0 == id) {
            return i + 1;
        }
    }
    return -1;
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/su/expressmorph/suexpressmorph_entrypoint_0.s")
#else
// NONMATCHING: temp register choice and addiu/add order in the size expression
s32 suexpressmorph_entrypoint_0(s16 arg0) {
    s32 idx;
    s32 size;

    idx = func_80800000_suexpressmorph(arg0);
    if (idx == -1) {
        return 0;
    }
    size = D_80801327_suexpressmorph[idx * 12] * 4;
    return (size + 8) + size;
}
#endif

f32 time_getDelta(void);

void func_808000EC_suexpressmorph(f32 *arg0, SuExpressMorph *arg1) {
    SuExpressMorphData *d;
    f32 *val;
    f32 *tgt;
    s32 i;

    tgt = arg1->unk8;
    d = &D_80801320_suexpressmorph[arg1->unk2];
    val = d->unk7 + arg1->unk8;
    for (i = 0; i < d->unk7; i++) {
        if (*val <= 0) {
            arg0[i] = ((f32 (*)[9])d->unk0)[arg1->unk5][i + 1];
        } else {
            *val -= time_getDelta();
        }
        if (arg0[i] < tgt[i]) {
            tgt[i] += (arg0[i] - tgt[i]) * 0.2f;
            if (tgt[i] < 0.0f) {
                tgt[i] = 0.0f;
            }
        } else if (tgt[i] < arg0[i]) {
            tgt[i] += (arg0[i] - tgt[i]) * 0.2f;
            if (1.0f < tgt[i]) {
                tgt[i] = 1.0f;
            }
        }
        val++;
        d = &D_80801320_suexpressmorph[arg1->unk2];
    }
}

typedef struct {
    /* 0x00 */ s16 unk0;
    /* 0x02 */ u8 pad2[0x22];
} SuExpressMorphEntry;

s32 func_800D52F4(void);
u8 func_800D52A4(void);
u8 func_800D5298(void);

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/su/expressmorph/func_808002BC_suexpressmorph.s")
#else
// NONMATCHING: register numbers, stack slot 0x20 vs 0x28, in-loop table reload uses multu 12 instead of sll/subu/sll
void func_808002BC_suexpressmorph(f32 *arg0, SuExpressMorph *arg1) {
    SuExpressMorphData *d;
    f32 *val;
    s32 key;
    s32 idx;
    s32 i;

    d = &D_80801320_suexpressmorph[arg1->unk2];
    val = d->unk7 + arg1->unk8;
    idx = -1;
    if (func_800D52F4() != arg1->unk0) {
        return;
    }
    key = func_800D52A4() + 1;
    d = &D_80801320_suexpressmorph[arg1->unk2];
    for (i = 0; i < d->unk6; i++) {
        if (((SuExpressMorphEntry *)d->unk0)[i].unk0 == key) {
            idx = i;
        }
    }
    if (func_800D5298() != 0) {
        d = &D_80801320_suexpressmorph[arg1->unk2];
        for (i = 0; i < d->unk7; i++) {
            if (((f32 (*)[9])d->unk0)[idx][i + 1] != -1.0f) {
                if (*val < ((f32 (*)[9])d->unk0)[idx][i + 5]) {
                    *val = ((f32 (*)[9])d->unk0)[idx][i + 5];
                    arg0[i] = ((f32 (*)[9])d->unk0)[idx][i + 1];
                    d = &D_80801320_suexpressmorph[arg1->unk2];
                }
            }
            val++;
        }
    } else {
        d = &D_80801320_suexpressmorph[arg1->unk2];
        for (i = 0; i < d->unk7; i++) {
            if (((f32 (*)[9])d->unk0)[idx][i + 1] != -1.0f) {
                arg0[i] =((f32 (*)[9])d->unk0)[idx][i + 1];
                d = &D_80801320_suexpressmorph[arg1->unk2];
            }
        }
    }
}
#endif

void suexpressmorph_entrypoint_1(SuExpressMorph *arg0) {
    f32 sp28[4];
    SuExpressMorphData *d;
    s32 i;

    d = &D_80801320_suexpressmorph[arg0->unk2];
    for (i = 0; i < d->unk7; i++) {
        sp28[i] = ((f32 (*)[9])d->unk0)[arg0->unk5][i + 1];
        d = &D_80801320_suexpressmorph[arg0->unk2];
    }
    func_808002BC_suexpressmorph(sp28, arg0);
    func_808000EC_suexpressmorph(sp28, arg0);
}

typedef struct {
    /* 0x00 */ u8 pad0[0x10];
    /* 0x10 */ s16 unk10;
} SuExpressMorphActor;

typedef struct {
    /* 0x00 */ SuExpressMorphActor *unk0;
} SuExpressMorphArg;

s32 func_80103AA0(void *);
s32 func_80103CDC(SuExpressMorphArg *, s32);
s32 func_800B2840(void *);
s32 func_800B2768(void *);
s32 func_800AE080(s16);
void _dbmorph_entrypoint_3(s32, s32, s32, s32, f32 *);
void _dbmorph_entrypoint_4(s32, s32, s32, s32, s32);

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/su/expressmorph/suexpressmorph_entrypoint_2.s")
#else
// NONMATCHING: frame is 0x38 instead of 0x40 and temps are one register lower
void suexpressmorph_entrypoint_2(SuExpressMorph *arg0, SuExpressMorphArg *arg1) {
    s32 x;
    s32 model;
    s32 m;
    s32 y;

    x = func_80103AA0(arg1->unk0);
    if (x == 0) {
        return;
    }
    m = func_80103CDC(arg1, x);
    if (m == 0) {
        return;
    }
    model = func_800B2840((void *)x);
    y = func_800B2768((void *)x);
    _dbmorph_entrypoint_3(y, m, model, arg0->unk6, arg0->unk8);
    if (D_80801328_suexpressmorph[arg0->unk2 * 12] & 1) {
        *(u8 *)(m + 0x17) |= 1;
        _dbmorph_entrypoint_4(y, m, model, arg0->unk6,
                              func_800AE080(arg1->unk0->unk10));
    }
}
#endif

void suexpressmorph_entrypoint_3(SuExpressMorph *arg0, s16 arg1) {
    arg0->unk0 = arg1;
    arg0->unk2 = func_80800000_suexpressmorph(arg0->unk0);
}

void suexpressmorph_entrypoint_4(SuExpressMorph *arg0, s32 arg1) {
    arg0->unk6 = arg1;
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/su/expressmorph/suexpressmorph_entrypoint_5.s")
#else
// NONMATCHING: register allocation only (table base in a3 / d in a1 vs a1 / temps)
void suexpressmorph_entrypoint_5(SuExpressMorph *arg0, s16 arg1) {
    SuExpressMorphData *d;
    f32 *val;
    f32 *tgt;
    s32 i;

    suexpressmorph_entrypoint_3(arg0, arg1);
    tgt = arg0->unk8;
    d = &D_80801320_suexpressmorph[arg0->unk2];
    arg0->unk5 = 0;
    arg0->unk6 = 1;
    val = d->unk7 + arg0->unk8;
    for (i = 0; i < d->unk7; i++) {
        *tgt = 0.0f;
        *val = 0.0f;
        tgt++;
        val++;
        d = &D_80801320_suexpressmorph[arg0->unk2];
    }
}
#endif
