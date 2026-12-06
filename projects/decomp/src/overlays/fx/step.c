#include "common.h"

typedef void (*FxStepCallback)(void *, s32, s32);

typedef struct {
    s32 unk0;
    f32 unk4[3];
    f32 unk10;
    FxStepCallback unk14;
    s32 unk18;
    FxStepCallback unk1C;
    s32 unk20;
    u8 unk24;
    u8 unk25;
    u8 unk26;
    u8 unk27;
} FxStep;

typedef struct {
    s16 unk0;
    s16 unk2;
    f32 unk4;
    f32 unk8;
    s16 unkC;
    s16 padE;
} FxStepSoundA;

typedef struct {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 pad6;
    f32 unk8;
    f32 unkC;
    f32 unk10;
    s16 unk14;
    s16 pad16;
} FxStepSoundB;

extern FxStepSoundA D_80800AA0_fxstep[];
extern FxStepSoundB D_80800830_fxstep[26];

void *heap_alloc(s32 size);
void heap_free(void *mem);
s32 func_800C2FDC(u8 id);
u8 func_800C2E04(void);
void func_800C301C(u8 id, s32);
void func_800C3058(u8 id, s32);
void func_800C31DC(u8 id, f32);
void func_800C330C(u8 id, s32);
void func_800C3418(u8 id, s32);
void func_800C35E8(u8, s32);
void func_800C3584(u8, f32, f32);
void func_800C3BDC(u8 id);
s32 func_800C84B0(s32);
f32 rand_fBounded(f32, f32);
void ml_vec3f_clear(f32 vec[3]);
void ml_vec3f_copy(f32 dst[3], f32 src[3]);

void func_80800078_fxstep(FxStep *arg0, s32 arg1, f32 arg2, f32 arg3, s32 arg4);
void func_8080012C_fxstep(FxStep *arg0, s32 arg1, s32 arg2, f32 arg3, f32 arg4, f32 arg5, s32 arg6);
s32 func_80800210_fxstep(FxStep *arg0, f32 arg1, f32 arg2, s32 arg3);
s32 func_808002B4_fxstep(FxStep *arg0, f32 arg1, f32 arg2, s32 arg3);
void func_80800344_fxstep(FxStep *arg0, f32 arg1, f32 arg2, s32 arg3);
void func_808003B4_fxstep(FxStep *arg0, f32 arg1, f32 arg2, s32 arg3);
void fxstep_entrypoint_4(FxStep *arg0, FxStepCallback arg1, s32 arg2);
void fxstep_entrypoint_5(FxStep *arg0, s32 arg1, f32 arg2);
void fxstep_entrypoint_7(FxStep *arg0, FxStepCallback arg1, s32 arg2);
s32 fxstep_entrypoint_15(s32 arg0, s32 arg1, s32 *arg2, s32 *arg3, f32 *arg4);

s32 func_80800000_fxstep(FxStep *arg0)
{
    f32 diff = arg0->unk10 - arg0->unk4[1];

    if (0.0f < diff && diff < 60.0f) {
        return 4;
    }
    if (arg0->unk0 == 0) {
        return 0;
    }
    return func_800C84B0(arg0->unk0);
}

void func_80800078_fxstep(FxStep *arg0, s32 arg1, f32 arg2, f32 arg3, s32 arg4)
{
    f32 half;
    f32 value;
    u8 id;

    half = arg3 * 0.5f;
    value = rand_fBounded(arg2 - half, arg2 + half);
    id = (arg0->unk26) ? arg0->unk24 : arg0->unk25;
    func_800C35E8(id, (s32)arg0->unk4);
    func_800C301C(id, arg1);
    func_800C31DC(id, value);
    func_800C3058(id, arg4);
    func_800C3BDC(id);
    arg0->unk26 ^= 1;
}

