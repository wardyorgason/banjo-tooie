#include "common.h"
#include "core2/1EA9160.h"
#include "core2/1EB3750.h"
#include "core2/1ED8C80.h"
#include "gc/cubesearch.h"
#include "props.h"
#include "core2/1E93440.h"
#include "core2/1EC8070.h"
#include "core2/1ECE0B0.h"
#include "core2/1EDCA30.h"
#include "su/baddieaudioquick.h"
#include "su/baddiefind.h"

extern ActorData D_80800540_chbilldrillboulder;

void func_808002C4_chbilldrillboulder(Actor*);
s32 func_808004D4_chbilldrillboulder(Actor*);
s32 _gspropctrl_entrypoint_12(Prop*);

ActorData* chbilldrillboulder_entrypoint_0()
{
    return &D_80800540_chbilldrillboulder;
}
extern ActorData D_80800588_chbilldrillboulder;
ActorData* chbilldrillboulder_entrypoint_1()
{
    return &D_80800588_chbilldrillboulder;
}
extern ActorData D_808005D0_chbilldrillboulder;
ActorData* chbilldrillboulder_entrypoint_2()
{
    return &D_808005D0_chbilldrillboulder;
}
extern s32 D_80800684_chbilldrillboulder[];
extern s32 D_80800618_chbilldrillboulder[];
extern s32 D_808006F0_chbilldrillboulder[];
extern void _chbaddiesetup_entrypoint_9(void);
extern void _capod_entrypoint_21(s32, s32, s32, s32);

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/billdrillboulder/func_80800024_chbilldrillboulder.s")
#else
// NONMATCHING: stack slots, 0x322 compare as xori vs li/bne, schedule of move a2,a1, jtbl label
void func_80800024_chbilldrillboulder(Actor* arg0)
{
    s32 temp;
    f32 sp48[3];
    s32 type;
    f32 sp38[3];
    f32* pos;

    temp = func_808004D4_chbilldrillboulder(arg0);
    pos = arg0->position;
    func_800BABB8(0, pos, pos, *(f32*)((u8*)arg0 + 0x38),
                  (arg0->unk6C_9 == 0x322) ? D_80800684_chbilldrillboulder : D_80800618_chbilldrillboulder);
    _subaddieaudioquick_entrypoint_2(arg0, pos, D_808006F0_chbilldrillboulder);
    if (temp != 0) {
        flag_setValueTrue(temp);
        if (temp == 0x514) {
            if (arg0->unk64_20) {
                ml_vec3f_copy(sp48, pos);
                ml_translateAngleDist(sp48, *(f32*)((u8*)arg0 + 0x48) - 70.0f, 450.0f);
                func_800F77E8(character_getActiveIndex(), sp48);
            }
            func_800F7F98(character_getActiveIndex(), 1);
            _capod_entrypoint_21(*(s32*)_subaddiefind_entrypoint_2(0x117, 0), 0, 0x1D, 0);
            flag_setValueTrue(0x5B);
        }
    }
    if (arg0->unk6C_9 == 0x3CF) {
        type = -1;
        switch (arg0->unk74_7 - 0x33) {
        case 0:
            collectable_spawnItem(arg0->unk6C_0, 4, pos, 0, NULL);
            break;
        case 1:
            type = 2;
            break;
        case 2:
            type = 0x15;
            break;
        case 3:
            type = 0x16;
            break;
        case 4:
            type = 0x17;
            break;
        case 5:
            collectable_spawnItem(arg0->unk6C_0, 2, pos, 0, NULL);
            break;
        }
        if (type != -1) {
            ml_vec3f_copy(sp38, pos);
            sp38[1] += 0.5f * func_80103EF4(arg0);
            _chbaddiesetup_entrypoint_4((void*)_chbaddiesetup_entrypoint_9, type, *(s32*)&sp38[0], *(s32*)&sp38[1], *(s32*)&sp38[2]);
        }
    }
}
#endif

