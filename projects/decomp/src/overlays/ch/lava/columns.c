#include "common.h"

extern void func_80103014(void *);
extern s32 func_80800200_chlavacolumns(void *, f32);
extern void ml_vec3f_clear(void *);

void func_80800000_chlavacolumns(void *arg0) {
    func_80800200_chlavacolumns(arg0, -400.0f);
    ml_vec3f_clear((u8 *)arg0 + 4);
    *(f32 *)((u8 *)arg0 + 8) = -400.0f;
    func_80103014(arg0);
}

extern s32 _glcutDll_entrypoint_19(u32);
extern void _subaddieDll_entrypoint_0(Actor *);
extern s32 flag_getValue(s32);
extern void func_80101FDC(Actor *, u32);
extern void func_80102FE8(Actor *, s32);
extern void func_80103110(Actor *, u32);
extern void _capod_entrypoint_13(Unk80132ED0 *, Unk80132ED0 *, u32, u32);

s32 func_80800044_chlavacolumns(Actor *arg0, s32 arg1, s32 arg2) {
    if (arg1 == 0x95) {
        if (_glcutDll_entrypoint_19(0x4E) != 0) {
            arg0->unk64_16 = 1;
            arg0->position[1] = -400.0f;
            func_80103110(arg0, 1);
            func_80102FE8(arg0, 0);
            _subaddieDll_entrypoint_0(arg0);
            func_80101FDC(arg0, 2);
            func_80800200_chlavacolumns(arg0, -400.0f);
            _capod_entrypoint_13(arg0->unk0, NULL, 0x1A, 0x910);
        } else if (flag_getValue(0x390) != 0) {
            arg0->position[1] = 0.0f;
            func_80101FDC(arg0, 3);
            func_80800200_chlavacolumns(arg0, 0.0f);
        } else {
            arg0->position[1] = -400.0f;
            func_80800200_chlavacolumns(arg0, -400.0f);
        }
        func_80103014(arg0);
        return 1;
    }
    return 0;
}

extern s32 _subaddieaudioloop_entrypoint_4(Actor *, f32 *, u32, u32 *);
extern void _subaddieaudioquick_entrypoint_2(Actor *, f32[3], s32 *);
extern f32 time_getDelta(void);
extern u32 D_80800250_chlavacolumns[];
extern s32 D_80800258_chlavacolumns[];

void func_8080014C_chlavacolumns(Actor *arg0) {
    if (arg0->unk70_10 == 2) {
        _subaddieaudioloop_entrypoint_4(arg0, arg0->position, 1, D_80800250_chlavacolumns);
        arg0->position[1] += 100.0f * time_getDelta();
        if (arg0->position[1] > 0.0f) {
            arg0->position[1] = 0.0f;
            func_80101FDC(arg0, 3);
            _subaddieaudioquick_entrypoint_2(arg0, arg0->position, D_80800258_chlavacolumns);
            func_80103110(arg0, 0);
        }
    }
}

extern s32 _idworld_entrypoint_3(s32);
extern void func_800EDCB8(s32, f32);

s32 func_80800200_chlavacolumns(void *arg0, f32 arg1) {
    s32 temp_v0;

    temp_v0 = _idworld_entrypoint_3(0x190);
    if (temp_v0 != 0) {
        func_800EDCB8(temp_v0, arg1);
        return 1;
    }
    return 0;
}

extern ActorData D_80800260_chlavacolumns;
ActorData* chlavacolumns_entrypoint_0()
{
    return &D_80800260_chlavacolumns;
}
