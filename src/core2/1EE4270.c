#include "core2/1EE4270.h"
#include "ba/playerstate.h"

extern f32 D_80136F20[3];
extern f32 D_80136F30[3];
extern f32 D_80136F40[3];

typedef struct {
    void* unk0;
    s32 unk4;
    u32 flags;
} Ds5E9E88;

f32 func_8010C4AC(Actor*);
f32 func_80103F38(Actor*, f32*);
s32* func_800BE3F8(f32*);
Ds5E9E88* func_800E9E88(s16*);
Ds5E9E88* func_800E9EB4(s16*);
void _chflamer_entrypoint_1(Actor*, Unk80132ED0*);

/* prototypes for this file's unit functions */
s32 func_800CC338(f32*, s32, s32);
s32 func_8010B800(Actor*, f32*, s32, s32);
s32 func_8010C2D8(Actor*, f32*, f32, Actor*);
s32 func_8010A980(Actor*, f32*, s32, s32);
f32 func_8010C460(Actor*);
void func_801045AC(Actor*, f32*, f32*, s32);
s32 func_8010B330(Actor*, s32, s32, s32);
f32 func_800EC708(Unk80132ED0*);
s32 func_800BF340(f32*, f32*, f32*, s32, f32);
s32 func_8010AD4C(Actor*, f32*, s32, s32);
s32 func_800BEF00(f32[3], f32[3], f32[3], s32);
s32 func_8010AAC0(Actor*, f32*, s32, s32);
s32 func_8010AE9C(Actor*, f32*, s32, s32);
s32 func_8010B1F4(Actor*, f32*, s32, s32);
s32 func_8010B410(Actor*, f32*, s32, s32);
s32 func_8010B514(Actor*, f32*, s32, s32);
s32 func_8010B990(Actor*, s32);
s32 func_8010BB5C(Actor*, f32*, f32*, f32, f32, f32);
s32 func_8010BCC8(Actor*, f32*, s32);
s32 func_8010BDB0(Actor*, f32*, s32, s32);
s32 func_8010BFA4(Actor*, f32*, f32*, f32);
s32 func_8010C100(Actor*, f32*, s32, s32);
s32 func_8010C3E8(Actor*);
s32 func_800BF0E0(f32*, f32*, f32, f32*, s32, s32);

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EE4270/func_8010A980.s")
#else
// NONMATCHING: tail only: beqzl+lw s0 in delay slot instead of beqz+nop, and move v1,zero placed after lw ra
s32 func_8010A980(Actor* arg0, f32* arg1, s32 arg2, s32 arg3) {
    f32 sp3C[3];
    f32 sp30[3];
    s32 tmp2C;
    s32 tmp28;
    s32 ret;

    tmp2C = func_8010A698(arg0);
    func_8010A624(arg0);
    sp3C[0] = arg1[0];
    sp3C[1] = arg1[1] + 4.0f;
    sp3C[2] = arg1[2];
    sp30[0] = arg0->position[0];
    sp30[1] = arg0->position[1] + 4.0f;
    sp30[2] = arg0->position[2];
    tmp28 = func_800C6A7C(sp3C, sp30, D_80136F30, arg0->unk14);
    ml_vec3f_copy(D_80136F20, sp30);
    func_8010A654(arg0, tmp2C);
    ret = 0;
    if (tmp28 != 0) {
        ret = 1;
    }
    return ret;
}
#endif

void func_8010AA54(f32* arg0) {
    ml_vec3f_copy(arg0, D_80136F30);
}

void func_8010AA78(f32* arg0) {
    ml_vec3f_copy(arg0, D_80136F20);
}

void func_8010AA9C(f32* arg0) {
    ml_vec3f_copy(arg0, D_80136F40);
}

