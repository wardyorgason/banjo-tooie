#include "common.h"

typedef struct {
    u8 id;
    u8 unk1;
    u8 pad2[2];
    f32 unk4;
    f32 unk8;
    f32 unkC;
} BaReactEntry;

typedef struct {
    BaReactEntry *entry;
} BaReactState;

typedef struct {
    u8 pad0[0xEC];
    BaReactState *state;
} BaReactOwner;

extern BaReactEntry D_808000B0_bareact[];

s32 bareact_entrypoint_0()
{
    return 0x4;
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ba/react/bareact_entrypoint_1.s")

s32 bareact_entrypoint_2(BaReactOwner *arg0) {
    return arg0->state->entry->unk1;
}

f32 bareact_entrypoint_3(BaReactOwner *arg0) {
    return arg0->state->entry->unk4;
}

f32 bareact_entrypoint_4(BaReactOwner *arg0) {
    return arg0->state->entry->unkC;
}

f32 bareact_entrypoint_5(BaReactOwner *arg0) {
    return arg0->state->entry->unk8;
}
