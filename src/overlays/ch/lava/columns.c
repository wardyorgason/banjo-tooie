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

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/lava/columns/func_80800044_chlavacolumns.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/lava/columns/func_8080014C_chlavacolumns.s")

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
