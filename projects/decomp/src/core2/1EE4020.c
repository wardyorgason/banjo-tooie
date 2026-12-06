#include "core2/1EE4020.h"

void func_800EB800(void);
void func_800E3A30(void*);
void func_800EB3D0(void*, s32, s16*);
s32 _subaddiezone_entrypoint_1(Actor*);

void func_8010A730(s32 arg0, s32 arg1) {
}
typedef struct {
    u8 pad0[0x2A];
    u16 unk2A_9 : 7;
    u16 unk2A_1 : 8;
    u16 unk2A_0 : 1;
} Unk1EE4020Half;

typedef struct {
    u8 pad0[0x28];
    u32 unk28_9 : 23;
    u32 unk28_1 : 8;
    u32 unk28_0 : 1;
} Unk1EE4020Word;

void func_8010A73C(Actor *arg0, s32 arg1) {
    func_801039E4(arg0->unk0);
}

void func_8010A764(s32 arg0, void *arg1) {
    actor_getActorData((Actor *)arg0)->unk14_func((Actor *)arg0, arg1);
}

void func_8010A79C(Actor *arg0, GraphicsBuffers *arg1) {
    if (arg0->unk7C_15 &&!arg0->unk64_17 && arg0->unk64_16) {
        actor_getActorData(arg0)->unk14_func(arg0, arg1);
    }
}

void func_8010A800(Actor *arg0, s32 arg1) {
    ((Unk1EE4020Half *)arg0->unk0)->unk2A_1 = 1 << arg1;
}

u32 func_8010A828(Actor *arg0, u32 arg1) {
    ((Unk1EE4020Half *)arg0->unk0)->unk2A_1 = arg1;
}

u32 func_8010A848(Actor *arg0) {
    return ((Unk1EE4020Word *)arg0->unk0)->unk28_1;
}

void func_8010A85C(Actor *arg0, s32 arg1) {
    arg0->unk74_0 = arg1;
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EE4020/func_8010A874.s")
#else
// NONMATCHING: frame 0x68 vs 0x58 (locals at sp+0x58/sp+0x54 vs sp+0x40/sp+0x50); li/move scheduling
typedef struct {
    u8 pad0[0x64];
    u16 unk64;
    u8 pad66[0x12];
    u8 unk78;
} ActorRaw1EE4020;

void func_8010A874(s32 arg0) {
    s16 sp40[8];
    s32 sp50;
    Actor* actor;
    Unk80132ED0* obj;
    u32 bits;
    s32 i;
    u32 mask;
    ActorRaw1EE4020* raw;

    func_800EB800();
    func_800E3A30(sp40);
    for (actor = actorList_getLast(&sp50); actor != NULL; actor = actorList_getNext(&sp50)) {
        raw = (ActorRaw1EE4020*)actor;
        obj = actor->unk0;
        if (obj->unk14 == 0 || (raw->unk64 & 1) == 0) {
            continue;
        }
        if (raw->unk78 != 0 && !_subaddiezone_entrypoint_1(actor)) {
            continue;
        }
        bits = ((Unk1EE4020Word*)obj)->unk28_1;
        for (i = 0, mask = 1; i != 7; i++, mask <<= 1) {
            if (bits & mask) {
                func_800EB3D0(obj->unk0, i, sp40);
            }
        }
    }
}
#endif
