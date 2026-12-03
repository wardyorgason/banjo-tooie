#include "common.h"

void func_80800218_chpiranha(Actor *, s32);
u32* func_80100074(Actor *, u32, u32);
void flag_setValue(s32, s32);

void func_80800000_chpiranha(Actor *arg0)
{
    func_80100074(arg0, 0, 0);
    arg0->unk3C = 0;
    flag_setValue(0x6A8, 0);
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/piranha/func_8080003C_chpiranha.s")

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

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/piranha/func_808002A0_chpiranha.s")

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

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/piranha/func_80800DD0_chpiranha.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/piranha/func_80800EFC_chpiranha.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/piranha/func_8080106C_chpiranha.s")

void ml_vec3f_apply_scale(f32 *, f32);

void func_80801210_chpiranha(f32 *arg0, f32 arg1, f32 arg2)
{
    if (arg1 != 0.0f)
    {
        ml_vec3f_apply_scale(arg0, arg2 / arg1);
    }
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/piranha/func_80801250_chpiranha.s")

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/piranha/func_80801420_chpiranha.s")
#else
// NONMATCHING: "move s2,zero" and "addiu s0,v0,28" scheduled in the other order; 2500.0f literal goes to .rodata, not late_rodata
typedef struct {
    f32 unk0[3];
    f32 unkC[3];
    f32 unk18[3];
    f32 unk24[2];
    s32 unk2C;
} PiranhaFish;

typedef struct {
    u8 pad0[0x1C];
    PiranhaFish fish[1];
} PiranhaMem;

void func_80801250_chpiranha(f32 *, f32 *, f32 *, s32, f32, f32 *, f32 *);
void func_80800DD0_chpiranha(Actor *, PiranhaFish *);

void func_80801420_chpiranha(Actor *arg0)
{
    s32 i;
    PiranhaFish *p;
    f32 tmp[4];

    p = ((PiranhaMem *)actor_getAdditionalMem(arg0, 0))->fish;
    for (i = 0; i < arg0->unk6C_0; i++) {
        func_80801250_chpiranha(p->unk18, p->unk0, p->unkC, p->unk2C, 150.0f, p->unk24, tmp);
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

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/piranha/func_808016D0_chpiranha.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/piranha/func_8080182C_chpiranha.s")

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
