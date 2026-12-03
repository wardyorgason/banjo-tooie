#include "ch/transparentfish.h"

/* ---- prototypes needed by this unit ---- */
void* func_800CC63C(s32, s32);
void func_80102924(Actor*, f32);
void func_80102950(Actor*, f32);
s32 func_80102CCC(Actor*);
f32 func_80102D78(Actor*, f32*);
f32 rand_fBounded(f32, f32);
f32 time_getDelta(void);
s32 _subaddieDll_entrypoint_11(Actor*, s32, s32);
f32 _subaddiejoy_entrypoint_3(Actor*);
void func_80102BAC(Actor*, f32, f32, f32);
s32 func_8010BA80(Actor*, s32, s32);
s32 _subaddiesect_entrypoint_1(Actor*);
s32 func_80800EE0_chtransparentfish(s32);
void func_80800B60_chtransparentfish(void);

typedef struct {
    f32 unk0;
    f32 unk4;
    s16 unk8;
    s16 unkA;
    s16 unkC;
    s16 unkE;
} TransparentFishNode;

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/transparentfish/func_80800000_chtransparentfish.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/transparentfish/func_80800204_chtransparentfish.s")

void func_808002B8_chtransparentfish(Actor* arg0) {
    if (!flag_getValue(FLAG3_9F4_UNK)) {
        flag_setValueTrue(FLAG3_9F4_UNK);
        func_80800B60_chtransparentfish();
    }
    arg0->unk6C_0 = func_80800EE0_chtransparentfish(arg0->unk6C_21);
    *(f32*)((u8*)arg0 + 0x24) = 150.0f;
    *(f32*)((u8*)arg0 + 0x34) = 150.0f;
    *(f32*)((u8*)arg0 + 0x2C) = (f32)_subaddiesect_entrypoint_1(arg0);
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/transparentfish/func_80800348_chtransparentfish.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/transparentfish/func_80800690_chtransparentfish.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/transparentfish/func_8080078C_chtransparentfish.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/transparentfish/func_80800AC4_chtransparentfish.s")

void func_80800B30_chtransparentfish(s32 arg0)
{
    flag_setValueFalse(FLAG3_9F4_UNK);
}

extern ActorData D_80801098_chtransparentfish;
ActorData* chtransparentfish_entrypoint_0()
{
    return &D_80801098_chtransparentfish;
}
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/transparentfish/func_80800B60_chtransparentfish.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/transparentfish/func_80800E10_chtransparentfish.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/transparentfish/func_80800EE0_chtransparentfish.s")
