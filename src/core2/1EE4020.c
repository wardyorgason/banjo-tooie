#include "core2/1EE4020.h"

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

#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EE4020/func_8010A874.s")
