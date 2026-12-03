#include "common.h"
#include "core2/1EC3810.h"
#include "gc/cubesearch.h"
#include "gs/propctrl.h"
#include "ch/baddiesetup.h"
#include "su/baddietaxi.h"
#include "core2/1ECD170.h"
#include "core2/1EDB4D0.h"
#include "core2/1EDED00.h"
#include "core2/1EA4CD0.h"
#include "core2/1EB3750.h"
#include "core2/1ED8C80.h"
#include "gl/cutDll.h"

s32 func_80105494(Actor *);

s32 _gspropctrl_entrypoint_12(Prop *);

extern ActorData D_80800E60_chdinofamilysick;
ActorData* chdinofamilysick_entrypoint_0()
{
    return &D_80800E60_chdinofamilysick;
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/dino/familysick/func_8080000C_chdinofamilysick.s")

f32 func_808001FC_chdinofamilysick(Actor *arg0, f32 *arg1)
{
    Prop *prop;

    _gccubesearch_entrypoint_9(0x52D, &prop, 1);
    _gspropctrl_entrypoint_11(prop, arg1);
    return _gspropctrl_entrypoint_12(prop);
}

void func_80800244_chdinofamilysick(Actor *arg0, s32 arg1)
{
    f32 pos[3];

    switch (func_800CB3E0(arg1)) {
        case 1:
            func_80102424(arg0, 1);
            break;
        case 3:
            _subaddietaxi_entrypoint_10(arg0, arg1, 4);
            break;
        case 4:
            arg0->rotation[1] = func_808001FC_chdinofamilysick((Actor *)arg1, pos);
            func_80102424(arg0, 3);
            _subaddietaxi_entrypoint_0(arg0, arg1, pos, -1);
            break;
        case 6:
            func_80102424(arg0, 5);
            break;
    }
}

void func_8080030C_chdinofamilysick(Actor *arg0, s32 *arg1, s32 arg2, s32 arg3)
{
    _chbaddiesetup_entrypoint_6(_subaddietaxi_entrypoint_16, *(s32 *)&arg0, (*(s32 **)&arg1)[0], (*(s32 **)&arg1)[1], (*(s32 **)&arg1)[2], *(s32 *)&arg2, (Unk80132ED0 *)*(s32 *)&arg3);
}

s32 func_80800368_chdinofamilysick(Actor *arg0, s32 arg1, f32 *arg2)
{
    if (map_getCurrent() == 0x121) {
        func_808001FC_chdinofamilysick(arg0, arg2);
        return 2;
    }
    return 1;
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/dino/familysick/func_808003B0_chdinofamilysick.s")

extern ActorData D_80800EA8_chdinofamilysick;
ActorData* chdinofamilysick_entrypoint_1()
{
    return &D_80800EA8_chdinofamilysick;
}
void func_808005F8_chdinofamilysick(Actor *arg0)
{
    switch (map_getCurrent()) {
        case 0x114:
            if (!_glcutDll_entrypoint_19(0x38)) {
                func_800FFA88(arg0->unk0);
            }
            break;
        case 0x118:
            if (_glcutDll_entrypoint_20()) {
                if (func_80105494(arg0)) {
                    actor_mark_delete(arg0);
                } else {
                    func_80102424(arg0, 7);
                }
            } else if (!_glcutDll_entrypoint_19(0x38)) {
                if (!func_80105494(arg0)) {
                    if (!flag_getValue(0x189) && flag_getValue(0x15E)) {
                        func_80102424(arg0, 6);
                    } else {
                        actor_mark_delete(arg0);
                    }
                } else {
                    actor_mark_delete(arg0);
                }
            }
            break;
        case 0x121:
            if (flag_getValue(0x189)) {
                if (flag_getValue(0x15E)) {
                    func_80102424(arg0, 3);
                } else {
                    func_80102424(arg0, 1);
                }
            } else {
                func_800FFA88(arg0->unk0);
            }
            break;
        default:
            func_800FFA88(arg0->unk0);
            break;
    }
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/dino/familysick/func_80800768_chdinofamilysick.s")

extern s32 D_80800F48_chdinofamilysick[];

void func_80800A1C_chdinofamilysick(Actor *arg0)
{
    f32 speed;

    speed = func_800F3780(func_80101F24(arg0), D_80800F48_chdinofamilysick, 4);
    func_80105A9C(arg0, ((arg0->unk70_10 == 4) ? 0.75f : 1.0f) * (speed * 1200.0f));
    func_80105834(arg0);
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/dino/familysick/func_80800AB0_chdinofamilysick.s")

extern ActorData D_80800F78_chdinofamilysick;
ActorData* chdinofamilysick_entrypoint_2()
{
    return &D_80800F78_chdinofamilysick;
}
