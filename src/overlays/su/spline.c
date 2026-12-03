#include "common.h"

extern void ml_vec3f_copy(f32 *, f32 *);
extern s32 ml_vec3f_is_equal(f32 *, f32 *);
extern f32 ml_vec3f_distance(f32 *, f32 *);
extern s32 suspline_entrypoint_1(void *);
extern u32 suspline_entrypoint_18(s32, s32, s32);
extern void suspline_entrypoint_19(void *, s32, s32, s32, s32, s32);
extern u32 *func_80100074(void *, u32, u32);
extern void *actor_getAdditionalMem(void *, u32);

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/su/spline/suspline_entrypoint_0.s")
#else
// NONMATCHING: pointer temp in $v1 instead of $v0 (register choice only)
u8 *suspline_entrypoint_0(void *arg0, s32 arg1, s32 arg2) {
    u8 *p = (u8 *)arg0 + arg1 / 8;
    if (arg2 != 0) {
        p[0x7E] |= 1 << (arg1 & 7);
    } else {
        p[0x7E] &= ~(1 << (arg1 & 7));
    }
    return p + 0x7E;
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/su/spline/func_80800074_suspline.s")
#else
// NONMATCHING: shift/andi setup hoisted above the /8 sign fixup; 2-exit return order
s32 func_80800074_suspline(void *arg0, s32 arg1) {
    s32 ret = 0;
    if (*(u8 *)((u8 *)arg0 + arg1 / 8 + 0x7E) & (1 << (arg1 & 7))) {
        ret = 1;
    }
    return ret;
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/su/spline/func_808000B4_suspline.s")
#else
// NONMATCHING: shift/andi setup hoisted above the /8 sign fixup; 2-exit return order
s32 func_808000B4_suspline(void *arg0, s32 arg1) {
    s32 ret = 0;
    if (*(u8 *)((u8 *)arg0 + arg1 / 8 + 0x87) & (1 << (arg1 & 7))) {
        ret = 1;
    }
    return ret;
}
#endif

s32 suspline_entrypoint_1(void *arg0) {
    return 0.99f <= *(f32 *)((u8 *)arg0 + 0x58);
}

s32 suspline_entrypoint_2(void *arg0, f32 arg1) {
    if (*(f32 *)((u8 *)arg0 + 0x5C) <= arg1 && arg1 < *(f32 *)((u8 *)arg0 + 0x58)) {
        return 1;
    }
    return 0;
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/su/spline/suspline_entrypoint_3.s")
#else
// NONMATCHING: arg0 spilled/reloaded instead of kept in $a3; temp registers shifted by one
void suspline_entrypoint_3(void *arg0, s32 arg1, f32 *arg2) {
    arg1 = (arg1 * 4 - arg1) * 4;
    ml_vec3f_copy(arg2, (f32 *)((u8 *)arg0 + arg1));
}
#endif

f32 suspline_entrypoint_4(void *arg0, s32 arg1) {
    return *(f32 *)((u8 *)arg0 + (arg1 << 2) + 0x30);
}

void suspline_entrypoint_5(f32 *arg0, f32 *arg1) {
    ml_vec3f_copy((f32 *)((u8 *)arg0 + 0x3C), arg1);
}

f32 suspline_entrypoint_6(void *arg0) {
    return *(f32 *)((u8 *)arg0 + 0x58);
}

u8 suspline_entrypoint_7(void *arg0) {
    return *(u8 *)((u8 *)arg0 + 0x8B);
}

void suspline_entrypoint_8(void *arg0, f32 arg1) {
    *(f32 *)((u8 *)arg0 + 0x58) = arg1;
}

void suspline_entrypoint_9(void *arg0, f32 arg1) {
    *(f32 *)((u8 *)arg0 + 0x5C) = arg1;
}

s32 suspline_entrypoint_10(void *arg0, s32 arg1) {
    return (s32)((u8 *)arg0 + *(s16 *)((u8 *)arg0 + (arg1 << 1) + 0x68));
}

s32 suspline_entrypoint_11(void *arg0, s32 arg1) {
    return (s32)((u8 *)arg0 + *(s16 *)((u8 *)arg0 + (arg1 << 1) + 0x70));
}

void suspline_entrypoint_12(void *arg0, s8 arg1) {
    *(u8 *)((u8 *)arg0 + 0x8A) = arg1;
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/su/spline/func_80800224_suspline.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/su/spline/suspline_entrypoint_13.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/su/spline/suspline_entrypoint_14.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/su/spline/suspline_entrypoint_15.s")

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/su/spline/suspline_entrypoint_16.s")
#else
// NONMATCHING: spill slots 4 bytes low (sp+0x24/0x20 vs 0x28/0x24) and float regs differ
void suspline_entrypoint_16(void *arg0) {
    f32 d;
    if (suspline_entrypoint_1(arg0) != 0) {
        return;
    }
    if (*(f32 *)((u8 *)arg0 + 0x64) == 0.0f) {
        return;
    }
    if (ml_vec3f_is_equal((f32 *)((u8 *)arg0 + 0x48), (f32 *)((u8 *)arg0 + 0x3C)) != 0) {
        return;
    }
    d = ml_vec3f_distance((f32 *)((u8 *)arg0 + 0x48), (f32 *)((u8 *)arg0 + 0x3C));
    {
        f32 q = *(f32 *)((u8 *)arg0 + 0x64) / d;
        *(f32 *)((u8 *)arg0 + 0x54) = *(f32 *)((u8 *)arg0 + 0x54) * q;
    }
}
#endif

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/su/spline/suspline_entrypoint_17.s")

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/su/spline/func_80800C8C_suspline.s")
#else
// NONMATCHING: accumulator/counter in opposite registers; loop-entry move a1,a0 hoisted
s32 func_80800C8C_suspline(void *arg0) {
    s32 v = 0x8C;
    s32 i = 0;
    u8 *p = (u8 *)arg0;
    u8 *q = p;
    while (i < p[0x88]) {
        *(s16 *)(q + 0x68) = v;
        v += *(s16 *)(p + 0x78) * 0xC;
        i++;
        q += 2;
    }
    i = 0;
    q = p;
    while (i < p[0x89]) {
        *(s16 *)(q + 0x70) = v;
        v += *(s16 *)(p + 0x78) * 4;
        i++;
        q += 2;
    }
    return v;
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/su/spline/suspline_entrypoint_18.s")
#else
// NONMATCHING: register choice in the (arg1*4-arg1)*4 temp chain (~t6 vs t7/t8/t9)
u32 suspline_entrypoint_18(s32 arg0, s32 arg1, s32 arg2) {
    s32 t = (arg1 * 4) - arg1;
    t = (t * 4) + (arg2 * 4);
    return arg0 * t + 0x8C;
}
#endif

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/su/spline/suspline_entrypoint_19.s")

void suspline_entrypoint_20(void *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5) {
    u32 *mem;
    s32 n = suspline_entrypoint_18(arg1, arg2, arg3);
    func_80100074(arg0, 1, n);
    mem = actor_getAdditionalMem(arg0, 1);
    suspline_entrypoint_19(mem, arg1, arg2, arg3, arg4, arg5);
}
