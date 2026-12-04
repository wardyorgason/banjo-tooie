#include "common.h"
#include "gameflags.h"
#include "core2/1EB3750.h"

void func_800DF5D8(u32, u32, u32, s32);
void func_800EF5A0(f32*, f32*, f32, f32, f32);
void ml_vec3f_copy(f32[3], f32[3]);
void ml_vec3f_add(f32[3], f32[3]);
void func_80101870(Actor*, void*);
s32 _sumumbofx_entrypoint_10(void*);
void _sumumbofx_entrypoint_9(void*, s32);
void _sumumbofx_entrypoint_8(void*, s32);

s32 func_800DA9E4(GameFlag, s32);
f32 time_getDelta(void);
void _chglowbo_entrypoint_6(void);
s32 func_8001211C(void);
f32 rand_f(void);
void func_808010EC_chcrusherboulder(void);
void func_80800A1C_chcrusherboulder(Actor*, s32);
s32 map_getCurrent(void);
void actor_mark_delete(Actor*);
void _capod_entrypoint_13(void*, s32, s32, s32);
s32 flag_getValue(GameFlag);

void func_80800000_chcrusherboulder(Actor* arg0, s32 arg1)
{
    f32 sp4C[3];
    f32 sp40[3];
    void* temp;
    s32 v;

    temp = actor_getAdditionalMem(arg0, 1);
    sp40[0] = -arg0->rotation[0];
    sp40[1] = arg0->rotation[1];
    sp40[2] = arg0->rotation[2];
    if (temp != NULL)
    {
        v = _sumumbofx_entrypoint_10(temp);
        func_800DF5D8(v, 0xFF, v, 0xFF);
    }
    ml_vec3f_copy(sp4C, arg0->position);
    func_800EF5A0(arg0->position, sp40, 0.0f, 150.0f, 0.0f);
    ml_vec3f_add(arg0->position, sp4C);
    arg0->position[1] -= 150.0f;
    if (temp != NULL)
    {
        _sumumbofx_entrypoint_9(temp, arg1);
    }
    func_80101870(arg0, arg1);
    ml_vec3f_copy(arg0->position, sp4C);
    if (temp != NULL)
    {
        _sumumbofx_entrypoint_8(temp, arg1);
    }
}

extern Vec3f D_80801388_chcrusherboulder;
extern Vec3f D_80801394_chcrusherboulder;
void _sumumbofx_entrypoint_7(void*, f32, s32, s32, Vec3f*, Vec3f*, Vec3f*);
void _sumumbofx_entrypoint_14(void*);
void _sumumbofx_entrypoint_11(void*, Vec3f*);

void func_80800100_chcrusherboulder(void* arg0, Vec3f* arg1)
{
    Vec3f sp3C;
    Vec3f sp30;

    sp3C = D_80801388_chcrusherboulder;
    sp30 = D_80801394_chcrusherboulder;
    _sumumbofx_entrypoint_7(arg0, 225.0f, 0, 0x19, arg1, &sp30, &sp3C);
    _sumumbofx_entrypoint_14(arg0);
    arg1->f[1] += 300.0f;
    _sumumbofx_entrypoint_11(arg0, arg1);
    arg1->f[1] -= 300.0f;
}

void _sumumbofx_entrypoint_5(void*, f32);

void func_808001CC_chcrusherboulder(Actor* arg0)
{
    void* temp;

    temp = actor_getAdditionalMem(arg0, 1);
    _sumumbofx_entrypoint_5(temp, 3.0f);
    func_80800100_chcrusherboulder(temp, &arg0->position);
}

void func_80105A9C(Actor*, f32);
void func_80105834(Actor*);
f32 rand_fBounded(f32, f32);

