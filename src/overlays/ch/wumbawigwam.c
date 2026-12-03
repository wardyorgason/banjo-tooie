#include "ch/wumbawigwam.h"

extern ActorData D_8080116C_chwumbawigwam;

void func_80800B9C_chwumbawigwam(s32 arg0, s32 arg1);

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/wumbawigwam/func_80800000_chwumbawigwam.s")
#else
// NONMATCHING: frame 8 bytes small (spills at 0x24/0x2C vs 0x28/0x30-ish) and float literals land in .rodata instead of the overlay's R_ labels
void func_80800000_chwumbawigwam(Actor *arg0) {
    f32 sp2C;
    f32 sp24;
    f32 var_f0;
    f32 var_f2;

    if (map_getCurrent() == MAP_112_TDL_TERRYDACTYLAND) {
        if ((flag_getValue(FLAG_18A_TDL_WIGWAM_ENLARGED) != 0) && (map_getCurrent() == MAP_112_TDL_TERRYDACTYLAND)) {
            arg0->scale = 2.8f;
        } else {
            arg0->scale = 1.0f;
        }
        sp24 = func_80103EAC(arg0);
        if (character_includedInTransformMask(character_getActiveIndex(), 0x40000) != 0) {
            var_f2 = 1.0f;
        } else {
            var_f2 = 0.6f;
        }
        sp2C = var_f2;
        if (character_includedInTransformMask(character_getActiveIndex(), 0x40000) != 0) {
            var_f0 = 40.0f;
        } else {
            var_f0 = arg0->scale * 280.0f;
        }
        if (func_8010C9FC(arg0->position, (s32)(sp2C * sp24), (s32)var_f0, 0) != 0) {
            func_80800B9C_chwumbawigwam((s32)arg0, 2);
        } else {
            func_80800B9C_chwumbawigwam((s32)arg0, 3);
        }
        ml_vec3f_assign_value((f32 *)&arg0->actorData[4], 1.0f, 1.0f, 1.0f);
    }
}
#endif

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/wumbawigwam/func_80800158_chwumbawigwam.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/wumbawigwam/func_80800B9C_chwumbawigwam.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/wumbawigwam/func_80800E04_chwumbawigwam.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/wumbawigwam/func_80800FEC_chwumbawigwam.s")

ActorData* chwumbawigwam_entrypoint_0()
{
    return &D_8080116C_chwumbawigwam;
}
