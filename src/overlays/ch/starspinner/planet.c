#include "common.h"

extern ActorData D_80800260_chstarspinnerplanet;
ActorData* chstarspinnerplanet_entrypoint_0()
{
    return &D_80800260_chstarspinnerplanet;
}
extern ActorData D_808002A8_chstarspinnerplanet;
ActorData* chstarspinnerplanet_entrypoint_1()
{
    return &D_808002A8_chstarspinnerplanet;
}
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/starspinner/planet/func_80800018_chstarspinnerplanet.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/starspinner/planet/func_808000E4_chstarspinnerplanet.s")

extern s32 flag_getValue(s32);
extern f32 func_800F15F8(f32, f32, f32);
extern f32 ml_normalizeAngle_f(f32);
extern f32 time_getDelta(void);

void func_80800170_chstarspinnerplanet(Actor *arg0) {
    f32 sp1C;
    f32 temp_f0;

    if (flag_getValue(0) != 0) {
        sp1C = time_getDelta();
        temp_f0 = func_800F15F8(((f32 *)arg0)[0x2C / 4], 25.0f, 0.6f);
        ((f32 *)arg0)[0x2C / 4] = temp_f0;
        ((f32 *)arg0)[0x48 / 4] = ml_normalizeAngle_f(((f32 *)arg0)[0x48 / 4] - (temp_f0 * sp1C));
    }
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/starspinner/planet/func_808001E8_chstarspinnerplanet.s")
