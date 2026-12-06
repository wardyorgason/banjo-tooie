#include "common.h"
#include "vector.h"
#include "core2/1E9A960.h"
#include "core1/heap.h"
#include "core2/1EC8070.h"
#include "core2/1EAF950.h"
#include "core2/1EB5E70.h"
#include "core2/1EB5980.h"
#include "core2/1EBCFC0.h"

typedef struct {
    /* 0x00 */ u8 unk0;
    /* 0x04 */ f32 unk4[3];
    /* 0x10 */ f32 unk10[3];
    /* 0x1C */ u8 unk1C;
    /* 0x20 */ Vector* unk20;
    /* 0x24 */ s32 unk24;
    /* 0x28 */ s32 unk28;
    /* 0x2C */ f32 unk2C;
    /* 0x30 */ u8 unk30;
    /* 0x34 */ f32 unk34;
    /* 0x38 */ f32 unk38;
    /* 0x3C */ f32 unk3C;
    /* 0x40 */ f32 unk40;
    /* 0x44 */ f32 unk44;
    /* 0x48 */ f32 unk48;
} FxRain;

typedef struct {
    /* 0x00 */ f32 unk0[3];
    /* 0x0C */ f32 unkC[3];
} FxRainParticle;

s32 func_800E3F8C(f32, f32, f32);

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/fx/rain/func_80800000_fxrain.s")
#else
// NONMATCHING: stack slots differ (sp+0x34..0x64 vs sp+0x34..0x4C region), add.s operand order, scheduling
void func_80800000_fxrain(FxRain* arg0)
{
    FxRainParticle* part;
    s32 i;
    f32 f20;
    f32 sp64[3];
    f32 sp58[3];
    f32 sp4C[3];
    f32 sp34[3];

    if (vector_size(arg0->unk20) < arg0->unk24)
    {
        func_800E3980(sp64);
        func_800E3958(sp58);
        func_800E3A58((Vec3f*)sp4C);
        part = vector_push_back(&arg0->unk20);
        f20 = rand_fBounded(50.0f, 2000.0f);
        ml_vec3f_assign_value(sp34, 0.0f, rand_fBounded(200.0f, 300.0f), -f20);
        if (ml_vec3f_magnitude_sq(arg0->unk10) < 25.0f)
        {
            func_800EF934(sp34, sp34, rand_fBounded(0.0f, 360.0f));
        }
        else
        {
            func_800EF934(sp34, sp34, rand_fBounded(-70.0f, 70.0f) + sp4C[1]);
        }
        ml_vec3f_add(sp34, sp64);
        if (f20 < 1000.0f)
        {
            i = 0;
            while (func_800E3F8C(sp34[0], sp34[1] - 10.0f, sp34[2]) != 0)
            {
                i++;
                if (i >= 10)
                {
                    break;
                }
                sp34[1] += 100.0f;
            }
        }
        ml_vec3f_copy(part, sp34);
        ml_vec3f_assign_value(part->unkC, 0.0f, rand_fBounded(-1600.0f, -1500.0f), 0.0f);
    }
}
#endif

void func_808001E8_fxrain(FxRain* arg0, s32 arg1)
{
    arg0->unk28 = arg1;
}

void fxrain_entrypoint_0(FxRain* arg0)
{
    vector_clear(arg0->unk20);
}

typedef struct {
    /* 0x00 */ u8 pad0[0x18];
    /* 0x18 */ u8 unk18;
    /* 0x19 */ u8 pad19[3];
} FxRainEntry;

