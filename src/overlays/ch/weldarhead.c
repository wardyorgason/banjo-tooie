#include "common.h"
#include "su/subgame.h"
#include "core2/1EDB4D0.h"
#include "core2/1EE1510.h"
#include "core2/1ED8C80.h"
#include "su/baddiedialog.h"
#include "su/deflect.h"

extern ActorData D_808004F0_chweldarhead;
extern s16 D_8080053E_chweldarhead;
extern s32 D_80800538_chweldarhead;

s32 rand_iBounded(s32, s32);

ActorData* chweldarhead_entrypoint_0()
{
    return &D_808004F0_chweldarhead;
}
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/weldarhead/func_8080000C_chweldarhead.s")

void func_80800170_chweldarhead(Actor* arg0)
{
    if ((u32)(*(u16*)((u8*)arg0 + 0x72)) >> 10 == 1)
    {
        D_8080053E_chweldarhead = rand_iBounded(0, 4) + 0x1361;
        _subaddiedialog_entrypoint_7(arg0, (s32)arg0->position, &D_80800538_chweldarhead);
    }
    _sudeflect_entrypoint_0(arg0->position, 20.0f, 120.0f, 0xA);
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/weldarhead/func_808001E4_chweldarhead.s")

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
        break;
    case 0x1384:
        _susubgame_entrypoint_4(arg0, mem + 0x18);
        break;
    }
    func_80102424(arg0, 1);
}
#endif
