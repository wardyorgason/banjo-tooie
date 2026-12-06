#include "common.h"

extern ActorData D_808003E0_chchompaslunch;
ActorData* chchompaslunch_entrypoint_0()
{
    return &D_808003E0_chchompaslunch;
}
extern s32 _glcutDll_entrypoint_20();
void actor_mark_delete(Actor*);
s32 rand_iBounded(s32, s32);

void func_8080000C_chchompaslunch(Actor* arg0)
{
    if (_glcutDll_entrypoint_20() == 0)
    {
        actor_mark_delete(arg0);
    }
    arg0->unk58 = 8.0f;
    arg0->unk6C_0 = rand_iBounded(0, 3);
}

extern void func_80800250_chchompaslunch(Actor*);
extern void func_8080037C_chchompaslunch(Actor*);
extern s32 func_80101DDC(Actor*);
extern s32 func_80105230(Actor*, s32);
extern s32 timer_reachedZero(f32*);
extern void func_80102424(Actor*, s32);

void func_80800070_chchompaslunch(Actor* arg0)
{
    switch (arg0->unk70_10) {
    case 1:
        func_80800250_chchompaslunch(arg0);
        if (timer_reachedZero(&arg0->unk58)) {
            func_80102424(arg0, 2);
        }
        break;
    case 2:
        func_8080037C_chchompaslunch(arg0);
        if (func_80101DDC(arg0)) {
            func_80102424(arg0, 3);
        }
        break;
    case 3:
        func_80105230(arg0, 0);
        break;
    }
}

void func_8080017C_chchompaslunch(Actor*);

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/ompaslun/func_80800118_chchompaslunch.s")
#else
// NONMATCHING: result in $v1 with a tail move v0,v1 (original uses $v0 directly), sw a2 hoisted above the first beq, and the original's unreachable trailing move v0,zero/li v0,1 absent; same blocks, calls and order
s32 func_80800118_chchompaslunch(Actor* arg0, s32 arg1, s32 arg2)
{
    s32 ret;

    ret = 0;
    switch (arg1)
    {
    case 0x1F:
        func_8080017C_chchompaslunch(arg0);
        ret = 1;
        break;
    case 0xBC:
        actor_mark_delete(arg0);
        ret = 1;
        break;
    }
    return ret;
}
#endif

typedef struct {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
    u8 pad8[4];
} ChChompasLunchEntry;

extern ChChompasLunchEntry D_80800428_chchompaslunch[];
extern void func_801015D0(Actor*);

void func_8080017C_chchompaslunch(Actor* arg0)
{
    func_801015D0(arg0);
    func_800DF744(4, D_80800428_chchompaslunch[arg0->unk6C_0].unk0);
    func_800DF744(5, D_80800428_chchompaslunch[arg0->unk6C_0].unk2);
    func_800DF744(6, D_80800428_chchompaslunch[arg0->unk6C_0].unk4);
    func_800DF744(7, 0);
    func_800DF744(8, D_80800428_chchompaslunch[arg0->unk6C_0].unk6);
}

extern s32 D_8080044C_chchompaslunch;
extern s32 D_80800458_chchompaslunch;
extern f32 D_80800468_chchompaslunch[];
extern f32 D_80800478_chchompaslunch[];
extern s16 D_80800488_chchompaslunch[];
extern s16 D_80800490_chchompaslunch[];
extern s16 D_80800498_chchompaslunch;
extern u8 func_800C4350(u8, f32*, s16*);
void func_800C301C(u8, s32);
void func_800C3058(u8, s32);
void func_800C31DC(u8, f32);
void func_800C3BDC(u8);
s32 func_80101E14(Actor*, f32);
f32 rand_fBounded(f32, f32);
void _subaddieaudioquick_entrypoint_4(Actor*, f32*, u32*, u32*);

void func_80800250_chchompaslunch(Actor* arg0) {
    s32 i;

    if (!arg0->unk5F) {
        arg0->unk5F = func_800C4350(0, arg0->position, &D_80800498_chchompaslunch);
    }
    for (i = 0; i < 4; i++) {
        if (func_80101E14(arg0, D_80800468_chchompaslunch[i])) {
            func_800C301C(arg0->unk5F, D_80800488_chchompaslunch[i]);
            func_800C31DC(arg0->unk5F, D_80800478_chchompaslunch[i] + rand_fBounded(-0.02f, 0.02f));
            func_800C3058(arg0->unk5F, D_80800490_chchompaslunch[i]);
            func_800C3BDC(arg0->unk5F);
            break;
        }
    }
    if (!arg0->unk6C_0) {
        _subaddieaudioquick_entrypoint_4(arg0, arg0->position, (u32*)&D_8080044C_chchompaslunch, (u32*)&D_80800458_chchompaslunch);
    }
}

extern u32 D_808004A4_chchompaslunch;
s32 _subaddieaudioquick_entrypoint_3(Actor*, f32*, u32*, f32);

void func_8080037C_chchompaslunch(Actor* arg0)
{
    _subaddieaudioquick_entrypoint_3(arg0, arg0->position, &D_808004A4_chchompaslunch, 0.0f);
}
