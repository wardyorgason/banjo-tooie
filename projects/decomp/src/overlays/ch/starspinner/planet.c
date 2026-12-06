#include "common.h"
#include "core2/1EB3750.h"
#include "core2/1EB2840.h"
#include "core2/1ECA640.h"
#include "core1/1E2B200.h"
#include "gl/cutDll.h"
#include "su/baddiefade.h"
#include "core2/1EE27C0.h"
#include "core2/1EC3810.h"
#include "core2/1EE1510.h"
#include "su/baddieaudioloop.h"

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
extern u32 D_808002F0_chstarspinnerplanet;

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/starspinner/planet/func_80800018_chstarspinnerplanet.s")
#else
// NONMATCHING: add.s operand order commuted ($f10,$f8 vs $f8,$f10) at the two ml_normalizeAngle_f calls
void func_80800018_chstarspinnerplanet(Actor *arg0) {
    f32 sp1C;
    f32 temp_f0;
    u32 v;

    if (flag_getValue(0) != 0) {
        sp1C = time_getDelta();
        temp_f0 = func_800F15F8(((f32 *)arg0)[0x2C / 4], 20.0f, 0.5f);
        ((f32 *)arg0)[0x2C / 4] = temp_f0;
        ((f32 *)arg0)[0x28 / 4] = func_800F15F8(((f32 *)arg0)[0x28 / 4], 40.0f, 0.8f);
        ((f32 *)arg0)[0x48 / 4] = ml_normalizeAngle_f(((f32 *)arg0)[0x2C / 4] * sp1C + ((f32 *)arg0)[0x48 / 4]);
        ((f32 *)arg0)[0x44 / 4] = ml_normalizeAngle_f(((f32 *)arg0)[0x28 / 4] * sp1C + ((f32 *)arg0)[0x44 / 4]);
    }
    v = flag_getValue(0);
    _subaddieaudioloop_entrypoint_4(arg0, (f32 *)((u8 *)arg0 + 4), v, &D_808002F0_chstarspinnerplanet);
}
#endif

void func_808000E4_chstarspinnerplanet(Actor *arg0) {
    if ((flag_getValue(0xEA) != 0) || (_glcutDll_entrypoint_20() != 0)) {
        flag_setValueTrue(0);
    }
    func_80108A30(0x335, (s32 *)arg0->position, 0.0f, 0x32);
    if (map_getCurrent() != 0xE6) {
        func_8010A624(arg0);
    }
    _subaddiefade_entrypoint_12(arg0, 0xA0, 0xA0, 0xA0);
}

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

void func_808001E8_chstarspinnerplanet(Actor *arg0) {
    if ((flag_getValue(0xEA) != 0) || (_glcutDll_entrypoint_20() != 0)) {
        flag_setValueTrue(0);
    }
    if (map_getCurrent() != 0xE6) {
        func_8010A624(arg0);
    }
    _subaddiefade_entrypoint_12(arg0, 0xA0, 0xA0, 0xA0);
}
