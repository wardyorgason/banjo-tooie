#include "common.h"

extern ActorData D_808011A8_chkingjinjo;
ActorData* chkingjinjo_entrypoint_0()
{
    return &D_808011A8_chkingjinjo;
}
extern ActorData D_808011F0_chkingjinjo;
ActorData* chkingjinjo_entrypoint_1()
{
    return &D_808011F0_chkingjinjo;
}
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/kingjinjo/func_80800018_chkingjinjo.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/kingjinjo/func_80800194_chkingjinjo.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/kingjinjo/func_80800634_chkingjinjo.s")

void func_80800C18_chkingjinjo(Actor *);
s32 func_80800C60_chkingjinjo(Actor *, s32, s32);
void _suexpression_entrypoint_8(Actor *, u32);
void _capod_entrypoint_3(u32);
s32 _subaddiedialog_entrypoint_7(Actor *, f32 *, s32 *);
s32 _gcdialogcamera_entrypoint_0(s32, s32);
void func_800DF744(s32, s32);
void func_80101870(Actor *, void *);

void func_808009D0_chkingjinjo(Actor *arg0)
{
    func_80800C18_chkingjinjo(arg0);
    _suexpression_entrypoint_8(arg0, 1);
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/kingjinjo/func_808009FC_chkingjinjo.s")

void func_80800AE4_chkingjinjo(Actor *arg0, s32 arg1)
{
    s32 r;

    r = _subaddiedialog_entrypoint_7(arg0, arg0->position, (s32 *)arg1);
    if (r != 0 && r != 0x1208) {
        func_80800C60_chkingjinjo(arg0, 3, 0);
    }
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/kingjinjo/func_80800B28_chkingjinjo.s")

s32 func_80800BBC_chkingjinjo(Actor *arg0, s32 arg1, s32 arg2)
{
    if (_gcdialogcamera_entrypoint_0(arg1, arg2) != 0) {
        if (arg0->unk6C_0 != 2) {
            func_80800C60_chkingjinjo(arg0, 2, 1);
        }
        return 2;
    }
    return 1;
}

void func_80800C18_chkingjinjo(Actor *arg0)
{
    if (arg0->unk6C_0 != 0) {
        _capod_entrypoint_3(0);
        arg0->unk6C_0 = 0;
    }
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/kingjinjo/func_80800C60_chkingjinjo.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/kingjinjo/func_80800CFC_chkingjinjo.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/kingjinjo/func_80800D80_chkingjinjo.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/kingjinjo/func_80800E58_chkingjinjo.s")

s32 func_80800F60_chkingjinjo(s32 arg0, s32 arg1, s32 arg2) 
{
    return 0;
}
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/kingjinjo/func_80800F74_chkingjinjo.s")
