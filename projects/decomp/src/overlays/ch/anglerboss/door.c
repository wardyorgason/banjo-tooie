#include "common.h"

extern ActorData D_80800110_changlerbossdoor;
ActorData* changlerbossdoor_entrypoint_0()
{
    return &D_80800110_changlerbossdoor;
}
extern s32 flag_getValue(s32);
extern s32 _glcutDll_entrypoint_20();
extern void func_80101FDC(Actor*, u32);
extern void func_80102FDC(Actor*, f32);
extern void func_800EF6A8(f32*, f32*, f32, f32, f32);
extern void func_800F1A88(f32*, f32*);
extern s32 _chdoormake_entrypoint_3(Actor*, f32, f32, f32, s32, s32);
extern void _chdoormake_entrypoint_5(Actor*, f32);
extern void _chdoormake_entrypoint_6(Actor*, f32);
extern void _chdoormake_entrypoint_8(Actor*, u32);

void func_8080000C_changlerbossdoor(Actor* arg0)
{
    s32 var_v1;
    f32 angles[2];
    f32 vec[3];

    var_v1 = flag_getValue(0x1AF) != 0;
    if (var_v1 == 0) {
        var_v1 = _glcutDll_entrypoint_20() != 0;
    }
    if (var_v1 != 0) {
        func_80101FDC(arg0, 1);
    }
    func_80102FDC(arg0, arg0->scale * 1.75f);
    arg0->unk70_0 = 1;
    func_800EF6A8(vec, arg0->rotation, 0.0f, 500.0f, 0.0f);
    func_800F1A88(vec, angles);
    if (_chdoormake_entrypoint_3(arg0, angles[1], angles[0], 500.0f, 0x802, -1)) {
        _chdoormake_entrypoint_5(arg0, 3.0f);
        _chdoormake_entrypoint_6(arg0, 0.8f);
        _chdoormake_entrypoint_8(arg0, 5);
    }
}
