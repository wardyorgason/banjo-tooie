#include "common.h"

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/in/drv_lights/indrv_lights_entrypoint_0.s")
#else
// NONMATCHING: frame is 0x68 in the original (0x58 here), so stack slots differ; jump table label
#include "core2/1EA1DA0.h"
#include "core2/1EB57A0.h"
#include "core2/1EDFED0.h"

extern void _sulights_entrypoint_1(s32 id, s32 *arg1, f32 arg2);
extern void _sulights_entrypoint_3(s32 id, f32 *arg1, f32 arg2);

void indrv_lights_entrypoint_0(u32 arg0, s32 arg1, s32 arg2)
{
    s32 sp54[3];
    s32 sp48[3];
    f32 sp40[2];
    f32 sp38[2];
    f32 sp24[3];
    Actor *actor;

    switch ((u16)arg0) {
    case 0:
        sp54[0] = (arg1 & 0xFF000000) >> 24;
        sp54[1] = (arg1 & 0xFF0000) >> 16;
        sp54[2] = (arg1 & 0xFF00) >> 8;
        _sulights_entrypoint_1((arg0 & 0xFFFF0000) >> 16, sp54, (f32)arg2 * 0.00390625f);
        break;
    case 5:
        sp48[0] = (arg1 & 0xFF000000) >> 24;
        sp48[1] = (arg1 & 0xFF0000) >> 16;
        sp48[2] = (arg1 & 0xFF00) >> 8;
        func_800C8E84((arg0 & 0xFFFF0000) >> 16, (u32 *)sp48);
        break;
    case 1:
        func_800C8FE0((arg0 & 0xFFFF0000) >> 16, 1);
        break;
    case 2:
        func_800C8FE0((arg0 & 0xFFFF0000) >> 16, 0);
        break;
    case 3:
        sp40[0] = (f32)(u32)(arg2 & 0xFFFF);
        sp40[1] = (f32)(u32)(arg1 & 0xFFFF);
        _sulights_entrypoint_3((arg0 & 0xFFFF0000) >> 16, sp40, (f32)arg2 * 0.00390625f);
        break;
    case 4:
        sp38[0] = (f32)(u32)(arg2 & 0xFFFF);
        sp38[1] = (f32)(u32)(arg1 & 0xFFFF);
        func_800C8D4C((arg0 & 0xFFFF0000) >> 16, sp38);
        break;
    case 6:
        actor = func_80106790((Unk80132ED0 *)arg1);
        if (!actor->unk7C_12 || arg2 == -1) {
            func_800C8CB8((arg0 & 0xFFFF0000) >> 16, actor->position);
        } else {
            func_800DBEFC((UNKfunc_800DBEB0_ARG0 *)((Unk80132ED0 *)arg1)->unk4, arg2, sp24);
            func_800C8CB8((arg0 & 0xFFFF0000) >> 16, sp24);
        }
        break;
    }
}
#endif
