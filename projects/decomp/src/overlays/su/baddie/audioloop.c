#include "common.h"
#include "core2/1E9A960.h"
#include "core2/1EB2840.h"
#include "core2/1EC8070.h"

extern s16 D_808003C0_subaddieaudioloop[];
extern s16 D_808003CC_subaddieaudioloop[];

void func_8010D640(f32 *);
void _subaddieaudioquick_entrypoint_0(u8, s32);

u8 subaddieaudioloop_entrypoint_3(u8 id);
s32 subaddieaudioloop_entrypoint_4(Actor *arg0, f32 *arg1, s32 arg2, s16 *arg3);
u8 subaddieaudioloop_entrypoint_7(u8 id, f32 *arg1, s32 arg2, s16 *arg3, s32 arg4);

void subaddieaudioloop_entrypoint_0(Actor *arg0, f32 arg1)
{
    if (arg0->unk5F) {
        func_800C31DC(arg0->unk5F, arg1);
    }
}

void subaddieaudioloop_entrypoint_1(Actor *arg0, s32 arg1)
{
    if (arg0->unk5F) {
        func_800C3058(arg0->unk5F, arg1);
    }
}

void subaddieaudioloop_entrypoint_2(Actor *arg0)
{
    arg0->unk5F = subaddieaudioloop_entrypoint_3(arg0->unk5F);
}

u8 subaddieaudioloop_entrypoint_3(u8 id)
{
    if (id) {
        func_800C2FDC(id);
        id = 0;
    }
    return id;
}

s32 subaddieaudioloop_entrypoint_4(Actor *arg0, f32 *arg1, s32 arg2, s16 *arg3)
{
    arg0->unk5F = subaddieaudioloop_entrypoint_7(arg0->unk5F, arg1, arg2, arg3, arg0->unk70_0);
    return arg0->unk5F != 0;
}

void subaddieaudioloop_entrypoint_5(Actor *arg0, f32 *arg1, s32 arg2, s32 arg3, s16 *arg4)
{
    f32 sp1C[3];

    if (arg2) {
        func_8010D640(sp1C);
        if (arg3 == -1) {
            arg3 = 3000;
        }
        if ((f32)(arg3 * arg3) < ml_vec3f_distance_sq(sp1C, arg1)) {
            arg2 = 0;
        }
    }
    subaddieaudioloop_entrypoint_4(arg0, arg1, arg2, arg4);
}

u8 subaddieaudioloop_entrypoint_6(u8 id, f32 *arg1, s32 arg2, s32 arg3, s16 *arg4, s32 arg5)
{
    f32 sp24[3];

    if (arg2) {
        func_8010D640(sp24);
        if (arg3 == -1) {
            arg3 = 3000;
        }
        if ((f32)(arg3 * arg3) < ml_vec3f_distance_sq(sp24, arg1)) {
            arg2 = 0;
        }
    }
    return subaddieaudioloop_entrypoint_7(id, arg1, arg2, arg4, arg5);
}

u8 subaddieaudioloop_entrypoint_7(u8 id, f32 *arg1, s32 arg2, s16 *arg3, s32 arg4)
{
    if (arg2) {
        if (id == 0) {
            id = func_800C4350(id, arg1, D_808003C0_subaddieaudioloop);
            func_800C4350(id, arg1, arg3);
        }
        if (id) {
            _subaddieaudioquick_entrypoint_0(id, arg4);
            func_800C4350(id, arg1, NULL);
            func_800C3BDC(id);
        }
    } else if (id) {
        func_800C2FDC(id);
        id = 0;
    }
    return id;
}

f32 subaddieaudioloop_entrypoint_8(Actor *arg0, f32 *arg1, s32 arg2, f32 arg3)
{
    if (arg2) {
        if (arg0->unk5F == 0) {
            arg0->unk5F = func_800C4350(0, arg0->position, D_808003CC_subaddieaudioloop);
            arg3 = 0.7f;
        } else if (func_800D9154(&arg3, 0.7f) && arg0->unk5F) {
            func_800C3BDC(arg0->unk5F);
        }
    } else if (arg0->unk5F) {
        func_800C2FDC(arg0->unk5F);
        arg0->unk5F = 0;
    }
    return arg3;
}
