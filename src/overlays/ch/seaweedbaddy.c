#include "common.h"

extern ActorData D_80800EB4_chseaweedbaddy;
ActorData* chseaweedbaddy_entrypoint_0()
{
    return &D_80800EB4_chseaweedbaddy;
}
extern ActorData D_80800EFC_chseaweedbaddy;
ActorData* chseaweedbaddy_entrypoint_1()
{
    return &D_80800EFC_chseaweedbaddy;
}
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/seaweedbaddy/func_80800018_chseaweedbaddy.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/seaweedbaddy/func_8080043C_chseaweedbaddy.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/seaweedbaddy/func_80800498_chseaweedbaddy.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/seaweedbaddy/func_80800554_chseaweedbaddy.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/seaweedbaddy/func_8080065C_chseaweedbaddy.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/seaweedbaddy/func_808006A8_chseaweedbaddy.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/seaweedbaddy/func_80800710_chseaweedbaddy.s")

typedef struct {
    u8 pad0[0x72];
    u16 unk72;
    u8 pad74[4];
    u32 pad78 : 29;
    u32 unk78_2 : 1;
    u32 pad78_0 : 2;
} SeaweedActor;

extern void func_80800710_chseaweedbaddy(Actor*, s32);
void func_808007E4_chseaweedbaddy(Actor* arg0, s32 arg1)
{
    SeaweedActor* a = (SeaweedActor*)arg0;

    if (!a->unk78_2 && ((u32)a->unk72 >> 10) != 4) {
        func_80800710_chseaweedbaddy(arg0, 4);
    }
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/seaweedbaddy/func_8080082C_chseaweedbaddy.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/seaweedbaddy/func_80800910_chseaweedbaddy.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/seaweedbaddy/func_808009BC_chseaweedbaddy.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/seaweedbaddy/func_80800BCC_chseaweedbaddy.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/seaweedbaddy/func_80800CE0_chseaweedbaddy.s")
