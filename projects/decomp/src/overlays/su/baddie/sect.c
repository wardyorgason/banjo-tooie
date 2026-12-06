#include "common.h"
#include "gc/mapsects.h"
#include "core2/1EC8070.h"
#include "core2/1ECB0F0.h"
#include "core2/1EE27C0.h"

typedef struct {
    u8 pad0[8];
    s32 unk8;
} SectData;

s32 _gcmapsects_entrypoint_25(void *, s32, f32 *, f32 *, f32 *, s32);
s32 func_801045AC(Actor *, f32 *, f32 *, s32);
u8 *func_800BF704(void);
s32 _gcmapsects_entrypoint_5(s32);
void func_8010381C(Actor *);
void _subaddiefade_entrypoint_2(Actor *);

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/su/baddie/sect/subaddiesect_entrypoint_0.s")
#else
// NONMATCHING: branch-likely polarity (beqzl vs bnezl) and one register (t2 vs t1)
s32 subaddiesect_entrypoint_0(Actor *arg0, s32 arg1, u32 arg2) {
    if (!_gcmapsects_entrypoint_5(arg1)) {
        if ((arg2 & 1) && (arg0->unk70_3)) {
            func_8010381C(arg0);
        }
        if (arg2 & 2) {
            actor_disableCollision(arg0);
        }
        if (arg2 & 4) {
            func_8010A624(arg0);
        }
        if (arg2 & 8) {
            *(u8 *)((u8 *)arg0 + 0x65) &= ~1;
        }
        return 0;
    }
    if (arg2 & 2) {
        actor_enableCollision(arg0);
    }
    if (arg2 & 4) {
        func_8010A63C(arg0);
    }
    if (arg2 & 8) {
        if ((arg2 & 0x10) && !(*(u16 *)((u8 *)arg0 + 0x64) & 1)) {
            _subaddiefade_entrypoint_2(arg0);
        }
        *(u8 *)((u8 *)arg0 + 0x65) |= 1;
    }
    return 1;
}
#endif

s32 subaddiesect_entrypoint_1(Actor *arg0) {
    return _gcmapsects_entrypoint_4(&arg0->position[0]);
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/su/baddie/sect/subaddiesect_entrypoint_2.s")
#else
// NONMATCHING: `sect` register (v1 vs t0), one spill slot (0x2C vs 0x28), tail return shape
s32 subaddiesect_entrypoint_2(Actor *arg0, s32 arg1, s32 arg2) {
    f32 sp5C[3];
    f32 sp50[3];
    f32 sp44[3];
    SectData *sect;
    f32 sp34[3];
    s32 ret;

    ml_vec3f_copy(sp5C, &arg0->position[0]);
    ml_vec3f_copy(sp50, &arg0->position[0]);
    sp5C[1] += 100.0f;
    sp50[1] -= 100.0f;
    sect = (SectData *)_gcmapsects_entrypoint_25(func_800BF704(), arg1, sp5C, sp50, sp44, arg0->unk14);
    ret = 0;
    if (sect != NULL) {
        if (arg2 != 0) {
            arg0->position[1] = sp50[1];
            if (func_800F1B78(sp34, sp44, arg0->rotation[1], 1.0f)) {
                arg0->rotation[0] = sp34[0];
                arg0->rotation[2] = sp34[2];
            }
        }
        func_801045AC(arg0, sp44, sp50, sect->unk8);
        ret = 1;
    }
    return ret;
}
#endif
