#include "common.h"
#include "ca/pod.h"
#include "ch/doormake.h"
#include "ch/switch.h"
#include "core2/1EB3750.h"
#include "core2/1EC8070.h"
#include "core2/1EDA900.h"
#include "core2/1EE1510.h"
#include "su/baddiefade.h"

void func_800C87DC(s32 *);
void _chdoormake_entrypoint_9(Actor *, s32, s32, s32);

extern ActorData D_808008D0_chtrashcompactor;
ActorData* chtrashcompactor_entrypoint_0()
{
    return &D_808008D0_chtrashcompactor;
}
extern ActorData D_80800918_chtrashcompactor;
ActorData* chtrashcompactor_entrypoint_1()
{
    return &D_80800918_chtrashcompactor;
}
extern ActorData D_80800960_chtrashcompactor;
ActorData* chtrashcompactor_entrypoint_2()
{
    return &D_80800960_chtrashcompactor;
}
extern ActorData D_808009A8_chtrashcompactor;
ActorData* chtrashcompactor_entrypoint_3()
{
    return &D_808009A8_chtrashcompactor;
}
void func_80800030_chtrashcompactor(Actor *arg0) {
    s32 sp24[3];

    ml_vec3f_copy((f32 *)arg0->actorData, arg0->position);
    ml_vec3f_copy((f32 *)&arg0->actorData[4], arg0->position);
    ((f32 *)arg0->actorData)[5] = 0.0f;
    if (arg0->unk74_7 == 0x32) {
        *(s32 *)&arg0->unk50 = 0x8000000;
    } else {
        *(s32 *)&arg0->unk50 = 0x10000000;
    }
    ((f32 *)arg0->actorData)[7] = 800.0f;
    func_800C87DC(sp24);
    _subaddiefade_entrypoint_11(arg0, sp24);
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/trashcompactor/func_808000BC_chtrashcompactor.s")

s32 func_80800684_chtrashcompactor(Actor *arg0, s32 arg1, s32 arg2) {
    Actor *other;

    switch (arg1) {
        case 0x3D:
            other = func_801084B0(0x3B5, &arg0);
            if (other != NULL) {
                func_80108944(other, arg0);
                other->position[1] += ((f32 *)arg0->actorData)[7];
                arg0->unk3C = other->unk0;
            }
            break;
        case 0x95:
            arg0->unk3C = NULL;
            func_80108B04(arg0, 0);
            if (!flag_getValue(0x1A0)) {
                event_sendToActorsOfType(0x3A7, 0xA, 0);
            }
            break;
        case 0xB:
            if (arg2 == 8) {
                arg0->unk64_19 = 0;
            }
            return 3;
        case 0x9F:
            if (arg0->unk64_19) {
                _capod_entrypoint_14();
                arg0->unk64_19 = 0;
            }
            break;
        default:
            return 0;
    }
    return 1;
}

void func_808007A4_chtrashcompactor(Actor *arg0) {
    _chswitch_entrypoint_7(arg0, 0x9F5);
    _chswitch_entrypoint_8(arg0, 0x200);
    _chswitch_entrypoint_9(arg0);
}

void func_808007DC_chtrashcompactor(Actor *arg0, s32 arg1, s32 arg2) {
    if (arg1 == 7) {
        event_sendToActorsOfType(0x3B7, 7, 0);
    } else {
        _chswitch_entrypoint_10(arg0, arg1, arg2);
    }
}

void func_8080081C_chtrashcompactor(Actor *arg0) {
    s32 sp24[3];

    if (_chdoormake_entrypoint_3(arg0, 0.0f, 90.0f, 200.0f, 1, 0x9F5)) {
        _chdoormake_entrypoint_9(arg0, 0, 0, 0x10);
        _chdoormake_entrypoint_8(arg0, 0xC);
    }
    func_800C87DC(sp24);
    _subaddiefade_entrypoint_11(arg0, sp24);
}