void func_8080012C_fxstep(FxStep *arg0, s32 arg1, s32 arg2, f32 arg3, f32 arg4, f32 arg5, s32 arg6)
{
    f32 value;
    f32 unused;
    s32 sound;
    f32 half;
    u8 id;

    value = (arg0->unk26) ? arg3 : arg4;
    half = arg5 * 0.5f;
    value = rand_fBounded(value - half, value + half);
    sound = (arg0->unk26) ? arg1 : arg2;
    id = (arg0->unk26) ? arg0->unk24 : arg0->unk25;
    func_800C35E8(id, (s32)arg0->unk4);
    func_800C301C(id, sound);
    func_800C31DC(id, value);
    func_800C3058(id, arg6);
    func_800C3BDC(id);
    arg0->unk26 ^= 1;
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/fx/step/func_80800210_fxstep.s")
#else
// NONMATCHING: instruction scheduling only (register order and one latency nop); jal list identical
s32 func_80800210_fxstep(FxStep *arg0, f32 arg1, f32 arg2, s32 arg3)
{
    FxStepSoundB *p;
    s32 i;

    for (i = 0; D_80800830_fxstep[i].unk0 != 0; i++) {
        p = &D_80800830_fxstep[i];
        if (arg3 == p->unk0) {
            func_8080012C_fxstep(arg0, p->unk2, p->unk4, p->unk8 + arg1, p->unkC + arg1, p->unk10, (s32)(p->unk14 * arg2));
            return 1;
        }
    }
    return 0;
}
#endif

s32 func_808002B4_fxstep(FxStep *arg0, f32 arg1, f32 arg2, s32 arg3)
{
    FxStepSoundA *p;
    s32 i;

    for (i = 0; D_80800AA0_fxstep[i].unk0 != 0; i++) {
        p = &D_80800AA0_fxstep[i];
        if (arg3 == p->unk0) {
            func_80800078_fxstep(arg0, p->unk2, p->unk4 + arg1, p->unk8, (s32)(p->unkC * arg2));
            return 1;
        }
    }
    return 0;
}

void func_80800344_fxstep(FxStep *arg0, f32 arg1, f32 arg2, s32 arg3)
{
    s32 v = func_80800000_fxstep(arg0);

    if (arg3) {
        func_80800210_fxstep(arg0, arg1, arg2, v);
    }
    if (arg0->unk14 != NULL) {
        arg0->unk14(arg0, v, arg0->unk18);
    }
}

void func_808003B4_fxstep(FxStep *arg0, f32 arg1, f32 arg2, s32 arg3)
{
    s32 v = func_80800000_fxstep(arg0);

    if (arg3) {
        func_808002B4_fxstep(arg0, arg1, arg2, v);
    }
    if (arg0->unk1C != NULL) {
        arg0->unk1C(arg0, v, arg0->unk20);
    }
}

void fxstep_entrypoint_0(FxStep *arg0)
{
    func_800C2FDC(arg0->unk24);
    func_800C2FDC(arg0->unk25);
    heap_free(arg0);
}

FxStep *fxstep_entrypoint_1(void)
{
    FxStep *this = heap_alloc(sizeof(FxStep));

    this->unk26 = 0;
    this->unk27 = 1;
    this->unk24 = func_800C2E04();
    func_800C330C(this->unk24, 3);
    func_800C3418(this->unk24, 0);
    this->unk25 = func_800C2E04();
    func_800C330C(this->unk25, 3);
    func_800C3418(this->unk25, 0);
    ml_vec3f_clear(this->unk4);
    fxstep_entrypoint_4(this, NULL, 0);
    fxstep_entrypoint_5(this, 0, 0.0f);
    fxstep_entrypoint_7(this, NULL, 0);
    return this;
}

void fxstep_entrypoint_2(FxStep *arg0, s32 arg1)
{
    arg0->unk26 = arg1;
}

void fxstep_entrypoint_3(FxStep *arg0, s32 arg1)
{
    arg0->unk27 = arg1;
}

void fxstep_entrypoint_4(FxStep *arg0, FxStepCallback arg1, s32 arg2)
{
    arg0->unk1C = arg1;
    arg0->unk20 = arg2;
}

void fxstep_entrypoint_5(FxStep *arg0, s32 arg1, f32 arg2)
{
    arg0->unk0 = arg1;
    arg0->unk10 = arg2;
}

void fxstep_entrypoint_6(FxStep *arg0, f32 *arg1)
{
    ml_vec3f_copy(arg0->unk4, arg1);
}

void fxstep_entrypoint_7(FxStep *arg0, FxStepCallback arg1, s32 arg2)
{
    arg0->unk14 = arg1;
    arg0->unk18 = arg2;
}

void fxstep_entrypoint_8(FxStep *arg0, f32 arg1, f32 arg2)
{
    func_808003B4_fxstep(arg0, arg1, arg2, arg0->unk27);
}

void fxstep_entrypoint_9(FxStep *arg0)
{
    func_808003B4_fxstep(arg0, 0.0f, 1.0f, 0);
}

s32 fxstep_entrypoint_10(FxStep *arg0, s32 arg1)
{
    return func_808002B4_fxstep(arg0, 0.0f, 1.0f, arg1);
}

void fxstep_entrypoint_11(FxStep *arg0, f32 arg1, f32 arg2)
{
    func_80800344_fxstep(arg0, arg1, arg2, arg0->unk27);
}

void fxstep_entrypoint_12(FxStep *arg0)
{
    func_80800344_fxstep(arg0, 0.0f, 1.0f, 0);
}

void fxstep_entrypoint_13(FxStep *arg0, s32 arg1)
{
    if (arg0->unk27) {
        func_80800210_fxstep(arg0, 0.0f, 1.0f, arg1);
    }
}

void fxstep_entrypoint_14(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4)
{
    s32 sp3C;
    s32 sp38;
    f32 sp34;
    u8 id;

    if (fxstep_entrypoint_15(arg0, arg1, &sp3C, &sp38, &sp34)) {
        id = func_800C2E04();
        func_800C330C(id, 1);
        func_800C35E8(id, arg2);
        func_800C301C(id, sp3C);
        func_800C31DC(id, rand_fBounded(-0.05f, 0.05f) + sp34);
        func_800C3058(id, sp38);
        func_800C3584(id, (f32)arg3, (f32)arg4);
        func_800C3BDC(id);
    }
}

s32 fxstep_entrypoint_15(s32 arg0, s32 arg1, s32 *arg2, s32 *arg3, f32 *arg4)
{
    s32 i;

    for (i = 0; D_80800830_fxstep[i].unk0 != 0; i++) {
        if (arg0 == D_80800830_fxstep[i].unk0) {
            if (arg1) {
                *arg4 = D_80800830_fxstep[i].unk8;
                *arg2 = D_80800830_fxstep[i].unk2;
            } else {
                *arg4 = D_80800830_fxstep[i].unkC;
                *arg2 = D_80800830_fxstep[i].unk4;
            }
            *arg4 += rand_fBounded(-0.05f, 0.05f);
            *arg3 = D_80800830_fxstep[i].unk14;
            return 1;
        }
    }
    return 0;
}
