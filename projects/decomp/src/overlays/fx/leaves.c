#include "common.h"
#include "vector.h"
#include "core1/heap.h"
#include "core2/1EAF950.h"
#include "core2/1EB5E70.h"
#include "core2/1E691A0.h"
#include "core2/1E9A960.h"
#include "core2/1EB5980.h"
#include "core2/1EC8070.h"
#include "core2/1EB2840.h"
#include "core2/1ECA640.h"

typedef struct {
    /* 0x00 */ s32 unk0;
    /* 0x04 */ f32 unk4[3];
    /* 0x10 */ f32 unk10[3];
    /* 0x1C */ f32 unk1C[3];
    /* 0x28 */ f32 unk28[3];
    /* 0x34 */ u8 unk34;
} FxLeavesParticle;

typedef struct {
    /* 0x00 */ f32 unk0[3];
    /* 0x0C */ f32 unkC[3];
    /* 0x18 */ s32 unk18;
    /* 0x1C */ Vector* unk1C;
    /* 0x20 */ s16 unk20;
    /* 0x22 */ u8 unk22;
    /* 0x24 */ s32 unk24[4];
    /* 0x34 */ u8 unk34;
    /* 0x38 */ f32 unk38;
} FxLeaves;

s32 func_800DF350(void);
void func_800E3958(f32*);
s32 func_800E3F8C(f32, f32, f32);

void func_80800000_fxleaves(FxLeaves* arg0)
{
    f32 sp74[3];
    f32 sp68[3];
    f32 sp5C[3];
    f32 dist;
    s32 i;
    FxLeavesParticle* part;
    f32 sp44[3];

    if (vector_size(arg0->unk1C) < arg0->unk20)
    {
        activePlayer_getCoords(sp74);
        func_800E3958(sp68);
        func_800E3A58((Vec3f*)sp5C);
        part = vector_push_back(&arg0->unk1C);
        dist = rand_fBounded(50.0f, 1200.0f);
        ml_vec3f_assign_value(sp44, 0.0f, rand_fBounded(200.0f, 500.0f), -dist);
        if (ml_vec3f_magnitude_sq(arg0->unkC) < 25.0f)
        {
            func_800EF934(sp44, sp44, rand_fBounded(0.0f, 360.0f));
        }
        else
        {
            func_800EF934(sp44, sp44, sp5C[1] + rand_fBounded(-70.0f, 70.0f));
        }
        ml_vec3f_sum(sp44, sp74, sp44);
        if (dist < 600.0f)
        {
            for (i = 0; i < 10 && func_800E3F8C(sp44[0], sp44[1] - 10.0f, sp44[2]) != 0; i++)
            {
                sp44[1] += 100.0f;
            }
        }
        ml_vec3f_copy(part->unk4, sp44);
        ml_vec3f_assign_value(part->unk10, 0.0f, -100.0f, 0.0f);
        ml_vec3f_clear(part->unk1C);
        ml_vec3f_assign_value(part->unk28, rand_fBounded(-300.0f, 300.0f), rand_fBounded(-300.0f, 300.0f), rand_fBounded(-300.0f, 300.0f));
        if (++arg0->unk34 >= 4)
        {
            arg0->unk34 = 0;
        }
        part->unk0 = arg0->unk24[arg0->unk34];
    }
}

void func_80800288_fxleaves(FxLeaves* arg0, s32 arg1)
{
    arg0->unk22 = arg1;
}

void fxleaves_entrypoint_0(FxLeaves* arg0)
{
    vector_clear(arg0->unk1C);
}

void fxleaves_entrypoint_1(FxLeaves* arg0)
{
    FxLeavesParticle* begin;
    FxLeavesParticle* end;
    FxLeavesParticle* it;

    begin = vector_begin(arg0->unk1C);
    end = vector_end(arg0->unk1C);
    for (it = begin; it < end; it++)
    {
        func_800DF830(2);
        func_800DE448(it->unk4, it->unk1C, 1.0f, NULL, asset_load(it->unk0));
        it->unk34 = func_800DF350();
    }
}

int fxleaves_entrypoint_2(FxLeaves* arg0)
{
    return arg0->unk22 != 1 && vector_size(arg0->unk1C) == 0;
}

void fxleaves_entrypoint_3(FxLeaves* arg0)
{
    vector_free(arg0->unk1C);
    heap_free(arg0);
}

FxLeaves* fxleaves_entrypoint_4(s32 arg0)
{
    FxLeaves* self;

    self = heap_alloc(0x3C);
    self->unk18 = 0;
    self->unk0[0] = self->unk0[1] = self->unk0[2] = 0.0f;
    self->unkC[0] = self->unkC[1] = self->unkC[2] = 0.0f;
    self->unk1C = vector_new(0x38, arg0);
    self->unk20 = arg0;
    self->unk22 = 0;
    self->unk24[0] = 0x9ED;
    self->unk24[1] = 0x9EE;
    self->unk24[2] = 0x9EF;
    self->unk24[3] = 0x9F0;
    self->unk34 = 0;
    self->unk38 = 0.1f;
    return self;
}

void fxleaves_entrypoint_5(s32 arg0)
{
    func_80800288_fxleaves(arg0,1);
}

void fxleaves_entrypoint_6(s32 arg0)
{
    func_80800288_fxleaves(arg0,0x2);
}

void fxleaves_entrypoint_7(FxLeaves* arg0)
{
    f32 sp64[3];
    s32 i;
    FxLeavesParticle* p;
    f32 dt;

    dt = time_getDelta();
    activePlayer_getCoords(sp64);
    ml_getdiff_vec3f(arg0->unkC, sp64, arg0->unk0);
    ml_vec3f_copy(arg0->unk0, sp64);
    if (func_800A5490())
    {
        vector_clear(arg0->unk1C);
    }
    for (i = 0; i < vector_size(arg0->unk1C); i++)
    {
        p = vector_at(arg0->unk1C, i);
        p->unk4[0] += p->unk10[0] * dt;
        p->unk4[1] += p->unk10[1] * dt;
        p->unk4[2] += p->unk10[2] * dt;
        p->unk10[0] += rand_fBounded(-400.0f, 400.0f) * dt;
        p->unk10[2] += rand_fBounded(-400.0f, 400.0f) * dt;
        p->unk1C[0] += p->unk28[0] * dt;
        p->unk1C[1] += p->unk28[1] * dt;
        p->unk1C[2] += p->unk28[2] * dt;
        p->unk28[0] += rand_fBounded(-300.0f, 300.0f) * dt;
        p->unk28[1] += rand_fBounded(-300.0f, 300.0f) * dt;
        p->unk28[2] += rand_fBounded(-300.0f, 300.0f) * dt;
        if (p->unk4[1] < sp64[1] - 500.0f && p->unk34 == 0)
        {
            vector_erase(arg0->unk1C, i);
            i--;
        }
    }
    arg0->unk18++;
    if (arg0->unk18 < vector_size(arg0->unk1C))
    {
        p = vector_at(arg0->unk1C, arg0->unk18);
        if (ml_vec3f_distance(p->unk4, sp64) > 1320.0f)
        {
            vector_erase(arg0->unk1C, arg0->unk18);
        }
    }
    else
    {
        arg0->unk18 = 0;
    }
    if (ml_timer_update(&arg0->unk38, dt))
    {
        if (arg0->unk22 == 1 && !func_800A5490())
        {
            func_80800000_fxleaves(arg0);
        }
        arg0->unk38 = 0.1f;
    }
}