extern s32 _subaddieDll_entrypoint_6(Actor*, s32);
extern s32 actor_disableCollision(Actor*);
extern void _chexploder_entrypoint_3(void*, void*, u32);

void func_8080026C_chbilldrillboulder(Actor* arg0)
{
    if (arg0->unk70_10 == 2) {
        if (_subaddieDll_entrypoint_6(arg0, 0xB) != 0) {
            actor_disableCollision(arg0);
            _chexploder_entrypoint_3(arg0, (u8*)arg0 + 4, 2);
        }
    }
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/billdrillboulder/func_808002C4_chbilldrillboulder.s")
#else
// NONMATCHING: register allocation only (t0/t1/t2/t3/t4/t5 numbering in both cases)
void func_808002C4_chbilldrillboulder(Actor* arg0)
{
    s32 temp;
    s32 prop;
    s32 type;

    temp = func_808004D4_chbilldrillboulder(arg0);
    if (temp != 0)
    {
        if (flag_getValue(temp) != 0)
        {
            actor_mark_delete(arg0);
            return;
        }
    }
    if (arg0->unk6C_9 != 0x3CF)
    {
        return;
    }
    type = (((u32)*(u16*)((u8*)arg0 + 0x76)) >> 7) - 0x32;
    switch (type)
    {
    case 1:
        prop = _gspropctrl_entrypoint_12(_gccubesearch_entrypoint_0(PROP_201_CHEATOPAGE_SPAWN, arg0));
        *(u16*)((u8*)arg0 + 0x6E) = (prop & 0x1FF) | (*(u16*)((u8*)arg0 + 0x6E) & 0xFE00);
        if (collectable_isSpawned(arg0->unk6C_0, TYPE_4_CHEATO) != 0)
        {
            actor_mark_delete(arg0);
        }
        break;
    case 6:
        prop = _gspropctrl_entrypoint_12(_gccubesearch_entrypoint_0(PROP_1F7_HONEYCOMB_SPAWN, arg0));
        *(u16*)((u8*)arg0 + 0x6E) = (prop & 0x1FF) | (*(u16*)((u8*)arg0 + 0x6E) & 0xFE00);
        if (collectable_isSpawned(arg0->unk6C_0, TYPE_2_EMPTY_HONEYCOMB) != 0)
        {
            actor_mark_delete(arg0);
        }
        break;
    }
}
#endif

extern void func_80800024_chbilldrillboulder(Actor*);
extern s32 _subaddieDll_entrypoint_5(Actor*, s32);
extern void func_80103110(Actor*, u32);
extern void func_80101FDC(Actor*, u32);
extern void actor_mark_delete(Actor*);

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/billdrillboulder/func_808003F0_chbilldrillboulder.s")
#else
// NONMATCHING: lw a1,40(sp) and move a0,s0 swapped around the state branch (scheduling only)
s32 func_808003F0_chbilldrillboulder(Actor* arg0, s32 arg1, s32 arg2)
{
    switch (arg1) {
    case 0x3F:
        if (arg0->unk70_10 != 2 && _subaddieDll_entrypoint_5(arg0, *(s32*)&arg2) != 0) {
            arg0->unk64_20 = 1;
            func_80103110(arg0, 1);
            func_80101FDC(arg0, 2);
        }
        break;
    case 0x40:
        actor_disableCollision(arg0);
        _chexploder_entrypoint_3(arg0, (u8*)arg0 + 4, 2);
        break;
    case 0x90:
        func_80800024_chbilldrillboulder(arg0);
        actor_mark_delete(arg0);
        break;
    default:
        return 0;
    }
    return 1;
}
#endif

s32 func_808004D4_chbilldrillboulder(Actor* arg0)
{
    s32 v1;

    if (arg0->unk6C_9 == 0x3CF) {
        return 0;
    }
    v1 = arg0->unk74_7 - 0x33;
    if (v1 < 0 || v1 >= 0x1E) {
        return 0;
    }
    return v1 + 0x514;
}
