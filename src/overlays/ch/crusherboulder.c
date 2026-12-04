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

f32 _sumumbofx_entrypoint_22(void*);
void _sumumbofx_entrypoint_1(void*, s32);
void func_80800F38_chcrusherboulder(Actor*);
void func_800187B4(s32, f32, f32, f32);
s32 _subaddieaudioloop_entrypoint_7(s32, f32*, s32, s32*, s32);
void func_80800100_chcrusherboulder(void*, Vec3f*);
void func_8010A800(Actor*, s32);
extern s32 D_808013A0_chcrusherboulder[];

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/crusherboulder/func_80800338_chcrusherboulder.s")
#else
// NONMATCHING: stack slot of the float local r (0x34 vs 0x30), temp registers; .rodata labels
void func_80800338_chcrusherboulder(Actor* arg0)
{
    void* mem;
    u8 v;
    f32 r;

    mem = actor_getAdditionalMem(arg0, 1);
    switch (arg0->unk70_10) {
    case 1:
        break;
    case 2:
        func_80800100_chcrusherboulder(mem, &arg0->position);
        if (arg0->position[1] > 5.0f) {
            arg0->position[1] -= 210.0f * time_getDelta();
        } else {
            *(u8*)((u8*)arg0 + 0x65) = *(u8*)((u8*)arg0 + 0x65) & 0xFFEF;
            arg0->unk58 = 0.0f;
            func_80800A1C_chcrusherboulder(arg0, 3);
        }
        break;
    case 3:
        func_80800100_chcrusherboulder(mem, &arg0->position);
        arg0->position[1] = 15.0f;
        *(f32*)((u8*)arg0 + 0x34) = 0.0f;
        if (flag_getValue(0x4FB)) {
            func_80800A1C_chcrusherboulder(arg0, 5);
        } else {
            func_80800A1C_chcrusherboulder(arg0, 4);
        }
        flag_setValueTrue(0x4FD);
        flag_setValueTrue(0x9DF);
        break;
    case 4:
        func_80800100_chcrusherboulder(mem, &arg0->position);
        if (_sumumbofx_entrypoint_22(mem) <= 0.02f) {
            _sumumbofx_entrypoint_1(arg0, 1);
            func_8010A800(arg0, 0);
            func_80800A1C_chcrusherboulder(arg0, 6);
        }
        break;
    case 6:
        if (flag_getValue(0x4FB)) {
            _capod_entrypoint_13(arg0->unk0, NULL, 4, 0x4030);
            func_80800A1C_chcrusherboulder(arg0, 7);
        }
        break;
    case 5:
        func_80800100_chcrusherboulder(mem, &arg0->position);
        if (_sumumbofx_entrypoint_22(mem) <= 0.02f) {
            _sumumbofx_entrypoint_1(arg0, 1);
            func_8010A800(arg0, 0);
            func_80800A1C_chcrusherboulder(arg0, 7);
        }
    case 7:
        if (arg0->position[0] < -2850.0f) {
            func_80800A1C_chcrusherboulder(arg0, 0xC);
        }
        if (arg0->position[0] < -1900.0f) {
            if (-2350.0f < arg0->position[0]) {
                if (*(f32*)((u8*)arg0 + 0x34) < 500.0f) {
                    *(f32*)((u8*)arg0 + 0x34) += 2.0f;
                }
            } else {
                if (0.0f < *(f32*)((u8*)arg0 + 0x34)) {
                    *(f32*)((u8*)arg0 + 0x34) -= 2.0f;
                }
            }
            if (-325.0f < arg0->position[2]) {
                if (rand_f() < 0.4f) {
                    arg0->position[2] -= rand_fBounded(4.0f, 8.0f);
                    arg0->rotation[2] = -rand_fBounded(2.0f, 8.0f);
                }
            }
            if (arg0->position[2] < -375.0f) {
                if (rand_f() < 0.4f) {
                    arg0->position[2] += rand_fBounded(4.0f, 8.0f);
                    arg0->rotation[2] = rand_fBounded(2.0f, 8.0f);
                }
            }
            if (arg0->unk74_30) {
                r = rand_fBounded(0.2f, 0.3f);
                arg0->position[0] -= 144.0f * time_getDelta() * r;
                v = _subaddieaudioloop_entrypoint_7(*(u8*)((u8*)arg0 + 0x24), arg0->position, 1, D_808013A0_chcrusherboulder, arg0->unk70_0);
                *(f32*)((u8*)arg0 + 0x24) = *(f32*)&v;
                if (rand_f() < 0.2f) {
                    *(u8*)((u8*)arg0 + 0x74) = *(u8*)((u8*)arg0 + 0x74) & 0xFFBF;
                }
            } else {
                r = rand_fBounded(0.9f, 1.0f);
                arg0->position[0] -= 144.0f * time_getDelta() * r;
                if (rand_f() < 0.2f) {
                    *(u8*)((u8*)arg0 + 0x74) = *(u8*)((u8*)arg0 + 0x74) | 0x40;
                }
            }
            func_80800F38_chcrusherboulder(arg0);
            if (!arg0->unk64_20) {
                func_800187B4(0, 1.0f, 1.0f, 6.5f);
                *(u8*)((u8*)arg0 + 0x65) = *(u8*)((u8*)arg0 + 0x65) | 0x10;
            }
        } else {
            arg0->position[0] -= 144.0f * time_getDelta();
        }
        break;
    case 8:
    case 9:
    case 10:
    case 11:
    case 12:
        break;
    }
}
#endif

