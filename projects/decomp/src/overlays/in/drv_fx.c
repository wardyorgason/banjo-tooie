#include "common.h"

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/in/drv_fx/func_80800000_indrv_fx.s")
#else
// NONMATCHING: the -1 compare constant is materialised in at instead of v0
#include "core2/1EB57A0.h"
#include "core2/1E93440.h"
#include "core2/1EC8070.h"
#include "core2/1EDFED0.h"

void func_80800000_indrv_fx(Unk80132ED0 *arg0, s32 arg1, f32 arg2, s32 arg3, s32 *arg4)
{
    f32 sp24[3];

    if (func_80106790(arg0)->unk7C_12 || arg1 == -1) {
        if (arg1 != -1) {
            func_800DBEFC((UNKfunc_800DBEB0_ARG0 *)arg0->unk4, arg1, sp24);
        } else {
            ml_vec3s_to_vec3f(sp24, &arg0->unk0->unk4);
        }
        func_800BBCB8(sp24, sp24, arg2, arg3, arg4);
    }
}
#endif

extern s32 D_808005B0_indrv_fx[];
extern s32 D_80800608_indrv_fx[];
extern s32 D_80800648_indrv_fx[];
extern s32 D_80800684_indrv_fx[];
extern s32 D_808006E4_indrv_fx[];
extern s32 D_80800720_indrv_fx[];
extern s32 D_80800780_indrv_fx[];
extern s32 D_808007E0_indrv_fx[];
extern s32 D_80800818_indrv_fx[];
extern s32 D_80800870_indrv_fx[];
extern s32 D_808008C0_indrv_fx[];
extern s32 D_80800920_indrv_fx[];
extern s32 D_80800964_indrv_fx[];
extern s32 D_808009A8_indrv_fx[];
extern s32 D_808009F4_indrv_fx[];
extern s32 D_80800A4C_indrv_fx[];
extern s32 D_80800AA4_indrv_fx[];
extern s32 D_80800AFC_indrv_fx[];
extern s32 D_80800B2C_indrv_fx[];
extern s32 D_80800B5C_indrv_fx[];
extern s32 D_80800BA0_indrv_fx[];
extern s32 D_80800BE8_indrv_fx[];
extern s32 D_80800C3C_indrv_fx[];
extern s32 D_80800CA4_indrv_fx[];
extern s32 D_80800CF0_indrv_fx[];
extern s32 D_80800D30_indrv_fx[];
extern s32 D_80800D6C_indrv_fx[];
extern s32 D_80800DBC_indrv_fx[];
extern s32 D_80800E0C_indrv_fx[];
extern s32 D_80800E5C_indrv_fx[];
extern s32 D_80800EAC_indrv_fx[];

void func_80800000_indrv_fx(Unk80132ED0 *arg0, s32 arg1, f32 arg2, s32 arg3, s32 *arg4);

void indrv_fx_entrypoint_0(Unk80132ED0 *arg0, s32 arg1, s32 arg2)
{
    switch (arg1) {
    case 0:
        func_80800000_indrv_fx(arg0, arg2, 1.0f, 2, D_808005B0_indrv_fx);
        break;
    case 1:
        func_80800000_indrv_fx(arg0, arg2, 1.0f, 5, D_80800608_indrv_fx);
        break;
    case 2:
        func_80800000_indrv_fx(arg0, arg2, 1.0f, 5, D_80800648_indrv_fx);
        break;
    case 3:
        func_80800000_indrv_fx(arg0, arg2, 1.0f, 1, D_80800684_indrv_fx);
        break;
    case 4:
        func_80800000_indrv_fx(arg0, arg2, 1.0f, 4, D_808006E4_indrv_fx);
        break;
    case 5:
        func_80800000_indrv_fx(arg0, arg2, 1.0f, 1, D_80800720_indrv_fx);
        break;
    case 10:
        func_80800000_indrv_fx(arg0, arg2, 1.0f, 1, D_80800780_indrv_fx);
        break;
    case 6:
        func_80800000_indrv_fx(arg0, arg2, 1.0f, 3, D_808007E0_indrv_fx);
        break;
    case 7:
        func_80800000_indrv_fx(arg0, arg2, 1.0f, 6, D_80800818_indrv_fx);
        break;
    case 8:
        func_80800000_indrv_fx(arg0, arg2, 1.0f, 0x20, D_80800870_indrv_fx);
        break;
    case 9:
        func_80800000_indrv_fx(arg0, arg2, 1.0f, 1, D_808008C0_indrv_fx);
        break;
    case 11:
        func_80800000_indrv_fx(arg0, arg2, 1.0f, 1, D_80800920_indrv_fx);
        break;
    case 12:
        func_80800000_indrv_fx(arg0, arg2, 1.0f, 1, D_80800964_indrv_fx);
        break;
    case 13:
        func_80800000_indrv_fx(arg0, arg2, 1.0f, 1, D_808009A8_indrv_fx);
        break;
    case 14:
        func_80800000_indrv_fx(arg0, arg2, 1.0f, 2, D_808009F4_indrv_fx);
        break;
    case 15:
        func_80800000_indrv_fx(arg0, arg2, 1.0f, 2, D_80800A4C_indrv_fx);
        break;
    case 16:
        func_80800000_indrv_fx(arg0, arg2, 1.0f, 3, D_80800AA4_indrv_fx);
        break;
    case 17:
        func_80800000_indrv_fx(arg0, arg2, 1.0f, 1, D_80800AFC_indrv_fx);
        break;
    case 18:
        func_80800000_indrv_fx(arg0, arg2, 1.0f, 1, D_80800B2C_indrv_fx);
        break;
    case 19:
        func_80800000_indrv_fx(arg0, arg2, 1.0f, 1, D_80800B5C_indrv_fx);
        break;
    case 20:
        func_80800000_indrv_fx(arg0, arg2, 1.0f, 0x1E, D_80800BA0_indrv_fx);
        break;
    case 21:
        func_80800000_indrv_fx(arg0, arg2, 1.0f, 6, D_80800BE8_indrv_fx);
        break;
    case 22:
        func_80800000_indrv_fx(arg0, arg2, 1.0f, 1, D_80800C3C_indrv_fx);
        break;
    case 23:
        func_80800000_indrv_fx(arg0, arg2, 1.0f, 1, D_80800CA4_indrv_fx);
        break;
    case 24:
        func_80800000_indrv_fx(arg0, arg2, 1.0f, 0x20, D_80800CF0_indrv_fx);
        break;
    case 25:
        func_80800000_indrv_fx(arg0, arg2, 1.0f, 1, D_80800D30_indrv_fx);
        break;
    case 26:
        func_80800000_indrv_fx(arg0, arg2, 1.0f, 0x20, D_80800D6C_indrv_fx);
        break;
    case 27:
        func_80800000_indrv_fx(arg0, arg2, 1.0f, 0x20, D_80800DBC_indrv_fx);
        break;
    case 28:
        func_80800000_indrv_fx(arg0, arg2, 1.0f, 0x20, D_80800E0C_indrv_fx);
        break;
    case 29:
        func_80800000_indrv_fx(arg0, arg2, 1.0f, 0x20, D_80800E5C_indrv_fx);
        break;
    case 30:
        func_80800000_indrv_fx(arg0, arg2, 1.0f, 0x20, D_80800EAC_indrv_fx);
        break;
    }
}
