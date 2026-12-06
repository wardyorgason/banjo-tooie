#include "common.h"
#include "maps.h"
#include "gameflags.h"

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/su/templeboss/sutempleboss_entrypoint_0.s")
#else
// NONMATCHING: register numbers, stack slot offsets of the three locals (sp+0x30/0x24/0x20 vs sp+0x3C/0x30/0x28) and the order the compiler laid out the case blocks
extern s16 *_gccubesearch_entrypoint_15(s32, s32, f32 *);
extern s32 character_getActiveIndex(void);
extern s32 func_800F4BE4(s32);
extern MapId map_getCurrent(void);
extern s32 flag_getValue(GameFlag);
extern void flag_setValue(GameFlag, s32);
extern void ml_vec3s_to_vec3f(f32 *, s16 *);
extern f32 ml_vec3f_distance_sq(f32 *, f32 *);
extern s32 collectable_isCollected(s32, s32);

void sutempleboss_entrypoint_0(s16 *arg0, s32 *arg1, s32 *arg2)
{
    f32 sp30[3];
    f32 sp24[3];
    s16 *prop;
    f32 d1;
    s32 sel;
    s32 res;

    if (func_800F4BE4(character_getActiveIndex()) == 0) {
        *arg2 = 0;
        *arg1 = 0;
        return;
    }
    switch (map_getCurrent()) {
        case 0x177:
            *arg1 = 0x178;
            if (flag_getValue(0x9D2) != 0) {
                *arg2 = 2;
            } else {
                *arg2 = 1;
            }
            break;
        case 0x178:
            ml_vec3s_to_vec3f(sp30, arg0);
            prop = _gccubesearch_entrypoint_15(1, 0, sp30);
            ml_vec3s_to_vec3f(sp24, prop);
            d1 = ml_vec3f_distance_sq(sp30, sp24);
            prop = _gccubesearch_entrypoint_15(2, 0, sp30);
            ml_vec3s_to_vec3f(sp24, prop);
            if (d1 < ml_vec3f_distance_sq(sp30, sp24)) {
                sel = 0;
            } else {
                sel = 1;
            }
            if (collectable_isCollected(2, 1) != 0) {
                if (flag_getValue(0x9D2) != 0) {
                    res = sel ^ 1;
                } else {
                    res = sel;
                }
            } else {
                res = 0;
                flag_setValue(0x9D2, sel);
            }
            if (res != 0) {
                *arg1 = 0x17A;
            } else {
                *arg1 = 0x177;
            }
            *arg2 = 1;
            break;
        case 0x17A:
            *arg1 = 0x178;
            if (flag_getValue(0x9D2) != 0) {
                *arg2 = 1;
            } else {
                *arg2 = 2;
            }
            break;
    }
}
#endif
