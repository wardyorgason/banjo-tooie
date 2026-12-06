#include "ch/factory/flypad.h"

extern ActorData D_80800250_chfactoryflypad;
ActorData* chfactoryflypad_entrypoint_0()
{
    return &D_80800250_chfactoryflypad;
}
extern ActorData D_80800298_chfactoryflypad;
ActorData* chfactoryflypad_entrypoint_1()
{
    return &D_80800298_chfactoryflypad;
}
void func_80800018_chfactoryflypad(s32 arg0)
{
    _chswitch_entrypoint_7(arg0,FLAG_16B_UNK);
    _chswitch_entrypoint_9(arg0);
}

extern void _glcutDll_entrypoint_6(u32, u32);
extern s32 _chswitch_entrypoint_10(Actor*);

s32 func_80800044_chfactoryflypad(Actor* arg0, s32 arg1)
{
    if (arg1 == 7) {
        _glcutDll_entrypoint_6(0x100, 0x42);
        return 1;
    }
    return _chswitch_entrypoint_10(arg0);
}

void func_80800080_chfactoryflypad(s32 arg0) 
{
}
extern s32 _glcutDll_entrypoint_19(u32);
extern void func_80108B04(Actor*, u32);
extern void actor_mark_delete(Actor*);
extern s32 flag_getValue(GameFlag);

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/factory/flypad/func_80800088_chfactoryflypad.s")
#else
// NONMATCHING: one reload of $a0 (lw a0,32(sp)) is scheduled one instruction later
void func_80800088_chfactoryflypad(Actor* arg0)
{
    s32 sp1C = 0;

    if (arg0->unk74_7 == 0x32) {
        if (_glcutDll_entrypoint_19(0x42) != 0) {
            func_80108B04(arg0, 0);
            sp1C = 1;
        }
    }
    if (_glcutDll_entrypoint_19(0x42) == 0) {
        if (flag_getValue(FLAG_16B_UNK) != 0) {
            sp1C = 1;
            func_80108B04(arg0, 0);
        }
    }
    if (sp1C == 0) {
        if (_glcutDll_entrypoint_19(0x42) == 0) {
            actor_mark_delete(arg0);
        }
    }
}
#endif

extern Actor* func_801084B0(s32, Actor**);
extern void _chappearfx_entrypoint_1(Actor*, u32, u32, f32);
extern Actor* _subaddiefind_entrypoint_1(Actor*, u32, s32, s32);
extern void _capod_entrypoint_13(Unk80132ED0*, Unk80132ED0*, u32, u32);
void func_80800088_chfactoryflypad(Actor* arg0);

s32 func_80800130_chfactoryflypad(Actor* arg0, s32 arg1, s32 arg2)
{
    Actor* sp1C;

    switch (arg1) {
    case 0x3D:
        sp1C = func_801084B0(0x234, &arg0);
        if (_glcutDll_entrypoint_19(0x42) != 0) {
            _chappearfx_entrypoint_1(sp1C, 0x22, 2, 1.0f);
        }
        actor_mark_delete(arg0);
        break;
    case 0x49:
        if (arg0->unk74_7 == 0x32) {
            if (_glcutDll_entrypoint_19(0x42) != 0) {
                _capod_entrypoint_13(arg0->unk0, _subaddiefind_entrypoint_1(arg0, 0x42F, -1, 0)->unk0, 5, 0x900);
                break;
            }
        }
        return 0;
    case 0x0C:
        func_80108B04(arg0, 0);
        return 3;
    case 0x95:
        func_80800088_chfactoryflypad(arg0);
        break;
    default:
        return 0;
    }
    return 1;
}
