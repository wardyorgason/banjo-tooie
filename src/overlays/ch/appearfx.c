#include "common.h"

extern ActorData D_80800990_chappearfx;
ActorData* chappearfx_entrypoint_0()
{
    return &D_80800990_chappearfx;
}
void func_8080000C_chappearfx(s32 arg0) 
{
}
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/appearfx/func_80800014_chappearfx.s")

typedef struct {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
    s16 unk8;
    s16 unkA;
    f32 unkC;
    f32 unk10;
} AppearFxEntry;

typedef struct {
    s16 unk0;
    s16 unk2;
    u16 unk4;
    s16 unk6;
    s16 unk8;
    s16 unkA;
    u8 unkC;
    u8 unkD;
    s16 unkE;
    u8 pad10[4];
    u8 unk14[8];
    AppearFxEntry entries[1];
} AppearFxMem;

void *actor_getAdditionalMem(Actor *, u32);
void func_800FCA90(u32);
void func_800FCAE0(u32, u32, u32);
void _subaddielink_entrypoint_3(void *);
void chappearfx_entrypoint_3();
void _chappearfx_entrypoint_3();
void _chbaddiesetup_entrypoint_4(void *, s32, s32, s32, s32);

void func_8080031C_chappearfx(Actor *arg0)
{
    AppearFxMem *mem;

    mem = actor_getAdditionalMem(arg0, 0);
    if (mem->unkD) {
        mem->unkD = 0;
        func_800FCAE0(0x1C, 0, 0x1F4);
        func_800FCA90(0x1C);
    }
}

s32 func_80800360_chappearfx(Actor *arg0, s32 arg1, f32 arg2)
{
    if (arg1 == 0x95) {
        _subaddielink_entrypoint_3(((AppearFxMem *)actor_getAdditionalMem(arg0, 0))->unk14);
        return 1;
    }
    return 0;
}

typedef struct {
    s32 unk0;
    s32 unk4;
} AppearFxModel;

extern AppearFxModel D_80800970_chappearfx[];

void *asset_load(s32);
void func_800E2588(u32);
void func_800E2594(u32, void *);
void func_800E24D8(s32);
void ml_vec3f_copy(f32 *, f32 *);
void ml_translateAngleDist(f32 *, f32, f32);
void ml_vec3f_assign_value(f32 *, f32, f32, f32);
void func_800E2530(f32);
void func_800E2720(void *, u8, s32, void *, f32 *, s32);
void func_800E2A14(s32);

void func_808003A0_chappearfx(Actor *arg0, s32 arg1)
{
    AppearFxMem *mem;
    AppearFxEntry *e;
    s32 i;
    f32 scale;
    f32 pos[3];
    f32 sc[3];
    void *model;

    mem = actor_getAdditionalMem(arg0, 0);
    e = mem->entries;
    arg0->unk7C_12 = 1;
    if (mem->unk0 != 0) {
        model = asset_load(D_80800970_chappearfx[mem->unkE].unk0);
        func_800E2588((mem->unk4 & 0x10) ? 0 : 1);
        func_800E2594(arg1, model);
        func_800E24D8(1);
        for (i = 0; i < mem->unk0; i++, e++) {
            scale = arg0->scale * e->unk10;
            ml_vec3f_copy(pos, arg0->position);
            ml_translateAngleDist(pos, e->unk6, mem->unk6);
            pos[1] += e->unk8;
            ml_vec3f_assign_value(sc, scale, scale, scale);
            func_800E2530(e->unkC);
            func_800E2720(arg1, 0, e->unk4, pos, sc, mem->unkC);
        }
        func_800E2A14(arg1);
    }
}

s32 rand_iBounded(s32, s32);
f32 rand_fBounded(f32, f32);
int rand_percentChance(f32);
f32 ml_map_f(f32, f32, f32, f32, f32);

void func_80800554_chappearfx(Actor *arg0)
{
    AppearFxMem *mem;
    AppearFxEntry *e;
    f32 t;

    mem = actor_getAdditionalMem(arg0, 0);
    if (mem->unk0 < mem->unk2) {
        e = &mem->entries[mem->unk0];
        e->unk6 = rand_fBounded(0.0f, 359.0f);
        e->unk0 = rand_iBounded(0xFA, 0x15E);
        t = ml_map_f(mem->unk8 - mem->unkA, 0.0f, 500.0f, 30.0f, 350.0f);
        e->unk2 = rand_fBounded(0.8f, 1.2f) * t;
        e->unk8 = mem->unkA;
        e->unk4 = rand_percentChance(0.5f);
        e->unk10 = rand_fBounded(0.8f, 1.4f);
        e->unkC = rand_fBounded(0.0f, 360.0f);
        e->unkA = rand_iBounded(-200, 200);
        mem->unk0++;
    }
}

void chappearfx_entrypoint_1(Actor *arg0, s32 arg1, s32 arg2, s32 arg3)
{
    _chbaddiesetup_entrypoint_4(_chappearfx_entrypoint_3, (s32)arg0->unk0, arg1, arg2, arg3);
}

void chappearfx_entrypoint_2(Actor *arg0, s32 arg1, s32 arg2, f32 arg3)
{
    chappearfx_entrypoint_3(arg0->unk0, arg1, arg2, *(s32 *)&arg3);
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/appearfx/chappearfx_entrypoint_3.s")
