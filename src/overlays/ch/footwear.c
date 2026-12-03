#include "common.h"

void func_80800424_chfootwear(Actor*, s32);
void func_8080050C_chfootwear(s32, s32, s32);
s32 flag_getValue(GameFlag);

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/footwear/func_80800000_chfootwear.s")
#else
// NONMATCHING: only the f4/f6 register names in the tail differ (same loads/stores/calls/order)
void func_80800000_chfootwear(Actor* arg0)
{
    s32 val;

    val = (arg0->unk6C_9);
    switch (val) {
        case 0x21A:
            *(s32*)((u8*)arg0 + 0x2C) = 0;
            break;
        case 0x22E:
            *(s32*)((u8*)arg0 + 0x2C) = 1;
            break;
        case 0x3DB:
            *(s32*)((u8*)arg0 + 0x2C) = 2;
            break;
        case 0x16A:
            *(s32*)((u8*)arg0 + 0x2C) = 3;
            break;
        case 0x471:
            *(s32*)((u8*)arg0 + 0x2C) = 4;
            break;
    }
    ml_vec3f_copy((f32*)((u8*)arg0 + 0x18), arg0->position);
    *(f32*)((u8*)arg0 + 0x34) = 0.0f;
    arg0->unk50 = arg0->rotation[1];
    func_80800424_chfootwear(arg0, 1);
}
#endif

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/footwear/func_808000B8_chfootwear.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/footwear/func_80800364_chfootwear.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/footwear/func_80800424_chfootwear.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/footwear/func_8080050C_chfootwear.s")

void func_80800644_chfootwear(s32 arg0, s32 arg1)
{
    func_8080050C_chfootwear(arg0, arg1, 0);
}

void func_80800664_chfootwear(s32 arg0,s32 arg1)
{
    func_8080050C_chfootwear(arg0,arg1,0x1);
}

extern ActorData D_80800788_chfootwear;
ActorData* chfootwear_entrypoint_0()
{
    return &D_80800788_chfootwear;
}
extern ActorData D_808007D0_chfootwear;
ActorData* chfootwear_entrypoint_1()
{
    return &D_808007D0_chfootwear;
}
extern ActorData D_80800818_chfootwear;
ActorData* chfootwear_entrypoint_2()
{
    return &D_80800818_chfootwear;
}
extern ActorData D_80800860_chfootwear;
ActorData* chfootwear_entrypoint_3()
{
    return &D_80800860_chfootwear;
}
extern ActorData D_808008A8_chfootwear;
ActorData* chfootwear_entrypoint_4()
{
    return &D_808008A8_chfootwear;
}
