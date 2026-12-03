#include "common.h"
#include "core2/1EA0210.h"
#include "core2/1EB3750.h"
#include "core2/1EB5E70.h"
#include "core2/1EC3810.h"
#include "core2/1EC8070.h"
#include "core2/1EDA900.h"
#include "core2/1EDAEA0.h"
#include "core2/1EDB4D0.h"
#include "core2/1EDC7B0.h"
#include "gl/cutDll.h"
#include "su/baddiefind.h"

extern ActorData D_80800288_chfantasysafeswitch;

void func_80800000_chfantasysafeswitch(Actor* arg0)
{
    *(u8*)((u8*)arg0 + 0x65) &= 0xFFEF;
    func_80103110(arg0, 0);
}

void func_8080002C_chfantasysafeswitch(Actor* arg0)
{
    if (((u32)*(u16*)((u8*)arg0 + 0x72) >> 10) == 2) {
        if (func_80101DDC(arg0) != 0) {
            func_80102424(arg0, 3);
        }
    }
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/fantasy/safeswitch/func_80800070_chfantasysafeswitch.s")
#else
// NONMATCHING: stack slots 4 bytes high (sp+0x34 vs sp+0x30) and temp register numbers
s32 func_80800070_chfantasysafeswitch(Actor* arg0, s32 arg1, s32 arg2)
{
    Vec3f sp[2];
    Actor* temp;

    switch (arg1) {
    case 0x40:
        if (((u32)*(u16*)((u8*)arg0 + 0x72) >> 10) == 1) {
            temp = _subaddiefind_entrypoint_2(0x2B2, 0);
            if (temp != NULL) {
                ml_vec3f_copy(sp[1].f, temp->position);
                ml_vec3f_assign_value(sp[0].f, arg0->position[0], arg0->position[1] + 40.0f, arg0->position[2]);
                if (func_800C6A7C(sp[1].f, sp[0].f, (f32*)((u8*)arg0 + 0x28), 0) != 0) {
                    return 0;
                }
            }
            func_80102424(arg0, 2);
            func_80103110(arg0, 1);
            *(u8*)((u8*)arg0 + 0x65) |= 0x10;
        }
        return 1;
    case 0x39:
        if (arg0->unk64_20) {
            if (map_getCurrent() == 0x13A) {
                event_sendToActorsOfType(0x417, 0x49, arg0->unk74_7 + 0x1F);
            } else {
                _glcutDll_entrypoint_6(0x13A, arg0->unk74_7 + 0x1F);
            }
            *(u8*)((u8*)arg0 + 0x65) &= 0xFFEF;
            func_80102424(arg0, 3);
            return 1;
        }
        return 0;
    case 0x95:
        if (flag_getValue(arg0->unk74_7 + 0x357) != 0) {
            func_80102424(arg0, 3);
        } else {
            func_80102424(arg0, 1);
        }
        return 1;
    case 0x1F:
        func_801015D0(arg0);
        func_800DF744(1, arg0->unk74_7 - 0x31);
        return 1;
    }
    return 0;
}
#endif

ActorData* chfantasysafeswitch_entrypoint_0()
{
    return &D_80800288_chfantasysafeswitch;
}
