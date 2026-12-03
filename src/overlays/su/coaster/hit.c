#include "common.h"
#include "core2/1EDFED0.h"
#include "core2/1EBAA10.h"
#include "core2/1EDA900.h"
#include "core1/1E2F380.h"
#include "core2/1ED8C80.h"
#include "core2/1EB2840.h"
#include "su/baddierouteDll.h"

typedef struct {
    u8 pad0[0x18];
    s32 unk18;
} HitEntryData;

u8 *_sucoasterdata_entrypoint_1(s32);
void _subaddiejoy_entrypoint_10(Actor *, f32, f32);
s32 func_801021BC(Actor *);

s32 _sucoaster_entrypoint_9(Actor *, s32, s32);

typedef struct {
    u32 pad0 : 29;
    u32 unk2 : 1;
    u32 pad3 : 2;
} HitFlags;

extern s32 D_80800CB0_sucoasterhit[];

s32 *sucoasterhit_entrypoint_0(void) {
    return D_80800CB0_sucoasterhit;
}

void func_8080000C_sucoasterhit(Unk80132ED0 *arg0, Unk80132ED0 *arg1) {
    Actor *actor;
    u8 *mem;
    s32 mode;

    actor = func_80106790(arg0);
    mem = actor_getAdditionalMem(actor, 0);
    if (((HitFlags *)((u8 *)actor + 0x78))->unk2) {
        return;
    }
    if (*(u8 *)((u8 *)actor + 0x74) & 1) {
        return;
    }
    actor->unk6C_0 = func_800D9058(2.0f);
    mode = ((u32)(*(u16 *)((u8 *)actor + 0x72)) >> 10);
    if ((mode == 2) || (mode == 9) || (mode == 0xE)) {
        return;
    }
    if (actor->unk64_29) {
        return;
    }
    if (_sucoaster_entrypoint_9(actor, 3, 3) != 0) {
        if (arg1->unk24_22 == 0) {
            _subaddierouteDll_entrypoint_6(actor, mem, *(u8 *)(mem + 0x16), 0, 1.0f, 0x46, 0x78);
        }
    }
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/su/coaster/hit/func_80800114_sucoasterhit.s")
#else
// NONMATCHING: extra hoisted `li a1,11` and register numbering only
void func_80800114_sucoasterhit(Unk80132ED0 *arg0, Unk80132ED0 *arg1) {
    Actor *actor;
    u8 *mem;

    actor = func_80106790(arg0);
    if (!((HitFlags *)((u8 *)actor + 0x78))->unk2) {
        mem = actor_getAdditionalMem(actor, 0);
        if (arg1->unk24_22 == 0x27D) {
            if (((u32)(*(u16 *)((u8 *)actor + 0x72)) >> 10) != 0xF) {
                _sucoaster_entrypoint_9(actor, 0xF, 4);
            }
            mem[0x18] |= 8;
        } else if (func_801021BC(actor) != 0) {
            _sucoaster_entrypoint_9(actor, 0xB, 4);
        }
    }
}
#endif

void func_808001C8_sucoasterhit(Unk80132ED0 *arg0, s32 arg1) {
    Actor *actor;

    actor = func_80106790(arg0);
    if (!((HitFlags *)((u8 *)actor + 0x78))->unk2) {
        _sucoaster_entrypoint_9(actor, 0xC, 5);
    }
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/su/coaster/hit/func_80800208_sucoasterhit.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/su/coaster/hit/func_80800294_sucoasterhit.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/su/coaster/hit/func_80800870_sucoasterhit.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/su/coaster/hit/sucoasterhit_entrypoint_1.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/su/coaster/hit/func_80800AEC_sucoasterhit.s")

void sucoasterhit_entrypoint_2(Actor *arg0) {
    u8 *mem;
    u8 *data;

    mem = actor_getAdditionalMem(arg0, 0);
    data = (u8 *)_sucoasterdata_entrypoint_1(*(u32 *)(mem + 0x18) >> 28);
    if (*(u32 *)(data + 0x44) & 2) {
        func_800E1610(0, 12.0f, 0.85f, &arg0->position[0]);
        func_80018820(0, 1.5f, 0.4f);
        _subaddiejoy_entrypoint_10(arg0, 1.5f, 0.6f);
        event_sendToActor(arg0, 0xB6, 0);
    }
}
