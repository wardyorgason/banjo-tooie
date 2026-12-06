#include "ch/factory/entrydoors.h"
#include "ch/doormake.h"
#include "core2/1E93440.h"
#include "core2/1E9A960.h"
#include "core2/1EAD6C0.h"
#include "core2/1EB2840.h"
#include "core2/1EB3750.h"
#include "core2/1EDA900.h"
#include "core2/1EDB4D0.h"
#include "core2/1EDC7B0.h"
#include "core2/1EDCA30.h"
#include "core2/1ED8C80.h"
#include "gl/cutDll.h"
#include "su/jiggy.h"

void _chdoor_entrypoint_1(Actor *, s32, s32);
extern s32 D_808002F8_chfactoryentrydoors[];
extern s32 D_80800390_chfactoryentrydoors[];

void func_80800000_chfactoryentrydoors(Actor *arg0) {
    s32 pad;
    s32 flag;

    if (_sujiggy_entrypoint_20(5)) {
        flag_setValueTrue(0x397);
    }
    if (cheat_isActive(0xB) && !_glcutDll_entrypoint_19(0x7F)) {
        flag = -1;
        func_80101FDC(arg0, 4);
    } else {
        flag = 0x397;
    }
    _chdoormake_entrypoint_0(arg0, (arg0->unk74_7 == 0x33) ? -75.0f : 75.0f, 0, flag);
    _chdoormake_entrypoint_8(arg0, 1);
    _chdoormake_entrypoint_5(arg0, 0.0f);
}

void func_808000CC_chfactoryentrydoors(Actor *arg0, s32 arg1, s32 arg2) {
    if (arg1 == 0x95) {
        func_80103140(arg0, (u16)((arg0->unk74_7 == 0x33) ? 0x971 : 0x972), arg0->unk0->unk16);
    }
    _chdoor_entrypoint_1(arg0, arg1, arg2);
}

extern ActorData D_808002B0_chfactoryentrydoors;
ActorData* chfactoryentrydoors_entrypoint_0()
{
    return &D_808002B0_chfactoryentrydoors;
}
void func_8080014C_chfactoryentrydoors(Actor *arg0) {
    if (flag_getValue(0x397) || cheat_isActive(0xB)) {
        if (!_glcutDll_entrypoint_19(0x7F)) {
            actor_mark_delete(arg0);
        }
    }
}

void func_808001A0_chfactoryentrydoors(Actor *arg0) {
    if (timer_reachedZero_dupe(&arg0->unk58)) {
        event_sendToActorsOfType(0x48B, 7, (s32)((f32 *)arg0->actorData)[7]);
        actor_mark_delete(arg0);
    }
}

s32 func_808001F0_chfactoryentrydoors(Actor *arg0, s32 arg1, s32 arg2) {
    if (arg1 == 7) {
        func_800BABB8(0, arg0->position, arg0->position, arg0->scale, D_808002F8_chfactoryentrydoors);
        func_800C4AF0(arg0->position, D_80800390_chfactoryentrydoors);
        arg0->unk64_16 = 0;
        arg0->unk58 = 2.0f;
        func_80103110(arg0, 1);
        ((f32 *)arg0->actorData)[7] = arg2;
        return 1;
    }
    return 0;
}

extern ActorData D_808003A0_chfactoryentrydoors;
ActorData* chfactoryentrydoors_entrypoint_1()
{
    return &D_808003A0_chfactoryentrydoors;
}
