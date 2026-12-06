#include "common.h"
#include "ch/doormake.h"
#include "core2/1EB3750.h"
#include "core2/1EB5E70.h"
#include "core2/1ECE0B0.h"
#include "core2/1EDAEA0.h"
#include "core2/1EDB4D0.h"
#include "core2/1EDCA30.h"
#include "gl/cutDll.h"
#include "su/baddiefade.h"

void _chdoor_entrypoint_1(Actor *, s32, s32);

extern ActorData D_80800270_chweldarbossdoors;
ActorData* chweldarbossdoors_entrypoint_0()
{
    return &D_80800270_chweldarbossdoors;
}
extern ActorData D_808002B8_chweldarbossdoors;
ActorData* chweldarbossdoors_entrypoint_1()
{
    return &D_808002B8_chweldarbossdoors;
}

typedef struct {
    u8 pad[0x48];
    f32 unk48;
} WeldarDoorActor;

void func_80800018_chweldarbossdoors(Actor *arg0) {
    f32 y;
    s32 var;

    y = ((WeldarDoorActor *)arg0)->unk48;
    var = 0;
    if (arg0->unk74_7 == 0x32) {
        y += 180.0f;
        var = 1;
    }
    _subaddiefade_entrypoint_14(arg0);
    if (_chdoormake_entrypoint_3(arg0, y + 90.0f, 0.0f, 750.0f, 0x102, -1)) {
        _chdoormake_entrypoint_5(arg0, 8.5f);
        _chdoormake_entrypoint_6(arg0, 1.0f);
        if (var) {
            _chdoormake_entrypoint_8(arg0, 8);
        }
    }
}

void func_808000E0_chweldarbossdoors(Actor *arg0, s32 arg1, s32 arg2) {
    if (arg1 == 0x95) {
        func_80103140(arg0, (u16)(arg0->unk74_7 + 0x837), 0);
    }
    _chdoor_entrypoint_1(arg0, arg1, arg2);
}

void func_80800140_chweldarbossdoors(Actor *arg0, s32 arg1) {
    func_800DF744(1, (arg0->unk70_10 == 1) ? 0 : 1);
    func_80101870(arg0, (void *)arg1);
}

void func_80800194_chweldarbossdoors(Actor *arg0) {
    s32 cond;

    cond = flag_getValue(0x174) != 0;
    if (cond) {
        cond = (u32)flag_getValue(0x18C) < 1;
        if (cond) {
            cond = character_includedInTransformMask(character_getActiveIndex(), 1) != 0;
        }
    }
    if (cond || _glcutDll_entrypoint_20()) {
        func_80101FDC(arg0, 1);
    }
    if (_chdoormake_entrypoint_3(arg0, 0.0f, 90.0f, 350.0f, 2, -1)) {
        _chdoormake_entrypoint_5(arg0, 3.0f);
        _chdoormake_entrypoint_6(arg0, 0.15f);
        _chdoormake_entrypoint_8(arg0, 4);
    }
}
