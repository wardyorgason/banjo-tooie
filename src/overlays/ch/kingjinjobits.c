#include "common.h"
#include "core2/1EC3810.h"
#include "core2/1ECE0B0.h"
#include "core2/1EC8070.h"
#include "core2/1ECA640.h"
#include "core2/1EDFED0.h"

void func_80800744_chkingjinjobits(Actor*, s32, s32);
s32 func_8080029C_chkingjinjobits(Actor*, s32, s32);
void func_80800354_chkingjinjobits(Actor*);
void _capod_entrypoint_3(u32);
void actor_mark_delete(Actor*);
void _glcutDll_entrypoint_6(u32, u32);

extern ActorData D_80800A80_chkingjinjobits;
ActorData* chkingjinjobits_entrypoint_0()
{
    return &D_80800A80_chkingjinjobits;
}
void func_8080000C_chkingjinjobits(s32 arg0) 
{
}
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/kingjinjobits/func_80800014_chkingjinjobits.s")

s32 func_8080029C_chkingjinjobits(Actor *arg0, s32 arg1, s32 arg2) {
    switch (arg1) {
    case 0x95:
        func_80800354_chkingjinjobits(arg0);
        break;
    case 0x2E:
        func_80800744_chkingjinjobits(arg0, ((s16 *)&arg2)[0], ((s16 *)&arg2)[1]);
        break;
    case 0x32:
        arg0->unk64_20 = 1;
        func_800F82D4(character_getActiveIndex(), 1);
        break;
    case 0xB:
        if (map_getCurrent() == 0x14F) {
            actor_mark_delete(arg0);
        }
        return 3;
    default:
        return 0;
    }
    return 1;
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/kingjinjobits/func_80800354_chkingjinjobits.s")

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/kingjinjobits/func_80800744_chkingjinjobits.s")
#else
// NONMATCHING: register numbers only (t6/t7 vs t7/t8 in the 0x154C case)
void func_80800744_chkingjinjobits(Actor *arg0, s32 arg1, s32 arg2) {
    switch (arg1) {
    case 0x1536:
        _glcutDll_entrypoint_6(0x142, 0x66);
        break;
    case 0x154C:
        *(u8 *)((u8 *)arg0 + 0x65) |= 8;
        break;
    case 0x14D7:
        _capod_entrypoint_3(0);
        actor_mark_delete(arg0);
        break;
    }
}
#endif

typedef struct {
    s16 ob[3];
    u16 flag;
    s16 tc[2];
    u8 cn[4];
} KingjinjoVtx;

extern f32 D_80800AC8_chkingjinjobits[3];

void chkingjinjobits_entrypoint_1(Actor *arg0, KingjinjoVtx *arg1, KingjinjoVtx *arg2, s32 arg3, Unk80132ED0 *arg4) {
    Actor *actor;
    f32 lim;
    f32 dist;
    f32 sp70[3];
    KingjinjoVtx *end;
    s32 pad;

    actor = func_80106790(arg4);
    if (actor->unk6C_0 != 0) {
        lim = func_800F12D4(actor->unk58, 0.0f, 12.0f, 10.0f, 3000.0f);
    } else {
        lim = func_800F12D4(actor->unk58, 0.0f, 12.0f, 3000.0f, 10.0f);
    }
    for (end = arg1 + arg3; arg1 < end; arg1++, arg2++) {
        ml_vec3s_to_vec3f(sp70, arg1->ob);
        dist = ml_vec3f_distance(sp70, D_80800AC8_chkingjinjobits);
        if (dist < lim) {
            arg2->cn[3] = 0;
        } else if (lim + 200.0f < dist) {
            arg2->cn[3] = 0xFF;
        } else {
            arg2->cn[3] = ml_map_f(dist - lim, 0.0f, 200.0f, 0, 255.0f);
        }
    }
}
