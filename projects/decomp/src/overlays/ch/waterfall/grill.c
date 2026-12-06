#include "common.h"
#include "core2/1EC3810.h"
#include "core2/1EB3750.h"
#include "core2/1EA78C0.h"
#include "core2/1ED4E30.h"
#include "core2/1EDC7B0.h"
#include "core2/1EE5DF0.h"

void _chdoor_entrypoint_0(Actor*);
s32 _chdoor_entrypoint_1(Actor*, s32, s32);
s32 func_800CE95C(s32);
s32 _chdoormake_entrypoint_3(Actor*, f32, f32, f32, s32, s32);
void _chdoormake_entrypoint_5(Actor*, f32);
void _chdoormake_entrypoint_8(Actor*, u32);
void _chdoormake_entrypoint_9(Actor*, s32, s32, s32);
void _chdoormake_entrypoint_10(Actor*, s32, s32);
void _chdoormake_entrypoint_11(Actor*, s32, f32);
void ml_vec3f_copy(f32[3], f32[3]);
extern s32 _chwaterfallgrill_entrypoint_0;

void func_80800000_chwaterfallgrill(Actor* arg0)
{
    _chdoor_entrypoint_0(arg0);
    if (arg0->unk70_10 == 4)
    {
        if (func_8010CB0C((f32*)((u8*)arg0 + 0x18), 0xB4, 0xC8, -0x15E) != 0)
        {
            flag_setValueTrue(0x503);
            func_800CE928(0, 0, 0);
            func_800CE88C(0, 0);
            func_800FC660(0x10);
            func_80103110(arg0, 0);
        }
    }
}

void func_8080008C_chwaterfallgrill(Actor* arg0)
{
    if (flag_getValue(0x503) != 0) {
        flag_setValueTrue(0x9F2);
    } else if (func_800CEAA8(0) == 0 || func_800CE95C(0) != (s32)&_chwaterfallgrill_entrypoint_0) {
        flag_setValueFalse(0x9F2);
    }
    ml_vec3f_copy((f32*)((u8*)arg0 + 0x18), arg0->position);
    if (_chdoormake_entrypoint_3(arg0, 0.0f, 90.0f, 440.0f, 0x408A, 0x9F2) != 0) {
        _chdoormake_entrypoint_8(arg0, 2);
        _chdoormake_entrypoint_5(arg0, 2.5f);
        _chdoormake_entrypoint_9(arg0, 0, 0, 0x10);
        _chdoormake_entrypoint_10(arg0, 0, 0x501);
        _chdoormake_entrypoint_11(arg0, 0, 0.9499969482421875f);
        _chdoormake_entrypoint_9(arg0, 1, 2, 0x10);
        _chdoormake_entrypoint_10(arg0, 1, 0x502);
        _chdoormake_entrypoint_11(arg0, 1, 0.25f);
    }
    if (flag_getValue(0x503) != 0 || flag_getValue(0x9F2) == 0) {
        func_80103110(arg0, 0);
    }
}

s32 func_808001E0_chwaterfallgrill(Actor* arg0, s32 arg1, s32 arg2)
{
    switch (arg1) {
    case 7:
        if (flag_getValue(0x503) != 0) {
            return 0;
        }
        if (func_800CEAA8(0) != 0) {
            func_800CE8D8(0, 35.0f, 0x23);
            func_800CE928(0, (s32)&_chwaterfallgrill_entrypoint_0, 0);
        }
        func_80103110(arg0, 1);
        break;
    case 0x9D:
        func_800CE8D8(0, 35.0f, 0x23);
        func_800CE928(0, (s32)&_chwaterfallgrill_entrypoint_0, 0);
        func_800CE88C(0, 1);
        break;
    case 0x9E:
        func_80103110(arg0, 0);
        break;
    }
    return _chdoor_entrypoint_1(arg0, arg1, arg2);
}

void chwaterfallgrill_entrypoint_0(Actor* arg0, s32 arg1)
{
    if (map_getCurrent() == 0xC7)
    {
        event_sendToActorsOfType(0x11B, 8, 0);
    }
    else
    {
        flag_setValueFalse(0x9F2);
    }
}

extern ActorData D_80800330_chwaterfallgrill;
ActorData* chwaterfallgrill_entrypoint_1()
{
    return &D_80800330_chwaterfallgrill;
}
