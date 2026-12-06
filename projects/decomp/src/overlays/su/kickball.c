#include "common.h"
#include "maps.h"
#include "core2/1EC8070.h"
#include "core2/1EB5980.h"
#include "core2/1EC9740.h"

/* prototypes for functions and data used below */
void* actor_getAdditionalMem(Actor*, u32);
extern f32 D_80801234_sukickball[];
extern Vec3f D_80801200_sukickball;
extern Vec3f D_80801228_sukickball;
extern Vec3f D_8080120C_sukickball;
s32 func_800BF340(f32*, f32*, f32*, s32, f32);
void func_800EFDE8(f32*, f32*, f32*);
void func_800DF47C(s32 (*)(Actor*), Actor*);
f32 func_800138D0(f32);
s32 func_801015D0(Actor*);
s32 func_800DF350(void);
s32 func_80104130(void);
void func_800DBEFC(void*, s32, f32*);
void func_800DF410(s32);
extern s32 D_80801218_sukickball[];

void func_800DF830(s32);
void func_800DF744(s32, s32);
void* func_800DE448(f32*, f32*, f32, f32*, s32);
s32 func_801039E4(Unk80132ED0*);
void func_80101870(Actor*, void*);
f32 func_80102D78(Actor*, f32*);
s32 func_80102CF4(Actor*, f32);
void func_80102B2C(Actor*, f32);
s32 func_801022E4(Actor*);
void* func_80104248(Actor*);
void anctrl_setIndex(void*, s32);
void anctrl_start(void*);
f32 ml_map_f(f32, f32, f32, f32, f32);
void func_80101CDC(Actor*, f32);
s32 func_80101E14(Actor*, f32);
void func_800C4140(u32, f32*, u32);
s32 map_getCurrent(void);
void func_800F8294(s32, f32*);
void func_800D2748(s32, s32);
void func_800D2770(s32, s32);
s32 func_800D24E8(s32, s32, s32);
void func_800D28A0(s32);

