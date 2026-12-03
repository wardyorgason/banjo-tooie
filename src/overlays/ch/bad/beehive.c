#include "common.h"

extern ActorData D_80800B1C_chbadbeehive;

typedef struct {
    /* 0x00 */ u8 pad0[0x10];
    /* 0x10 */ f32 unk10[3];
} chbadbeehive_local;

typedef struct {
    /* 0x00 */ u8 pad0[0x24];
    /* 0x24 */ f32 unk24;
    /* 0x28 */ f32 unk28;
    /* 0x2C */ f32 unk2C;
    /* 0x30 */ f32 unk30;
} chbadbeehive_actor;

void* actor_getAdditionalMem(Actor*, u32);
void _subaddierouteDll_entrypoint_3(Actor*, void*, f32*);
void ml_vec3f_copy(f32*, f32*);
f32 func_8080000C_chbadbeehive(void);
void _subaddieaudioquick_entrypoint_2(Actor*, f32*, s32*);
s32 func_801022E4(Actor*);
s32 func_80101E14(Actor*, f32);
s32 func_80101E4C(Actor*, f32*);
f32 func_80101F24(Actor*);
void func_800C3CE8(s32);
void func_800C301C(s32, s32);
void func_800C3058(s32, s32);
void func_800C31DC(s32, f32);
void func_800C330C(s32, s32);
void func_800C3584(s32, f32, f32);
void func_800C35E8(s32, s32);
void func_800C3BDC(s32);
void func_80102424(Actor*, s32);
s32 _subaddierouteDll_entrypoint_4(Actor*);
s32 func_8010C9B0(f32*, u32);
s32 func_8010C500(Actor*);
s32 _suchase_entrypoint_1(Actor*);

extern f32 D_80800AEC_chbadbeehive[];
extern f32 D_80800B64_chbadbeehive[];
extern f32 D_80800B74_chbadbeehive[];

ActorData* chbadbeehive_entrypoint_0()
{
    return &D_80800B1C_chbadbeehive;
}
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/bad/beehive/func_8080000C_chbadbeehive.s")

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/bad/beehive/func_808000EC_chbadbeehive.s")
#else
// NONMATCHING: frame 8 bytes too big, one spill at 44(sp) vs 36(sp)
void func_808000EC_chbadbeehive(Actor* arg0)
{
    void* mem;
    chbadbeehive_actor* self;
    f32* pos;

    mem = actor_getAdditionalMem(arg0, 0);
    self = (chbadbeehive_actor*)arg0;
    pos = arg0->position;
    _subaddierouteDll_entrypoint_3(arg0, mem, pos);
    self->unk24 = 0.0f;
    self->unk2C = 0.0f;
    ml_vec3f_copy((f32*)((u8*)mem + 0x10), pos);
    self->unk30 = func_8080000C_chbadbeehive();
}
#endif

void func_80800158_chbadbeehive(Actor* arg0)
{
    s32 flag;

    flag = 0;
    switch (func_801022E4(arg0)) {
        case 0x1C7:
            if (func_80101E14(arg0, 0.48f) || func_80101E14(arg0, 0.98f)) {
                _subaddieaudioquick_entrypoint_2(arg0, arg0->position, D_80800AEC_chbadbeehive);
            }
            if (func_80101E4C(arg0, D_80800B74_chbadbeehive)) {
                flag = 1;
            }
            break;
        case 0x54:
            if (func_80101E4C(arg0, D_80800B64_chbadbeehive)) {
                flag = 1;
            }
            break;
    }
    if (flag) {
        func_800C3CE8(arg0->unk5F);
        func_800C301C(arg0->unk5F, 0x447);
        func_800C3058(arg0->unk5F, 0x2EE0);
        func_800C31DC(arg0->unk5F, func_80101F24(arg0) + 0.5f);
        func_800C35E8(arg0->unk5F, (s32)arg0->position);
        func_800C3584(arg0->unk5F, 300.0f, 1500.0f);
        func_800C330C(arg0->unk5F, 3);
        func_800C3BDC(arg0->unk5F);
    }
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/bad/beehive/func_80800298_chbadbeehive.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/bad/beehive/func_8080070C_chbadbeehive.s")

void func_808008F0_chbadbeehive(s32 arg0) 
{
}
void func_808008F8_chbadbeehive(Actor* arg0, s32 arg1)
{
    void* mem;

    mem = actor_getAdditionalMem(arg0, 0);
    func_80102424(arg0, arg1);
    switch (arg1) {
        case 1:
            break;
        case 2:
            ((chbadbeehive_actor*)arg0)->unk2C = ((chbadbeehive_actor*)arg0)->unk30;
            break;
        case 3:
            ml_vec3f_copy((f32*)((u8*)arg0 + 0x18), (f32*)((u8*)mem + 0x10));
            ((chbadbeehive_actor*)arg0)->unk2C = ((chbadbeehive_actor*)arg0)->unk2C * 0.5f;
            break;
    }
}

s32 func_80800990_chbadbeehive(Actor* arg0)
{
    if (arg0->unk58 > 0.0f) {
        return 0;
    }
    if (_subaddierouteDll_entrypoint_4(arg0) &&
        func_8010C9B0(arg0->position, 0x3E8) &&
        _suchase_entrypoint_1(arg0) &&
        func_8010C500(arg0)) {
        return 1;
    }
    return 0;
}