void func_8080087C_chcrusherboulder(Actor* arg0)
{
    switch (arg0->unk70_10) {
    case 1:
        if (func_800DA9E4(0x9DE, 0)) {
            func_80800A1C_chcrusherboulder(arg0, 8);
        }
        break;
    case 8:
        func_80800210_chcrusherboulder(arg0);
        func_808001CC_chcrusherboulder(arg0);
        if (0.0f < arg0->unk58) {
            arg0->unk58 = arg0->unk58 - time_getDelta();
        } else if (!arg0->unk64_19) {
            _chglowbo_entrypoint_6();
            arg0->unk64_19 = 1;
        }
        break;
    case 0xB:
        arg0->unk58 = arg0->unk58 - time_getDelta();
        if (0.0f < arg0->unk58) {
            if (!(func_8001211C() & 2)) {
                if (rand_f() < 0.3f) {
                    func_808010EC_chcrusherboulder();
                }
            }
        }
        break;
    }
}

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

s32 _chmumbopad_entrypoint_0(s32);
void _sumumbofx_entrypoint_0(Actor*, s32, s32, s16);
void _sumumbofx_entrypoint_2(void*);
void _sumumbofx_entrypoint_3(void*, f32);
void _sumumbofx_entrypoint_4(void*);
void _sumumbofx_entrypoint_12(void*, f32*, void*, void*);
void _sumumbofx_entrypoint_15(void*, f32);
void _sumumbofx_entrypoint_16(void*, f32);
void _sumumbofx_entrypoint_24(void*, f32);
void _sumumbofx_entrypoint_25(void*, s32, s32*);
void func_8010A800(Actor*, s32);
void func_80101FDC(Actor*, u32);
void _subaddieaudioquick_entrypoint_2(Actor*, f32*, s32*);
void _subaddieaudioloop_entrypoint_2(Actor*);
s32 func_800E1610(s32, f32, f32, f32*);
s32 event_sendToActorsOfType(s32, s32, s32);
void func_80800210_chcrusherboulder(Actor*);
s8 _subaddieaudioloop_entrypoint_3(u8);
extern s32 D_808013B4_chcrusherboulder[];
extern s32 D_808013C0_chcrusherboulder[];
extern s32 D_808013C8_chcrusherboulder[];
extern s32 D_80801360_chcrusherboulder[];
extern s32 D_80801374_chcrusherboulder[];
extern f32 D_808013D4_chcrusherboulder[];

