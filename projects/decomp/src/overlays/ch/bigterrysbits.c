#include "common.h"
#include "ch/doormake.h"
#include "ch/exploder.h"
#include "gl/cutDll.h"
#include "su/baddieaudioquick.h"
#include "su/baddieDll.h"
#include "core2/1EAD060.h"
#include "core2/1EC8070.h"
#include "core2/1ECE0B0.h"
#include "core2/1ED8C80.h"
#include "core2/1EDB4D0.h"
#include "core2/1EDC7B0.h"
#include "core2/1EE4020.h"

extern ActorData D_80800380_chbigterrysbits;
ActorData* chbigterrysbits_entrypoint_0()
{
    return &D_80800380_chbigterrysbits;
}
extern ActorData D_808003C8_chbigterrysbits;
ActorData* chbigterrysbits_entrypoint_1()
{
    return &D_808003C8_chbigterrysbits;
}
extern ActorData D_80800410_chbigterrysbits;
ActorData* chbigterrysbits_entrypoint_2()
{
    return &D_80800410_chbigterrysbits;
}
void func_8080022C_chbigterrysbits(Actor *arg0);

void func_80800024_chbigterrysbits(Actor *arg0)
{
    s32 sp2C;
    s32 sp28;

    sp2C = func_800D395C();
    sp28 = flag_getValue(0x172);
    if (character_includedInTransformMask(character_getActiveIndex(), 0x1000) || _glcutDll_entrypoint_20()) {
        func_80101FDC(arg0, 1);
    }
    arg0->rotation[0] = -50.0f;
    func_8010A800(arg0, 0);
    if (_chdoormake_entrypoint_3(arg0, 0.0f, arg0->rotation[0] + 90.0f, -400.0f, 0x802, -1)) {
        _chdoormake_entrypoint_5(arg0, 3.0f);
        _chdoormake_entrypoint_6(arg0, 0.8f);
        _chdoormake_entrypoint_8(arg0, 0xE);
    }
    if (!_glcutDll_entrypoint_20() && sp2C && !sp28) {
        event_sendToActor(arg0, 8, 0);
    }
}

void func_80800130_chbigterrysbits(Actor *arg0)
{
    if (_glcutDll_entrypoint_20()) {
        actor_mark_delete(arg0);
    }
}

void func_80800160_chbigterrysbits(Actor *arg0)
{
    if (arg0->unk70_10 == 2 && _subaddieDll_entrypoint_6(arg0, 0xB)) {
        func_8080022C_chbigterrysbits(arg0);
    }
}

typedef union {
    s32 i;
    f32 f;
} EventArg;

s32 func_808001A8_chbigterrysbits(Actor *arg0, s32 arg1, EventArg arg2)
{
    switch (arg1) {
    case 0x3F:
        if (_subaddieDll_entrypoint_5(arg0, arg2.i)) {
            func_80103110(arg0, 1);
            func_80101FDC(arg0, 2);
            return 1;
        }
        break;
    case 0x40:
        func_8080022C_chbigterrysbits(arg0);
        return 1;
    default:
        return 0;
    }
    return 1;
}

extern s32 D_80800458_chbigterrysbits[];

void func_8080022C_chbigterrysbits(Actor *arg0)
{
    f32 sp1C[3];

    ml_vec3f_copy(sp1C, arg0->position);
    sp1C[1] -= 80.0f;
    _chexploder_entrypoint_3(arg0, sp1C, 0xC);
    _subaddieaudioquick_entrypoint_2(arg0, arg0->position, D_80800458_chbigterrysbits);
    flag_setValueTrue(0x173);
}

void func_8080029C_chbigterrysbits(Actor *arg0)
{
    s32 sp2C;
    s32 sp28;

    sp2C = flag_getValue(0xE5);
    sp28 = func_800D395C();
    if (_glcutDll_entrypoint_20()) {
        actor_mark_delete(arg0);
        return;
    }
    if (sp2C && !sp28) {
        func_80101FDC(arg0, 4);
    }
    arg0->rotation[0] = -90.0f;
    func_8010A800(arg0, 0);
    if (_chdoormake_entrypoint_3(arg0, arg0->rotation[1], arg0->rotation[0] + 90.0f, -400.0f, 3, -1)) {
        _chdoormake_entrypoint_5(arg0, 3.0f);
        _chdoormake_entrypoint_6(arg0, 0.8f);
    }
}
