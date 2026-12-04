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
void func_800C301C(u8 id, s32);
void func_800C3058(u8 id, s32);
void func_800C31DC(u8 id, f32);
void func_800C3BDC(u8 id);
u8 func_800C4350(u8, f32 *, s16 *);
s32 func_80101E14(Actor *, f32);
f32 rand_fBounded(f32, f32);
u32 character_getActiveIndex(void);
void func_800F7F98(u32, s32);
s32 func_800F52B8(s32, s32);
void _capod_entrypoint_13(Unk80132ED0*, Unk80132ED0*, u32, u32);
void func_808004FC_chnicecavemenguard(Actor *);
void func_808005D4_chnicecavemenguard(Actor *, s32, s32);
void func_808007A8_chnicecavemenguard(Actor *);

extern u32 D_80800990_chnicecavemenguard[];
extern u32 D_8080099C_chnicecavemenguard[];
extern f32 D_808009AC_chnicecavemenguard[];
extern f32 D_808009BC_chnicecavemenguard[];
extern s16 D_808009CC_chnicecavemenguard[];
extern s16 D_808009D4_chnicecavemenguard[];
extern s16 D_808009DC_chnicecavemenguard[];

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

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/nicecavemenguard/func_808003A8_chnicecavemenguard.s")
#else
// NONMATCHING: branch-likely vs plain branch with nop, and shared return-1 tail
s32 func_808003A8_chnicecavemenguard(Actor* arg0, s32 arg1, s32 arg2)
{
    switch (arg1) {
    case 0x2E:
        func_808005D4_chnicecavemenguard(arg0, ((s16*)&arg2)[0], ((s16*)&arg2)[1]);
        return 1;
    case 0x1D:
    case 0x1E:
        if (func_800F52B8(character_getActiveIndex(), (s32)arg0->unk0) == 0x18) {
            if (arg0->unk70_10 == 1) {
                func_80102424(arg0, 3);
            }
        }
        return 1;
    case 0x1B:
        if (func_800F52B8(character_getActiveIndex(), (s32)arg0->unk0) == 0x17) {
            if (arg0->unk70_10 == 1) {
                _capod_entrypoint_13(arg0->unk0, NULL, 6, 0x20);
                func_800F7F98(character_getActiveIndex(), 1);
                func_80102424(arg0, 4);
            }
        }
        return 1;
    case 0x29:
        func_808007A8_chnicecavemenguard(arg0);
        return 1;
    case 0x2A:
        func_8080080C_chnicecavemenguard(arg0);
        return 1;
    case 0x1F:
        func_808004FC_chnicecavemenguard(arg0);
        return 1;
    default:
        return 0;
    }
}
#endif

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
void func_80800608_chnicecavemenguard(Actor *this)
{
    s32 i;

    if (this->unk5F == 0) {
        this->unk5F = func_800C4350(0, this->position, D_808009DC_chnicecavemenguard);
    }
    for (i = 0; i < 4; i++) {
        if (func_80101E14(this, D_808009AC_chnicecavemenguard[i])) {
            func_800C301C(this->unk5F, D_808009CC_chnicecavemenguard[i]);
            func_800C31DC(this->unk5F, D_808009BC_chnicecavemenguard[i] + rand_fBounded(-0.02f, 0.02f));
            func_800C3058(this->unk5F, D_808009D4_chnicecavemenguard[i]);
            func_800C3BDC(this->unk5F);
            break;
        }
    }
    _subaddieaudioquick_entrypoint_4(this, this->position, D_80800990_chnicecavemenguard, D_8080099C_chnicecavemenguard);
}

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
