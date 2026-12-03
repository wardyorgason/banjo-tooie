#include "common.h"

#include "core1/1E29B60.h"
#include "core2/1E93440.h"
#include "core2/1ED8C80.h"

extern s32 D_808009C0_chpowerhut;

s32 _chmumbopad_entrypoint_0(s32);
void _sumumbofx_entrypoint_0(void*, s32, s32, s32);
void _sumumbofx_entrypoint_2(void*);
void _sumumbofx_entrypoint_15(void*, f32);
void _sumumbofx_entrypoint_20(void*, f32);
void _sumumbofx_entrypoint_24(void*, f32);

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/powerhut/chpowerhut_entrypoint_0.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/powerhut/chpowerhut_entrypoint_1.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/powerhut/chpowerhut_entrypoint_2.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/powerhut/chpowerhut_entrypoint_3.s")

void func_80800400_chpowerhut(Actor *arg0) {
    void *mem;

    _sumumbofx_entrypoint_0(arg0, 1, 0x14, (s16)_chmumbopad_entrypoint_0(3));
    mem = actor_getAdditionalMem(arg0, 1);
    _sumumbofx_entrypoint_2(mem);
    _sumumbofx_entrypoint_24(mem, 2.25f);
    _sumumbofx_entrypoint_15(mem, 3.0f);
    _sumumbofx_entrypoint_20(mem, 3.0f);
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/powerhut/func_8080047C_chpowerhut.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/powerhut/func_808005F4_chpowerhut.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/powerhut/func_80800698_chpowerhut.s")

void func_80800870_chpowerhut(s32 *arg0) {
    f32 *p;

    if (func_8001210C(3) == 0) {
        p = (f32 *)(arg0 + 6);
        func_800BBCB8(p, p, 1.0f, 2, &D_808009C0_chpowerhut);
    }
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/powerhut/chpowerhut_entrypoint_4.s")
#else
// NONMATCHING: ret kept in $v1 and mem in $v0 (original the reverse), so an extra
// `move v0,v1` and sub.s moved after `move v1,zero`.
s32 chpowerhut_entrypoint_4(s32 arg0, f32 arg1, f32 *arg2) {
    s32 ret;
    void *mem;

    mem = actor_getAdditionalMem(arg0, 0);
    ret = 0;
    if (arg1 < arg2[2] - ((f32 *)mem)[1]) {
        ret = 1;
    }
    if (ret) {
        ret = 0;
        if (((f32 *)mem)[2] <= arg1) {
            ret = 1;
        }
    }
    return ret;
}
#endif
