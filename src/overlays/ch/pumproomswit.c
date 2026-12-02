#include "common.h"
#include "ch/switch.h"
#include "ca/pod.h"
#include "gl/cutDll.h"
#include "core2/1E9A960.h"
#include "core2/1EDB4D0.h"
#include "core2/1EDC7B0.h"
#include "core2/1EDCA30.h"

extern ActorData D_80800380_chpumproomswitch;
ActorData* chpumproomswitch_entrypoint_0()
{
    return &D_80800380_chpumproomswitch;
}
extern ActorData D_808003C8_chpumproomswitch;
ActorData* chpumproomswitch_entrypoint_1()
{
    return &D_808003C8_chpumproomswitch;
}
s32 func_8080016C_chpumproomswitch(Actor *arg0);

void func_80800018_chpumproomswitch(Actor *arg0)
{
    if (flag_getValue(0xB2)) {
        flag_setValueTrue(func_8080016C_chpumproomswitch(arg0));
    }
    _chswitch_entrypoint_7(arg0, func_8080016C_chpumproomswitch(arg0));
    _chswitch_entrypoint_8(arg0, (arg0->unk74_7 == 0x32) ? 0x400 : 0x200);
    if (flag_getValue(0xB2)) {
        _chswitch_entrypoint_9(arg0);
        func_80103110(arg0, 0);
    }
}

s32 func_808000BC_chpumproomswitch(Actor *arg0, s32 arg1, s32 arg2)
{
    switch (arg1) {
    case 0x95:
        func_801032B0(arg0, (u16)((arg0->unk74_7 == 0x32) ? 0x7B9 : 0x7B8), arg0->unk0->unk16);
        if (flag_getValue(0xB2)) {
            func_80103110(arg0, 0);
        }
        break;
    case 7:
        event_sendToActorsOfType(0x3D2, 0xA, 0);
        break;
    }
    return _chswitch_entrypoint_10(arg0, arg1, arg2);
}

s32 func_8080016C_chpumproomswitch(Actor *arg0)
{
    return (arg0->unk74_7 == 0x32) ? 0x9E6 : 0x9E7;
}

void func_80800194_chpumproomswitch(Actor *arg0)
{
    arg0->unk58 = 0.0f;
    if (flag_getValue(0xB2) || _glcutDll_entrypoint_19(0x20)) {
        func_80101FDC(arg0, 2);
    }
}

extern s16 D_80800410_chpumproomswitch[];
extern s16 D_80800424_chpumproomswitch[];

void func_808001E4_chpumproomswitch(Actor *arg0)
{
    if (arg0->unk70_10 == 2) {
        if (arg0->unk5F == 0) {
            arg0->unk5F = func_800C4350(0, arg0->position, (map_getCurrent() == 0xE3) ? D_80800410_chpumproomswitch : D_80800424_chpumproomswitch);
        }
        timer_reachedZero(&arg0->unk58);
        func_800C31DC(arg0->unk5F, func_800F12D4(arg0->unk58, 0.0f, 3.5f, 1.0f, 0.3f));
        func_800C4350(arg0->unk5F, NULL, NULL);
    }
}

s32 func_808002A0_chpumproomswitch(Actor *arg0, s32 arg1, s32 arg2)
{
    switch (arg1) {
    case 10:
        if (arg0->unk70_10 == 1 && flag_getValue(0x9E6) && flag_getValue(0x9E7)) {
            arg0->unk58 = 3.5f;
            func_80101FDC(arg0, 2);
            _capod_entrypoint_13(arg0->unk0, NULL, 0, 0x10);
            return 1;
        }
        break;
    case 11:
        _capod_entrypoint_14();
        _glcutDll_entrypoint_6(0xE1, 0x20);
        return 4;
    default:
        return 0;
    }
    return 1;
}
