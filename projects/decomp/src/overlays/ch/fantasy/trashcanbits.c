#include "common.h"
#include "ch/doormake.h"
#include "ch/switch.h"
#include "core2/1EC3810.h"
#include "core2/1EC8070.h"
#include "core2/1ECE0B0.h"
#include "core2/1EDA900.h"
#include "core2/1EDB4D0.h"
#include "su/baddieDll.h"

void _chdoormake_entrypoint_9(Actor *, s32, s32, s32);
void _chdoor_entrypoint_0(Actor *);

void func_80800000_chfantasytrashcanbits(Actor *arg0) {
    if (func_800EA090() == 0x11) {
        func_80101FDC(arg0, 4);
    } else {
        func_80101FDC(arg0, 1);
    }
    _chdoormake_entrypoint_3(arg0, arg0->rotation[1], 90.0f, arg0->scale * 325.0f, 0x80A, 0);
    _chdoormake_entrypoint_8(arg0, 2);
    _chdoormake_entrypoint_5(arg0, 2.0f);
    _chdoormake_entrypoint_9(arg0, 0, 7, 0x10);
    if (!character_includedInTransformMask(character_getActiveIndex(), 0x400)) {
        if (arg0->unk70_10 == 4) {
            event_sendToActor(arg0, 8, 0);
        }
    }
}

void func_808000EC_chfantasytrashcanbits(Actor *arg0) {
    f32 sp2C[3];

    switch (arg0->unk70_10) {
        case 4:
            character_getCoords(character_getActiveIndex(), sp2C);
            _subaddieDll_entrypoint_4(arg0, 1);
            if (4000000.0f < func_800EFC7C(arg0->position, sp2C)) {
                event_sendToActor(arg0, 8, 0);
            }
            break;
        case 1:
            _subaddieDll_entrypoint_4(arg0, 0);
            break;
    }
    _chdoor_entrypoint_0(arg0);
}

extern ActorData D_80800240_chfantasytrashcanbits;
ActorData* chfantasytrashcanbits_entrypoint_0()
{
    return &D_80800240_chfantasytrashcanbits;
}
void func_808001A8_chfantasytrashcanbits(Actor *arg0) {
    _chswitch_entrypoint_7(arg0, 0x9FF);
    _chswitch_entrypoint_8(arg0, 0x400);
}

void func_808001D8_chfantasytrashcanbits(Actor *arg0, s32 arg1, s32 arg2) {
    if (arg1 == 7) {
        event_sendToActorsOfType(0x40C, arg1, arg2);
    }
    _chswitch_entrypoint_10(arg0, arg1, arg2);
}

extern ActorData D_80800288_chfantasytrashcanbits;
ActorData* chfantasytrashcanbits_entrypoint_1()
{
    return &D_80800288_chfantasytrashcanbits;
}
