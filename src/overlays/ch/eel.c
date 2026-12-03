#include "common.h"

/* ---- prototypes needed by this unit ---- */
void* actor_getAdditionalMem(Actor*, u32);
void ml_vec3f_copy(f32*, f32*);
void ml_vec3f_add(f32*, f32*);
f32 ml_vec3f_distance_sq(f32*, f32*);
void func_800EEC30(f32*, f32, f32, f32);
f32 func_800F1DCC(f32, f32);
int position_isWithinRangeOf(f32*, f32, f32[3]);
s32 func_800CC338(f32*, s32, s32);
void* func_800CC63C(s32, s32);
void func_800C8B84(s32);
void func_800C8CB8(s32, f32*);
s32 func_800C8A98(void);
void func_800C8E54(s32, f32, f32);
void func_800C8FB0(s32, u32, u32, u32);
void func_80102B6C(Actor*, f32);
void func_80102B2C(Actor*, f32);
s32 func_8010B990(Actor*, s32);
void func_800DF744(s32, s32);
void func_800DF5D8(u32, u32, u32, s32);
void func_80101010(f32*);
s32 func_801015D0(Actor*);
s32 activePlayer_getTransformation(void);
void func_800904C8(s32);
void func_80090460(s32, s32);
void _subaddieaudioquick_entrypoint_2(Actor*, f32[3], s32*);
s32 _subaddieaudioloop_entrypoint_4(Actor*, f32*, u32, u32*);
s32 _subaddiejoy_entrypoint_6(Actor*, s32);
f32 rand_f(void);
f32 rand_fBounded(f32, f32);
f32 time_getDelta(void);
s32 actor_disableCollision(Actor*);
s32 actor_enableCollision(Actor*);
u32 actor_getCollision(Actor*);
s32 func_800B53A4(s32);
void func_800DBEFC(s32, s32, f32*);
s32 func_800BABB8(s32, f32*, f32*, f32, s32*);
void func_800BA3FC(s32, s32);
void func_800BA1D0(s32, f32*, f32*, s32);
void func_80800000_cheel(Actor*);
void func_80801200_cheel(Actor*, s32);

extern s32 D_808015DC_cheel[];
extern s32 D_808015F4_cheel[];
extern s32 D_80801608_cheel[];
extern s32 D_80801638_cheel[];

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/eel/func_80800000_cheel.s")

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/eel/func_808000B4_cheel.s")
#else
// NONMATCHING: only difference is which temp registers hold the two flag bytes (t7/t0 vs t6/t8)
void func_808000B4_cheel(Actor* arg0)
{
    func_80800000_cheel(arg0);
    *(f32*)((u8*)arg0 + 0x34) = 0.0f;
    func_80801200_cheel(arg0, 1);
    ml_vec3f_copy((f32*)((u8*)arg0 + 0x28), arg0->position);
    *(f32*)((u8*)arg0 + 0x24) = arg0->scale * 1000.0f;
    *(u8*)((u8*)arg0 + 0x73) |= 1;
    *(u8*)((u8*)arg0 + 0x64) |= 2;
}
#endif

typedef struct {
    /* 0x00 */ u8 pad0[0xDC];
    /* 0xDC */ s32 unkDC;
} ChEelMem;

void func_80800128_cheel(Actor* arg0)
{
    ChEelMem* mem;

    mem = actor_getAdditionalMem(arg0, 0);
    if (mem->unkDC != 0) {
        func_800C8B84(mem->unkDC);
        mem->unkDC = 0;
    }
}

void func_80800168_cheel(Actor* arg0)
{
    if (arg0->unk64_29) {
        func_80102B6C(arg0, 8.0f);
        func_80102B2C(arg0, 4.0f);
    } else {
        func_80102B6C(arg0, 5.0f);
        func_80102B2C(arg0, 3.0f);
    }
    if ((func_8010B990(arg0, 0x500006) & 0x24) && (arg0->unk70_10 != 2)) {
        func_80801200_cheel(arg0, 2);
    }
}

typedef struct {
    /* 0x72 */ u16 pad0 : 6;
    /* 0x72 */ u16 unk70_4 : 6;
    /* 0x72 */ u16 pad2 : 4;
} ChEelStateBits;

s32 func_8080020C_cheel(Actor* arg0)
{
    f32 sp24[3];
    s32 ret;

    func_800EEC30(sp24, arg0->rotation[0], arg0->rotation[1], 200.0f);
    ml_vec3f_add(sp24, arg0->position);
    ret = func_800CC338(sp24, arg0->unk70_25 - 1, arg0->unk70_4 - 1);
    if (ret != -1) {
        ((ChEelStateBits*)((u8*)arg0 + 0x72))->unk70_4 = ret + 1;
        return 1;
    }
    return 0;
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/eel/func_808002A0_cheel.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/eel/func_8080031C_cheel.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/eel/func_80800D60_cheel.s")

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/eel/func_80801120_cheel.s")
#else
// NONMATCHING: bc1tl (store in delay slot) vs bc1fl+extra b; flag temp in v0 vs t8
void func_80801120_cheel(Actor* arg0)
{
    f32* node;
    f32 dist;
    s32 b;

    node = func_800CC63C(arg0->unk70_25 - 1, arg0->unk70_4 - 1);
    if (node[1] + (f32)(s16)*((u16*)((u8*)node + 0xE)) <= arg0->position[1]) {
        *(f32*)((u8*)arg0 + 0x1C) = node[1];
    } else if (arg0->position[1] <= node[1] - (f32)(s16)*((u16*)((u8*)node + 0xE))) {
        *(f32*)((u8*)arg0 + 0x1C) = node[1];
    }
    dist = ml_vec3f_distance_sq(arg0->position, node);
    b = 0;
    if (dist == 0.0f) {
        b = 1;
    }
    if ((f32)b < *(f32*)((u8*)node + 0x10)) {
        *(f32*)((u8*)arg0 + 0x18) = node[0];
        *(f32*)((u8*)arg0 + 0x20) = node[2];
    }
}
#endif

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/eel/func_80801200_cheel.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/eel/func_80801330_cheel.s")

extern ActorData D_80801644_cheel;
ActorData* cheel_entrypoint_0()
{
    return &D_80801644_cheel;
}
