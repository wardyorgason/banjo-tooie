#include "common.h"

void func_80800218_chpiranha(Actor *, s32);
u32* func_80100074(Actor *, u32, u32);
void flag_setValue(s32, s32);

typedef struct {
    f32 unk0[3];
    f32 unkC[3];
    f32 unk18[3];
    f32 unk24[3];
} PiranhaFish;

typedef struct {
    u8 unk0;
    u8 unk1;
    u8 pad2[0xE];
    f32 unk10;
    u8 pad14[8];
    PiranhaFish fish[1];
} PiranhaMem;

void *actor_getAdditionalMem(Actor *, u32);
s32 func_801039E4(Unk80132ED0 *);
void ml_vec3f_assign_value(f32 *, f32, f32, f32);
void ml_vec3f_sum(f32 *, f32 *, f32 *);
void func_800DF830(s32);
void func_800DF410(s32);
void *func_800DE448(f32 *, f32 *, f32, f32 *, s32);
s32 func_800DF350(void);
void *asset_load(s32);
void func_8080003C_chpiranha(Actor *, s32);
void ml_getdiff_vec3f(f32 *, f32 *, f32 *);
void ml_vec3f_add(f32 *, f32 *);
void func_80800CEC_chpiranha(s32, f32 *, f32, f32 *, f32, f32);
void func_80800EFC_chpiranha(Actor *, f32 *, f32);
void func_80800DD0_chpiranha(Actor *, PiranhaFish *);
void ml_vec3f_clear(f32 *);
void func_8080106C_chpiranha(Actor *);