void func_800DF830(s32);
void* func_800DE448(f32*, f32*, f32, f32*, s32);
s32 func_800DF350(void);

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/fx/rain/fxrain_entrypoint_1.s")
#else
// NONMATCHING: arg0 in $s2 not $s0, 56-byte frame not 64, vector_begin not spilled
void fxrain_entrypoint_1(FxRain* arg0)
{
    FxRainEntry* begin;
    FxRainEntry* end;
    void* asset;

    asset = asset_load(0x9EC);
    begin = vector_begin(arg0->unk20);
    end = vector_end(arg0->unk20);
    while (begin < end)
    {
        func_800DF830(2);
        func_800DE448((f32*)begin, NULL, 1.0f, NULL, asset);
        begin->unk18 = func_800DF350();
        begin++;
    }
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/fx/rain/fxrain_entrypoint_2.s")
#else
// NONMATCHING: first condition kept in $v0 (not $v1), final move in the delay slot
s32 fxrain_entrypoint_2(FxRain* arg0)
{
    s32 temp;

    temp = arg0->unk28 != 1;
    if (temp != 0)
    {
        temp = (u32)vector_size(arg0->unk20) < 1;
    }
    return temp;
}
#endif

s32 fxrain_entrypoint_3(FxRain* arg0)
{
    if (arg0->unk28 != 1)
    {
        return 0;
    }
    switch (arg0->unk30)
    {
        case 1:
        case 2:
            return 1;
        case 3:
            return arg0->unk34 < arg0->unk44 * 0.9f;
    }
    return 0;
}

void fxrain_entrypoint_4(FxRain* arg0)
{
    if (arg0->unk0 != 0)
    {
        func_800C2FDC(arg0->unk0);
        arg0->unk0 = 0;
    }
    vector_free(arg0->unk20);
    heap_free(arg0);
}

FxRain* fxrain_entrypoint_5(s32 arg0)
{
    FxRain* temp_v0;

    temp_v0 = heap_alloc(0x4C);
    ml_vec3f_clear(temp_v0->unk4);
    ml_vec3f_clear(temp_v0->unk10);
    temp_v0->unk0 = 0;
    temp_v0->unk1C = 0;
    temp_v0->unk30 = 0;
    temp_v0->unk20 = vector_new(0x1C, arg0);
    temp_v0->unk24 = arg0;
    temp_v0->unk28 = 0;
    temp_v0->unk2C = 0.1f;
    return temp_v0;
}

void fxrain_entrypoint_6(FxRain* arg0, f32 arg1, f32 arg2, f32 arg3, f32 arg4)
{
    arg0->unk30 = 1;
    arg0->unk34 = 0.0f;
    arg0->unk38 = 0.1f;
    arg0->unk3C = arg1;
    arg0->unk40 = arg2;
    arg0->unk44 = arg3;
    arg0->unk48 = arg4;
}

void fxrain_entrypoint_7(s32 arg0)
{
    func_808001E8_fxrain(arg0,1);
}

void fxrain_entrypoint_8(FxRain* arg0)
{
    func_808001E8_fxrain(arg0, 2);
    if (arg0->unk0 != 0)
    {
        func_800C3A40(arg0->unk0, 0.0f, 0.0f, 3.0f);
        arg0->unk0 = 0;
    }
}

f32 time_getDelta(void);
int ml_timer_update(f32* timer, f32 delta);
void func_800C37E0(u8 id, f32, f32, f32);
void func_80800000_fxrain(FxRain* arg0);

typedef struct {
    /* 0x00 */ f32 pos[3];
    /* 0x0C */ f32 vel[3];
    /* 0x18 */ u8 unk18;
} FxRainParticle2;

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/fx/rain/fxrain_entrypoint_9.s")
#else
// NONMATCHING: sp44 vector at sp+0x3C instead of sp+0x44; float constants rodata labels
void fxrain_entrypoint_9(FxRain* arg0)
{
    f32 delta;
    s32 i;
    f32 sp44[3];
    FxRainParticle2* part;
    f32 lim;

    delta = time_getDelta();
    func_800E3980(sp44);
    ml_getdiff_vec3f(arg0->unk10, sp44, arg0->unk4);
    ml_vec3f_copy(arg0->unk4, sp44);
    if (func_800A5490() != 0)
    {
        vector_clear(arg0->unk20);
    }
    if (vector_size(arg0->unk20) > 0)
    {
        if (arg0->unk0 == 0)
        {
            arg0->unk0 = func_800C2E04();
            func_800C330C(arg0->unk0, 3);
            func_800C301C(arg0->unk0, 0x465);
            func_800C37E0(arg0->unk0, 0.95f, 1.05f, 0.01f);
            func_800C3A40(arg0->unk0, 3.0f, 12960000.0f, 0.0f);
            func_800C3418(arg0->unk0, 2);
            func_800C316C(arg0->unk0, 0x1388, 0x1770, 5.0f);
            func_800C3BDC(arg0->unk0);
        }
    }
    else if (arg0->unk0 != 0)
    {
        func_800C2FDC(arg0->unk0);
        arg0->unk0 = 0;
    }
    for (i = 0; i < vector_size(arg0->unk20); i++)
    {
        part = vector_at(arg0->unk20, i);
        part->pos[0] += part->vel[0] * delta;
        part->pos[1] += part->vel[1] * delta;
        part->pos[2] += part->vel[2] * delta;
        if (part->pos[1] < sp44[1] - 500.0f)
        {
            if (part->unk18 == 0)
            {
                vector_erase(arg0->unk20, i);
                i--;
            }
        }
    }
    arg0->unk1C++;
    if (arg0->unk1C < vector_size(arg0->unk20))
    {
        lim = 2200.0f;
        if (lim * lim < ml_vec3f_distance_sq(vector_at(arg0->unk20, arg0->unk1C), sp44))
        {
            vector_erase(arg0->unk20, arg0->unk1C);
        }
    }
    else
    {
        arg0->unk1C = 0;
    }
    if (arg0->unk30 != 0)
    {
        arg0->unk34 += delta;
        if ((&arg0->unk38)[arg0->unk30] <= arg0->unk34)
        {
            arg0->unk30++;
            arg0->unk34 = 0.0f;
            if (arg0->unk30 >= 5)
            {
                arg0->unk30 = 1;
            }
        }
        if (arg0->unk30 == 1)
        {
            arg0->unk38 = (1.0f - arg0->unk34 / arg0->unk3C) * 0.1f;
        }
        else if (arg0->unk30 == 2)
        {
            arg0->unk38 = 0.01f;
        }
        else if (arg0->unk30 == 3)
        {
            arg0->unk38 = arg0->unk34 / arg0->unk44 * 0.1f;
        }
        else
        {
            arg0->unk38 = 0.01f;
        }
        if (arg0->unk38 <= 0.01f)
        {
            arg0->unk38 = 0.01f;
        }
    }
    if (ml_timer_update(&arg0->unk2C, delta) != 0)
    {
        if (arg0->unk28 == 1 && func_800A5490() == 0 && arg0->unk30 != 4)
        {
            func_80800000_fxrain(arg0);
        }
        if (arg0->unk30 != 0)
        {
            arg0->unk2C = arg0->unk38;
        }
        else
        {
            arg0->unk2C = 0.01f;
        }
    }
}
#endif
