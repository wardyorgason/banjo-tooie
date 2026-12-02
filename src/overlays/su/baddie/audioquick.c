#include "common.h"
#include "core2/1E9A960.h"
#include "core2/1EDB4D0.h"

extern s16 D_808001D0_subaddieaudioquick[];

void subaddieaudioquick_entrypoint_0(u8 arg0, s32 arg1)
{
    if (arg1) {
        func_800C3418(arg0, 1);
        func_800C32C4(arg0, 0x40);
    } else {
        func_800C3418(arg0, 2);
    }
}

u8 subaddieaudioquick_entrypoint_1(Actor *arg0, f32 *arg1)
{
    u8 id = func_800C4350(0, arg1, D_808001D0_subaddieaudioquick);

    subaddieaudioquick_entrypoint_0(id, arg0->unk70_0);
    return id;
}

void subaddieaudioquick_entrypoint_2(Actor *arg0, f32 *arg1, s16 *arg2)
{
    u8 id = subaddieaudioquick_entrypoint_1(arg0, arg1);

    func_800C4350(id, arg1, arg2);
    func_800C3BDC(id);
}

s32 subaddieaudioquick_entrypoint_3(Actor *arg0, f32 *arg1, s16 *arg2, f32 arg3)
{
    if (func_80101E14(arg0, arg3)) {
        subaddieaudioquick_entrypoint_2(arg0, arg1, arg2);
        return 1;
    }
    return 0;
}

s32 subaddieaudioquick_entrypoint_4(Actor *arg0, f32 *arg1, s16 *arg2, f32 *arg3)
{
    for (; *arg3 != -1.0f; arg3++) {
        if (func_80101E14(arg0, *arg3)) {
            subaddieaudioquick_entrypoint_2(arg0, arg1, arg2);
            return 1;
        }
    }
    return 0;
}
