#include "common.h"
#include "core2/1EA1270.h"

void ml_vec3f_copy(f32[3], f32[3]);
void ml_vec3f_assign_value(f32[3], f32, f32, f32);
void ml_vec3f_subtract(f32[3], f32[3]);
void ml_vec3f_add(f32[3], f32[3]);
int ml_vec3f_is_within_range(f32*, f32*, f32);
f32 ml_map_f(f32, f32, f32, f32, f32);
f32 ml_remainder_f(f32, f32);
f32 func_80013970(f32);
s32 func_800BEF00(f32[3], f32[3], f32[3], s32);
s32 func_800E8714(s32);
void func_800E87E0(s32);
void func_800E8830(u8, f32*);
void func_800E8870(u8, f32);
s32 func_800E88E4(u8);
void func_800DF830(s32);
void* asset_load(s32);
void* func_800DE498(GraphicsBuffers*, f32*, f32*, f32, f32*, s32);
void func_80101870(Actor*, void*);
s32 func_8010568C(Actor*, s32);
void func_80105634(Actor*);
void func_80101FDC(Actor*, u32);
void func_80101EE4(Actor*, f32);
void func_80102BAC(Actor*, f32, f32, f32);
s32 _glsplinefind_entrypoint_3(f32*);
void* func_800D7520(s32);
void func_800C7A68(Unk800C7A68*, f32, s32);
void func_800D8648(s32, f32*);
s32 _plsu_entrypoint_3(Unk80132ED0*);
s32 func_80015184();
void func_80015178(s32);
s32 func_800F5C94(s32);
s32 func_800F79DC(s32, s32, Unk80132ED0*);
u32 character_getActiveIndex(void);
void character_getCoords(s32, f32[3]);
s32 timer_reachedZero_dupe(f32*);
f32 func_800F1DF4(f32[3], f32[3]);
void func_800F5B38(s32, f32*);
void func_800F832C(s32, f32*);
void func_800F8418(s32, f32*);
void func_800EF934(f32[3], f32[3], f32);
f32 rand_f(void);

extern f32 D_80800748_chfantasyonion[];

f32 func_80800000_chfantasyonion(Actor* arg0)
{
    f32 sp34[3];
    f32 sp28[3];
    f32 sp1C[3];

    ml_vec3f_copy(sp28, arg0->position);
    ml_vec3f_copy(sp34, arg0->position);
    sp34[1] += 250.0f;
    sp28[1] -= 1400.0f;
    func_800BEF00(sp34, sp28, sp1C, 0);
    if (arg0->actorData[0] == 0) {
        arg0->actorData[0] = func_800E8714(1);
        func_800E8870(arg0->actorData[0], 300.0f);
    }
    func_800E8830(arg0->actorData[0], sp28);
    return sp28[1];
}

