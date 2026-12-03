#include "common.h"

extern ActorData D_808003A0_chlightfader;
ActorData* chlightfader_entrypoint_0()
{
    return &D_808003A0_chlightfader;
}
void func_8080000C_chlightfader(s32 arg0) 
{
}
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/light/fader/func_80800014_chlightfader.s")

s32 func_800C954C(void);
void func_800C8B84(s32);
void _chbaddiesetup_entrypoint_3(void *, s32, f32, s32);
extern void _chlightfader_entrypoint_2(s32, f32, s32);

s32 chlightfader_entrypoint_1(s32 arg0, f32 arg1, s32 arg2) {
    if (!func_800C954C()) {
        _chbaddiesetup_entrypoint_3(_chlightfader_entrypoint_2, arg0, arg1, arg2);
    } else {
        func_800C8B84(arg0);
    }
    return 0;
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/light/fader/chlightfader_entrypoint_2.s")
