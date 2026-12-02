#include "ch/nicecavemenguard.h"

typedef struct {
    u32 v[3];
} ChNiceCavemenGuardVec3u;

extern u32 D_808009E8_chnicecavemenguard[];
extern ChNiceCavemenGuardVec3u D_808009F0_chnicecavemenguard;
extern u32 D_808009FC_chnicecavemenguard[];

void _subaddieaudioquick_entrypoint_3(Actor *, f32 *, u32 *, f32);
void _subaddieaudioquick_entrypoint_4(Actor *, f32 *, u32 *, u32 *);
void func_80102424(Actor *, s32);
s32 _suexpression_entrypoint_7(Actor *, u32, s16);
void _suexpression_entrypoint_12(void *, f32, f32);
void _suexpression_entrypoint_17(s32, s32);
void *actor_getAdditionalMem(Actor *, u32);

extern ActorData D_80800920_chnicecavemenguard;
ActorData* chnicecavemenguard_entrypoint_0()
{
    return &D_80800920_chnicecavemenguard;
}
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/nicecavemenguard/func_8080000C_chnicecavemenguard.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/nicecavemenguard/func_808000D4_chnicecavemenguard.s")

void func_80800388_chnicecavemenguard(Actor* arg0)
{
    func_8080080C_chnicecavemenguard(arg0);
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/nicecavemenguard/func_808003A8_chnicecavemenguard.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/nicecavemenguard/func_808004FC_chnicecavemenguard.s")

void func_808005D4_chnicecavemenguard(Actor *this, s32 arg1, s32 arg2)
{
    if (arg1 != 0x17E8) {
        func_80102424(this, 1);
    }
}

void func_80800600_chnicecavemenguard(s32 arg0) 
{
}
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/nicecavemenguard/func_80800608_chnicecavemenguard.s")

void func_80800730_chnicecavemenguard(Actor *this)
{
    _subaddieaudioquick_entrypoint_3(this, this->position, D_808009E8_chnicecavemenguard, 0.0f);
}

void func_8080075C_chnicecavemenguard(Actor *this)
{
    ChNiceCavemenGuardVec3u sp1C = D_808009F0_chnicecavemenguard;

    _subaddieaudioquick_entrypoint_4(this, this->position, D_808009FC_chnicecavemenguard, sp1C.v);
}

void func_808007A8_chnicecavemenguard(Actor *this)
{
    void *mem;

    if (actor_getAdditionalMem(this, 1) == NULL) {
        _suexpression_entrypoint_7(this, 1, 0x96);
        mem = actor_getAdditionalMem(this, 1);
        _suexpression_entrypoint_12(mem, 60.0f, 15.0f);
        _suexpression_entrypoint_17((s32)mem, 800);
    }
}

void func_8080080C_chnicecavemenguard(Actor* arg0) 
{
    if (actor_getAdditionalMem(arg0,1) != 0)
    {
        _suexpression_entrypoint_8(arg0, 1);
    }
}