void func_80800000_chpiranha(Actor *arg0)
{
    func_80100074(arg0, 0, 0);
    arg0->unk3C = 0;
    flag_setValue(0x6A8, 0);
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/piranha/func_8080003C_chpiranha.s")
#else
// NONMATCHING: frame 8 bytes small, locals 8 lower, register numbering; float literals land in .rodata not late_rodata
void func_8080003C_chpiranha(Actor *arg0, s32 arg1)
{
    PiranhaMem *mem;
    PiranhaFish *p;
    s32 s0;
    s32 i;
    void *a;
    f32 sp98[3];
    f32 sp8C[3];

    mem = actor_getAdditionalMem(arg0, 0);
    s0 = func_801039E4(arg0->unk0);
    i = 0;
    p = mem->fish;
    while (i < (arg0->unk6C_0 & 0x1FF))
    {
        ml_vec3f_assign_value(sp8C, 0.0f, p->unk24[1] - 90.0f, 0);
        ml_vec3f_sum(sp98, arg0->position, p->unk0);
        func_800DF830(2);
        func_800DF410(0xFF);
        func_800DE448(sp98, sp8C, 0.075f, NULL, s0);
        mem->unk1 |= func_800DF350();
        if (i < 10)
        {
            a = asset_load(0x637);
            if (a != NULL)
            {
                sp98[1] = *(f32 *)((u8 *)mem + 0x10) + 6.0f;
                func_800DF410(0xC0);
                func_800DF830(2);
                func_800DE448(sp98, sp8C, 0.1f, NULL, (s32)a);
                mem->unk1 |= func_800DF350();
            }
        }
        i++;
        p++;
    }
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/piranha/func_80800218_chpiranha.s")
#else
// NONMATCHING: register numbering only
void func_80101FDC(Actor *, u32);

void func_80800218_chpiranha(Actor *arg0, s32 arg1)
{
    if (arg0->unk70_10 == 7)
    {
        ((u8 *)arg0)[0x65] |= 1;
    }
    func_80101FDC(arg0, arg1);
    if (arg1 == 7)
    {
        ((u8 *)arg0)[0x65] &= ~1;
    }
}
#endif

void func_80800280_chpiranha(Actor *arg0)
{
    arg0->unk6C_0 = arg0->unk74_7;
}

f32 time_getDelta(void);
f32 func_800EFC7C(f32 *, f32 *);
f32 func_80800CAC_chpiranha(void);
f32 func_80090010(void);
s32 func_8010C9B0(f32 *, u32);
s32 func_800C2FDC(u8);
Actor *func_80106790(Unk80132ED0 *);
s32 func_800BF0E0(f32 *, f32 *, f32, f32 *, s32, s32);
s32 func_8010D284(void);
void func_80090434(s32);
void func_8008FE94(s32, f32 *);
void func_800EFCD8(f32[3], f32, f32);
void func_800FFA88(Unk80132ED0 *);
void ml_vec3f_copy(f32 *, f32 *);
f32 ml_vec3f_dot_product(f32 *, f32 *);
void ml_vec3f_normalizeMagnitude(f32 *);
void ml_getScaledVec3f(f32 *, f32 *, f32);
void func_80801250_chpiranha(f32 *, f32 *, f32 *, f32, f32, f32 *, f32 *);
void func_80801420_chpiranha(Actor *);
void func_80801508_chpiranha(Actor *);
void func_8080154C_chpiranha(Actor *);
s32 func_80801638_chpiranha(Actor *);
void func_80801690_chpiranha(Actor *, f32 *);

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/piranha/func_808002A0_chpiranha.s")
#else
// NONMATCHING: frame 168 vs 176 (locals 8 bytes low), unk6C_0-- != 0 test as sltu instead of sltiu/xori, .rodata vs R_/jtbl_ labels
void func_808002A0_chpiranha(Actor *arg0)
{
    f32 spA4[3];
    f32 sp98[3];
    f32 sp8C[3];
    f32 sp80[3];
    PiranhaMem *mem;
    f32 sp70[3];
    f32 delta;
    f32 dist;
    Actor *v;
    f32 sp50[3];
    f32 sp44[3];

    mem = actor_getAdditionalMem(arg0, 0);
    delta = time_getDelta();
    if (!func_8010C9B0(arg0->position, 0x5DC) && arg0->unk5F != 0) {
        func_800C2FDC(arg0->unk5F);
        arg0->unk5F = 0;
        flag_setValue(0x6A8, 0);
    }
    if (arg0->unk3C != NULL && arg0->unk3C->unk24_22 == 0x22F) {
        ml_vec3f_copy((f32 *)((u8 *)mem + 4), func_80106790(arg0->unk3C)->position);
        *(f32 *)((u8 *)mem + 8) += 250.0f;
    }
    ml_vec3f_copy(sp98, arg0->position);
    ml_getScaledVec3f(sp8C, (f32 *)((u8 *)arg0 + 0x28), delta);
    ml_vec3f_add(sp8C, arg0->position);
    if (func_800BF0E0(sp98, sp8C, 75.0f, sp80, 3, 0)) {
        ml_vec3f_normalizeMagnitude(sp80);
        ml_getScaledVec3f((f32 *)((u8 *)arg0 + 0x28), sp80,
                          ml_vec3f_dot_product((f32 *)((u8 *)arg0 + 0x28), sp80) * -1.5f);
        ml_getScaledVec3f((f32 *)((u8 *)arg0 + 0x18), sp80, 37.5f);
        ml_vec3f_add((f32 *)((u8 *)arg0 + 0x18), arg0->position);
        if (arg0->unk70_10 != 6) {
            *((u8 *)mem + 2) = arg0->unk70_10;
            func_80800218_chpiranha(arg0, 6);
        }
    }
    func_80801250_chpiranha((f32 *)((u8 *)arg0 + 0x18), arg0->position, (f32 *)((u8 *)arg0 + 0x28),
                            *(f32 *)((u8 *)arg0 + 0x24), 100.0f, NULL, spA4);
    func_8008FE94(5, sp70);
    dist = func_800EFC7C(arg0->position, (f32 *)((u8 *)arg0 + 0x18));
    switch (arg0->unk70_10) {
    case 7:
        if (arg0->unk3C != NULL) {
            v = func_80106790(arg0->unk3C);
            if (arg0->unk3C->unk24_22 == 0x22F) {
                ml_vec3f_copy((f32 *)((u8 *)arg0 + 0x18), (f32 *)((u8 *)mem + 4));
                ml_vec3f_copy(arg0->position, (f32 *)((u8 *)mem + 4));
            }
            if (v->unk70_10 == 2) {
                *(f32 *)((u8 *)mem + 8) += 150.0f;
                func_80800EFC_chpiranha(arg0, (f32 *)((u8 *)mem + 4), 100.0f);
                func_80800218_chpiranha(arg0, 2);
                arg0->unk3C = NULL;
                arg0->unk58 = 0.0f;
            }
        } else {
            *(f32 *)((u8 *)mem + 8) += 150.0f;
            func_80800218_chpiranha(arg0, 3);
        }
        break;
    case 1:
        if (func_80801638_chpiranha(arg0)) {
            func_80800218_chpiranha(arg0, 2);
        }
        if (arg0->unk3C != NULL && arg0->unk3C->unk24_22 == 0x22F) {
            ml_vec3f_copy((f32 *)((u8 *)arg0 + 0x18), (f32 *)((u8 *)mem + 4));
            ml_vec3f_copy(arg0->position, (f32 *)((u8 *)mem + 4));
        }
        if (dist < 2500.0f) {
            func_80800EFC_chpiranha(arg0, (f32 *)((u8 *)mem + 4), 100.0f);
        }
        break;
    case 2:
        if (dist < 2500.0f) {
            func_80800EFC_chpiranha(arg0, (f32 *)((u8 *)mem + 4), 100.0f);
        }
        func_80801508_chpiranha(arg0);
        break;
    case 3:
        ml_vec3f_copy((f32 *)((u8 *)arg0 + 0x18), sp70);
        *(f32 *)((u8 *)arg0 + 0x1C) += 50.0f;
        if (arg0->unk0->unk24_22 == 0x2C2) {
            arg0->unk58 += delta;
            if (dist < 2500.0f && 0.5f < arg0->unk58 && 0.0f < (f32)arg0->unk6C_0 && func_8010D284() != 3 &&
                5000.0f < func_80800CAC_chpiranha()) {
                func_80090434(0xD);
                arg0->unk58 -= 0.5f;
            }
            if (2500.0f < dist) {
                sp50[1] = 0.0f;
                func_800EFCD8(sp50, func_80090010(), 100.0f);
                ml_vec3f_add((f32 *)((u8 *)arg0 + 0x18), sp50);
                if (*(f32 *)((u8 *)arg0 + 0x24) < 250.0f) {
                    *(f32 *)((u8 *)arg0 + 0x24) *= 1.1f;
                }
            }
            if (7500.0f < dist) {
                if (*(f32 *)((u8 *)arg0 + 0x24) < 250.0f) {
                    *(f32 *)((u8 *)arg0 + 0x24) *= 1.1f;
                } else if (100.0f < *(f32 *)((u8 *)arg0 + 0x24)) {
                    *(f32 *)((u8 *)arg0 + 0x24) *= 0.9f;
                }
            }
            if (dist < 2750.0f) {
                func_80800EFC_chpiranha(arg0, sp70, 50.0f);
                func_80800218_chpiranha(arg0, 4);
            }
        } else {
            if (*(f32 *)((u8 *)arg0 + 0x24) < 100.0f) {
                *(f32 *)((u8 *)arg0 + 0x24) += 5.0f;
            } else if (100.0f < *(f32 *)((u8 *)arg0 + 0x24)) {
                *(f32 *)((u8 *)arg0 + 0x24) -= 5.0f;
            }
            if (dist < 2500.0f) {
                func_80800EFC_chpiranha(arg0, sp70, 50.0f);
                func_80800218_chpiranha(arg0, 4);
            }
        }
        func_8080154C_chpiranha(arg0);
        break;
    case 4:
        sp70[1] += 50.0f;
        arg0->unk58 += delta;
        if (arg0->unk0->unk24_22 == 0x2C2) {
            if (0.5f < arg0->unk58 && 0.0f < (f32)arg0->unk6C_0 && func_8010D284() != 3 &&
                5000.0f < func_80800CAC_chpiranha()) {
                func_80090434(0xD);
                arg0->unk58 -= 0.5f;
            }
        } else {
            if (0.5f < arg0->unk58 && 0.0f < (f32)arg0->unk6C_0 && func_8010D284() != 3) {
                func_80090434(0xD);
                arg0->unk58 -= 0.5f;
            }
        }
        if (0.2f < arg0->unk58 && func_8010D284() == 3) {
            if (arg0->unk6C_0-- != 0) {
                ml_vec3f_sum(sp44, mem->fish[arg0->unk6C_0].unk0, arg0->position);
                func_80801690_chpiranha(arg0, sp44);
                arg0->unk58 -= 0.2f;
            }
        }
        if (arg0->unk6C_0 == 0) {
            func_800FFA88(arg0->unk0);
        }
        if (dist < 2500.0f) {
            func_80800EFC_chpiranha(arg0, sp70, 50.0f);
        }
        if (2500.0f < dist || 0.0f < func_80800CAC_chpiranha()) {
            func_80800218_chpiranha(arg0, 3);
        } else {
            func_8080154C_chpiranha(arg0);
        }
        break;
    case 5:
        ml_vec3f_copy((f32 *)((u8 *)arg0 + 0x18), (f32 *)((u8 *)mem + 4));
        if (arg0->unk0->unk24_22 != 0x2C2) {
            if (dist < 2500.0f) {
                func_80800218_chpiranha(arg0, 2);
            }
            func_80801508_chpiranha(arg0);
        } else if (7500.0f < func_80800CAC_chpiranha() && dist < 2500.0f) {
            func_80800218_chpiranha(arg0, 2);
        }
        break;
    case 6:
        if (dist < 2500.0f) {
            func_80800218_chpiranha(arg0, *((u8 *)mem + 2));
        }
        break;
    }
    if (mem->unk1 != 0) {
        if (arg0->unk70_10 != 7) {
            func_80801420_chpiranha(arg0);
        }
    }
    mem->unk1 = 0;
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/piranha/func_80800CAC_chpiranha.s")
#else
// NONMATCHING: register choice only ($f2 vs $f16 for v[1])
void func_8008FFBC(f32 *);

f32 func_80800CAC_chpiranha(void)
{
    f32 v[3];
    f32 ret;

    func_8008FFBC(v);
    ret = v[0] * v[0] + v[1] * v[1] + v[2] * v[2];
    return ret;
}
#endif

f32 rand_fBounded(f32, f32);
void ml_vec3f_assign_value(f32 *, f32, f32, f32);
f32 func_800EFC7C(f32 *, f32 *);

void func_80800CEC_chpiranha(s32 arg0, f32 *arg1, f32 arg2, f32 *arg3, f32 arg4, f32 arg5)
{
    f32 neg;
    f32 x;
    f32 y;
    f32 z;
    s32 i;

    neg = -arg2;
    i = 0;
    do
    {
        x = rand_fBounded(neg, arg2);
        y = rand_fBounded(neg, arg2);
        z = rand_fBounded(neg, arg2);
        ml_vec3f_assign_value(arg1, x, y, z);
        i++;
    } while (i < 10 && func_800EFC7C(arg0, arg1) < arg2 * arg2);
    *arg3 = rand_fBounded(arg4, arg5);
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/piranha/func_80800DD0_chpiranha.s")
#else
// NONMATCHING: operand order of the two state==1 compares (bne v1,v0 vs v0,v1)
void func_80800DD0_chpiranha(Actor *arg0, PiranhaFish *arg1)
{
    s32 state;
    f32 a;
    f32 b;
    f32 c;

    state = arg0->unk70_10;
    if (state != 7) {
        a = (state == 4) ? ((arg0->unk0->unk24_22 == 0x2C2) ? 150.0f : 50.0f) : ((state == 3) ? 100.0f : 150.0f);
        if (1 == state) {
            b = 20.0f;
        } else {
            b = 40.0f;
        }
        if (1 == state) {
            c = 40.0f;
        } else {
            c = 80.0f;
        }
        func_80800CEC_chpiranha((s32)arg1, arg1->unk18, a, &arg1->unk24[2], b, c);
    } else {
        func_80800CEC_chpiranha((s32)arg1, arg1->unk18, 5.0f, &arg1->unk24[2], 5.0f, 5.0f);
    }
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/piranha/func_80800EFC_chpiranha.s")
#else
// NONMATCHING: extra saved register s1 and pointer kept in a register instead of spilled at 0x28
void func_80800EFC_chpiranha(Actor *arg0, f32 *arg1, f32 arg2)
{
    f32 sp3C[3];
    s32 state;

    ml_getdiff_vec3f(sp3C, arg0->position, arg1);
    state = arg0->unk70_10;
    if (state != 7)
    {
        if (arg0->unk0->unk24_22 != 0x2C2)
        {
            func_80800CEC_chpiranha((s32)sp3C, (f32 *)((u8 *)arg0 + 0x18), arg2, (f32 *)((u8 *)arg0 + 0x24), (state == 5) ? 20.0f : 25.0f, (state == 5) ? 20.0f : 30.0f);
        }
        else
        {
            func_80800CEC_chpiranha((s32)sp3C, (f32 *)((u8 *)arg0 + 0x18), arg2, (f32 *)((u8 *)arg0 + 0x24), (state == 5) ? 20.0f : 25.0f, (state == 5) ? 20.0f : 30.0f);
        }
    }
    else
    {
        func_80800CEC_chpiranha((s32)sp3C, (f32 *)((u8 *)arg0 + 0x18), 5.0f, (f32 *)((u8 *)arg0 + 0x24), 5.0f, 5.0f);
    }
    ml_vec3f_add((f32 *)((u8 *)arg0 + 0x18), arg1);
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/piranha/func_8080106C_chpiranha.s")
#else
// NONMATCHING: register choice, save order and one stack slot only (mem spill 88 vs 92)
void func_8080106C_chpiranha(Actor *arg0)
{
    void *mem;
    PiranhaFish *p;
    s32 i;
    s32 n;

    n = arg0->unk6C_0 & 0x1FF;
    func_80100074(arg0, 0, n * 0x30 + 0x1C);
    mem = actor_getAdditionalMem(arg0, 0);
    i = 0;
    p = (PiranhaFish *)((u8 *)mem + 0x1C);
    while (i < (arg0->unk6C_0 & 0x1FF))
    {
        if (arg0->unk0->unk24_22 == 0x2C1)
        {
            ml_vec3f_assign_value(&p->unk0[0], rand_fBounded(-150.0f, 150.0f), rand_fBounded(-150.0f, 150.0f), rand_fBounded(-150.0f, 150.0f));
        }
        else
        {
            ml_vec3f_assign_value(&p->unk0[0], 0.0f, -50.0f, 0.0f);
        }
        ml_vec3f_clear(&p->unkC[0]);
        ml_vec3f_clear(&p->unk24);
        func_80800DD0_chpiranha(arg0, p);
        i++;
        p++;
    }
    ml_vec3f_assign_value((f32 *)((u8 *)arg0 + 0x28), 0.0f, 1.0f, 0.0f);
    func_80800EFC_chpiranha(arg0, (f32 *)((u8 *)mem + 4), 100.0f);
}
#endif

void ml_vec3f_apply_scale(f32 *, f32);

void func_80801210_chpiranha(f32 *arg0, f32 arg1, f32 arg2)
{
    if (arg1 != 0.0f)
    {
        ml_vec3f_apply_scale(arg0, arg2 / arg1);
    }
}

f32 ml_vec3f_magnitude(f32 *);
f32 time_getDelta(void);
void func_800F18FC(f32 *, f32 *, f32 *);

void func_80801250_chpiranha(f32 *arg0, f32 *arg1, f32 *arg2, f32 arg3, f32 arg4, f32 *arg5, f32 *arg6)
{
    f32 delta;
    f32 mag;
    f32 sp3C[3];

    delta = time_getDelta();
    ml_getdiff_vec3f(arg6, arg0, arg1);
    mag = ml_vec3f_magnitude(arg6);
    if (mag < arg4 + arg4) {
        func_80801210_chpiranha(arg6, mag, 8.0f * arg3);
    } else {
        func_80801210_chpiranha(arg6, mag, arg3 + arg3);
    }
    arg1[0] += arg2[0] * delta + arg6[0] * delta * delta;
    arg1[1] += arg2[1] * delta + arg6[1] * delta * delta;
    arg1[2] += arg2[2] * delta + arg6[2] * delta * delta;
    arg2[0] += arg6[0] * delta;
    arg2[1] += arg6[1] * delta;
    arg2[2] += arg6[2] * delta;
    mag = ml_vec3f_magnitude(arg2);
    if (arg3 < mag) {
        func_80801210_chpiranha(arg2, mag, arg3);
    }
    if (arg5 != NULL) {
        ml_vec3f_clear(sp3C);
        func_800F18FC(arg2, sp3C, arg5);
    }
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/piranha/func_80801420_chpiranha.s")
#else
// NONMATCHING: "move s2,zero" and "addiu s0,v0,28" scheduled in the other order; 2500.0f literal goes to .rodata, not late_rodata
typedef struct {
    u8 pad0[0x1C];
    PiranhaFish fish[1];
} PiranhaMem2;

void func_80800DD0_chpiranha(Actor *, PiranhaFish *);

void func_80801420_chpiranha(Actor *arg0)
{
    s32 i;
    PiranhaFish *p;
    f32 tmp[4];

    p = ((PiranhaMem2 *)actor_getAdditionalMem(arg0, 0))->fish;
    for (i = 0; i < arg0->unk6C_0; i++) {
        func_80801250_chpiranha(p->unk18, p->unk0, p->unkC, p->unk24[2], 150.0f, p->unk24, tmp);
        if (func_800EFC7C(p->unk0, p->unk18) < 2500.0f) {
            func_80800DD0_chpiranha(arg0, p);
        }
        p++;
    }
}
#endif

s32 func_8010C500(Actor *);
s32 func_8010C9B0(f32 *, u32);
s32 rand_iBounded(s32, s32);
void *actor_getAdditionalMem(Actor *, u32);
f32 func_80800CAC_chpiranha(void);
void func_80800EFC_chpiranha(Actor *, f32 *, f32);

void func_80801508_chpiranha(Actor *arg0)
{
    if (func_8010C500(arg0) != 0)
    {
        if (func_8010C9B0(arg0->position, 0x384) != 0)
        {
            func_80800218_chpiranha(arg0, 3);
        }
    }
}

void func_8080154C_chpiranha(Actor *arg0)
{
    s32 s1;

    s1 = 0;
    if (func_8010C500(arg0) == 0)
    {
        s1 = 1;
    }
    if (arg0->unk0->unk24_22 != 0x2C2)
    {
        if (func_8010C9B0(arg0->position, 0x384) == 0)
        {
            s1 = 1;
        }
    }
    else if (func_80800CAC_chpiranha() < 2500.0f)
    {
        if ((f32)rand_iBounded(0x19, 0x4B) < arg0->unk58)
        {
            s1 = 1;
            arg0->unk58 = 0.0f;
        }
    }
    if (s1)
    {
        func_80800218_chpiranha(arg0, 5);
        func_80800EFC_chpiranha(arg0, (f32 *)((u8 *)actor_getAdditionalMem(arg0, 0) + 4), 100.0f);
    }
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/piranha/func_80801638_chpiranha.s")
#else
// NONMATCHING: branch-likely vs plain branch, register choice only
void *actor_getAdditionalMem(Actor *, u32);

s32 func_80801638_chpiranha(Actor *arg0)
{
    u32 ret = 1;

    if (arg0->unk3C != NULL)
    {
        ret = arg0->unk3C->unk12_1 ^ ((u32 *)actor_getAdditionalMem(arg0, 0))[6];
        ret = ret != 0;
    }
    return ret;
}
#endif

extern s32 D_80801B10_chpiranha;
s32 func_800BBCB8(f32 *, f32 *, f32, s32, s32 *);

void func_80801690_chpiranha(Actor *arg0, f32 *arg1)
{
    func_800BBCB8(arg1, 0, 1.0f, 1, &D_80801B10_chpiranha);
}

extern Actor* _subaddiefind_entrypoint_0(f32 *, s32, s32, s32);

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/piranha/func_808016D0_chpiranha.s")
#else
// NONMATCHING: the shared out-param address is spilled and reused instead of recomputed; stack slots shift by 4
s32 func_808016D0_chpiranha(Actor *arg0)
{
    Actor *a1;
    Actor *a2;
    f32 d1;
    f32 d2;

    a1 = _subaddiefind_entrypoint_0(arg0->position, 0x211, -1, &d1);
    a2 = _subaddiefind_entrypoint_0(arg0->position, 0x199, -1, &d2);
    if (a2 != NULL && a1 == NULL)
    {
        a1 = a2;
    }
    if (a2 != NULL && a1 != NULL && (d2 < d1 || 500.0f < d1))
    {
        a1 = a2;
        d1 = d2;
    }
    a2 = _subaddiefind_entrypoint_0(arg0->position, 0x19A, -1, &d2);
    if (a2 != NULL && a1 == NULL)
    {
        a1 = a2;
    }
    if (a2 != NULL && a1 != NULL && (d2 < d1 || 500.0f < d1))
    {
        a1 = a2;
        d1 = d2;
    }
    if (a1 != NULL)
    {
        arg0->unk3C = a1->unk0;
    }
    else
    {
        arg0->unk3C = NULL;
    }
    if (500.0f < d1)
    {
        arg0->unk3C = NULL;
    }
    return (s32)a1;
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/piranha/func_8080182C_chpiranha.s")
#else
// NONMATCHING: frame 96 vs 88 and stack slot offsets of the spilled locals, temp registers, tail scheduling
typedef struct {
    u8 unk0;
    u8 unk1;
    u8 pad2[2];
    f32 unk4[3];
    f32 unk10;
    f32 unk14;
    s32 unk18;
} PiranhaMem2b;

s32 func_8080182C_chpiranha(Actor *arg0, s32 arg1, s32 arg2)
{
    PiranhaMem2b *mem;
    Actor *found;
    f32 sp4C[3];
    f32 sp40[3];
    f32 sp34[3];
    s32 r1;
    s32 r2;

    if (arg1 == 0x95) {
        func_8080106C_chpiranha(arg0);
        mem = actor_getAdditionalMem(arg0, 0);
        found = (Actor *)func_808016D0_chpiranha(arg0);
        mem->unk10 = arg0->position[1];
        ml_vec3f_copy(mem->unk4, (arg0->unk3C != NULL) ? found->position : arg0->position);
        if (arg0->unk0->unk24_22 == 0x2C1) {
            mem->unk4[1] += 250.0f;
        } else {
            mem->unk4[1] += 100.0f;
        }
        ml_vec3f_copy(arg0->position, mem->unk4);
        ml_vec3f_copy((f32 *)((u8 *)arg0 + 0x18), arg0->position);
        ml_vec3f_copy(sp4C, arg0->position);
        ml_vec3f_copy(sp40, arg0->position);
        sp4C[1] += 50.0f;
        sp40[1] -= 500.0f;
        if (func_800BEF00(sp4C, sp40, sp34, arg0->unk14) != 0) {
            mem->unk10 = sp40[1];
        }
        mem->unk18 = (arg0->unk3C != NULL) ? ((u32)*(u16 *)((u8 *)arg0->unk3C + 0x12) >> 1) : 0;
        mem->unk1 = 1;
        if (arg0->unk3C != NULL) {
            flag_setValue(0x34, 1);
        }
        if (arg0->unk0->unk24_22 == 0x2C1) {
            func_80800218_chpiranha(arg0, arg0->unk3C ? 1 : 2);
        } else {
            func_80800218_chpiranha(arg0, arg0->unk3C ? 7 : 2);
        }
        arg0->unk58 = 0.0f;
        r1 = func_800DB9B0();
        r2 = flag_getValue(0x650);
        ((u8 *)arg0)[0x65] = (((u8 *)arg0)[0x65] & ~0x10) | (((r2 | r1) << 4) & 0x10);
        return 1;
    }
    return 0;
}
#endif

extern ActorData D_80801B60_chpiranha;
ActorData* chpiranha_entrypoint_0()
{
    return &D_80801B60_chpiranha;
}
extern ActorData D_80801BA8_chpiranha;
ActorData* chpiranha_entrypoint_1()
{
    return &D_80801BA8_chpiranha;
}
extern ActorData D_80801BF0_chpiranha;
ActorData* chpiranha_entrypoint_2()
{
    return &D_80801BF0_chpiranha;
}
