#include "common.h"

extern ActorData D_80800500_chdiggergroundgen;
ActorData* chdiggergroundgen_entrypoint_0()
{
    return &D_80800500_chdiggergroundgen;
}
extern void* actor_getAdditionalMem(Actor*, u32);
extern void _subaddielink_entrypoint_0(s32*);

void func_8080000C_chdiggergroundgen(Actor* arg0)
{
    _subaddielink_entrypoint_0(actor_getAdditionalMem(arg0, 0));
}

extern s32 _subaddielink_entrypoint_4(s32*);
extern void func_80800118_chdiggergroundgen(Actor*);
extern void func_8080035C_chdiggergroundgen(Actor*);

void func_80800034_chdiggergroundgen(Actor* arg0)
{
    void* temp = actor_getAdditionalMem(arg0, 0);

    switch (arg0->unk70_10) {
    case 1:
        if (!_subaddielink_entrypoint_4(temp)) {
            func_80800118_chdiggergroundgen(arg0);
        }
        break;
    case 2:
        func_8080035C_chdiggergroundgen(arg0);
        break;
    }
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/digger/groundgen/func_808000AC_chdiggergroundgen.s")
#else
// NONMATCHING: original emits 4 extra unreachable instructions after the 0x95 case
extern void _subaddielink_entrypoint_3(s32*);
extern void func_808002C4_chdiggergroundgen(Actor*);

s32 func_808000AC_chdiggergroundgen(Actor* arg0, s32 arg1, s32 arg2)
{
    switch (arg1) {
    default:
        return 0;
    case 0x3D:
        func_808002C4_chdiggergroundgen(arg0);
        break;
    case 0x95:
        _subaddielink_entrypoint_3(actor_getAdditionalMem(arg0, 0));
        break;
    }
    return 1;
}
#endif

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/digger/groundgen/func_80800118_chdiggergroundgen.s")

extern void _subaddielink_entrypoint_1(s32*, s32);
extern void _subaddieaudioquick_entrypoint_2(Actor*, f32*, s32*);
extern f32 rand_fBounded(f32, f32);
extern Actor* func_801084B0(s32, Actor**);
extern void func_80102FDC(Actor*, f32);
extern f32 func_800F1DF4(f32*, f32*);
extern s32 D_80800548_chdiggergroundgen;

typedef struct {
    u8 pad[0x48];
    f32 unk48;
} GroundgenActorLocal;

void func_808002C4_chdiggergroundgen(Actor* arg0)
{
    void* temp;
    Actor* a;

    temp = actor_getAdditionalMem(arg0, 0);
    a = func_801084B0(0x131, &arg0);
    func_80102FDC(a, rand_fBounded(0.8f, 1.2f));
    ((GroundgenActorLocal*)a)->unk48 = func_800F1DF4(arg0->position, (f32*)((u8*)temp + 8));
    _subaddielink_entrypoint_1(temp, *(s32*)a);
    _subaddieaudioquick_entrypoint_2(arg0, arg0->position, &D_80800548_chdiggergroundgen);
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/digger/groundgen/func_8080035C_chdiggergroundgen.s")
