#include "common.h"
#include "core2/1ECE0B0.h"
#include "core2/1ECA640.h"
#include "core2/1EC8070.h"
#include "core2/1EB2840.h"
#include "core2/1EB5E70.h"
#include "core2/1EDAEA0.h"
#include "core2/1EDCA30.h"
#include "su/baddieaudioloop.h"

void* actor_getAdditionalMem(Actor*, u32);
s32 func_80100AC4(s32);
void func_800DF818(s32);
void func_800DF660(s32, s32, s32, s32);
void func_800DF720(s32);

typedef struct {
    /* 0x00 */ s32 unk0;
    /* 0x04 */ s16 unk4[7];
} ChFactoryTrashbeltLocal;

extern s32 D_808005C0_chfactorytrashbelt;

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/factory/trashbelt/func_80800000_chfactorytrashbelt.s")
#else
// NONMATCHING: float register allocation and instruction order only
void func_80800000_chfactorytrashbelt(Actor* arg0)
{
    f32 sp3C[3];
    f32 mapped;
    f32 ret;
    f32 speed;
    f32 timer;

    character_getCoords(character_getActiveIndex(), sp3C);
    if (sp3C[0] < 500.0f && sp3C[0] > -500.0f && sp3C[2] < 600.0f && sp3C[2] > -600.0f) {
        if (character_isStable(character_getActiveIndex())) {
            mapped = ml_map_f(sp3C[0], -700.0f, 700.0f, 0.0f, 1.5f);
            ret = func_800138D0(mapped * 360.0f * 7.0f);
            speed = (f32)(arg0->unk74_7) / 70.0f;
            ml_vec3f_assign_value(sp3C, 200.0f / speed, ret * 1.5f * 5.0f, 0.0f);
            func_800F48BC(character_getActiveIndex(), sp3C);
        }
    }
    _subaddieaudioloop_entrypoint_4(arg0, arg0->position, 1, (u32 *)&D_808005C0_chfactorytrashbelt);
    timer = timer_countUp(&arg0->unk58);
    speed = (f32)(arg0->unk74_7) / 70.0f;
    if (speed <= timer) {
        arg0->unk58 -= speed;
    }
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/factory/trashbelt/func_808001EC_chfactorytrashbelt.s")
#else
// NONMATCHING: float registers, local vector slots (128/140 vs 148/160) and frame 168 vs 176
typedef struct {
    f32 x;
    f32 y;
    f32 z;
} ChFactoryTrashbeltVec3;

extern ChFactoryTrashbeltVec3 D_808005D4_chfactorytrashbelt;
extern ChFactoryTrashbeltVec3 D_808005E0_chfactorytrashbelt;

void func_808001EC_chfactorytrashbelt(Actor* arg0, GraphicsBuffers* arg1)
{
    ChFactoryTrashbeltLocal* mem;
    ChFactoryTrashbeltVec3 sp80;
    ChFactoryTrashbeltVec3 sp8C;
    f32 speed;
    f32 mapped;
    f32 ang;
    s32 i;

    mem = actor_getAdditionalMem(arg0, 0);
    speed = (f32)(((u32)(*(u16 *)((u8 *)arg0 + 0x76))) >> 7) / 70.0f;
    mapped = ml_map_f(arg0->unk58, 0.0f, speed, 0.0f, 200.0f);
    for (i = 0; i < 7; i++) {
        sp8C = D_808005D4_chfactorytrashbelt;
        sp80 = D_808005E0_chfactorytrashbelt;
        sp8C.x = sp8C.x + ((f32)i * 200.0f + mapped);
        ang = ml_map_f(sp8C.x, -700.0f, 700.0f, 0.0f, 1.0f);
        sp8C.y = func_800138D0(ang * 360.0f * 7.0f) * 1.5f + arg0->position[1];
        sp80.x = func_800138D0(ang * 360.0f * 7.0f);
        mem->unk0 = i;
        func_800DF830(1);
        func_800DF47C(func_801017D0, arg0);
        func_800DE498(arg1, (f32 *)&sp8C, (f32 *)&sp80, 1.0f, NULL, func_8010347C(arg0->unk0));
    }
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/factory/trashbelt/func_8080041C_chfactorytrashbelt.s")
#else
// NONMATCHING: registers, a2 spilled to 0x40 instead of kept in s4, switch block order
s32 func_8080041C_chfactorytrashbelt(Actor* arg0, s32 arg1, void* arg2)
{
    ChFactoryTrashbeltLocal* mem;
    s32 i;
    s16 tex;

    mem = actor_getAdditionalMem(arg0, 0);
    switch (arg1) {
    case 0x1F:
        tex = mem->unk4[mem->unk0];
        func_800DF818(func_80100A74(tex, 0));
        func_800DF660(2, -2, 0, arg0->alpha);
        func_800DF720(func_80100AC4(tex));
        break;
    case 0x29:
        for (i = 0; i < 7; i++) {
            mem->unk4[i] = func_80100D24(arg2, arg0->unk0->unk14, 1, 1, arg0->unk0->unk16, 0);
        }
        break;
    case 0x2A:
        for (i = 0; i < 7; i++) {
            if (mem->unk4[i] != 0) {
                func_80100E18(mem->unk4[i]);
                mem->unk4[i] = 0;
            }
        }
        break;
    case 0x95:
        for (i = 0; i < 7; i++) {
            mem->unk4[i] = 0;
        }
        break;
    default:
        return 0;
    }
    return 1;
}
#endif

extern ActorData D_808005EC_chfactorytrashbelt;
ActorData* chfactorytrashbelt_entrypoint_0()
{
    return &D_808005EC_chfactorytrashbelt;
}
