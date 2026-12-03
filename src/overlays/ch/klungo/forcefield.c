#include "common.h"

extern ActorData D_80800400_chklungoforcefield;
ActorData* chklungoforcefield_entrypoint_0()
{
    return &D_80800400_chklungoforcefield;
}
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/klungo/forcefield/func_8080000C_chklungoforcefield.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/klungo/forcefield/func_808000F0_chklungoforcefield.s")

extern void func_800C8B84(s32);
extern void func_800E8C08(u8);

void func_808001D4_chklungoforcefield(Actor* arg0)
{
    Actor* p;
    s32 temp;
    u8 b;

    p = arg0;
    temp = p->actorData[0];
    if (temp != 0) {
        func_800C8B84(temp);
        p->actorData[0] = 0;
    }
    b = ((u8*)p)[0x24];
    if (b != 0) {
        func_800E8C08(b);
        ((u8*)p)[0x24] = 0;
    }
}

extern s32 _chlightfader_entrypoint_1(s32, f32, s32);
extern void _subaddiefade_entrypoint_3(Actor*);

s32 func_80800228_chklungoforcefield(Actor* arg0, s32 arg1, s32 arg2)
{
    s32 temp;

    if (arg1 == 0x2C) {
        temp = arg0->actorData[0];
        if (temp != 0) {
            arg0->actorData[0] = _chlightfader_entrypoint_1(temp, 2.4f, 2);
        }
        _subaddiefade_entrypoint_3(arg0);
        return 1;
    }
    return 0;
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/klungo/forcefield/func_80800288_chklungoforcefield.s")
