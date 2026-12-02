#include "common.h"

extern ActorData D_80800A50_chfactorycrusher;
ActorData* chfactorycrusher_entrypoint_0()
{
    return &D_80800A50_chfactorycrusher;
}
extern ActorData D_80800A98_chfactorycrusher;
ActorData* chfactorycrusher_entrypoint_1()
{
    return &D_80800A98_chfactorycrusher;
}
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/factory/crusher/func_80800018_chfactorycrusher.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/factory/crusher/func_80800150_chfactorycrusher.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/factory/crusher/func_80800580_chfactorycrusher.s")

void func_800E3980(f32*);
void func_80101870(Actor* arg0, void* arg1);
void func_8080067C_chfactorycrusher(Actor* arg0, void* arg1) {
    f32 sp1C[3];

    func_800E3980(sp1C);
    if (2500.0f < sp1C[2]) {
        func_80101870(arg0, arg1);
    }
}

void* actor_getAdditionalMem(Actor*, u32);
void ml_vec3f_sum(f32 dst[3], f32 a[3], f32 b[3]);
u32 character_getActiveIndex(void);
void func_800F4D18(s32, f32*, f32*);
void func_808006CC_chfactorycrusher(Actor* arg0) {
    f32* sp3C;
    f32 sp30[3];
    f32 sp24[3];

    sp3C = actor_getAdditionalMem(arg0, 0);
    ml_vec3f_sum(sp30, sp3C, arg0->position);
    ml_vec3f_sum(sp24, sp3C + 3, arg0->position);
    func_800F4D18(character_getActiveIndex(), sp30, sp24);
}

s32 func_800F6478(s32);
void character_getCoords(s32, f32[3]);
s32 func_80800738_chfactorycrusher(Actor* arg0, f32* arg1) {
    if (!func_800F6478(character_getActiveIndex())) {
        return 0;
    }
    character_getCoords(character_getActiveIndex(), arg1);
    if (-2350.0f < arg1[0] && arg1[0] < 3550.0f && 3400.0f < arg1[2] && arg1[2] < 4600.0f) {
        return 1;
    }
    return 0;
}

s32 character_getCurrentHealth(s32);
s32 character_includedInTransformMask(s32, s32);
void func_800F7F98(u32, s32);
s32 func_800F7B9C(s32, u32);
s32 func_80800800_chfactorycrusher(Actor* arg0) {
    s32* mem;
    s32 idx;

    mem = actor_getAdditionalMem(arg0, 0);
    if (arg0->unk64_20) {
        idx = character_getActiveIndex();
        if (character_getCurrentHealth(idx) == 1 && !character_includedInTransformMask(idx, 0x10000)) {
            func_800F7F98(idx, 0);
            mem[6] = 1;
        }
        func_800F7B9C(idx, 0x5C);
        return 1;
    }
    return 0;
}

Actor* func_80106790(Unk80132ED0*);
Actor* func_80800898_chfactorycrusher(Actor* arg0) {
    return func_80106790(arg0->unk3C);
}

void func_800EFE50(f32*, f32*, f32*, f32);
void func_808008B8_chfactorycrusher(Actor* arg0, f32 arg1) {
    func_800EFE50(arg0->position, (f32*)arg0->actorData, (f32*)&arg0->actorData[4], arg1);
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/factory/crusher/func_808008F0_chfactorycrusher.s")

s32 _chswitch_entrypoint_7(Actor*, s32);
void _chswitch_entrypoint_8(Actor*, s32);
void _chswitch_entrypoint_9(Actor*);
s32 _chswitch_entrypoint_10(Actor*, s32, s32);
void _chmrtannoy_entrypoint_0();
s32 _subaddiedialog_entrypoint_11(Unk80132ED0*, u32, u32, f32*, u32);
void func_80800984_chfactorycrusher(Actor* arg0) {
    _chswitch_entrypoint_7(arg0, 0x329);
    _chswitch_entrypoint_8(arg0, 1);
    _chswitch_entrypoint_9(arg0);
}

s32 func_808009BC_chfactorycrusher(Actor* arg0, s32 arg1, s32 arg2) {
    if (arg1 == 7) {
        _chmrtannoy_entrypoint_0();
        _subaddiedialog_entrypoint_11(arg0->unk0, 0x1340, 4, arg0->position, 0xA3);
        return 1;
    }
    return _chswitch_entrypoint_10(arg0, arg1, arg2);
}
