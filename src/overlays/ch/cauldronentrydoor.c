#include "ch/cauldronentrydoor.h"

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
s32 _chdoormake_entrypoint_4(Actor*, s32, s32);
void _chdoormake_entrypoint_5(Actor*, f32);
void _chdoormake_entrypoint_6(Actor*, f32);
void _chdoormake_entrypoint_8(Actor*, u32);
void _chdoormake_entrypoint_9(Actor*, s32, s32, s32);
void func_8010A800(Actor*, s32);
s32 func_80104004(Actor*, f32*, f32*);
s32 _glcutDll_entrypoint_19(u32);
void actor_mark_delete(Actor*);
void flag_setValueTrue(s32);
void _capod_entrypoint_13(void*, void*, u32, u32);

void func_80800000_chcauldronentrydoor(Actor* arg0)
{
    u8 *mem;

    mem = actor_getAdditionalMem(arg0, 1);
    if (_chdoormake_entrypoint_4(arg0, 1, 0x58E)) {
        _chdoormake_entrypoint_5(arg0, 1.0f);
        _chdoormake_entrypoint_6(arg0, 2.0f);
        _chdoormake_entrypoint_8(arg0, 0xB);
        _chdoormake_entrypoint_9(arg0, 0, 0x56, 0x14);
    }
    func_8010A800(arg0, 0);
    func_80104004(arg0, (f32 *)mem, (f32 *)(mem + 0xC));
    *(f32 *)(mem + 0x14) = *(f32 *)(mem + 8) + 40.0f;
    if (_glcutDll_entrypoint_19(0x5B)) {
        actor_mark_delete(arg0);
    }
}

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

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/cauldronentrydoor/func_80800274_chcauldronentrydoor.s")
#else
// NONMATCHING: only instruction scheduling and branch-likely differ
s32 func_80800274_chcauldronentrydoor(Actor* arg0, s32 arg1, s32 arg2)
{
    s32 temp;
    s32 val;

    if (arg1 == 0x95) {
        arg0->rotation[0] = *(f32 *)&arg0->actorData[1];
        return 1;
    }
    if (flag_getValue(0x436)) {
        return 0;
    }
    if (arg1 < 0x68 || arg1 >= 0x6C) {
        return 0;
    }
    temp = arg1 - 0x68;
    val = (temp & 2) ? 2 : 1;
    arg0->unk6C_0 = (arg0->unk6C_0 & (3 - val)) + (temp & 1) * val;
    if (arg0->unk6C_0 == 3) {
        flag_setValueTrue(0x436);
        _capod_entrypoint_13(arg0->unk0, 0, 4, 0x10);
        func_800FC6B0(0xE);
    }
    return 1;
}
#endif

void func_80800370_chcauldronentrydoor(s32 arg0) 
{
}
void chcauldronentrydoor_entrypoint_0()
{
    func_800E1720();
}

void func_800C9DE4(f32, u32*, s32);
s32 func_800E15CC(s32, f32, f32);
void func_80101FDC(Actor*, u32);
void _subaddieaudioquick_entrypoint_2(Actor*, f32[3], s32*);
extern u8 D_80800534_chcauldronentrydoor[];
extern u8 D_80800540_chcauldronentrydoor[];
extern u32 _chcauldronentrydoor_entrypoint_0;

void func_80800398_chcauldronentrydoor(Actor* arg0)
{
    if (arg0->unk6C_0 == 3) {
        switch (arg0->unk70_10) {
        case 1:
            *(f32 *)&arg0->actorData[0] += 1.0f;
            if (*(f32 *)&arg0->actorData[0] > 25.0f) {
                func_80101FDC(arg0, 2);
            }
            break;
        case 2:
            if (*(f32 *)&arg0->actorData[1] < 360.0f) {
                *(f32 *)&arg0->actorData[1] += *(f32 *)&arg0->actorData[2];
                *(f32 *)&arg0->actorData[2] = *(f32 *)&arg0->actorData[2] * 1.16f;
                if (*(f32 *)&arg0->actorData[1] > 360.0f) {
                    *(f32 *)&arg0->actorData[1] = 360.0f;
                }
                _subaddieaudioloop_entrypoint_4(arg0, arg0->position, 1, (u32 *)D_80800540_chcauldronentrydoor);
            } else {
                func_80101FDC(arg0, 3);
                _subaddieaudioquick_entrypoint_2(arg0, arg0->position, (s32 *)D_80800534_chcauldronentrydoor);
                func_800C9DE4(0.7f, &_chcauldronentrydoor_entrypoint_0, func_800E15CC(0, 20.0f, 1.0f));
            }
            break;
        }
    }
    arg0->rotation[0] = *(f32 *)&arg0->actorData[1];
}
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