void func_800D4584(ba_unknown_94_s*, f32*, f32*, f32*);

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EE4270/func_8010AAC0.s")
#else
// NONMATCHING: -O0 original: args homed and reloaded from the stack (mine keeps arg0 in s0), frame 176 vs 248, unfilled delay slots, float mul operand order, sltu return vs v1/beqz tail
s32 func_8010AAC0(Actor* arg0, f32* arg1, s32 arg2, s32 arg3) {
    ba_unknown_94_s unk;
    f32 sp4C[3];
    f32 sp30[3];
    s32 saved;
    s32 type;
    s32 res;

    saved = func_8010A698(arg0);
    func_8010A624(arg0);
    unk.unk8 = func_800EC708(arg0->unk0);
    type = arg2 & 0xF000;
    if (type == 0x1000 || type == 0x3000 || type == 0x5000 || type == 0x6000) {
        unk.unk8 = unk.unk8 * (0.6f * func_8010A40C(arg0));
    } else {
        unk.unk8 = unk.unk8 * (0.5f * func_8010A40C(arg0));
    }
    if (unk.unk8 * 1.25f < (f32)(*(s16 *)((u8 *)arg0->unk0 + 0x20))) {
        unk.unk4 = (f32)(*(s16 *)((u8 *)arg0->unk0 + 0x20));
    } else {
        unk.unk4 = unk.unk8 * 1.25f;
    }
    unk.unk0 = NULL;
    unk.unkC = 0;
    unk.unk10 = 0;
    unk.unk18[0] = 0;
    unk.unk1C = 0;
    unk.unk50 = 0;
    unk.unk54 = 0;
    unk.unk55 = 0;
    unk.unk56 = 0;
    unk.unk14 = arg0->unk14;
    ml_getdiff_vec3f(sp4C, arg0->position, arg1);
    func_800D4584(&unk, arg1, arg0->position, sp4C);
    res = unk.unk55;
    if (res != 0) {
        ml_vec3f_copy(D_80136F30, unk.unk44);
        if (!unk.unk54) {
            ml_vec3f_getNormalized(sp30, sp4C);
            if (-0.93969262f < ml_vec3f_dot_product(unk.unk44, sp30)) {
                res = 0;
            }
        }
    }
    func_8010A654(arg0, saved);
    return res != 0;
}
#endif

s32 func_800CC6CC(u32, u32);

