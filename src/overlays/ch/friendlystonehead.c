#include "common.h"

extern f32 D_80800968_chfriendlystonehead;

void flag_setValueFalse(s32);
void func_80102424(Actor*, s32);
s32 func_8010C9B0(f32[3], u32);
f32 func_8010CD28(Actor*);
void func_80102BF8(Actor*, f32, f32, f32);
void func_800C01A8(s32, s32);
void _capod_entrypoint_13(Unk80132ED0*, Unk80132ED0*, u32, u32);
void func_800DF744(s32, s32);
void func_80101870(Actor*, void*);
s32 _subaddiedialog_entrypoint_11(Unk80132ED0*, u32, u32, f32*, u32);
void _gcdialogcamera_entrypoint_3(f32*, f32);
void func_808006C4_chfriendlystonehead(Actor*, s32, s32);

void func_80800000_chfriendlystonehead(s32 arg0)
{
    func_80102424(arg0,1);
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/friendlystonehead/func_80800020_chfriendlystonehead.s")

void func_80800160_chfriendlystonehead(Actor* arg0, s32 arg1)
{
    func_800DF744(3, arg0->unk0->unk28_13);
    func_80101870(arg0, (void*)arg1);
}

s32 func_808001A8_chfriendlystonehead(Actor* arg0, s32 arg1, s32 arg2)
{
    switch (arg1)
    {
    case 0x2E:
        func_80102424(arg0, 3);
        break;
    case 0x2F:
        func_808006C4_chfriendlystonehead(arg0, ((s16*)&arg2)[0], ((s16*)&arg2)[1]);
        break;
    case 0x52:
        _gcdialogcamera_entrypoint_3(&D_80800968_chfriendlystonehead, arg0->scale);
        break;
    default:
        return 0;
    }
    return 1;
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/friendlystonehead/func_80800238_chfriendlystonehead.s")

void func_80800284_chfriendlystonehead(Actor* arg0)
{
    if (func_8010C9B0(arg0->position, 0x1F4) == 0)
    {
        func_80102424(arg0, 5);
    }
}

void func_808002BC_chfriendlystonehead(Actor* arg0)
{
    arg0->unk54 = func_8010CD28(arg0);
    func_80102BF8(arg0, 0.1f, 4.0f, 120.0f);
}

void func_808002F8_chfriendlystonehead(void)
{
    flag_setValueFalse(0x425);
    flag_setValueFalse(0x426);
    flag_setValueFalse(0x427);
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/friendlystonehead/func_80800328_chfriendlystonehead.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/friendlystonehead/func_80800444_chfriendlystonehead.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/friendlystonehead/func_80800540_chfriendlystonehead.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/friendlystonehead/func_80800680_chfriendlystonehead.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/friendlystonehead/func_808006C4_chfriendlystonehead.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/friendlystonehead/func_80800830_chfriendlystonehead.s")

extern ActorData D_808009B4_chfriendlystonehead;
ActorData* chfriendlystonehead_entrypoint_0()
{
    return &D_808009B4_chfriendlystonehead;
}
