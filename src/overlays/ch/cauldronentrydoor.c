#include "ch/cauldronentrydoor.h"

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/cauldronentrydoor/func_80800000_chcauldronentrydoor.s")

s32 flag_getValue(s32);
s32 func_800FC6B0(s32);
f32 func_800EC75C(s32, f32 *);
void _chdoor_entrypoint_1(Actor *, s32, s32);
void _chelectricfence_entrypoint_1(Actor*, f32*);
s32 actor_disableCollision(Actor*);
s32 _subaddieaudioloop_entrypoint_4(Actor*, f32*, u32, u32*);
s32 timer_reachedZero(f32*);
s32 actor_enableCollision(Actor*);
int rand_percentChance(f32);
void* actor_getAdditionalMem(Actor*, u32);
void _chelectricfence_entrypoint_2(Actor*, void*, void*);
void _chdoor_entrypoint_0(Actor*);
extern u8 D_80800520_chcauldronentrydoor[];

void func_808000C8_chcauldronentrydoor(Actor* arg0)
{
    _subaddieaudioloop_entrypoint_4(arg0, arg0->position, 1, (u32 *)D_80800520_chcauldronentrydoor);
    if (timer_reachedZero((f32 *)&arg0->actorData[4])) {
        actor_enableCollision(arg0);
    }
    if (arg0->unk7C_12) {
        if (flag_getValue(0x436)) {
            if (rand_percentChance(0.2f)) {
                void *mem = actor_getAdditionalMem(arg0, 1);
                _chelectricfence_entrypoint_2(arg0, mem, (u8 *)mem + 0xC);
            }
        }
    }
    _chdoor_entrypoint_0(arg0);
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/cauldronentrydoor/func_80800168_chcauldronentrydoor.s")
#else
// NONMATCHING: only instruction scheduling and register choice differ
s32 func_80800168_chcauldronentrydoor(Actor* arg0, s32 arg1, s32 arg2)
{
    f32 sp20[4];

    switch (arg1) {
    case 7:
        func_800FC6B0(0xE);
        _chdoor_entrypoint_1(arg0, arg1, arg2);
        return 0;
    case 0x3F:
        func_800EC75C(arg2, sp20);
        _chelectricfence_entrypoint_1(arg0, sp20);
        actor_disableCollision(arg0);
        *(f32 *)&arg0->actorData[4] = 0.2f;
        return 1;
    }
    return 0;
}
#endif

void func_808001FC_chcauldronentrydoor(Actor* arg0)
{
    arg0->unk6C_0 = 0;
    *(f32 *)&arg0->actorData[0] = 0.0f;
    if (flag_getValue(0x436)) {
        *(f32 *)&arg0->actorData[1] = 360.0f;
    } else {
        *(f32 *)&arg0->actorData[1] = 270.0f;
    }
    *(f32 *)&arg0->actorData[2] = 0.5f;
    arg0->rotation[0] = *(f32 *)&arg0->actorData[1];
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/cauldronentrydoor/func_80800274_chcauldronentrydoor.s")

void func_80800370_chcauldronentrydoor(s32 arg0) 
{
}
void chcauldronentrydoor_entrypoint_0()
{
    func_800E1720();
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/cauldronentrydoor/func_80800398_chcauldronentrydoor.s")

extern ActorData D_80800550_chcauldronentrydoor;
ActorData* chcauldronentrydoor_entrypoint_1()
{
    return &D_80800550_chcauldronentrydoor;
}
extern ActorData D_80800598_chcauldronentrydoor;
ActorData* chcauldronentrydoor_entrypoint_2()
{
    return &D_80800598_chcauldronentrydoor;
}
