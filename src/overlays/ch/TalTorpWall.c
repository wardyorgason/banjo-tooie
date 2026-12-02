#include "common.h"
#include "ch/exploder.h"
#include "su/baddieaudioquick.h"
#include "core2/1EB3750.h"

extern s32 D_80800080_chTalTorpWall;

void func_80800000_chTalTorpWall(s32 arg0) 
{
}
s32 func_80800008_chTalTorpWall(Actor *arg0, s32 arg1, s32 arg2)
{
    if (arg1 == 0x40) {
        _chexploder_entrypoint_3(arg0, arg0->position, 0xE);
        _subaddieaudioquick_entrypoint_2(arg0, arg0->position, &D_80800080_chTalTorpWall);
        flag_setValueTrue(0x3AA);
        return 1;
    }
    return 0;
}

extern ActorData D_80800098_chTalTorpWall;
ActorData* chTalTorpWall_entrypoint_0()
{
    return &D_80800098_chTalTorpWall;
}