void func_80800A1C_chcrusherboulder(Actor* arg0, s32 arg1)
{
    void* mem;
    f32 sp40[3];
    u8 v;
    void* mem2;
    f32 sp2C[3];

    mem =actor_getAdditionalMem(arg0, 1);
    func_80101FDC(arg0, arg1);
    switch (arg1) {
    case 2:
        arg0->position[1] = 750.0f;
        _sumumbofx_entrypoint_0(arg0, 1, 0x19, (s16)_chmumbopad_entrypoint_0(1));
        mem = actor_getAdditionalMem(arg0, 1);
        _sumumbofx_entrypoint_2(mem);
        _sumumbofx_entrypoint_4(mem);
        _sumumbofx_entrypoint_15(mem, 0.1f);
        _sumumbofx_entrypoint_25(mem, 0x80, D_808013B4_chcrusherboulder);
        func_8010A800(arg0, 2);
        _sumumbofx_entrypoint_3(mem, 250.0f);
        sp40[0] = arg0->position[0];
        sp40[1] = arg0->position[1] + 300.0f;
        sp40[2] = arg0->position[2];
        _sumumbofx_entrypoint_12(mem, sp40, D_808013C0_chcrusherboulder, D_808013C8_chcrusherboulder);
        break;
    case 4:
    case 5:
        _sumumbofx_entrypoint_16(mem, 0.5f);
        break;
    case 3:
        _subaddieaudioquick_entrypoint_2(arg0, arg0->position, D_80801360_chcrusherboulder);
        func_800E1610(0, 10.0f, 0.8f, arg0->position);
        break;
    case 6:
        arg0->position[1] = 15.0f;
        break;
    case 7:
        flag_setValueTrue(0x4FF);
        flag_setValueTrue(0);
        *(u8*)((u8*)arg0 + 0x74) = *(u8*)((u8*)arg0 + 0x74) & 0xFFBF;
        break;
    case 12:
        _subaddieaudioloop_entrypoint_2(arg0);
        v = _subaddieaudioloop_entrypoint_3(*(u8*)((u8*)arg0 + 0x24));
        *(f32*)((u8*)arg0 + 0x24) = *(f32*)&v;
        break;
    case 8:
        _sumumbofx_entrypoint_0(arg0, 1, 0x2D, (s16)_chmumbopad_entrypoint_0(1));
        mem2 = actor_getAdditionalMem(arg0, 1);
        _sumumbofx_entrypoint_2(mem2);
        _sumumbofx_entrypoint_24(mem2, 0.65f);
        _sumumbofx_entrypoint_15(mem2, 3.0f);
        _sumumbofx_entrypoint_25(mem2, 0x80, D_808013B4_chcrusherboulder);
        func_8010A800(arg0, 2);
        sp2C[0] = arg0->position[0];
        sp2C[1] = arg0->position[1] + 300.0f;
        sp2C[2] = arg0->position[2];
        _sumumbofx_entrypoint_12(mem2, sp2C, D_808013C0_chcrusherboulder, D_808013C8_chcrusherboulder);
        func_80800210_chcrusherboulder(arg0);
        _capod_entrypoint_13(arg0->unk0, NULL, 6, 0x4810);
        arg0->unk58 = 22.5f;
        break;
    case 11:
        _capod_entrypoint_13(arg0->unk0, NULL, 8, 0x2830);
        *(u8*)((u8*)arg0 + 0x65) = *(u8*)((u8*)arg0 + 0x65) & 0xFFFE;
        arg0->unk58 = 3.0f;
        func_808010EC_chcrusherboulder();
        event_sendToActorsOfType(0x180, 0xA, 0);
        _subaddieaudioquick_entrypoint_2(arg0, D_808013D4_chcrusherboulder, D_80801374_chcrusherboulder);
        break;
    case 9:
    case 10:
        break;
    }
}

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
