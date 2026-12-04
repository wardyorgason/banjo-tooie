#include "common.h"

/* prototypes for this unit */
void _subaddiefade_entrypoint_14(Actor*);
void func_8010A63C(Actor*);
s32 _chswitch_entrypoint_7(Actor*, s32);
void* actor_getAdditionalMem(Actor*, u32);
void ml_vec3f_copy(f32*, f32*);
s32 func_800C8A98(void);
void func_800C8B84(s32);
void func_800C8CB8(s32, f32*);
void func_800C8D4C(s32, f32*);
void func_800C8E84(s32, u32*);
void func_800C8F64(s32, s32);
void func_800C8FE0(s32, s32);
f32 rand_fBounded(f32, f32);
s8 _subaddieaudioloop_entrypoint_3(u8);
void func_80800DC8_chfactorysparkroom(Actor*);
s32 _gccubesearch_entrypoint_9(s32, void**, s32);
s32 _gspropctrl_entrypoint_8(void*);
void _gspropctrl_entrypoint_11(void*, f32*);
s32 _glsplinefind_entrypoint_3(f32*);
s32 _subaddieaudioloop_entrypoint_7(s32, f32*, s32, s32*, s32);
extern s32 D_80801070_chfactorysparkroom[];

typedef struct {
    /* 0x00 */ s32 pad0[4];
    /* 0x10 */ f32 unk10;
    /* 0x14 */ f32 unk14;
    /* 0x18 */ s32 unk18;
    /* 0x1C */ s32 pad1C;
} SparkItem; /* size 0x20 */

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/factory/sparkroom/func_80800000_chfactorysparkroom.s")
#else
// NONMATCHING: stack slots of props/pos arrays differ by 4/-4
void func_80800000_chfactorysparkroom(Actor* arg0)
{
    SparkItem* mem;
    void* props[16];
    f32 pos[3];
    u32 i;

    mem = actor_getAdditionalMem(arg0, 0);
    arg0->unk6C_0 = _gccubesearch_entrypoint_9(0x299, props, 0x10);
    for (i = 0; i < arg0->unk6C_0; i++) {
        mem[i].unk10 = _gspropctrl_entrypoint_8(props[i]) * 10.0f;
        mem[i].unk14 = _gspropctrl_entrypoint_8(props[i]) * 20.0f;
        _gspropctrl_entrypoint_11(props[i], pos);
        mem[i].unk18 = _glsplinefind_entrypoint_3(pos);
    }
    *(u8*)((u8*)arg0 + 0x50) = _subaddieaudioloop_entrypoint_7(*(u8*)((u8*)arg0 + 0x50), arg0->position, 0, D_80801070_chfactorysparkroom, arg0->unk70_0);
}
#endif

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/factory/sparkroom/func_8080013C_chfactorysparkroom.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/factory/sparkroom/func_808005E0_chfactorysparkroom.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/factory/sparkroom/func_808006D0_chfactorysparkroom.s")

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/factory/sparkroom/func_808007E0_chfactorysparkroom.s")
#else
// NONMATCHING: only the order of two register copies (p=... / i=0) differs
void func_808007E0_chfactorysparkroom(Actor* arg0)
{
    u8* p;
    s32 i;

    p = actor_getAdditionalMem(arg0, 0);
    for (i = 0; i < 4; i++) {
        func_800C8B84(*(s32*)(p + 0x200));
        p += 4;
        *(s32*)(p + 0x1FC) = 0;
    }
}
#endif

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/factory/sparkroom/func_80800838_chfactorysparkroom.s")

typedef struct {
    /* 0x00 */ f32 unk0;
    /* 0x04 */ f32 unk4;
    /* 0x08 */ s32 pad[5];
    /* 0x1C */ s32 unk1C;
} SparkStruct; /* size 0x20 */

void func_80800B60_chfactorysparkroom(Actor* arg0, s32 arg1)
{
    SparkStruct* mem;

    mem = actor_getAdditionalMem(arg0, 0);
    mem[arg1].unk0 = rand_fBounded(1.0f, 3.0f);
    mem[arg1].unk4 = 0.0f;
    func_800C8B84(mem[arg1].unk1C);
    mem[arg1].unk1C = 0;
    *(s32*)((u8*)arg0 + 0x34) -= 1;
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/factory/sparkroom/func_80800BE0_chfactorysparkroom.s")

void func_80800D30_chfactorysparkroom(Actor* arg0)
{
    s32 i;

    i = 0;
    while (i < arg0->unk6C_0) {
        _subaddieaudioloop_entrypoint_3(*(u8*)((u8*)arg0 + 0x50));
        i++;
        *(u8*)((u8*)arg0 + 0x50) = 0;
    }
}

s32 func_80800D90_chfactorysparkroom(Actor* arg0, s32 arg1, s32 arg2)
{
    if (arg1 == 0x95) {
        func_80800DC8_chfactorysparkroom(arg0);
        return 1;
    }
    return 0;
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/factory/sparkroom/func_80800DC8_chfactorysparkroom.s")
#else
// NONMATCHING: only register choice and the loop-end store's delay slot differ
void func_80800DC8_chfactorysparkroom(Actor* arg0)
{
    SparkStruct* p;
    s32 i;

    p = actor_getAdditionalMem(arg0, 0);
    *(s32*)((u8*)arg0 + 0x34) = 0;
    *(f32*)((u8*)arg0 + 0x54) = 0.0f;
    i = 0;
    if (arg0->unk6C_0 != 0) {
        *(s32*)((u8*)p + 0x1C) = 0;
        do {
            p[i].unk0 = rand_fBounded(0.0f, 3.0f);
            p[i].unk4 = 0.0f;
            i++;
            p[i].unk1C = 0;
        } while (i < arg0->unk6C_0);
    }
    *(s32*)((u8*)p + 0x204) = 0;
    *(s32*)((u8*)p + 0x208) = 0;
    *(s32*)((u8*)p + 0x20C) = 0;
    *(s32*)((u8*)p + 0x200) = 0;
}
#endif

extern ActorData D_80801108_chfactorysparkroom;
ActorData* chfactorysparkroom_entrypoint_0()
{
    return &D_80801108_chfactorysparkroom;
}
void func_80800E94_chfactorysparkroom(Actor* arg0)
{
    _subaddiefade_entrypoint_14(arg0);
    func_8010A63C(arg0);
    _chswitch_entrypoint_7(arg0, 0xA2F);
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/factory/sparkroom/func_80800EC8_chfactorysparkroom.s")

extern ActorData D_8080115C_chfactorysparkroom;
ActorData* chfactorysparkroom_entrypoint_1()
{
    return &D_8080115C_chfactorysparkroom;
}
