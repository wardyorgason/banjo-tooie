#include "ch/factory/maindoor.h"

extern void func_80101FDC(Actor*, u32);
extern f32 func_80103EF4(Actor*);
extern s32 flag_getValue(GameFlag);

void func_80800000_chfactorymaindoor(Actor* arg0)
{
    if (flag_getValue(0x1AB)) {
        func_80101FDC(arg0, 3);
        arg0->position[1] += func_80103EF4(arg0) * 0.8f;
    } else {
        arg0->unk58 = 8.0f;
    }
    *(f32 *)&arg0->actorData[7] = arg0->position[1];
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/factory/maindoor/func_80800078_chfactorymaindoor.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/factory/maindoor/func_808001F0_chfactorymaindoor.s")

extern ActorData D_808004D4_chfactorymaindoor;
ActorData* chfactorymaindoor_entrypoint_0()
{
    return &D_808004D4_chfactorymaindoor;
}
extern s32 _chswitch_entrypoint_7(Actor*, s32);
extern void _chswitch_entrypoint_8(Actor*, s32);

void func_80800344_chfactorymaindoor(Actor* arg0)
{
    if (arg0->unk74_7 == 0x32) {
        _chswitch_entrypoint_7(arg0, 0xA01);
        _chswitch_entrypoint_8(arg0, 0x200);
    } else {
        _chswitch_entrypoint_7(arg0, 0xA00);
        _chswitch_entrypoint_8(arg0, 0x400);
    }
}

extern void func_80103140(Actor*, s32, u32);
extern s32 _chswitch_entrypoint_10(Actor*, s32, s32);

void func_808003A8_chfactorymaindoor(Actor* arg0, s32 arg1, u32 arg2)
{
    if (arg1 == 0x95) {
        if (arg0->unk74_7 == 0x32) {
            func_80103140(arg0, 0x7B8, arg0->unk0->unk16);
        }
    }
    _chswitch_entrypoint_10(arg0, arg1, arg2);
}

extern ActorData D_8080051C_chfactorymaindoor;
ActorData* chfactorymaindoor_entrypoint_1()
{
    return &D_8080051C_chfactorymaindoor;
}
void func_8080041C_chfactorymaindoor(s32 arg0)
{
    _chswitch_entrypoint_3(arg0,FLAG_188_UNK);
}

extern void _glcutDll_entrypoint_6(u32, u32);
extern s32 _chswitch_entrypoint_5(Actor*, s32, u32);

void func_8080043C_chfactorymaindoor(Actor* arg0, s32 arg1, u32 arg2)
{
    if (arg1 == 7) {
        _glcutDll_entrypoint_6(0x100, 0x86);
    }
    _chswitch_entrypoint_5(arg0, arg1, arg2);
}

extern ActorData D_80800564_chfactorymaindoor;
ActorData* chfactorymaindoor_entrypoint_2()
{
    return &D_80800564_chfactorymaindoor;
}
