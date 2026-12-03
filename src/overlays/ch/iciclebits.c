#include "common.h"
#include "core2/1EB2840.h"
#include "core2/1EB3750.h"
#include "core2/1EB5980.h"
#include "core2/1EC8070.h"
#include "core2/1ED8C80.h"
#include "core2/1EDA900.h"
#include "core2/1EDB4D0.h"
#include "core2/1EDC7B0.h"
#include "core2/1EDCA30.h"
#include "core2/1E93440.h"
#include "core1/1E2F380.h"
#include "core2/1EE27C0.h"
#include "su/baddieDll.h"
#include "su/baddieaudioquick.h"
#include "ca/pod.h"

extern ActorData D_808003A0_chiciclebits;

typedef struct {
    s16 position[3];
    u16 unk6;
    u16 pad8;
} IcicleEntry;

typedef struct {
    u8 pad0[0x28];
    s32 unk28;
    f32 unk2C;
    u8 pad30[4];
    f32 unk34;
} IcicleActor;

typedef struct {
    u16 unk0;
    u16 pad2[4];
} IcicleProp;

extern IcicleEntry D_808003E8_chiciclebits[];
extern s32 D_80800430_chiciclebits;
extern s32 D_80800468_chiciclebits;
extern s32 D_808004A8_chiciclebits;
extern s32 D_808004B8_chiciclebits;
extern s32 D_808004C8_chiciclebits;
extern u16 D_808003EE_chiciclebits[];

extern IcicleProp D_808003F0_chiciclebits[];

void func_8080000C_chiciclebits(Actor*);
void func_808000D0_chiciclebits(Actor*);
s32 func_80800240_chiciclebits(Actor*, s32, u32);

ActorData* chiciclebits_entrypoint_0()
{
    return &D_808003A0_chiciclebits;
}
#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/iciclebits/func_8080000C_chiciclebits.s")
#else
// NONMATCHING: frame 56 vs 48 and two spill slots swapped; float literal lands in .rodata
void func_8080000C_chiciclebits(Actor* arg0)
{
    IcicleEntry* entry;
    s32 idx;
    f32 y;

    idx = (((u32)*(u16*)((u8*)arg0 + 0x76)) >> 7) - 0x32;
    entry = &D_808003E8_chiciclebits[idx];
    ml_vec3s_to_vec3f(arg0->position, (s16*)entry);
    ml_vec3f_apply_scale(arg0->position, 100.0f);
    y = arg0->position[1];
    ((IcicleActor*)arg0)->unk28 = idx;
    ((IcicleActor*)arg0)->unk2C = y;
    ((IcicleActor*)arg0)->unk34 = 600.0f;
    arg0->position[1] = y + 2500.0f;
    if (flag_getValue(entry->unk6) != 0)
    {
        arg0->position[1] = ((IcicleActor*)arg0)->unk2C;
        actor_disableCollision(arg0);
        func_80101FDC(arg0, 4);
    }
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/iciclebits/func_808000D0_chiciclebits.s")
#else
// NONMATCHING: bc1fl vs bc1f, one spill slot 4 bytes off, registers, and 2500.0f in .rodata
void func_808000D0_chiciclebits(Actor* arg0)
{
    IcicleActor* self = (IcicleActor*)arg0;
    f32 delta;

    switch ((((u32)*(u16*)((u8*)arg0 + 0x72)) >> 10))
    {
    case 1:
        break;
    case 2:
        _subaddieDll_entrypoint_7(arg0, 8);
        if (timer_reachedZero(&arg0->unk58) != 0)
        {
            func_800BBCB8(arg0->position, arg0->position, 1.0f, 6, &D_80800430_chiciclebits);
            func_800BBCB8(arg0->position, arg0->position, 1.0f, 8, &D_80800468_chiciclebits);
            func_80101FDC(arg0, 3);
        }
        break;
    case 3:
        delta = time_getDelta();
        arg0->position[1] -= self->unk34 * delta;
        if (arg0->position[1] < self->unk2C)
        {
            self->unk34 += 2500.0f * delta;
        }
        else
        {
            arg0->position[1] = self->unk2C;
            self->unk34 = 600.0f;
            _subaddieaudioquick_entrypoint_2(arg0, arg0->position, &D_808004A8_chiciclebits);
            func_80101FDC(arg0, 4);
            func_80103110(arg0, 0);
            flag_setValueTrue(D_808003EE_chiciclebits[self->unk28]);
            func_80018820(0, 5.0f, 0.4f);
        }
        break;
    }
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/iciclebits/func_80800240_chiciclebits.s")
#else
// NONMATCHING: branch-likely vs plain branch, register choice, and 1.4f in .rodata (func_808000D0's float still unclaimed)
s32 func_80800240_chiciclebits(Actor* arg0, s32 arg1, u32 arg2)
{
    s32 notFound;

    switch (arg1)
    {
    case 0x40:
        notFound = event_sendToActorsOfType(0x41C, 0x43, 0) == 0;
        _subaddieaudioquick_entrypoint_2(arg0, NULL, &D_808004B8_chiciclebits);
        _subaddieaudioquick_entrypoint_2(arg0, NULL, &D_808004C8_chiciclebits);
        actor_disableCollision(arg0);
        func_80101FDC(arg0, 2);
        func_80103110(arg0, 1);
        func_80018820(0, 3.0f, 0.5f);
        arg0->unk58 = 1.4f;
        if (notFound)
        {
            _capod_entrypoint_13(arg0->unk0, NULL, 0, 0x11);
        }
        return 1;
    case 0x43:
        if ((((u32)*(u16*)((u8*)arg0 + 0x72)) >> 10) == 1)
        {
            return 0;
        }
        break;
    case 0x95:
        func_80103140(arg0, D_808003F0_chiciclebits[((IcicleActor*)arg0)->unk28].unk0, arg0->unk0->unk16);
        return 1;
    default:
        return 0;
    }
    return 1;
}
#endif

