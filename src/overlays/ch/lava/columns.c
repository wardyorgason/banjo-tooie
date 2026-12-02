#include "common.h"

extern void func_80103014(void *);
extern void func_80800200_chlavacolumns(void *, f32);
extern void ml_vec3f_clear(void *);

void func_80800000_chlavacolumns(void *arg0) {
    func_80800200_chlavacolumns(arg0, -400.0f);
    ml_vec3f_clear((u8 *)arg0 + 4);
    *(f32 *)((u8 *)arg0 + 8) = -400.0f;
    func_80103014(arg0);
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/lava/columns/func_80800044_chlavacolumns.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/lava/columns/func_8080014C_chlavacolumns.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/lava/columns/func_80800200_chlavacolumns.s")

extern ActorData D_80800260_chlavacolumns;
ActorData* chlavacolumns_entrypoint_0()
{
    return &D_80800260_chlavacolumns;
}
