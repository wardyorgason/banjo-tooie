#include "common.h"

extern ActorData D_808004F0_chweldarhead;
extern s16 D_8080053E_chweldarhead;
extern s32 D_80800538_chweldarhead;

s32 rand_iBounded(s32, s32);
s32 _subaddiedialog_entrypoint_7(Actor*, s32, s32*);
void _sudeflect_entrypoint_0(f32*, f32, f32, s32);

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

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/weldarhead/func_8080038C_chweldarhead.s")
