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
s32 _glcutDll_entrypoint_20();
s32 flag_getValue(s32);
void actor_mark_delete(Actor *);
void func_80102FDC(Actor *, f32);
void ml_vec3f_copy(f32 dst[3], f32 src[3]);
void ml_translateAngleDist(f32 *, f32, f32);
void func_80105A9C(Actor *, f32);
void func_80105BAC(Actor *);
void func_800DF744(s32, s32);
s32 func_801015D0(Actor *);
f32 func_80101F24(Actor *);

extern ActorData D_80800920_chnicecavemenguard;
ActorData* chnicecavemenguard_entrypoint_0()
{
    return &D_80800920_chnicecavemenguard;
}
void func_8080000C_chnicecavemenguard(Actor *this)
{
    if (_glcutDll_entrypoint_20()) {
        func_80102424(this, 6);
    } else if (flag_getValue(0x186)) {
        actor_mark_delete(this);
        return;
    }
    func_80102FDC(this, this->scale * 1.25f);
    ml_vec3f_copy((f32 *)this->actorData, this->position);
    ml_translateAngleDist((f32 *)this->actorData, this->rotation[1] + 180.0f, 150.0f);
    func_80105A9C(this, 400.0f);
    func_80105BAC(this);
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/nicecavemenguard/func_808000D4_chnicecavemenguard.s")

void func_80800388_chnicecavemenguard(Actor* arg0)
{
    func_8080080C_chnicecavemenguard(arg0);
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/nicecavemenguard/func_808003A8_chnicecavemenguard.s")

void func_808004FC_chnicecavemenguard(Actor *this)
{
    func_801015D0(this);
    func_800DF744(5, 1);
    func_800DF744(6, 1);
    func_800DF744(8, 3);
    switch (this->unk70_10) {
    case 5:
        func_800DF744(4, 0);
        func_800DF744(7, 0);
        return;
    case 4:
        if (func_80101F24(this) > 0.26f) {
            func_800DF744(4, 0);
            func_800DF744(7, 1);
            return;
        }
        break;
    }
    func_800DF744(4, 1);
    func_800DF744(7, 0);
}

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