void func_808000BC_chfantasyonion(Actor* arg0)
{
    f32 sp44[3];
    f32 sp38[3];

    if (func_8010568C(arg0, 0) != 0) {
        func_80105634(arg0);
        arg0->unk74_4 = 0;
        if (99.0f < *(f32*)((u8*)arg0 + 0x48)) {
            arg0->unk64_20 = 1;
        } else {
            arg0->unk64_20 = 0;
        }
        *(f32*)((u8*)arg0 + 0x24) = ml_map_f(ml_remainder_f(*(f32*)((u8*)arg0 + 0x48), 100.0f), 0.0f, 99.0f, 0.0f, (f32)((s32)arg0->unk74_7 / 10));
        *(f32*)((u8*)arg0 + 0x34) = (f32)_glsplinefind_entrypoint_3(arg0->position);
        func_800C7A68(func_800D7520((s32)*(f32*)((u8*)arg0 + 0x34)), 0.0f, sp44);
        func_800C7A68(func_800D7520((s32)*(f32*)((u8*)arg0 + 0x34)), 1.0f, sp38);
        if (ml_vec3f_is_within_range(sp44, sp38, 200.0f)) {
            arg0->unk64_19 = 1;
            func_800D8648((s32)*(f32*)((u8*)arg0 + 0x34), sp38);
        } else {
            arg0->unk64_19 = 0;
        }
        func_80101FDC(arg0, 2);
    }
    *(f32*)((u8*)arg0 + 0x28) = func_80800000_chfantasyonion(arg0);
    func_80101EE4(arg0, rand_f());
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/fantasy/onion/func_80800254_chfantasyonion.s")
#else
// NONMATCHING: frame 8 bytes too big; every local's stack slot is +8. All loads, stores, constants, calls and arithmetic are identical.
void func_80800254_chfantasyonion(Actor* arg0)
{
    s32 id;
    f32 sp60[3];
    f32 sp5C;
    f32 sp58;
    f32 sp4C[3];
    s32 sp48;
    f32 sp44;
    f32 sp38[3];
    f32* p;

    id = _plsu_entrypoint_3(arg0->unk0);
    if (id != -1) {
        if (*(f32*)((u8*)arg0 + 0x2C) == -1.0f && *(f32*)((u8*)arg0 + 0x30) == 0.0f) {
            arg0->unk79_4 = func_80015184();
            func_80015178(4);
            *(f32*)((u8*)arg0 + 0x30) = 3.0f;
        }
        if (func_800F5C94(id) != 12) {
            func_800F79DC(id, 4, arg0->unk0);
            id = -1;
        }
        if (id != -1) {
            character_getCoords(character_getActiveIndex(), sp60);
            ml_vec3f_subtract(sp60, arg0->position);
            sp5C = *(f32*)((u8*)arg0 + 0x48);
        }
    } else if (*(f32*)((u8*)arg0 + 0x2C) != -1.0f) {
        func_80015178(arg0->unk79_4);
    }
    switch (arg0->unk70_10) {
    case 1:
        break;
    case 2:
        sp48 = arg0->unk64_20;
        p = arg0->position;
        ml_vec3f_copy(sp4C, p);
        if (timer_reachedZero_dupe((f32*)((u8*)arg0 + 0x24))) {
            if (!arg0->unk64_19) {
                arg0->unk64_20 = !arg0->unk64_20;
            }
            *(f32*)((u8*)arg0 + 0x24) = (f32)((s32)arg0->unk74_7 / 10);
        }
        if (arg0->unk64_20) {
            sp58 = ml_map_f(*(f32*)((u8*)arg0 + 0x24), 0.0f, (f32)((s32)arg0->unk74_7 / 10), 0.0f, 1.0f);
        } else {
            sp58 = ml_map_f(*(f32*)((u8*)arg0 + 0x24), 0.0f, (f32)((s32)arg0->unk74_7 / 10), 1.0f, 0.0f);
        }
        func_800C7A68(func_800D7520((s32)*(f32*)((u8*)arg0 + 0x34)), sp58, (Unk800C7A68*)p);
        if (sp48 != 0) {
            *(f32*)((u8*)arg0 + 0x54) = func_800F1DF4(sp4C, p);
        } else {
            *(f32*)((u8*)arg0 + 0x54) = func_800F1DF4(p, sp4C);
        }
        func_80102BAC(arg0, 0.05f, 0.01f, 4.0f);
        break;
    }
    if (!timer_reachedZero_dupe((f32*)((u8*)arg0 + 0x30))) {
        sp44 = ml_map_f(*(f32*)((u8*)arg0 + 0x30), 3.0f, 0.0f, 1.0f, 0.0f);
        *(f32*)((u8*)arg0 + 0x8) += func_80013970(sp44 * 2160.0f) * (20.0f * sp44);
    }
    if (id != -1) {
        p = arg0->position;
        sp5C -= *(f32*)((u8*)arg0 + 0x48);
        func_800F5B38(character_getActiveIndex(), sp38);
        sp38[1] -= sp5C;
        func_800F832C(character_getActiveIndex(), sp38);
        func_800EF934(sp60, sp60, -sp5C);
        ml_vec3f_add(sp60, p);
        func_800F8418(character_getActiveIndex(), sp60);
    }
    *(f32*)((u8*)arg0 + 0x2C) = (f32)id;
    *(f32*)((u8*)arg0 + 0x28) = func_80800000_chfantasyonion(arg0);
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/fantasy/onion/func_80800624_chfantasyonion.s")
#else
// NONMATCHING: only sp28's stack slot differs (0x28 vs 0x2C; 4-byte hole after it)
void func_80800624_chfantasyonion(Actor* arg0, void* arg1)
{
    f32 sp34[3];
    f32 sp30;
    f32 sp28;

    if (func_800E88E4(*(u8*)((u8*)arg0 + 0x1B)) != 0) {
        sp30 = *(f32*)((u8*)arg0 + 0x28);
        ml_vec3f_assign_value(sp34, arg0->position[0], sp30, arg0->position[2]);
        func_800DF830(0);
        sp28 = ml_map_f(arg0->position[1] - sp30, 1400.0f, 0.0f, 0.25f, 1.0f);
        func_800DE498(arg1, sp34, D_80800748_chfantasyonion, sp28, 0, asset_load(0x637));
    }
    func_80101870(arg0, arg1);
}
#endif

void func_808006E0_chfantasyonion(Actor* arg0)
{
    if (arg0->actorData[0] != 0) {
        func_800E87E0(arg0->actorData[0] & 0xFF);
        arg0->actorData[0] = 0;
    }
}

extern ActorData D_80800754_chfantasyonion;
ActorData* chfantasyonion_entrypoint_0()
{
    return &D_80800754_chfantasyonion;
}
