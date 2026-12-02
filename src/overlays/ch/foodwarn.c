#include "common.h"
#include "gc/cubesearch.h"
#include "gs/propctrl.h"
#include "core2/1EC8070.h"
#include "core2/1EDDC40.h"
#include "core2/1EE5DF0.h"
#include "core2/1EAAD80.h"
#include "su/baddiedialog.h"

typedef struct {
    f32 unk0[3];
    f32 padC;
    f32 unk10[3];
} FoodwarnData;

#define FOODWARN_DATA(a) ((FoodwarnData *)((a)->actorData))

extern s32 D_80800270_chfoodwarn;
extern s32 D_8080028C_chfoodwarn;

void func_80800000_chfoodwarn(Actor *arg0, s32 arg1, f32 *arg2) {
    _gspropctrl_entrypoint_11(_gccubesearch_entrypoint_1(arg1 + 0x521, arg0->position), arg2);
}

void func_8080003C_chfoodwarn(Actor *arg0) {
    func_80800000_chfoodwarn(arg0, 0, FOODWARN_DATA(arg0)->unk10);
    func_80800000_chfoodwarn(arg0, 1, FOODWARN_DATA(arg0)->unk0);
}

s32 func_80800074_chfoodwarn(Actor *arg0, f32 *arg1) {
    f32 sp1C;

    sp1C = func_800EFC7C(arg1, FOODWARN_DATA(arg0)->unk10);
    if (sp1C < func_800EFC7C(arg1, FOODWARN_DATA(arg0)->unk0)) {
        return TRUE;
    }
    return FALSE;
}

void func_808000D4_chfoodwarn(Actor *arg0) {
    f32 sp34[3];
    s32 sp30;
    s32 sp28;

    sp28 = (inventory_getValue(0x4B) != 0) || (inventory_getValue(0x4C) != 0);
    func_8010D254(sp34);
    sp30 = func_8010C500(arg0);
    if (sp30 != 0 && arg0->unk6C_0 == 0) {
        arg0->unk64_20 = func_80800074_chfoodwarn(arg0, sp34);
    }
    if (sp30 != 0) {
        if (arg0->unk64_20 && arg0->unk6C_0 == 0 && sp28) {
            *(u16 *)&D_80800270_chfoodwarn = arg0->unk74_7 + 0x541;
            _subaddiedialog_entrypoint_7(arg0, (s32)arg0->position, &D_80800270_chfoodwarn);
        } else {
            _subaddiedialog_entrypoint_7(arg0, (s32)arg0->position, &D_8080028C_chfoodwarn);
        }
    }
    arg0->unk6C_0 = sp30;
}

s32 func_808001F4_chfoodwarn(Actor *arg0, s32 arg1, s32 arg2) {
    switch (arg1) {
    case 0x2E:
        break;
    case 0x95:
        func_80105010(arg0);
        arg0->unk6C_0 = func_8010C500(arg0);
        break;
    default:
        return 0;
    }
    return 1;
}

extern ActorData D_808002A8_chfoodwarn;
ActorData* chfoodwarn_entrypoint_0()
{
    return &D_808002A8_chfoodwarn;
}
