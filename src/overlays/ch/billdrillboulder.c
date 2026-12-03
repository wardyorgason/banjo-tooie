#include "common.h"

extern ActorData D_80800540_chbilldrillboulder;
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
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/billdrillboulder/func_80800024_chbilldrillboulder.s")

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

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/billdrillboulder/func_808002C4_chbilldrillboulder.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/billdrillboulder/func_808003F0_chbilldrillboulder.s")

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
