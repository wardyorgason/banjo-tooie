#include "ch/egg/proximity.h"

extern ActorData D_80800CE0_cheggproximity;
ActorData* cheggproximity_entrypoint_0()
{
    return &D_80800CE0_cheggproximity;
}
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/egg/proximity/cheggproximity_entrypoint_1.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/egg/proximity/func_808000A8_cheggproximity.s")

void _subaddiedraw25d_entrypoint_1();

void func_80800164_cheggproximity(Actor* arg0)
{
    s32 v;

    v = *(u16*)((u8*)arg0 + 0x78) & 3;
    if (arg0->alpha != 0xFF) {
        arg0->unk79_0 = 1;
    }
    _subaddiedraw25d_entrypoint_1(arg0);
    arg0->unk79_0 = v;
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/egg/proximity/func_808001CC_cheggproximity.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/egg/proximity/cheggproximity_entrypoint_2.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/egg/proximity/func_80800330_cheggproximity.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/egg/proximity/func_8080048C_cheggproximity.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/egg/proximity/func_80800510_cheggproximity.s")

void* actor_getAdditionalMem();
s32 timer_reachedZero();
void func_80800874_cheggproximity();
void func_80800AFC_cheggproximity();
void func_80800718_cheggproximity();
s32 func_80800BF4_cheggproximity();

void func_80800588_cheggproximity(Actor* arg0, u8* arg1)
{
    u8* mem;

    mem = actor_getAdditionalMem(arg0, 1);
    if (*(s32*)(mem + 0xA4) != 0) {
        return;
    }
    func_80800874_cheggproximity(arg0);
    if (func_80800BF4_cheggproximity(arg0) != 0) {
        return;
    }
    if (timer_reachedZero((f32*)(arg1 + 0x30)) != 0) {
        func_80800718_cheggproximity(arg0, 4);
    }
}

void func_808005EC_cheggproximity(Actor* arg0, u8* arg1)
{
    u8* mem;

    mem = actor_getAdditionalMem(arg0, 1);
    if (*(s32*)(mem + 0xA4) != 0) {
        return;
    }
    func_80800874_cheggproximity(arg0);
    if (func_80800BF4_cheggproximity(arg0) != 0) {
        return;
    }
    if (timer_reachedZero((f32*)(arg1 + 0x30)) != 0) {
        func_80800718_cheggproximity(arg0, 5);
    }
}

void func_80800650_cheggproximity(Actor* arg0, s32 arg1)
{
    func_80800874_cheggproximity(arg0);
    func_80800AFC_cheggproximity(arg0);
    if (arg0->alpha < 0x79) {
        func_80800718_cheggproximity(arg0, 6);
    } else {
        arg0->alpha -= 8;
    }
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/egg/proximity/func_808006A4_cheggproximity.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/egg/proximity/func_80800718_cheggproximity.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/egg/proximity/func_80800874_cheggproximity.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/egg/proximity/func_80800AFC_cheggproximity.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/egg/proximity/func_80800BF4_cheggproximity.s")