s32 func_8010ACE0(arg0, arg1, arg2, arg3)
Actor* arg0;
s32 arg1;
s32 arg2;
s32 arg3;
{
    if (arg0->unk70_25 != 0) {
        if (func_800CC6CC(arg0->unk70_25 - 1, arg0->unk70_4 - 1) == 0) {
            return 0;
        }
    }
    return func_8010AAC0(arg0, arg1, arg2, arg3);
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EE4270/func_8010AD4C.s")
#else
// NONMATCHING: float literal goes to .rodata+8 instead of D_80126518, d/res spill slots swapped, tail beqzl
s32 func_8010AD4C(Actor* arg0, f32* arg1, s32 arg2, s32 arg3) {
    s32 res;
    s32 ret;
    f32 d;
    f32 dist;

    d = func_800EC708(arg0->unk0);
    dist = func_8010A40C(arg0) * (d * 0.666f);
    arg1[1] += dist;
    arg0->position[1] += dist;
    res = func_800BF340(arg1, arg0->position, D_80136F30, arg0->unk14, dist);
    ml_vec3f_copy(D_80136F20, arg0->position);
    arg1[1] -= dist;
    arg0->position[1] -= dist;
    ret = 0;
    if (res != 0) {
        ret = 1;
    }
    return ret;
}
#endif

s32 func_8010AE30(arg0, arg1, arg2, arg3)
Actor* arg0;
s32 arg1;
s32 arg2;
s32 arg3;
{
    if (arg0->unk70_25 != 0) {
        if (func_800CC6CC(arg0->unk70_25 - 1, arg0->unk70_4 - 1) == 0) {
            return 0;
        }
    }
    return func_8010AD4C(arg0, arg1, arg2, arg3);
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EE4270/func_8010AE9C.s")
#else
// NONMATCHING: 0.666f loads from .rodata not late_rodata D_8012651C (earlier float fn still pragma); d/dist spill slots swapped; tail beqzl
s32 func_8010AE9C(Actor* arg0, f32* arg1, s32 arg2, s32 arg3) {
    f32 dist;
    f32 d;
    s32 res;
    s32 ret;

    d = func_800EC708(arg0->unk0);
    dist = func_8010A40C(arg0) * (d * 0.666f);
    arg1[1] += dist;
    arg0->position[1] += dist;
    res = func_800BF0E0(arg1, arg0->position, dist, D_80136F30, 3, arg0->unk14);
    ml_vec3f_copy(D_80136F20, arg0->position);
    arg1[1] -= dist;
    arg0->position[1] -= dist;
    ret = 0;
    if (res != 0) {
        ret = 1;
    }
    return ret;
}
#endif

s32 func_8010AF8C(arg0, arg1, arg2, arg3)
Actor* arg0;
s32 arg1;
s32 arg2;
s32 arg3;
{
    if (arg0->unk70_25 != 0) {
        if (func_800CC6CC(arg0->unk70_25 - 1, arg0->unk70_4 - 1) == 0) {
            return 0;
        }
    }
    return func_8010AE9C(arg0, arg1, arg2, arg3);
}

s32 func_8010AFF8(arg0, arg1, arg2, arg3)
Actor* arg0;
s32 arg1;
s32 arg2;
s32 arg3;
{
    ml_translateAngleDist_3D(arg0->position, arg0->rotation[0], arg0->rotation[1], func_8010C4AC(arg0));
    return 0;
}

s32 func_8010B040(arg0, arg1, arg2, arg3)
Actor* arg0;
s32 arg1;
s32 arg2;
s32 arg3;
{
    ml_translateAngleDist(arg0->position, arg0->rotation[1], func_8010C4AC(arg0));
    return 0;
}

s32 func_8010B088(arg0, arg1, arg2, arg3)
Actor* arg0;
s32 arg1;
s32 arg2;
s32 arg3;
{
    ml_translateAngleDist(arg0->position, arg0->rotation[1], func_8010C4AC(arg0) * time_getDelta());
    return 0;
}

s32 func_8010B0E0(arg0, arg1, arg2, arg3)
Actor* arg0;
s32 arg1;
s32 arg2;
s32 arg3;
{
    ml_translateAngleDist_3D(arg0->position, arg0->rotation[0], arg0->rotation[1], func_8010C4AC(arg0) * time_getDelta());
    return 0;
}

s32 func_8010B13C(arg0, arg1, arg2, arg3)
Actor* arg0;
s32 arg1;
s32 arg2;
s32 arg3;
{
    ml_translateAngleDist_3D(arg0->position, -arg0->rotation[0], arg0->rotation[1], func_8010C4AC(arg0));
    return 0;
}

s32 func_8010B190(arg0, arg1, arg2, arg3)
Actor* arg0;
s32 arg1;
s32 arg2;
s32 arg3;
{
    ml_translateAngleDist_3D(arg0->position, -arg0->rotation[0], arg0->rotation[1], func_8010C4AC(arg0) * time_getDelta());
    return 0;
}

s32 func_8010B1F4(Actor* arg0, f32* arg1, s32 arg2, s32 arg3) {
    f32 sp44[3];
    f32 sp38[3];
    f32 y;
    f32 dt;
    s32 res;

    y = func_8010C460(arg0);
    dt = time_getDelta();
    ml_vec3f_copy(sp44, arg0->position);
    sp44[1] += y;
    ml_vec3f_copy(sp38, arg0->position);
    sp38[1] += ml_min_f(((f32*)arg0->actorData)[7] * dt, -200.0f);
    res = func_800BEF00(sp44, sp38, D_80136F40, arg0->unk14);
    if (res != 0) {
        ((f32*)arg0->actorData)[7] = 0.0f;
        ml_vec3f_copy(arg0->position, sp38);
        if (arg0->unk8E != 0) {
            func_801045AC(arg0, D_80136F40, sp38, *(s32*)((u8*)res + 8));
        }
        return 1;
    }
    ((f32*)arg0->actorData)[7] -= 1200.0f * dt;
    arg0->position[1] += ((f32*)arg0->actorData)[7];
    if (func_8010C3E8(arg0) != 0) {
        return -1;
    }
    return 0;
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EE4270/func_8010B330.s")
#else
// NONMATCHING: a1 spill at 32(sp) vs 36(sp), beqz vs beqzl, res in t0 vs v1, trailing move v0,v1
s32 func_8010B330(Actor* arg0, s32 arg1, s32 arg2, s32 arg3) {
    f32 sp3C[3];
    f32 sp30[3];
    f32 y;
    s32 res;
    s32 ret;

    y = func_8010C460(arg0);
    ml_vec3f_copy(sp3C, arg0->position);
    sp3C[1] += y;
    ml_vec3f_copy(sp30, arg0->position);
    sp30[1] -= 100.0f;
    res = func_800C6A7C(sp3C, sp30, D_80136F40, arg0->unk14);
    ret = 0;
    if (res != 0) {
        ((f32*)arg0->actorData)[7] = 0.0f;
        ml_vec3f_copy(arg0->position, sp30);
        if (arg0->unk8E != 0) {
            func_801045AC(arg0, D_80136F40, sp30, *(s32*)((u8*)res + 8));
        }
        ret = 1;
    }
    return ret;
}
#endif

s32 func_8010B410(Actor* arg0, f32* arg1, s32 arg2, s32 arg3) {
    f32 sp3C[3];
    f32 sp30[3];
    f32 y;
    s32 res;

    y = func_8010C460(arg0);
    ml_vec3f_copy(sp3C, arg0->position);
    sp3C[1] += y;
    ml_vec3f_copy(sp30, arg0->position);
    sp30[1] -= 200.0f;
    res = func_800BEF00(sp3C, sp30, D_80136F40, arg0->unk14);
    if (res != 0) {
        if (arg0->unk8E != 0) {
            func_801045AC(arg0, D_80136F40, sp30, *(s32*)((u8*)res + 8));
        }
        if (arg0->position[1] < sp30[1]) {
            arg0->position[1] = sp30[1] + 1.0f;
            return 1;
        }
    }
    if (func_8010C3E8(arg0) != 0) {
        return -1;
    }
    return 0;
}

s32 func_8010B514(Actor* arg0, f32* arg1, s32 arg2, s32 arg3) {
    f32 sp44[3];
    f32 sp38[3];
    f32 y;
    f32 dt;
    s32 res;

    y = func_8010C460(arg0);
    dt = time_getDelta();
    ml_vec3f_copy(sp44, arg0->position);
    sp44[1] += y;
    ml_vec3f_copy(sp38, arg0->position);
    sp38[1] += ml_min_f(((f32*)arg0->actorData)[7] * dt, -200.0f);
    ((f32*)arg0->actorData)[7] -= 300.0f * dt;
    res = func_800BEF00(sp44, sp38, D_80136F40, arg0->unk14);
    if (res != 0) {
        arg0->position[1] += ((f32*)arg0->actorData)[7];
        if (func_8010C3E8(arg0) != 0) {
            return -1;
        }
        ((f32*)arg0->actorData)[7] = 0.0f;
        if (arg0->position[1] < sp38[1]) {
            ((f32*)arg0->actorData)[7] = -50.0f;
            arg0->position[1] = sp38[1];
        }
        if (arg0->unk8E != 0) {
            func_801045AC(arg0, D_80136F40, sp38, *(s32*)((u8*)res + 8));
        }
        return 1;
    }
    arg0->position[1] += ((f32*)arg0->actorData)[7];
    if (func_8010C3E8(arg0) != 0) {
        return -1;
    }
    return 0;
}

f32 func_800BED50(f32*, Actor*);

s32 func_8010B69C(Actor* arg0, s32 arg1, s32 arg2, s32 arg3) {
    f32 y;

    y = func_800BED50(arg0->position, arg0) - 130.0f;
    if (arg0->position[1] < y) {
        arg0->position[1] = arg0->position[1];
    } else {
        arg0->position[1] = y;
    }
    return y == arg0->position[1];
}

s32 func_8010B71C(Actor* arg0, s32 arg1, s32 arg2, s32 arg3) {
    f32 sp34[3];
    f32 y;
    f32 dt;
    s32 res;

    y = func_8010C460(arg0);
    dt = time_getDelta();
    sp34[0] = arg0->position[0];
    sp34[1] = arg0->position[1] + y;
    sp34[2] = arg0->position[2];
    arg0->position[1] += ((f32*)arg0->actorData)[5] * dt;
    res = func_800BEF00(sp34, arg0->position, D_80136F40, arg0->unk14);
    if (res != 0) {
        ((f32*)arg0->actorData)[5] = 0.0f;
        ((f32*)arg0->actorData)[7] = 0.0f;
        if (arg0->unk8E != 0) {
            func_801045AC(arg0, D_80136F40, arg0->position, *(s32*)((u8*)res + 8));
        }
        return 1;
    }
    ((f32*)arg0->actorData)[5] -= ((f32*)arg0->actorData)[7] * dt;
    return 0;
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EE4270/func_8010B800.s")
#else
// NONMATCHING: bitfield update block uses t7/t9/t0/t1/t8/t2 instead of t8/t9/t0/t1/t2/t3 and loads 0x72 before the addiu
s32 func_8010B800(Actor* arg0, f32* arg1, s32 arg2, s32 arg3) {
    s32 idx;

    if (arg0->unk70_25 != 0) {
        idx = func_800CC338(arg0->position, arg0->unk70_25 - 1, arg0->unk70_4 - 1);
        if (idx == -1) {
            ml_vec3f_copy(arg0->position, arg1);
            return 1;
        }
        *(u16*)((u8*)arg0 + 0x72) = (u16)((((idx + 1) << 4) & 0x3F0)
            | (*(u16*)((u8*)arg0 + 0x72) & 0xFC0F));
        return 0;
    }
    return 0;
}
#endif

s32 func_8010B8A4(arg0, arg1, arg2, arg3)
Actor* arg0;
s32 arg1;
s32 arg2;
s32 arg3;
{
    f32 dt;
    f32 sp18[3];

    dt = time_getDelta();
    ((f32*)arg0->actorData)[5] += ((f32*)arg0->actorData)[7] * dt;
    ml_getScaledVec3f(sp18, &((f32*)arg0->actorData)[4], dt);
    ml_vec3f_add(arg0->position, sp18);
    return 0;
}

s32 func_8010B910(Actor* arg0, s32 arg1, s32 arg2, s32 arg3) {
	ml_vec3f_add(arg0->position, &((f32*)arg0->actorData)[4]);
	return 0;
}
s32 func_8010B94C(Actor* arg0, s32 arg1, s32 arg2, s32 arg3) {
    ml_vec3f_translate_scale(arg0->position, &((f32*)arg0->actorData)[4], time_getDelta());
    return 0;
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EE4270/func_8010B990.s")
#else
// NONMATCHING: IDO strength-reduces i*4 into an extra saved register (frame 96 vs 88, s-register numbers); original recomputes sll each iteration
extern s32* D_80124714[6];

s32 func_8010B990(Actor* arg0, s32 arg1) {
    f32 sp40[3];
    s32 ret;
    s32 i;
    s32 res;

    ret = 0;
    func_80104580(arg0);
    ml_vec3f_copy(sp40, arg0->position);
    for (i = 0; i != 6; i++) {
        res = ((u32)arg1 >> (i * 4)) & 0xF;
        if (res != 0) {
            res = ((s32 (*)(Actor*, f32*, s32, s32))D_80124714[i][res])(arg0, sp40, arg1, ret);
            if (res == -1) {
                return 0;
            }
            if (res != 0) {
                ret |= res << i;
            }
        }
    }
    return ret;
}
#endif

s32 func_8010BA80(Actor* arg0, s32 arg1, s32 arg2) {
    s32 ret;
    f32 sp20[3];

    ml_vec3f_copy(sp20, arg0->position);
    ret = func_8010B990(arg0, arg1);
    if (ret & arg2) {
        ml_vec3f_copy(arg0->position, sp20);
    }
    return ret;
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EE4270/func_8010BAEC.s")
#else
// NONMATCHING: beql operands swapped (a0,t6 instead of t6,a0)
s32 func_8010BAEC(Actor* arg0, s32 arg1, s32 arg2) {
    s32 ret;
    f32 sp20[3];

    ml_vec3f_copy(sp20, arg0->position);
    ret = func_8010B990(arg0, arg1);
    if ((ret & arg2) != arg2) {
        ml_vec3f_copy(arg0->position, sp20);
    }
    return ret;
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EE4270/func_8010BB5C.s")
#else
// NONMATCHING: only two spill slots swapped: arg5 at 88 vs 92(sp), dist at 48 vs 52(sp)
s32 func_8010BB5C(Actor* arg0, f32* arg1, f32* arg2, f32 arg3, f32 arg4, f32 arg5) {
    f32 sp3C[3];
    f32 mag2;
    f32 dist;

    if (arg1[1] < arg2[1] + arg5) {
        return 0;
    }
    if (arg2[1] + arg3 < arg1[1]) {
        return 0;
    }
    ml_vec3f_assign_value(sp3C, arg1[0] - arg2[0], 0.0f, arg1[2] - arg2[2]);
    mag2 = sp3C[0] * sp3C[0] + sp3C[1] * sp3C[1] + sp3C[2] * sp3C[2];
    if (arg4 * arg4 < mag2) {
        return 0;
    }
    mag2 = sqrtf(mag2);
    dist = ml_min_f(time_getDelta() * 400.0f, arg4 - mag2);
    if (mag2 == 0.0f) {
        ml_vec3f_assign_value(sp3C, rand_f(), 0.0f, rand_f());
    }
    ml_vec3f_set_length(sp3C, dist);
    ml_vec3f_add(arg1, sp3C);
    return 1;
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EE4270/func_8010BCC8.s")
#else
// NONMATCHING: stack slots 4 bytes off, scheduling of -30.0f/lw a1,a3, final mul.s operand order
s32 func_8010BCC8(Actor* arg0, f32* arg1, s32 arg2) {
    Actor* actor;
    f32 sp34[3];
    f32 t;
    f32 r;

    actor = (Actor*)arg2;
    if (*(u16*)((u8*)actor + 0x62) == 0) {
        return 0;
    }
    ml_vec3f_copy(sp34, actor->position);
    sp34[1] += actor->scale * (f32)*(s16*)((u8*)arg0 + 0x88);
    t = actor->scale * (f32)(*(s16*)((u8*)arg0 + 0x8A) - *(s16*)((u8*)arg0 + 0x88));
    r = func_8010A40C(arg0);
    return func_8010BB5C(arg0, arg1, sp34, t, -30.0f,
        r * ((f32)*(u16*)((u8*)actor + 0x62) * actor->scale));
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EE4270/func_8010BDB0.s")
#else
// NONMATCHING: only s3/s4 register naming (arg0 in s4 vs s3, end ptr in s3 vs s4)
s32 func_8010BDB0(Actor* arg0, f32* arg1, s32 arg2, s32 arg3) {
    s32** list;
    Ds5E9E88* p;
    Ds5E9E88* end;
    Unk80132ED0* obj;
    Actor* actor;

    list = func_800BE3F8(arg0->position);
    while (*list != 0) {
        p = func_800E9E88((s16*)*list);
        end = func_800E9EB4((s16*)*list);
        while (p < end) {
            if (p->flags & 1) {
                obj = (Unk80132ED0*)p->unk0;
                if ((*(u16*)((u8*)obj + 0x18) & 1) && obj != arg0->unk0) {
                    actor = func_80106790(obj);
                    if ((*(u16*)((u8*)actor + 0x70) & 1)
                        && func_8010BCC8(arg0, arg0->position, (s32)actor) != 0) {
                        if (*(u8*)((u8*)actor + 0x74) & 1) {
                            if (!(*(u8*)((u8*)arg0 + 0x74) & 1)) {
                                if (func_80102F74(arg0, 0x80020000)) {
                                    _chflamer_entrypoint_1(arg0, obj);
                                }
                            }
                        }
                        if (!(*(u8*)((u8*)actor + 0x74) & 1)) {
                            if (*(u8*)((u8*)arg0 + 0x74) & 1) {
                                if (func_80102F74(actor, 0x80020000)) {
                                    _chflamer_entrypoint_1(actor, arg0->unk0);
                                }
                            }
                        }
                        return 1;
                    }
                }
            }
            p++;
        }
        list++;
    }
    return 0;
}
#endif

s32 func_80102844(Actor*, f32, s32, f32*);

s32 func_8010BF4C(Actor* arg0, void* arg1, f32 arg2, s32 arg3, s32 arg4)
{
    ((f32*)arg0->actorData)[3] = arg2;
    func_80102844(arg0, (f32)arg3, -1, arg1);
    func_8010B990(arg0, arg4);
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EE4270/func_8010BFA4.s")
#else
// NONMATCHING: frame 88 vs 80 (one local too many), all slots +12, add.s operand order
s32 func_8010BFA4(Actor* arg0, f32* arg1, f32* arg2, f32 arg3) {
    f32 mag;
    f32 tmp;
    f32 sp34[3];
    f32 sp40[3];
    f32 ang;

    ml_getdiff_vec3f(sp34, arg0, arg1);
    if (func_800F1EA4(sp34, sp40) == 0) {
        ml_vec3f_copy(arg0, arg1);
        return 0;
    }
    tmp = arg1[1];
    ang = func_800F1DF4(arg1, arg2);
    sp40[1] = func_800F1DCC(sp40[0], ang);
    ml_vec3f_copy(arg0, arg2);
    ml_translateAngleDist(arg0, ang + 180.0f, arg3 + 2.0f);
    ang = ml_normalizeAngle_f(ang + ((0.0f < sp40[1]) ? 90.0f : -90.0f));
    mag = ml_vec3f_magnitude(sp34);
    ml_translateAngleDist(arg0, ang, func_800138D0(func_800F1DCC(sp40[0], ang)) * mag);
    ((f32*)arg0)[1] = tmp;
    return 1;
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EE4270/func_8010C100.s")
#else
// NONMATCHING: dist spill 72 vs 96(sp); 0.7f lands in .rodata not D_80126520
s32 func_8010C100(Actor* arg0, f32* arg1, s32 arg2, s32 arg3) {
    f32 sp64[3];
    f32 dist;
    f32 mag;
    s32** list;
    Ds5E9E88* p;
    Ds5E9E88* end;
    Unk80132ED0* obj;
    Actor* actor;

    dist = func_80103F38(arg0, sp64);
    mag = func_8010A40C(arg0) * (0.7f * dist);
    list = func_800BE3F8(arg0->position);
    while (*list != 0) {
        p = func_800E9E88((s16*)*list);
        end = func_800E9EB4((s16*)*list);
        while (p < end) {
            if (p->flags & 1) {
                obj = (Unk80132ED0*)p->unk0;
                if ((*(u16*)((u8*)obj + 0x18) & 1) && obj != arg0->unk0) {
                    actor = func_80106790(obj);
                    if ((*(u16*)((u8*)actor + 0x70) & 1)
                        && func_8010C2D8(arg0, sp64, mag, actor) != 0) {
                        if (*(u8*)((u8*)actor + 0x74) & 1) {
                            if (!(*(u8*)((u8*)arg0 + 0x74) & 1)) {
                                if (func_80102F74(arg0, 0x80020000)) {
                                    _chflamer_entrypoint_1(arg0, obj);
                                }
                            }
                        }
                        if (!(*(u8*)((u8*)actor + 0x74) & 1)) {
                            if (*(u8*)((u8*)arg0 + 0x74) & 1) {
                                if (func_80102F74(actor, 0x80020000)) {
                                    _chflamer_entrypoint_1(actor, arg0->unk0);
                                }
                            }
                        }
                        return 1;
                    }
                }
            }
            p++;
        }
        list++;
    }
    return 0;
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EE4270/func_8010C2D8.s")
#else
// NONMATCHING: frame 72 vs 64 (one local too many), f4/f18 swapped, bc1fl instead of bc1f+nop, result in v1
s32 func_8010C2D8(Actor* arg0, f32* arg1, f32 arg2, Actor* arg3) {
    f32 sp34[3];
    f32 sp28[3];
    f32 temp1;
    f32 temp2;
    f32 mag;
    s32 ret;

    temp1 = func_80103F38(arg3, sp34);
    temp2 = func_8010A40C(arg3) * temp1;
    ml_getdiff_vec3f(sp28, arg1, sp34);
    mag = ml_vec3f_magnitude_sq(sp28);
    ret = 0;
    temp2 += arg2;
    if (mag < temp2 * temp2) {
        ml_vec3f_set_length(sp28, temp2 + 4.0f - sqrtf(mag));
        ml_vec3f_add(arg0->position, sp28);
        ret = 1;
    }
    return ret;
}
#endif

void func_8010C3A8(Actor* arg0, u32 arg1, f32 arg2)
{
    s32 pad;
    f32 temp_f0;

    temp_f0 = ((f32*)arg0->actorData)[3];
    ((f32*)arg0->actorData)[3] *= arg2;
    func_8010B990(arg0, arg1);
    ((f32*)arg0->actorData)[3] = temp_f0;
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EE4270/func_8010C3E8.s")
#else
// NONMATCHING: arg0 is re-spilled to its home slot before event_sendToActor (extra sw; store not in the jal delay slot)
f32 func_800BECCC(Actor*);

s32 func_8010C3E8(Actor* arg0) {
    f32 y;

    y = func_800BECCC(arg0) - 1000.0f;
    if (arg0->position[1] < y) {
        arg0->position[1] = y;
        if (event_sendToActor(arg0, 0x4D, 1) > 0) {
            return 0;
        }
        actor_mark_delete(arg0);
        return 1;
    }
    return 0;
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EE4270/func_8010C460.s")
#else
// NONMATCHING: floor clamp; only branch form (c.lt.s/c.le.s), register choice and order differ
f32 func_8010C460(Actor* arg0) {
    f32 temp = func_80103F38(arg0, NULL) * 0.666f;
    return (temp < 60.0f) ? 60.0f : temp;
}
#endif

f32 func_8010C4AC(Actor* arg0) {
    if (cheat_isActive(8)) {
        return ((f32*)arg0->actorData)[3] * 1.5f;
    }
    return ((f32*)arg0->actorData)[3];
}