void func_80800000_sukickball(Unk80132ED0* arg0, s32 arg1, f32* arg2, f32 arg3)
{
    Vec3f v;

    v = D_80801200_sukickball;
    func_800DF830(3);
    func_800DE448(arg2, v.f, arg3, 0, func_801039E4(arg0));
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/su/kickball/sukickball_entrypoint_0.s")
#else
// NONMATCHING: d/mem kept in s1/regs instead of stack slots (frame 80 vs 88), mul operand order
void sukickball_entrypoint_0(Actor* arg0, s32 arg1)
{
    u8* mem = actor_getAdditionalMem(arg0, 0);
    Vec3f v;
    s32 d;
    Vec3f w;

    v = D_8080120C_sukickball;
    v.f[1] = 0.0f;
    v.f[0] = arg0->rotation[0];
    v.f[2] = arg0->rotation[2];
    func_800DF47C(func_801015D0, arg0);
    d = *(u8*)((u8*)arg0 + 0x9B) * func_800138D0(*(f32*)(mem + 0x14));
    if (d < 0) {
        d = -d;
    }
    if (d >= 0x61) {
        func_800DF744(3, 1);
        func_800DF410(d);
        func_800DE448(arg0->position, v.f, arg0->scale, 0, func_8010347C(arg0->unk0));
        if (func_800DF350()) {
            func_800DBEFC((void*)func_80104130(), 4, (f32*)(mem + 8));
        }
    }
    if (d < 0xA0) {
        func_800DF744(3, 2);
        func_800DF410(*(u8*)((u8*)arg0 + 0x9B) - d);
        func_800DE448(arg0->position, v.f, arg0->scale, 0, func_8010347C(arg0->unk0));
        if (func_800DF350()) {
            func_800DBEFC((void*)func_80104130(), 5, (f32*)(mem + 8));
        }
    }
    if (func_800DF350()) {
        w.f[0] = arg0->position[0];
        w.f[1] = arg0->position[1] - 30.0f;
        w.f[2] = arg0->position[2];
        func_80800000_sukickball(arg0->unk3C, arg1, w.f, 0.4f);
    }
}
#endif

void sukickball_entrypoint_1(Actor* arg0, s32 arg1)
{
    func_800DF744(1, D_80801218_sukickball[arg0->unk6C_0]);
    func_80101870(arg0, (void*)arg1);
    if (arg0->unk7C_12) {
        func_80800000_sukickball(arg0->unk3C, arg1, arg0->position, 0.5f);
    }
}

void sukickball_entrypoint_2(Actor* arg0, f32 arg1, f32 arg2)
{
    u8* mem = actor_getAdditionalMem(arg0, 0);

    if (*(f32*)((u8*)arg0 + 0x24) > 0.5f) {
        if (func_801022E4(arg0) == 0x63) {
            anctrl_setIndex(func_80104248(arg0), 0x1D7);
            anctrl_start(func_80104248(arg0));
        }
        func_80101CDC(arg0, ml_map_f(*(f32*)((u8*)arg0 + 0x24), arg1, arg2, 1.0f, 0.5f));
    } else {
        if (func_801022E4(arg0) != 0x63) {
            anctrl_setIndex(func_80104248(arg0), 0x63);
            func_80101CDC(arg0, 8.0f);
            anctrl_start(func_80104248(arg0));
        }
    }
    if (*(f32*)(mem + 4) <= 0.0f) {
        if (func_80101E14(arg0, 0.5f) != 0 || func_80101E14(arg0, 0.0f) != 0) {
            func_800C4140(0xE627D4AE, arg0->position, 0x3E800640);
            *(f32*)(mem + 4) = 1.0f;
        }
    }
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/su/kickball/sukickball_entrypoint_3.s")
#else
// NONMATCHING: last test is beql instead of bnel (same behaviour)
s32 sukickball_entrypoint_3(void)
{
    switch (map_getCurrent()) {
    case MAP_C6_MT_KICKBALL_1:
    case MAP_12E_HP_KICKBALL_1:
        break;
    case MAP_C8_MT_KICKBALL_2:
    case MAP_12F_HP_KICKBALL_2:
        return 1;
    case MAP_C9_MT_KICKBALL_3:
    case MAP_130_HP_KICKBALL_3:
        return 2;
    case MAP_17F_MP_KICKBALL_1:
    case MAP_180_MP_KICKBALL_2:
        return 4;
    case MAP_BB_MT_KICKBALL_STADIUM:
        return 3;
    }
    return 0;
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/su/kickball/sukickball_entrypoint_4.s")
#else
// NONMATCHING: float constants .rodata vs R_ labels only
void sukickball_entrypoint_4(s32 arg0, f32* arg1)
{
    arg1[1] = 0.0f;
    switch (arg0) {
    case 0:
        arg1[0] = 846.0f;
        if (arg1[2] < -108.0f || arg1[2] > 108.0f) {
            arg1[2] = rand_fBounded(-108.0f, 108.0f);
        }
        break;
    case 2:
        if (arg1[0] < -108.0f || arg1[0] > 108.0f) {
            arg1[0] = rand_fBounded(-108.0f, 108.0f);
        }
        arg1[2] = 846.0f;
        break;
    case 1:
        arg1[0] = -846.0f;
        if (arg1[2] < -108.0f || arg1[2] > 108.0f) {
            arg1[2] = rand_fBounded(-108.0f, 108.0f);
        }
        break;
    case 3:
        if (arg1[0] < -108.0f || arg1[0] > 108.0f) {
            arg1[0] = rand_fBounded(-108.0f, 108.0f);
        }
        arg1[2] = -846.0f;
        break;
    }
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/su/kickball/sukickball_entrypoint_5.s")
#else
// NONMATCHING: stack frame 104 vs 112 (slot offsets), float constants .rodata vs R_ labels
s32 sukickball_entrypoint_5(Actor* arg0, f32* arg1)
{
    Vec3f out;
    Vec3f diff;
    Vec3f copy;
    s32 ret;
    Vec3f tmp;

    ret = 0;
    ml_getdiff_vec3f(diff.f, arg0->position, arg1);
    ml_vec3f_copy(copy.f, arg0->position);
    if (func_800BF340(arg1, copy.f, out.f, 0x20020, 30.0f)) {
        func_800EFDE8(tmp.f, diff.f, out.f);
        tmp.f[1] = 0.0f;
        func_800EFA98(tmp.f, tmp.f, 5.0f);
        ml_vec3f_sum(arg0->position, copy.f, tmp.f);
        ml_vec3f_copy(arg1, arg0->position);
        return 1;
    }
    if (arg0->position[2] > 690.0f) {
        if (arg0->position[0] > -159.0f && arg0->position[0] < 159.0f) {
            if (arg0->position[2] > 822.0f) {
                arg0->position[2] = 816.0f;
                ret = 1;
            }
        } else {
            arg0->position[2] = 690.0f;
            ret = 1;
        }
    }
    if (arg0->position[2] < -696.0f) {
        if (arg0->position[0] > -159.0f && arg0->position[0] < 159.0f) {
            if (arg0->position[2] < -822.0f) {
                arg0->position[2] = -816.0f;
                ret = 1;
            }
        } else {
            arg0->position[2] = -690.0f;
            ret = 1;
        }
    }
    if (arg0->position[0] < -696.0f) {
        if (arg0->position[2] < 159.0f && arg0->position[2] > -159.0f) {
            if (arg0->position[0] < -822.0f) {
                arg0->position[0] = -816.0f;
                ret = 1;
            }
        } else {
            arg0->position[0] = -690.0f;
            ret = 1;
        }
    }
    if (arg0->position[0] > 696.0f) {
        if (arg0->position[2] > -159.0f && arg0->position[2] < 159.0f) {
            if (arg0->position[0] > 822.0f) {
                arg0->position[0] = 816.0f;
                ret = 1;
            }
        } else {
            arg0->position[0] = 690.0f;
            ret = 1;
        }
    }
    if (ret) {
        ml_vec3f_copy(arg0->position, arg1);
    }
    return ret;
}
#endif

s32 sukickball_entrypoint_6(Actor* arg0, s32 arg1)
{
    u8* p = (u8*)actor_getAdditionalMem(arg0, 0) + arg1;

    return *(u8*)(p + 0xA) == 2;
}

s32 sukickball_entrypoint_7(Actor* arg0, s32 arg1)
{
    u8* p = (u8*)actor_getAdditionalMem(arg0, 0) + arg1;

    return *(u8*)(p + 0xA) == 1;
}

s32 sukickball_entrypoint_8(Actor* arg0, s32 arg1)
{
    u8* p = (u8*)actor_getAdditionalMem(arg0, 0) + arg1 * 4;

    return *(s32*)(p + 0x10);
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/su/kickball/sukickball_entrypoint_9.s")
#else
// NONMATCHING: -O0-ish original: ret kept in v1 with no spill, register names, branch-likely forms, addu operand order, li a1 vs lui at
s32 sukickball_entrypoint_9(Actor* arg0, s32 arg1, s32 arg2)
{
    u8* mem = actor_getAdditionalMem(arg0, 0);
    s32 ret;

    ret = 0;
    if (arg0->unk70_10 != 4) {
        return ret;
    }
    switch (arg2) {
    case 1:
        *(s32*)(mem + arg1 * 4 + 0x20) += 2;
        if (arg1 == 0 && mem[0x39] != 4) {
            ret = 2;
        } else if (mem[0x39] == 4 && rand_percentChance(0.5f)) {
            ret = 2;
        } else {
            ret = 1;
        }
        break;
    case 5:
        *(s32*)(mem + arg1 * 4 + 0x20) += 4;
        if (arg1 == 0 && mem[0x39] != 4) {
            ret = 2;
        } else if (mem[0x39] == 4 && rand_percentChance(0.5f)) {
            ret = 2;
        } else {
            ret = 1;
        }
        break;
    case 2:
        *(s32*)(mem + arg1 * 4 + 0x20) -= 1;
        if (*(s32*)(mem + arg1 * 4 + 0x20) < 0) {
            *(s32*)(mem + arg1 * 4 + 0x20) = 0;
        }
        if (arg1 == 0 && mem[0x39] != 4) {
            ret = 1;
        } else if (mem[0x39] == 4 && rand_percentChance(0.5f)) {
            ret = 1;
        } else {
            ret = 2;
        }
        break;
    case 4:
        *(s32*)(mem + arg1 * 4 + 0x20) -= 2;
        if (*(s32*)(mem + arg1 * 4 + 0x20) < 0) {
            *(s32*)(mem + arg1 * 4 + 0x20) = 0;
        }
        if (arg1 == 0 && mem[0x39] != 4) {
            ret = 1;
        } else if (mem[0x39] == 4 && rand_percentChance(0.5f)) {
            ret = 1;
        } else {
            ret = 2;
        }
        break;
    }
    if (ret == 1) {
        if (*(f32*)mem <= 0.0f) {
            func_800C4140(0x7FFF453A, arg0->position, 0x3E800640);
            *(f32*)mem = 1.0f;
        }
    } else if (ret == 2) {
        if (*(f32*)(mem + 4) <= 0.0f) {
            func_800C4140(0x7FFF453B, arg0->position, 0x3E800640);
            *(f32*)(mem + 4) = 1.0f;
        }
    }
    return ret;
}
#endif

void sukickball_entrypoint_10(Actor* arg0, s32 arg1, s32 arg2)
{
    u8* p = (u8*)actor_getAdditionalMem(arg0, 0) + arg1;

    *(u8*)(p + 0x34) = arg2;
}

void sukickball_entrypoint_11(Actor* arg0, s32 arg1)
{
    u8* p = (u8*)actor_getAdditionalMem(arg0, 0) + arg1;

    *(u8*)(p + 0x34) = 0;
}

s32 sukickball_entrypoint_12(Actor* arg0, s32 arg1)
{
    u8* p = (u8*)actor_getAdditionalMem(arg0, 0) + arg1;

    return *(u8*)(p + 0x34);
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/su/kickball/sukickball_entrypoint_13.s")
#else
// NONMATCHING: float constant .rodata vs R_ label only
s32 sukickball_entrypoint_13(f32* arg0, f32* arg1, f32 arg2)
{
    Vec3f v;
    Vec3f a;
    Vec3f b;
    f32 y1;
    f32 y0;

    if (func_800F0064(arg0, arg2, arg1)) {
        v = D_80801228_sukickball;
        y1 = arg1[1];
        y0 = arg0[1];
        ml_vec3f_copy(a.f, arg0);
        ml_vec3f_copy(b.f, arg1);
        if (arg1[0] == arg0[0] && arg1[2] == arg0[2]) {
            arg1[0] += rand_fBounded(-5.0f, 5.0f);
            arg1[2] += rand_fBounded(-5.0f, 5.0f);
        }
        v.f[0] = arg0[0] - arg1[0];
        v.f[1] = arg0[1] - arg1[1];
        v.f[2] = arg0[2] - arg1[2];
        ml_vec3f_set_length(v.f, arg2 * 1.1f);
        ml_getdiff_vec3f(arg1, a.f, v.f);
        ml_vec3f_sum(arg0, b.f, v.f);
        arg1[1] = y1;
        arg0[1] = y0;
        return 1;
    }
    return 0;
}
#endif

f32 sukickball_entrypoint_15(s32 arg0);

void sukickball_entrypoint_14(Actor* arg0)
{
    arg0->unk54 = func_80102D78(arg0, (f32*)((u8*)arg0 + 0x18));
    if (arg0->unk70_10 == 3) {
        arg0->unk54 = sukickball_entrypoint_15(arg0->unk6C_0);
    }
    if (!func_80102CF4(arg0, 8.0f)) {
        func_80102B2C(arg0, 8.0f);
    }
}

f32 sukickball_entrypoint_15(s32 arg0)
{
    return D_80801234_sukickball[arg0];
}

void sukickball_entrypoint_16(s32 arg0, f32* arg1)
{
    switch (arg0) {
    case 0:
        arg1[1] = 0.0f;
        arg1[2] = 0.0f;
        arg1[0] = 720.0f;
        break;
    case 2:
        arg1[0] = 0.0f;
        arg1[1] = 0.0f;
        arg1[2] = 720.0f;
        break;
    case 1:
        arg1[1] = 0.0f;
        arg1[2] = 0.0f;
        arg1[0] = -720.0f;
        break;
    case 3:
        arg1[0] = 0.0f;
        arg1[1] = 0.0f;
        arg1[2] = -720.0f;
        break;
    }
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/su/kickball/sukickball_entrypoint_17.s")
#else
// NONMATCHING: local float array is 4 bytes off (s1 = sp+0x30, original sp+0x2C)
void sukickball_entrypoint_17(Actor* arg0)
{
    s32 i;
    f32 vec[4];

    if (*(u8*)((u8*)actor_getAdditionalMem(arg0, 0) + 0x39) == 3) {
        return;
    }
    for (i = 0; i < 4; i++) {
        if (sukickball_entrypoint_6(arg0, i)) {
            sukickball_entrypoint_16(i, vec);
            func_800F8294(i, vec);
        }
    }
}
#endif

void sukickball_entrypoint_18(Actor* arg0)
{
    u8* mem = actor_getAdditionalMem(arg0, 0);

    switch (mem[0x39]) {
    case 0:
    case 1:
    case 2:
        func_800D2748(0xC3, 0x2D);
        break;
    case 4:
        func_800D2748(0xC3, 0x1F);
        break;
    }
    func_800D2748(0xC4, 0x20);
    func_800D2748(0xC5, 0x21);
    func_800D2748(0xC6, 0x22);
}

void sukickball_entrypoint_19(Actor* arg0, s32 arg1, s32 arg2)
{
    u8* mem = actor_getAdditionalMem(arg0, 0);
    s32 i;

    for (i = 0; i < arg2; i++) {
        if (mem[0x38] == 0) {
            func_800D2770(i + 0xC3, 0);
        } else {
            func_800D24E8(i + 0xC3, *(s32*)(mem + 0x20 + i * 4), 0);
        }
        if (arg1 != 0 && *(u8*)(mem + i + 0x30) != 0) {
            func_800D28A0(i + 0xC3);
        }
    }
    mem[0x38] = 1;
}
