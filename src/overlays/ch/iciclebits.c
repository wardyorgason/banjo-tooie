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

extern IcicleEntry D_808003E8_chiciclebits[];
extern s32 D_80800430_chiciclebits;
extern s32 D_80800468_chiciclebits;
extern s32 D_808004A8_chiciclebits;
extern s32 D_808004B8_chiciclebits;
extern s32 D_808004C8_chiciclebits;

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

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/iciclebits/func_808000D0_chiciclebits.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/iciclebits/func_80800240_chiciclebits.s")
