#include "common.h"

extern Actor* func_80106790(Unk80132ED0*);

extern ActorData D_80800A10_chbadshad;
ActorData* chbadshad_entrypoint_0()
{
    return &D_80800A10_chbadshad;
}
#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/bad/shad/func_8080000C_chbadshad.s")
#else
// NONMATCHING: register numbers only in the 0x7A update
extern void func_8010A800(Actor*, s32);
extern s32 func_80102F74(Actor*, s32);
void func_8080000C_chbadshad(Actor* arg0)
{
    Actor* a;

    func_8010A800(arg0, 5);
    a = (arg0->unk40 != NULL) ? func_80106790(arg0->unk40) : NULL;
    if (a != NULL) {
        if (func_80102F74(a, 0x82000000)) {
            *(u8*)((u8*)arg0 + 0x7A) |= 0xC0;
        } else {
            *(u8*)((u8*)arg0 + 0x7A) = (*(u8*)((u8*)arg0 + 0x7A) & 0xFF3F) | 0x80;
        }
    }
}
#endif

extern s32 func_8001211C(void);
extern void func_8080082C_chbadshad(Actor*);
void func_80800090_chbadshad(Actor* arg0)
{
    if (arg0->unk64_17) {
        return;
    }
    if (*(s32*)((u8*)arg0 + 0x18) < func_8001211C() - 1) {
        func_8080082C_chbadshad(arg0);
    }
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/bad/shad/func_808000E0_chbadshad.s")
#else
// NONMATCHING: frame 8 small, scale/shadow spills 8 low, 0.18f from .rodata not R_80800A00, regs/scheduling
extern void func_800DF410(s32);
extern f32 func_800DF428(f32);
extern void func_800DF470(s32);
extern void func_800DF830(s32);
extern s32 _subaddiefade_entrypoint_0(Actor*);
extern f32* func_80101918(f32);
extern s32 func_801039E4(Unk80132ED0*);
extern void* func_800DE448(f32*, f32*, f32, f32*, s32);
extern f32 ml_map_f(f32, f32, f32, f32, f32);

void func_808000E0_chbadshad(Actor* arg0, s32 arg1)
{
    f32 f;
    Actor* a;
    f32* p;
    void* v;

    if (arg0->unk64_17) {
        return;
    }
    f = arg0->scale;
    a = NULL;
    if (arg0->unk40 != NULL) {
        a = func_80106790(arg0->unk40);
    }
    if (a != NULL) {
        func_800DF410(_subaddiefade_entrypoint_0(a));
    }
    if (a == NULL || !a->unk74_26) {
        f *= ml_map_f(*(f32*)((u8*)arg0 + 0x24), 0.0f, 800.0f, 0.53f, 0.18f);
    } else {
        f *= 0.5f;
    }
    func_800DF470(1);
    func_800DF428(4000.0f);
    func_800DF830(arg0->unk7A_14);
    if (arg0->unk7A_14 == 3) {
        v = func_800DE448(arg0->position, arg0->rotation, f, NULL, func_801039E4(arg0->unk0));
        if (v != NULL) {
            *(u8*)((u8*)arg0 + 0x7E) |= 0x10;
        } else {
            *(u8*)((u8*)arg0 + 0x7E) &= ~0x10;
        }
    } else {
        p = func_80101918(f);
        v = func_800DE448(arg0->position, arg0->rotation, f, p, func_801039E4(arg0->unk0));
        if (v != NULL) {
            *(u8*)((u8*)arg0 + 0x7E) |= 0x10;
        } else {
            *(u8*)((u8*)arg0 + 0x7E) &= ~0x10;
        }
    }
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/bad/shad/func_8080028C_chbadshad.s")
#else
// NONMATCHING: bltz vs bltzl, register numbers, arg0 load from stack after each &&, sra vs sll on 0x1C sign test
typedef struct {
    u8 pad0[0x70];
    s32 unk70_25 : 7;
    s32 unk70_24 : 1;
    s32 unk70_23 : 1;
    s32 unk70_22 : 1;
    s32 unk70_21 : 1;
    s32 unk70_20 : 1;
    s32 unk70_19 : 1;
    s32 unk70_18_0 : 19;
} ShadBits70;

typedef struct {
    u8 pad0[0x78];
    s32 unk78_31_4 : 28;
    s32 unk78_3 : 1;
    s32 unk78_2_0 : 3;
} ShadBits78;

typedef struct {
    u8 pad0[0x1C];
    s32 unk1C_31 : 1;
    s32 unk1C_30_0 : 31;
} ShadBits1C;

extern s32 func_8080078C_chbadshad(Actor*, Actor*);
extern void* func_80105494(Actor*);
extern s32 func_80104668(Actor*, f32*, f32*, f32*, f32*);
extern s32 func_8010518C(Actor*);
extern void func_8010279C(Actor*, f32*);
extern s32 func_8080086C_chbadshad(Actor*, Actor*, f32*, f32*);

f32 func_8080028C_chbadshad(Actor* arg0, Actor* arg1, f32* arg2)
{
    f32 rot[3];
    f32 sp30;

    sp30 = 0.0f;
    if (!((ShadBits78*)arg0)->unk78_3
        && (arg1->actorData[1] & 0x80008000) == 0
        && arg1->unk7E < 0
        && (s32)arg2[0] == (s32)arg1->position[0]
        && (s32)arg2[2] == (s32)arg1->position[2]) {
        arg1->position[0] = arg2[0];
        arg1->position[2] = arg2[2];
        return sp30;
    }
    if (((ShadBits70*)arg0)->unk70_19) {
        ml_vec3f_copy(arg1->position, arg2);
        return 0.0f;
    }
    if (arg0->unk8E != 0 && func_80105494(arg0) == NULL) {
        if (func_80104668(arg0, arg2, arg1->position, rot, &sp30) != 0) {
            arg1->actorData[1] = func_8010518C(arg0);
            func_8010279C(arg1, rot);
            if (((ShadBits1C*)arg1)->unk1C_31) {
                *(u8*)((u8*)arg1 + 0x65) &= ~1;
            } else {
                *(u8*)((u8*)arg1 + 0x65) |= 1;
            }
            return sp30;
        }
    }
    if (func_8080086C_chbadshad(arg1, arg0, &sp30, arg2) == 0) {
        *(u8*)((u8*)arg1 + 0x65) &= ~1;
    } else if (((ShadBits1C*)arg1)->unk1C_31) {
        *(u8*)((u8*)arg1 + 0x65) &= ~1;
    } else {
        *(u8*)((u8*)arg1 + 0x65) |= 1;
    }
    return sp30;
}
#endif

extern Actor* func_80800664_chbadshad(Actor*, f32*, f32);
void chbadshad_entrypoint_1(Actor* arg0, f32* arg1, f32 arg2)
{
    Actor* a = func_80800664_chbadshad(arg0, arg1, arg2);
    if (a != NULL) {
        a->scale = arg2;
    }
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/bad/shad/chbadshad_entrypoint_2.s")
#else
// NONMATCHING: order of move s0,a3 / sw a2,64(sp) and temp vector slot (44 vs 40)
extern s32 _subaddieskeleton_entrypoint_0(Actor*, s32, f32*);
s32 chbadshad_entrypoint_2(Actor* arg0, s32 arg1, f32 arg2, f32* arg3)
{
    f32 sp2C[3];
    f32* p;

    p = arg3;
    if (arg3 == NULL) {
        p = sp2C;
    }
    if (_subaddieskeleton_entrypoint_0(arg0, arg1, p)) {
        chbadshad_entrypoint_1(arg0, p, arg2);
        if (arg0->unk40 != NULL) {
            ml_vec3f_copy(p, func_80106790(arg0->unk40)->position);
        }
        return 1;
    } else {
        return 0;
    }
}
#endif

extern void chbadshad_entrypoint_1(Actor*, f32*, f32);
extern s32 chbadshad_entrypoint_2(Actor*, s32, f32, f32*);
void chbadshad_entrypoint_3(Actor* arg0, f32* arg1, s32 arg2, f32 arg3, s16* arg4)
{
    s32 state;

    if (*arg4 != -1) {
        state = arg0->unk70_10;
        do {
            if (state == *arg4) {
                chbadshad_entrypoint_2(arg0, arg2, arg3, NULL);
                return;
            }
            arg4++;
        } while (*arg4 != -1);
    }
    chbadshad_entrypoint_1(arg0, arg1, arg3);
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/bad/shad/chbadshad_entrypoint_4.s")
#else
// NONMATCHING: frame size and stack slots (56/0x24-base vs 48/0x18-base), bltz vs bltzl
extern Actor* func_801084B0(s32, Actor**);
extern f32 func_8080028C_chbadshad(Actor*, Actor*, f32*);
void chbadshad_entrypoint_4(Unk80132ED0* arg0, f32 arg1, f32 arg2, f32 arg3, f32 arg4)
{
    Actor* b;
    f32 scale;
    Actor* a;
    Unk80132ED0* p;
    f32 vec[3];

    p = arg0;
    scale = arg1;
    a = func_80106790(p);
    vec[0] = arg2;
    vec[1] = arg3;
    vec[2] = arg4;
    if (a->unk64_17 == 0) {
        b = func_801084B0(0x243, &a);
        if (b != NULL) {
            b->unk14 = a->unk14;
            *(f32*)((u8*)b + 0x24) = func_8080028C_chbadshad(a, b, vec);
            if (b->unk64_17 == 0) {
                a->unk40 = b->unk0;
                b->scale = scale;
                b->unk40 = p;
                b->actorData[0] = func_8001211C();
            }
        }
    }
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/bad/shad/func_80800664_chbadshad.s")
#else
// NONMATCHING: register allocation (arg0/arg1/b in different saved regs) and frame size
extern void _chbaddiesetup_entrypoint_5(s32, s32, s32, s32, s32, s32);
extern void _chbadshad_entrypoint_4();
extern f32 func_8080028C_chbadshad(Actor*, Actor*, f32*);
Actor* func_80800664_chbadshad(Actor* arg0, f32* arg1, f32 arg2)
{
    Actor* b;

    if (arg0->unk64_17) {
        if (arg0->unk40 != NULL) {
            func_8080082C_chbadshad(func_80106790(arg0->unk40));
        }
        return NULL;
    }
    if (arg0->unk40 == NULL) {
        _chbaddiesetup_entrypoint_5((s32)&_chbadshad_entrypoint_4, (s32)arg0->unk0, *(s32*)&arg2,
                                    ((s32*)arg1)[0], ((s32*)arg1)[1], ((s32*)arg1)[2]);
        return NULL;
    }
    b = func_80106790(arg0->unk40);
    if (b->unk64_17) {
        return NULL;
    }
    if (func_8080078C_chbadshad(b, arg0)) {
        *(f32*)((u8*)b + 0x24) = func_8080028C_chbadshad(arg0, b, arg1);
    } else {
        b->position[0] = arg1[0];
        b->position[2] = arg1[2];
    }
    b->actorData[0] = func_8001211C();
    b->scale = arg2;
    return b;
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/bad/shad/func_8080078C_chbadshad.s")
#else
// NONMATCHING: register numbers only (one extra temp live in the original)
typedef struct {
    u8 pad0[0x1A];
    u16 unk1A;
} ShadUnk80132ED0;

extern s32 func_80104544(Actor*);
extern int func_800DB9B0(void);
s32 func_8080078C_chbadshad(Actor* arg0, Actor* arg1)
{
    if (arg0->unk7E >= 0) {
        return 1;
    }
    if (func_80104544(arg1)) {
        return 1;
    }
    if (func_800DB9B0()) {
        return 1;
    }
    if (arg0->unk7A_14 == 3) {
        return 1;
    }
    return ((func_8001211C() ^ ((u32)((ShadUnk80132ED0*)arg0->unk0)->unk1A >> 5)) & 3) == 0;
}
#endif

extern void actor_mark_delete(Actor*);
void func_8080082C_chbadshad(Actor* arg0)
{
    Actor* a;

    if (arg0->unk40 != NULL) {
        a = func_80106790(arg0->unk40);
        a->unk40 = NULL;
    }
    actor_mark_delete(arg0);
}

u32 func_8010A654(Actor*, s32);
s32 func_800C6A7C(f32*, f32*, f32*, s32);
f32 ml_max_f(f32, f32);
void func_800F1988(f32*, f32*, f32*);
void func_801045AC(Actor*, f32*, f32*, s32);

s32 func_8080086C_chbadshad(Actor* arg0, Actor* arg1, f32* arg2, f32* arg3)
{
    f32 a[3];
    f32 b[3];
    f32 c[3];
    f32 rot[3];
    u32 idx;
    s32* p;

    idx = func_8010A654(arg1, 0);
    ml_vec3f_copy(a, arg3);
    ml_vec3f_copy(b, arg3);
    a[1] += 80.0f;
    b[1] -= 100.0f;
    p = (s32*)func_800C6A7C(a, b, c, arg0->unk14);
    if (p == NULL) {
        b[1] = arg3[1] - 2000.0f;
        p = (s32*)func_800C6A7C(a, b, c, arg0->unk14);
        if (p == NULL) {
            *arg2 = 0.0f;
            func_8010A654(arg1, idx);
            arg0->actorData[1] = 0;
            return 0;
        }
    }
    arg0->actorData[1] = p[2];
    func_8010A654(arg1, idx);
    ml_vec3f_copy(arg0->position, b);
    *arg2 = ml_max_f(0.0f, arg3[1] - arg0->position[1]);
    func_800F1988(c, &rot[0], &rot[1]);
    rot[2] = 0.0f;
    func_8010279C(arg0, rot);
    if (arg1->unk8E != 0) {
        func_801045AC(arg1, c, arg0->position, p[2]);
    }
    return 1;
}
