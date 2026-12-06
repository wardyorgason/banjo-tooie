#include "common.h"
#include "su/subgame.h"
#include "core2/1EDB4D0.h"
#include "core2/1EE1510.h"
#include "core2/1ED8C80.h"
#include "su/baddiedialog.h"
#include "su/deflect.h"
#include "core2/1EB3750.h"
#include "core2/1ECE0B0.h"
#include "core2/1EE5DF0.h"

extern ActorData D_808004F0_chweldarhead;
extern s16 D_8080053E_chweldarhead;
extern s32 D_80800538_chweldarhead;
extern s32 D_808004E0_chweldarhead;

s32 rand_iBounded(s32, s32);
s32 _subaddiemarker_entrypoint_1(Actor*, s32, s32, f32*, s32);

ActorData* chweldarhead_entrypoint_0()
{
    return &D_808004F0_chweldarhead;
}
void func_8080000C_chweldarhead(Actor* arg0)
{
    u8* mem;
    f32 sp4C[6];
    f32 sp34[6];
    s32 idx;

    mem = actor_getAdditionalMem(arg0, 0);
    _susubgame_entrypoint_0(arg0, mem + 0x18, 0);
    _susubgame_entrypoint_12((s32)(mem + 0x18), &D_808004E0_chweldarhead);
    if (!flag_getValue(0x18C))
    {
        actor_mark_delete(arg0);
        return;
    }
    _subaddiemarker_entrypoint_1(arg0, 0x320, 0x32, (f32*)mem, 1);
    if (func_800DA9E4(0x9C9, 0))
    {
        idx = character_getActiveIndex();
        _subaddiemarker_entrypoint_1(arg0, 0x320, 0x33, sp4C, 1);
        _subaddiemarker_entrypoint_1(arg0, 0x320, 0x34, sp34, 1);
        func_800F8294(idx, sp4C);
        func_800F497C(idx);
        func_800F49D4(idx, func_8010D5DC, (s32)arg0->unk0);
        func_800F4A58(idx, (s32)sp34, 250.0f);
        _susubgame_entrypoint_6(arg0, mem + 0x18, 0x44, 0x2030, 0);
        func_80102424(arg0, 2);
    }
    else
    {
        *(u8*)((u8*)arg0 + 0x65) &= ~0x10;
        func_80108B04(arg0, 0);
    }
}

void func_80800170_chweldarhead(Actor* arg0)
{
    if ((u32)(*(u16*)((u8*)arg0 + 0x72)) >> 10 == 1)
    {
        D_8080053E_chweldarhead = rand_iBounded(0, 4) + 0x1361;
        _subaddiedialog_entrypoint_7(arg0, (s32)arg0->position, &D_80800538_chweldarhead);
    }
    _sudeflect_entrypoint_0(arg0->position, 20.0f, 120.0f, 0xA);
}

void func_8080038C_chweldarhead(Actor*, s32, s32);
void _gcdialogcamera_entrypoint_3(f32*, f32);
void _chappearfx_entrypoint_1(Actor*, u32, u32, f32);

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/weldarhead/func_808001E4_chweldarhead.s")
#else
// NONMATCHING: only the jump table label (.rodata vs jtbl_80800430); instructions identical
s32 func_808001E4_chweldarhead(Actor* arg0, s32 arg1, s32 arg2)
{
    u8* mem;
    Actor* spawn;

    mem = actor_getAdditionalMem(arg0, 0);
    switch (arg1)
    {
    default:
        return 0;
    case 0x2E:
        func_8080038C_chweldarhead(arg0, ((s16*)&arg2)[0], ((s16*)&arg2)[1]);
        return 1;
    case 0x57:
        return _susubgame_entrypoint_3(arg0, (s32)(mem + 0x18), arg2 & 0xFFFF, ((u32)arg2 & 0xFFFF0000) >> 16);
    case 0x52:
        _gcdialogcamera_entrypoint_3((f32*)&D_808004E0_chweldarhead, arg0->scale);
        return 1;
    case 0x32:
        _subaddiedialog_entrypoint_11(arg0->unk0, 0x1360, 0xE, arg0->position, 0xB5);
        return 1;
    case 0xB:
        if (arg2 == 0x48) {
            _subaddiedialog_entrypoint_11(arg0->unk0, 0x1384, 0xE, arg0->position, 0xB5);
            return 4;
        }
        return 3;
    case 0x3D:
        spawn = func_80108528(0x210, (f32*)mem, (s32)*(f32*)(mem + 0x10), &arg0);
        func_80102FDC(spawn, *(f32*)(mem + 0x14));
        if (arg0->unk64_20) {
            _chappearfx_entrypoint_1(spawn, 0x22, 1, 1.0f);
        }
        return 1;
    }
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/weldarhead/func_8080038C_chweldarhead.s")
#else
// NONMATCHING: temporaries use t6/t7 instead of t7/t8 for the unk65 |= 0x10 byte op
void func_8080038C_chweldarhead(Actor* arg0, s32 arg1, s32 arg2)
{
    u8* mem;

    mem = actor_getAdditionalMem(arg0, 0);
    switch (arg1)
    {
    case 0x1360:
        _susubgame_entrypoint_6(arg0, mem + 0x18, 0x48, 0x30, 0);
        func_80108B04(arg0, 0);
        *(u8*)((u8*)arg0 + 0x65) |= 0x10;
        return;
    case 0x1384:
        _susubgame_entrypoint_4(arg0, mem + 0x18);
        break;
    }
    func_80102424(arg0, 1);
}
#endif
