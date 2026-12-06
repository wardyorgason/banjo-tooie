#include "common.h"
#include "core2/1E93440.h"

extern u8 D_80127F00[3];

s32 func_800B5758(s32);
void func_800B58D4(u8);

void func_800B43E0(void) {
    s32 i;

    for (i = 0; i < 3; i++) {
        D_80127F00[i] = func_800B5758(0x20);
    }
}

void func_800B4428(void) {
    s32 i;

    for (i = 0; i < 3; i++) {
        func_800B58D4(D_80127F00[i]);
    }
}

extern u16 D_8011A5B0[];

s32 func_800B56D0(u8);
void func_800BA594(s32, f32, f32);
void func_800BA5B0(s32, s32, s32);

void func_800B4470(f32 *arg0, f32 *arg1, s32 *arg2, s32 arg3, f32 arg4, f32 arg5, s32 arg6, s32 arg7, s32 arg8) {
    f32 pad[3];
    f32 vec[3];
    s32 sp3C;
    s32 handle;

    sp3C = 0x228;
    handle = func_800B56D0(D_80127F00[arg8]);
    func_800BA3FC(handle, D_8011A5B0[arg8]);
    func_800BA594(handle, 0.075f, 0.4f);
    func_800BA75C(handle, arg0);
    if (arg1 != NULL) {
        ml_getScaledVec3f(vec, arg1, 30.0f);
    } else {
        vec[0] = vec[1] = vec[2] = 0.0f;
    }
    if (arg5 != 0.0f) {
        vec[1] += arg5 / arg4;
    }
    func_800BA930((unkStruct800BA198 *)handle, vec[0], vec[1], vec[2], vec[0], vec[1], vec[2]);
    if (arg2 != NULL) {
        func_800BAB80(handle, arg2);
    }
    if (!arg3) {
        sp3C = 0x238;
    }
    func_800BA5A8((s16 *)handle, sp3C);
    func_800BA8F8((unkStruct800BA198 *)handle, arg4, arg4);
    func_800BA7C4((unkStruct800BA198 *)handle, arg6 / 175.0f, arg6 / 175.0f);
    func_800BA7FC((unkStruct800BA198 *)handle, (arg6 + arg7) / 175.0f, (arg6 + arg7) / 175.0f);
    if (D_8011A5B0 == &D_8011A5B0[arg8]) {
        func_800BA5BC((unkStruct800BA198 *)handle, 15.0f / arg4, 15.0f / arg4);
    } else {
        func_800BA5B0(handle, 0, 0xC);
    }
    func_800BA22C(handle, 1);
}