void func_80800210_chcrusherboulder(Actor *arg0)
{
    f32 sp5C[3];
    s32 i;

    if (arg0->unk58 < 20.0f) {
        ml_vec3f_copy(sp5C, arg0->rotation);
        func_80105A9C(arg0, 80.0f);
        func_80105834(arg0);
        ml_vec3f_copy(arg0->rotation, sp5C);
    }
    for (i = 0; i < 3; i++) {
        arg0->rotation[i] += rand_fBounded(-0.25f, 0.25f);
        arg0->rotation[i] = (arg0->rotation[i] < -10.0f) ? -10.0f : ((arg0->rotation[i] > 10.0f) ? 10.0f : arg0->rotation[i]);
    }
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/crusherboulder/func_80800338_chcrusherboulder.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/crusherboulder/func_8080087C_chcrusherboulder.s")

void func_80800338_chcrusherboulder(Actor*);
void func_8080087C_chcrusherboulder(Actor*);
void _sudeflect_entrypoint_0(f32*, f32, f32, s32);

void func_808009C0_chcrusherboulder(Actor* arg0)
{
    _sudeflect_entrypoint_0(&arg0->position, 150.0f, 240.0f, 10);
    if (arg0->unk74_29)
    {
        func_80800338_chcrusherboulder(arg0);
    }
    else
    {
        func_8080087C_chcrusherboulder(arg0);
    }
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/crusherboulder/func_80800A1C_chcrusherboulder.s")

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/crusherboulder/func_80800D3C_chcrusherboulder.s")
#else
// NONMATCHING: register allocation in the map_getCurrent()/unk74 flag block differs
void func_80800D3C_chcrusherboulder(Actor* arg0)
{
    arg0->scale = 0.7f;
    if (map_getCurrent() == 0xCB) {
        *(u8*)((u8*)arg0 + 0x74) |= 0x20;
    } else {
        *(u8*)((u8*)arg0 + 0x74) &= ~0x20;
    }
    if (arg0->unk74_29) {
        if (flag_getValue(0x4FF) || !flag_getValue(0x4FC)) {
            actor_mark_delete(arg0);
            return;
        }
        if (!flag_getValue(0x4FC)) {
            return;
        }
        if (flag_getValue(0x4FD)) {
            func_80800A1C_chcrusherboulder(arg0, 6);
            return;
        }
        if (flag_getValue(0x4FB)) {
            _capod_entrypoint_13(arg0->unk0, NULL, 2, 0x2820);
        } else {
            _capod_entrypoint_13(arg0->unk0, NULL, 0, 0x2820);
        }
        func_80800A1C_chcrusherboulder(arg0, 2);
    } else {
        if (flag_getValue(0x4FF)) {
            if (!func_800DA9E4(0x500, 1)) {
                func_80800A1C_chcrusherboulder(arg0, 0xB);
                return;
            }
            actor_mark_delete(arg0);
            return;
        }
        if (flag_getValue(0x4FC)) {
            actor_mark_delete(arg0);
            return;
        }
        if (flag_getValue(0x4FD)) {
            actor_mark_delete(arg0);
        }
    }
}
#endif

void _sumumbofx_entrypoint_1(void*, s32);
void _subaddieaudioloop_entrypoint_2(Actor*);
s8 _subaddieaudioloop_entrypoint_3(u8);

void func_80800ED0_chcrusherboulder(Actor* arg0)
{
    u8 v;

    if (actor_getAdditionalMem(arg0, 1))
    {
        _sumumbofx_entrypoint_1(arg0, 1);
    }
    _subaddieaudioloop_entrypoint_2(arg0);
    v = _subaddieaudioloop_entrypoint_3(*(u8*)((u8*)arg0 + 0x24));
    *(f32*)((u8*)arg0 + 0x24) = *(f32*)&v;
    flag_setValueFalse(FLAG0_000_STATE_CANARY_MARY_CAGE_TRIGGER_DIALOG);
}

extern Vec3f D_808013E0_chcrusherboulder;
extern s32 D_808013EC_chcrusherboulder[];
s32 _subaddieaudioloop_entrypoint_4(Actor*, f32*, u32, u32*);
void func_80801064_chcrusherboulder(f32* arg0, f32* arg1);
void func_80801128_chcrusherboulder(f32 *arg0, s32 arg1);

void func_80800F38_chcrusherboulder(Actor* arg0)
{
    Vec3f sp24;

    sp24 = D_808013E0_chcrusherboulder;
    if ((func_8001211C() & 3) == 0) {
        sp24.f[2] = *(f32 *)((u8 *)arg0 + 0x34) + -325.0f;
        if (rand_f() < 0.6f) {
            func_80801064_chcrusherboulder(sp24.f, *(f32 **)((u8 *)arg0 + 0x38));
        }
        sp24.f[2] += 25.0f;
        rand_f();
        func_80801128_chcrusherboulder(sp24.f, *(s32 *)((u8 *)arg0 + 0x38));
        sp24.f[2] = -325.0f - *(f32 *)((u8 *)arg0 + 0x34);
        if (rand_f() < 0.6f) {
            func_80801064_chcrusherboulder(sp24.f, *(f32 **)((u8 *)arg0 + 0x38));
        }
        sp24.f[2] -= 25.0f;
        rand_f();
        func_80801128_chcrusherboulder(sp24.f, *(s32 *)((u8 *)arg0 + 0x38));
    }
    _subaddieaudioloop_entrypoint_4(arg0, arg0->position, 1, (u32 *)D_808013EC_chcrusherboulder);
}

void func_800BBCB8(f32*, f32*, f32, s32, s32*);
s32 func_800BABB8(s32, f32*, f32*, f32, s32*);
extern f32 D_808013FC_chcrusherboulder[];
extern f32 D_8080143C_chcrusherboulder[];
extern f32 D_80801450_chcrusherboulder[];
extern f32 D_80801464_chcrusherboulder[3];
extern s32 D_80801470_chcrusherboulder[];
extern s32 D_808014BC_chcrusherboulder[];

void func_80801064_chcrusherboulder(f32* arg0, f32* arg1)
{
    s32 temp;
    f32* p;

    temp = func_800BABB8(0, arg0, NULL, 1.0f, (s32*)D_808013FC_chcrusherboulder);
    p = (arg0[2] < -325.0f) ? D_8080143C_chcrusherboulder : D_80801450_chcrusherboulder;
    func_800BABB8(temp, arg0, NULL, 1.0f, (s32*)p);
}

void func_808010EC_chcrusherboulder(void)
{
    func_800BBCB8(D_80801464_chcrusherboulder, NULL, 1.0f, 3, D_80801470_chcrusherboulder);
}

void func_80801128_chcrusherboulder(f32 *arg0, s32 arg1)
{
    s32 temp;

    temp = func_800BABB8(0, arg0, NULL, 1.0f, D_808014BC_chcrusherboulder);
    func_800BA3FC(temp, 0x9DD);
    func_800BA22C(temp, 1);
}

void _glcutDll_entrypoint_6(u32, u32);
void _glcutDll_entrypoint_17(void);
s32 _glcutDll_entrypoint_23(void);
void _capod_entrypoint_14(void);
void _capod_entrypoint_15(void);
s32 func_800DB9B0(void);

s32 func_80801184_chcrusherboulder(Actor* arg0, s32 arg1, s32 arg2)
{
    if (arg1 == 0xB) {
    switch (arg2) {
    case 6:
        flag_setValueTrue(0x4FC);
        _glcutDll_entrypoint_6(0xCB, 0x19);
    case 1:
    case 3:
    case 5:
    case 7:
    default:
        return 3;
    case 0:
        _glcutDll_entrypoint_17();
        return 3;
    case 4:
        _capod_entrypoint_15();
        _glcutDll_entrypoint_6(0xC7, 0x19);
        return 4;
    case 2:
        _glcutDll_entrypoint_17();
        return 3;
    case 8:
        if (_glcutDll_entrypoint_23()) {
            _glcutDll_entrypoint_17();
            return 3;
        }
        if (func_800DB9B0()) {
            _glcutDll_entrypoint_17();
        }
        _capod_entrypoint_14();
        actor_mark_delete(arg0);
        return 4;
    }
    } else {
        return 0;
    }
}

extern ActorData D_808014EC_chcrusherboulder;
ActorData* chcrusherboulder_entrypoint_0()
{
    return &D_808014EC_chcrusherboulder;
}
