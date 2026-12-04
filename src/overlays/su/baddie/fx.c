#include "common.h"

typedef struct {
    union {
        s32 unk0;
        s16 unk0_s;
    };
    s16 unk4;
    s16 unk6;
} SubaddieFxState;

void *func_80104118(void);
u8 _subaddieaudioloop_entrypoint_3(u8);
s32 _subaddieaudioloop_entrypoint_7(s32, f32 *, s32, s32 *, s32);
f32 func_80103EAC(Actor *);
f32 func_8010A40C(Actor *);
f32 func_80103EF4(Actor *);
s32 _subaddieskeleton_entrypoint_2(Unk80132ED0 *, s32, f32 *);
f32 time_getDelta(void);
s32 func_800B5BE4(s32);
void func_800BA3FC(s32, s32);
void ml_vec3f_getVecFromYaw(f32[3], f32, f32);
void ml_vec3f_sum(f32[3], f32[3], f32[3]);
f32 func_80013970(f32);
s32 func_800BABB8(s32, f32[3], f32[3], f32, s32[]);
f32 ml_normalizeAngle_f(f32);
void func_800E3980(f32 *);
f32 ml_vec3f_distance_sq(f32[3], f32[3]);
void ml_vec3f_copy(f32[3], f32[3]);

extern s32 D_808004E0_subaddiefx[];
extern s32 D_80800500_subaddiefx[];

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/su/baddie/fx/subaddiefx_entrypoint_0.s")
#else
// NONMATCHING: frame 0xC8 vs 0xD8, stack slot offsets, register names, commutative mul order, one eliminated dead store
void subaddiefx_entrypoint_0(Actor *arg0, s32 arg1, SubaddieFxState *arg2)
{
    f32 vec[3];
    f32 speed;
    f32 sum[3];
    f32 dir[3];
    f32 delta;
    f32 ang;
    f32 prev[3];
    f32 f20;
    f32 f22;
    f32 f28;
    f32 f30;
    s32 t;
    s32 fx1;
    s32 fx2;
    s32 i;
    f32 *l;
    s32 st;
    u32 uv;

    f20 = func_80103EAC(arg0);
    speed = func_8010A40C(arg0) * f20;
    if (arg1 != -1) {
        if (_subaddieskeleton_entrypoint_2(arg0->unk0, arg1, vec) != 0) {
            goto have;
        }
    }
    ml_vec3f_copy(vec, arg0->position);
    vec[1] = vec[1] + 0.8f * func_80103EF4(arg0);
have:
    if (!arg0->unk7C_12) {
        goto done;
    }
    f22 = 0.0f;
    f28 = 0.0f;
    delta = time_getDelta();
    ang = (f32)arg2->unk4 * 0.00390625f;
    f30 = (f32)arg2->unk6 * 0.00390625f;
    fx1 = func_800B5BE4(0x15);
    fx2 = func_800B5BE4(0x16);
    func_800BA3FC(fx1, 0x9E0);
    func_800BA3FC(fx2, 0x9E9);
    f20 = f22;
    for (i = 0; i < 4; i++) {
        f22 = speed + f28;
        ml_vec3f_getVecFromYaw(dir, (f32)(arg2->unk0 >> 17) + f20, f22);
        ml_vec3f_sum(sum, vec, dir);
        sum[1] = sum[1] + 30.0f * func_80013970(ang + f20);
        func_800BABB8(fx1, sum, NULL, 1.0f, D_808004E0_subaddiefx);
        f28 = 40.0f;
        ml_vec3f_getVecFromYaw(dir, (f32)((arg2->unk0 << 15) >> 17) + f20, f22);
        ml_vec3f_sum(sum, vec, dir);
        sum[1] = sum[1] + 30.0f * func_80013970(f30 + f20);
        func_800BABB8(fx2, sum, NULL, 1.0f, D_808004E0_subaddiefx);
        f20 += 90.0f;
    }
    st = (s32)ml_normalizeAngle_f((f32)(arg2->unk0 >> 17) + 390.0f * delta);
    arg2->unk0_s = (st << 1) | (arg2->unk0_s & 1);
    t = (s32)ml_normalizeAngle_f((f32)((arg2->unk0 << 15) >> 17) - 430.0f * delta);
    uv = arg2->unk0;
    arg2->unk0 = uv ^ (((uv >> 2) ^ (u32)t) << 17 >> 15);
    ang = ang + 100.0f * delta;
    f30 = f30 + 150.0f * delta;
    arg2->unk4 = (s16)(s32)(256.0f * f30);
done:
    l = func_80104118();
    if (((s16 *)l)[7] == 0 || ((u8 *)l)[0xD] == 0) {
        ml_vec3f_copy(l, vec);
        ((u8 *)l)[0xD] = 1;
    } else {
        func_800E3980(prev);
        f20 = ml_vec3f_distance_sq(prev, vec);
        if (f20 < ml_vec3f_distance_sq(prev, l)) {
            ml_vec3f_copy(l, vec);
        }
    }
    ((u8 *)l)[0xC] = _subaddieaudioloop_entrypoint_7(((u8 *)l)[0xC], l, 1,
                                                    D_80800500_subaddiefx, arg0->unk70_0);
    if ((arg2->unk0 & 3) == 0) {
        ((u8 *)arg2)[3] = (((u8 *)arg2)[3] & 0xFFFC) | 1;
        ((s16 *)l)[7] = ((s16 *)l)[7] + 1;
    }
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/su/baddie/fx/subaddiefx_entrypoint_1.s")
#else
// NONMATCHING: register names (t8/t9 vs v1/t8) and the original reloads 0xE after storing it (redundant-load elimination)
void subaddiefx_entrypoint_1(u8 *arg0, u8 *arg1)
{
    u8 *v;
    u8 b;
    s16 t;

    if ((*(u32 *)arg1 & 3) == 0) {
        return;
    }
    v = func_80104118();
    b = arg1[3];
    *(u16 *)(arg1 + 4) = 0;
    *(u16 *)(arg1 + 6) = 0;
    arg1[3] = b & 0xFFFC;
    t = *(s16 *)(v + 0xE);
    v[0xD] = 0;
    *(s16 *)(v + 0xE) = t - 1;
    if (*(s16 *)(v + 0xE) == 0) {
        v[0xC] = _subaddieaudioloop_entrypoint_3(v[0xC]);
    }
}
#endif
