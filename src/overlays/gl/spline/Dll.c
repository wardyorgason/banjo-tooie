#include "common.h"

typedef struct {
    s16 id;
    s16 val;
} GlSplineTable;

typedef struct {
    u8 pad0[4];
    u32 unk4;
    u32 unk8;
    u32 unkC;
} GlSplineUnk;

typedef struct {
    u8 pad0[0x184];
    s16 unk184;
    s16 unk186;
    s32 unk188;
    u8 pad18C[0x10];
    s32 unk19C;
    s32 unk1A0;
    s32 unk1A4;
} GlSplineFindUnk;

extern u8 D_8012762C;
extern GlSplineTable D_80800FC8_glsplineDll[];
s32 _gspropctrl_entrypoint_6(void *);
s16 *func_8001B798(s16);
void func_8001B754(s16);
void *heap_alloc(s32);
void heap_free(void *);
void *asset_load(s32);

s32 func_80800000_glsplineDll(s32 *arg0, s32 *arg1, s32 *arg2, s32 *arg3,
                              s32 *arg4, s32 *arg5, s32 *arg6, GlSplineUnk *arg7) {
    u32 v;

    v = arg7->unk4;
    if (!(v & 1)) {
        if (((v << 25) >> 26) == 0xB) {
            *arg0 = (u32)(arg7->unk8 << 22) >> 31;
            *arg1 = ((u8 *)arg7)[0xA] & 1;
            *arg2 = (u32)(arg7->unkC << 18) >> 22;
            *arg3 = (u32)(arg7->unk8 << 18) >> 31;
            *arg4 = arg7->unkC >> 23;
            *arg5 = (u32)(arg7->unkC << 9) >> 23;
            *arg6 = _gspropctrl_entrypoint_6(arg7);
            return 1;
        }
    }
    return 0;
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/gl/spline/Dll/glsplineDll_entrypoint_0.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/gl/spline/Dll/func_80800C70_glsplineDll.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/gl/spline/Dll/glsplineDll_entrypoint_1.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/gl/spline/Dll/glsplineDll_entrypoint_2.s")
