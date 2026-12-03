#include "common.h"

typedef struct {
    f32 unk0;
    f32 unk4;
    f32 unk8;
} ScorePointsVecF;

extern void _chbaddiesetup_entrypoint_6(s32*, s32, s32, s32, s32, s32, s32);
extern void _chscorepoints_entrypoint_1(void);

extern void string_setNull(char*);
extern void string_IToA(char*, s32);
extern s32 string_length(char*);
extern u32* func_80100074(Actor*, u32, u32);
extern void* actor_getAdditionalMem(Actor*, u32);
extern void rare_memcpy(void*, void*, int);
extern void func_800FC660(s32);

extern ActorData D_808003C0_chscorepoints;
ActorData* chscorepoints_entrypoint_0()
{
    return &D_808003C0_chscorepoints;
}

typedef struct {
    u8 pad0[4];
    f32 position[3];
    u8 pad10[0x18];
    s32 unk28;
    s32 unk2C;
    f32 unk30;
    u8 pad34[0x1C];
    s32 unk50;
    s32 unk54;
    f32 unk58;
    u8 pad5C[0x16];
    u16 unk72;
} ScorePointsActor;

void func_8080000C_chscorepoints(ScorePointsActor* a)
{
    char sp28[0x20];
    s32 len;

    string_setNull(sp28);
    string_IToA(sp28, a->unk28);
    len = string_length(sp28);
    func_80100074((Actor*)a, 0, len + 1);
    rare_memcpy(actor_getAdditionalMem((Actor*)a, 0), sp28, len + 1);
    a->unk58 = 0.8f;
    if (a->unk2C & 1)
    {
        if (a->unk28 < 0)
        {
            func_800FC660(0xF);
        }
        else
        {
            func_800FC660(0xE);
        }
    }
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/scorepoints/func_808000BC_chscorepoints.s")
#else
// NONMATCHING: mul.s/add.s use $f16/$f10/$f18 the other way round (register choice only)
extern s32 timer_reachedZero(f32*);
extern f32 func_800F12D4(f32, f32, f32, f32, f32);
extern f32 func_80013970(f32);
extern void _subaddiefade_entrypoint_3(Actor*);
extern void func_80101FDC(Actor*, u32);
extern f32 time_getDelta(void);

void func_808000BC_chscorepoints(ScorePointsActor* arg0)
{
    s32 temp_v0;
    u32 state;

    state = (u32)arg0->unk72 >> 10;
    switch (state)
    {
    case 1:
        temp_v0 = timer_reachedZero(&arg0->unk58);
        arg0->unk30 = func_80013970(func_800F12D4(arg0->unk58, 0.0f, 0.8f, 0.0f, 720.0f)) * 50.0f;
        if (temp_v0 != 0)
        {
            _subaddiefade_entrypoint_3((Actor*)arg0);
            func_80101FDC((Actor*)arg0, 2);
        }
        break;
    case 2:
        arg0->unk30 = 0.0f;
        arg0->position[1] = time_getDelta() * 120.0f + arg0->position[1];
        break;
    }
}
#endif

extern s32 func_800A89F8(void);
extern void graphics_resetTextParams(void);
extern void graphics_setTextAlpha(s32);
extern void graphics_setTextFont(s32);
extern void graphics_setTextPattern(s32);
extern s32 _subaddiefade_entrypoint_0(Actor*);
extern void func_800B7F14(GraphicsBuffers*);
extern void func_800B811C(GraphicsBuffers*);
extern s32 func_800A940C(s32);
extern s32 func_800C4C34(s32, f32*, f32*, s32*);
extern void func_800B8E28(GraphicsBuffers*, s32, s32, void*);
extern void ml_vec3f_copy(f32*, f32*);

void func_8080019C_chscorepoints(ScorePointsActor* arg0, GraphicsBuffers* arg1)
{
    s32 sp4C;
    s32 sp48;
    f32 sp40[2];
    f32 sp34[3];
    s32 sp2C[2];
    s32 temp_v0;

    sp4C = arg0->unk54;
    sp48 = func_800A89F8();
    graphics_resetTextParams();
    graphics_setTextAlpha(_subaddiefade_entrypoint_0((Actor*)arg0));
    graphics_setTextFont(1);
    graphics_setTextPattern(arg0->unk50);
    func_800B7F14(arg1);
    if (sp4C == -1 || func_800A940C(sp4C) == sp48)
    {
        ml_vec3f_copy(sp34, arg0->position);
        sp34[1] = sp34[1] + arg0->unk30;
        temp_v0 = func_800C4C34(sp48, sp34, sp40, sp2C);
        if (sp2C[0] != 0 && temp_v0 != 0)
        {
            func_800B8E28(arg1, (s32)sp40[0], (s32)sp40[1], actor_getAdditionalMem((Actor*)arg0, 0));
        }
    }
    func_800B811C(arg1);
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/scorepoints/chscorepoints_entrypoint_1.s")
#else
// NONMATCHING: after the func_80108474 call, the two stores sw a0,84(v0) / sw t9,40(v0) are emitted in the other order
extern s32 func_800D3DA4(s32);
extern Actor* func_80108474(u32, f32*, s32);
extern void ml_vec3f_assign_value(f32[3], f32, f32, f32);

void chscorepoints_entrypoint_1(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5)
{
    f32 sp1C[3];
    ScorePointsActor* temp_v0;

    ml_vec3f_assign_value(sp1C, arg2, arg3, arg4);
    temp_v0 = (ScorePointsActor*)func_80108474(0x14E, sp1C, 0);
    temp_v0->unk54 = arg1;
    temp_v0->unk28 = arg0;
    temp_v0->unk2C = arg5;
    temp_v0->unk50 = func_800D3DA4(arg1) + 0xC29;
}
#endif

void chscorepoints_entrypoint_2(s32 arg0, s32 arg1, ScorePointsVecF* arg2, s32 arg3)
{
    _chbaddiesetup_entrypoint_6((s32*)_chscorepoints_entrypoint_1, arg0, arg1, arg2->unk0, arg2->unk4, arg2->unk8, arg3);
}
