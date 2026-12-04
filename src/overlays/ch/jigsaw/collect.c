#include "common.h"

typedef struct {
    /* 0x00 */ f32 unk0;
    /* 0x04 */ f32 unk4;
    /* 0x08 */ f32 unk8;
    /* 0x0C */ s32 unkC;
    /* 0x10 */ s32 unk10;
} ChJigsawCollectMem;

extern void* actor_getAdditionalMem(Actor*, u32);
extern s32 collectable_getSpecialColorIdx_DUPE(s32, s32);
extern s32 func_800C8A98(void);
extern void func_800CF9E4(s32, s32, s32);
extern void func_800C8CB8(s32, f32[3]);
extern void func_800FC660(s32);
extern void func_800C8B84(s32);
extern void func_800FCAE0(u32, u32, u32);
extern void func_800FCA90(u32);
extern Actor* func_80108528(s32, f32[3], s32, Actor**);
extern s32 func_800BBCB8(f32*, f32*, f32, s32, s32*);

extern ActorData D_80800670_chjigsawcollect;
extern s32 D_808006D0_chjigsawcollect;

ActorData* chjigsawcollect_entrypoint_0()
{
    return &D_80800670_chjigsawcollect;
}
#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/jigsaw/collect/func_8080000C_chjigsawcollect.s")
#else
// NONMATCHING: branch-likely vs bne+nop+b, delay slot store, float reg numbering
void func_8080000C_chjigsawcollect(Actor* arg0)
{
    ChJigsawCollectMem* mem;
    s32 temp;

    mem = actor_getAdditionalMem(arg0, 0);
    temp = collectable_getSpecialColorIdx_DUPE(mem->unkC, 1);
    if (temp == -1) {
        mem->unk10 = 0;
    } else {
        temp = func_800C8A98();
        mem->unk10 = temp;
        func_800CF9E4(mem->unkC, 1, temp);
        func_800C8CB8(mem->unk10, arg0->position);
    }
    mem->unk0 = -70.0f;
    mem->unk4 = 0.0f;
    mem->unk8 = 500.0f;
    func_800FC660(0x1C);
    func_800FC660(5);
    *(u8*)((u8*)arg0 + 0x65) |= 0x10;
}
#endif

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/jigsaw/collect/func_808000CC_chjigsawcollect.s")

void func_80800524_chjigsawcollect(Actor* arg0)
{
    ChJigsawCollectMem* mem;

    mem = actor_getAdditionalMem(arg0, 0);
    if (mem->unk10 != 0) {
        func_800C8B84(mem->unk10);
        mem->unk10 = 0;
    }
    if (arg0->unk64_20) {
        func_800FCAE0(0x1C, 0, 0x1F4);
        func_800FCA90(0x1C);
        *(u8*)((u8*)arg0 + 0x65) &= 0xFFEF;
    }
}

s32 func_808005A4_chjigsawcollect(s32 arg0, s32 arg1, s32 arg2) 
{
    return 0;
}

void func_808005B8_chjigsawcollect(Actor* arg0, f32* arg1)
{
    func_800BBCB8(arg1, NULL, 1.0f, 1, &D_808006D0_chjigsawcollect);
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/jigsaw/collect/chjigsawcollect_entrypoint_1.s")
#else
// NONMATCHING: only temp register numbering and two-load order differ
void chjigsawcollect_entrypoint_1(Actor* arg0, s32 arg1, s32 arg2)
{
    Actor* ret;
    s32 flag;

    flag = arg2;
    ret = func_80108528(0x4EF, (f32*)((u8*)arg0->unk0 + 4), 0, (Actor**)arg0);
    *(u8*)((u8*)ret + 0x73) = (flag & 1) | (*(u8*)((u8*)ret + 0x73) & 0xFFFE);
    *(s32*)((u8*)actor_getAdditionalMem(ret, 0) + 0xC) = arg1;
}
#endif
