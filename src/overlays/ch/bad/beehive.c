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

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/bad/beehive/func_80800158_chbadbeehive.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/bad/beehive/func_80800298_chbadbeehive.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/bad/beehive/func_8080070C_chbadbeehive.s")

void func_808008F0_chbadbeehive(s32 arg0) 
{
}
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/bad/beehive/func_808008F8_chbadbeehive.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/bad/beehive/func_80800990_chbadbeehive.s")
