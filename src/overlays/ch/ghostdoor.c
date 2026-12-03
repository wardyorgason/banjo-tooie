#include "ch/ghostdoor.h"
#include "ch/doormake.h"
#include "ch/switch.h"
#include "ca/pod.h"
#include "core2/1EC8070.h"
#include "core2/1ED8C80.h"
#include "core2/1EDB4D0.h"
#include "core2/1EDC7B0.h"
#include "core2/1EDCA30.h"
#include "core2/1EDA900.h"

s32 _chdoor_entrypoint_1(Actor *, s32, s32);
s32 _chswitch_entrypoint_10(Actor*, s32, s32);

extern ActorData D_80800220_chghostdoor;
ActorData* chghostdoor_entrypoint_0()
{
    return &D_80800220_chghostdoor;
}
extern ActorData D_80800268_chghostdoor;
ActorData* chghostdoor_entrypoint_1()
{
    return &D_80800268_chghostdoor;
}

void func_80800018_chghostdoor(Actor *arg0) {
    f32 sp2C;
    s32 sp28;

    sp2C = arg0->rotation[1];
    sp28 = 0;
    if (arg0->unk74_7 == 0x32) {
        sp28 = 1;
        sp2C += 180.0f;
    }
    ml_vec3f_clear(arg0->position);
    func_80103014(arg0);
    if (_chdoormake_entrypoint_3(arg0, sp2C, 0.0f, 650.0f, 0x20, 0x96)) {
        _chdoormake_entrypoint_5(arg0, 3.5f);
        _chdoormake_entrypoint_6(arg0, 2.0f);
        if (sp28) {
            _chdoormake_entrypoint_8(arg0, 0xF);
        }
    }
    if (flag_getValue(0x96)) {
        actor_mark_delete(arg0);
    }
}

s32 func_808000F4_chghostdoor(Actor *arg0, s32 arg1, s32 arg2) {
    switch (arg1) {
    case 0x95:
        func_80103140(arg0, (u16)((arg0->unk74_7 == 0x32) ? 0x782 : 0x783), arg0->unk0->unk16);
        break;
    case 0x9D:
        actor_mark_delete(arg0);
        return 1;
    }
    return _chdoor_entrypoint_1(arg0, arg1, arg2);
}

void func_80800190_chghostdoor(s32 arg0)
{
    _chswitch_entrypoint_7(arg0,FLAG_096_STATION_UNLOCKED_WW);
    _chswitch_entrypoint_9(arg0);
}

s32 func_808001BC_chghostdoor(Actor *arg0, s32 arg1, s32 arg2) {
    if (arg1 == 7) {
        _capod_entrypoint_13(arg0->unk0, 0, 5, 0x10);
        event_sendToActorsOfType(0x344, 7, 0);
    } else {
        return _chswitch_entrypoint_10(arg0, arg1, arg2);
    }
    return 1;
}
