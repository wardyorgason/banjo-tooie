#include "common.h"
#include "core2/1EB5980.h"
#include "core2/1EC8070.h"
#include "core2/1E8DFA0.h"
#include "core2/1EE27C0.h"
#include "su/coaster.h"

extern ActorData D_80800298_chfactorygoblin;
extern s32 D_808002E0_chfactorygoblin;

void func_8080007C_chfactorygoblin(Actor*);
s32 func_800BABB8(s32, f32[3], f32[3], f32, s32[]);

ActorData* chfactorygoblin_entrypoint_0()
{
    return &D_80800298_chfactorygoblin;
}

void func_8080000C_chfactorygoblin(Actor* arg0)
{
    _sucoaster_entrypoint_0(arg0, 0);
    func_8010A3E8(arg0, 0.75f);
}

void func_8080003C_chfactorygoblin(Actor* arg0, s32 arg1, s32 arg2)
{
    if (arg1 == 0xB6) {
        func_8080007C_chfactorygoblin(arg0);
    }
    _sucoaster_entrypoint_21(arg0, arg1, arg2);
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/factory/goblin/func_8080007C_chfactorygoblin.s")
