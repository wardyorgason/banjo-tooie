#include "common.h"

extern void *actor_getAdditionalMem(void *, void *);
extern void func_80100074(void *, void *, s32);

void suflamefx_entrypoint_0(void *arg0, void *arg1, s32 arg2, s16 arg3) {
    void *temp_v0;

    func_80100074(arg0, arg1, (arg2 * 0x30) + 0x20);
    temp_v0 = actor_getAdditionalMem(arg0, arg1);
    *(s16 *)((u8 *)temp_v0 + 0x18) = arg3;
    *((u8 *)temp_v0 + 0x1B) = (s8)arg2;
}

extern void func_80100074(void *, void *, s32);

void suflamefx_entrypoint_1(void *arg0, void *arg1) {
    func_80100074(arg0, arg1, 0);
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/su/flamefx/suflamefx_entrypoint_2.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/su/flamefx/suflamefx_entrypoint_3.s")

void suflamefx_entrypoint_4(void *arg0) {
    *((u8 *)arg0 + 0x1C) = 1;
}

void suflamefx_entrypoint_5(void *arg0, f32 arg1, f32 arg2) {
    *(s16 *)((u8 *)arg0 + 0xC) = (s16)(s32)arg1;
    *(s16 *)((u8 *)arg0 + 0xE) = (s16)(s32)arg2;
}

void suflamefx_entrypoint_6(void *arg0, f32 arg1) {
    *(f32 *)((u8 *)arg0 + 0x14) = arg1;
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/su/flamefx/suflamefx_entrypoint_7.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/su/flamefx/func_80800428_suflamefx.s")
