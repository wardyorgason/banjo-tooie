#include "common.h"
#include "ch/switch.h"

void func_80800000_chminegrill2switches(Actor *arg0, s32 arg1, s32 arg2) {
    _chswitch_entrypoint_7(arg0, arg1);
    _chswitch_entrypoint_8(arg0, arg2);
}

void func_80800030_chminegrill2switches(Actor *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4) {
    if (arg1 == 7) {
        event_sendToActorsOfType(0x4C2, arg3, 0);
        _chswitch_entrypoint_10(arg0, arg1, arg2);
    } else {
        _chswitch_entrypoint_10(arg0, arg1, arg2);
    }
}

void func_80800094_chminegrill2switches(Actor *arg0) {
    func_80800000_chminegrill2switches(arg0, 0xA26, 0x200);
}

void func_808000B8_chminegrill2switches(Actor *arg0, s32 arg1, s32 arg2) {
    func_80800030_chminegrill2switches(arg0, arg1, arg2, 0x7A, 0x79);
}

extern ActorData D_80800150_chminegrill2switches;
ActorData* chminegrill2switches_entrypoint_0()
{
    return &D_80800150_chminegrill2switches;
}
void func_808000EC_chminegrill2switches(Actor *arg0) {
    func_80800000_chminegrill2switches(arg0, 0xA28, 0x400);
}

void func_80800110_chminegrill2switches(Actor *arg0, s32 arg1, s32 arg2) {
    func_80800030_chminegrill2switches(arg0, arg1, arg2, 0x7C, 0x7B);
}

extern ActorData D_80800198_chminegrill2switches;
ActorData* chminegrill2switches_entrypoint_1()
{
    return &D_80800198_chminegrill2switches;
}
