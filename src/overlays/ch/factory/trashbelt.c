#include "common.h"

void* actor_getAdditionalMem(Actor*, u32);
s16 func_80100D24(void*, s32, s32, s32, s32, s32);
void func_80100E18(s16);
s32 func_80100A74(s32, s32);
s32 func_80100AC4(s32);
void func_800DF818(s32);
void func_800DF660(s32, s32, s32, s32);
void func_800DF720(s32);

typedef struct {
    /* 0x00 */ s32 unk0;
    /* 0x04 */ s16 unk4[7];
} ChFactoryTrashbeltLocal;

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/factory/trashbelt/func_80800000_chfactorytrashbelt.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/factory/trashbelt/func_808001EC_chfactorytrashbelt.s")

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/factory/trashbelt/func_8080041C_chfactorytrashbelt.s")
#else
// NONMATCHING: registers, a2 spilled to 0x40 instead of kept in s4, switch block order
s32 func_8080041C_chfactorytrashbelt(Actor* arg0, s32 arg1, void* arg2)
{
    ChFactoryTrashbeltLocal* mem;
    s32 i;
    s16 tex;

    mem = actor_getAdditionalMem(arg0, 0);
    switch (arg1) {
    case 0x1F:
        tex = mem->unk4[mem->unk0];
        func_800DF818(func_80100A74(tex, 0));
        func_800DF660(2, -2, 0, arg0->alpha);
        func_800DF720(func_80100AC4(tex));
        break;
    case 0x29:
        for (i = 0; i < 7; i++) {
            mem->unk4[i] = func_80100D24(arg2, arg0->unk0->unk14, 1, 1, arg0->unk0->unk16, 0);
        }
        break;
    case 0x2A:
        for (i = 0; i < 7; i++) {
            if (mem->unk4[i] != 0) {
                func_80100E18(mem->unk4[i]);
                mem->unk4[i] = 0;
            }
        }
        break;
    case 0x95:
        for (i = 0; i < 7; i++) {
            mem->unk4[i] = 0;
        }
        break;
    default:
        return 0;
    }
    return 1;
}
#endif

extern ActorData D_808005EC_chfactorytrashbelt;
ActorData* chfactorytrashbelt_entrypoint_0()
{
    return &D_808005EC_chfactorytrashbelt;
}
