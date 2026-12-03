#include "common.h"

extern void *actor_getAdditionalMem(void *, void *);
extern void func_80100074(void *, void *, s32);
extern f32 time_getDelta(void);
extern void ml_vec3f_sum(f32 *dst, f32 *a, f32 *b);
void func_80800428_suflamefx(void *arg0, void *arg1, f32 *arg2);

void suflamefx_entrypoint_0(void *arg0, void *arg1, s32 arg2, s16 arg3) {
    void *temp_v0;

    func_80100074(arg0, arg1, (arg2 * 0x30) + 0x20);
    temp_v0 = actor_getAdditionalMem(arg0, arg1);
    *(s16 *)((u8 *)temp_v0 + 0x18) = arg3;
    *((u8 *)temp_v0 + 0x1B) = (s8)arg2;
}

extern void func_80100074(void *, void *, s32);

void suflamefx_entrypoint_1(void *arg0, void *arg1) {
    func_80100074(arg0, arg1, 0);
}

typedef struct {
    f32 unk0[3];
    f32 unkC;
    f32 unk10;
    f32 unk14;
    f32 unk18[3];
    f32 unk24;
    f32 unk28;
    u8 unk2C;
    u8 pad2D[3];
} FlameParticle;

typedef struct {
    f32 unk0;
    f32 unk4;
    f32 unk8;
    s16 unkC;
    s16 unkE;
    f32 unk10;
    f32 unk14;
    s16 unk18;
    u8 unk1A;
    u8 unk1B;
    u8 unk1C;
    u8 unk1D;
    u8 pad1E[2];
    FlameParticle particles[1];
} FlameState;

void suflamefx_entrypoint_2(FlameState *arg0, void *arg1)
{
    FlameParticle *particle;
    s32 i;
    f32 delta;

    delta = time_getDelta();
    particle = arg0->particles;
    for (i = 0; i < arg0->unk1B; i++) {
        if (0.05f < particle->unk28) {
            particle->unk10 += particle->unk24 * delta;
            particle->unkC = particle->unkC * arg0->unk10;
            particle->unk14 = particle->unk14 * arg0->unk10;
            particle->unk28 = particle->unk28 + arg0->unk14;
        } else if (arg0->unk1C == 1) {
            particle->unk28 = 0.0f;
        } else {
            func_80800428_suflamefx(arg0, particle, arg1);
        }
        if (arg0->unk1A == 0xFF) {
            if (particle->unk2C >= arg0->unk1D) {
                particle->unk2C = 0;
            } else {
                particle->unk2C = particle->unk2C + 1;
            }
        }
        ml_vec3f_sum(particle->unk18, particle->unk0, &particle->unkC);
        particle++;
    }
}

extern s32 func_800E3E8C(void *, f32);
extern s32 asset_load(s16);
extern void func_800E2588(s32);
extern void func_800E2594(void *, s32);
extern void func_800E2720(void *, u8, s32, void *, f32 *, s32);
extern void func_800E2A14(void *);
extern void ml_vec3f_assign_value(f32 *, f32, f32, f32);

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/su/flamefx/suflamefx_entrypoint_3.s")
#else
// NONMATCHING: loop bound loaded into v0 instead of v1; 0.05f literal shifts the overlay rodata
void suflamefx_entrypoint_3(FlameState *arg0, void *arg1) {
    f32 sp54[3];
    FlameParticle *particle;
    s32 i;

    particle = arg0->particles;
    if (func_800E3E8C((u8 *)arg0 + 0x38, 250.0f) != 0) {
        i = asset_load(arg0->unk18);
        func_800E2588(1);
        func_800E2594(arg1, i);
        for (i = 0; i < arg0->unk1B; i++) {
            if (0.05f < particle->unk28) {
                ml_vec3f_assign_value(sp54, particle->unk28, particle->unk28, particle->unk28);
                func_800E2720(arg1, particle->unk2C, 0, particle->unk18, sp54, 0xFF);
            }
            particle++;
        }
        func_800E2A14(arg1);
    }
}
#endif

void suflamefx_entrypoint_4(void *arg0) {
    *((u8 *)arg0 + 0x1C) = 1;
}

void suflamefx_entrypoint_5(void *arg0, f32 arg1, f32 arg2) {
    *(s16 *)((u8 *)arg0 + 0xC) = (s16)(s32)arg1;
    *(s16 *)((u8 *)arg0 + 0xE) = (s16)(s32)arg2;
}

void suflamefx_entrypoint_6(void *arg0, f32 arg1) {
    *(f32 *)((u8 *)arg0 + 0x14) = arg1;
}

extern s32 func_800AF5A0(s32);
extern f32 rand_fBounded(f32, f32);
void func_80800428_suflamefx(void *arg0, void *arg1, f32 *arg2);

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/su/flamefx/suflamefx_entrypoint_7.s")
#else
// NONMATCHING: store/lui scheduling order differs; -0.03f literal shifts the overlay rodata
void suflamefx_entrypoint_7(FlameState *arg0, f32 *arg1, f32 arg2, f32 arg3, f32 arg4, u8 arg5, f32 arg6) {
    FlameParticle *particle;
    s32 i;

    arg0->unk8 = arg2;
    arg0->unk4 = arg3;
    arg0->unk0 = arg4;
    arg0->unk1A = arg5;
    arg0->unkC = 100;
    arg0->unkE = 200;
    arg0->unk10 = arg6;
    arg0->unk1C = 0;
    arg0->unk14 = -0.03f;
    if (arg0->unk1A == 0xFF) {
        arg0->unk1D = func_800AF5A0(asset_load(arg0->unk18)) - 1;
    } else {
        arg0->unk1D = 0xFF;
    }
    particle = arg0->particles;
    for (i = 0; i < arg0->unk1B; i++) {
        func_80800428_suflamefx(arg0, particle, arg1);
        particle->unk28 = rand_fBounded(0.0f, arg0->unk4);
        particle++;
    }
}
#endif

extern void func_800E3980(f32 *);
extern void func_800EFCD8(f32 *, f32, f32);
extern f32 func_800F1DF4(f32 *, f32 *);
extern void ml_vec3f_copy(f32 *, f32 *);
extern f32 rand_fBounded(f32, f32);
extern s32 rand_iBounded(s32, s32);

void func_80800428_suflamefx(void *arg0, void *arg1, f32 *arg2) {
    f32 sp2C[3];
    f32 sp28;

    *(f32 *)((u8 *)arg1 + 0x10) = rand_fBounded(0.0f, 20.0f);
    *(f32 *)((u8 *)arg1 + 0x24) = rand_fBounded((f32)*(s16 *)((u8 *)arg0 + 0xC), (f32)*(s16 *)((u8 *)arg0 + 0xE));
    *(f32 *)((u8 *)arg1 + 0x28) = rand_fBounded(*(f32 *)((u8 *)arg0 + 8), *(f32 *)((u8 *)arg0 + 4));
    if (*((u8 *)arg0 + 0x1A) == 0xFF) {
        *((u8 *)arg1 + 0x2C) = rand_iBounded(0, *((u8 *)arg0 + 0x1D));
    } else {
        *((u8 *)arg1 + 0x2C) = *((u8 *)arg0 + 0x1A);
    }
    ml_vec3f_copy((f32 *)arg1, arg2);
    func_800E3980(sp2C);
    sp28 = func_800F1DF4((f32 *)arg1, sp2C);
    func_800EFCD8((f32 *)((u8 *)arg1 + 0xC), rand_fBounded(-90.0f, 90.0f) + sp28, *(f32 *)arg0);
}
