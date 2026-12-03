#include "common.h"
#include "core2/1EDB4D0.h"
#include "core2/1EDC7B0.h"

extern ActorData D_80800288_chfantasysafeswitch;

void func_80800000_chfantasysafeswitch(Actor* arg0)
{
    *(u8*)((u8*)arg0 + 0x65) &= 0xFFEF;
    func_80103110(arg0, 0);
}

void func_8080002C_chfantasysafeswitch(Actor* arg0)
{
    if (((u32)*(u16*)((u8*)arg0 + 0x72) >> 10) == 2) {
        if (func_80101DDC(arg0) != 0) {
            func_80102424(arg0, 3);
        }
    }
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/fantasy/safeswitch/func_80800070_chfantasysafeswitch.s")

ActorData* chfantasysafeswitch_entrypoint_0()
{
    return &D_80800288_chfantasysafeswitch;
}
