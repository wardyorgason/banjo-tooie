#include "common.h"

extern ActorData D_808011A8_chkingjinjo;
ActorData* chkingjinjo_entrypoint_0()
{
    return &D_808011A8_chkingjinjo;
}
extern ActorData D_808011F0_chkingjinjo;
ActorData* chkingjinjo_entrypoint_1()
{
    return &D_808011F0_chkingjinjo;
}
typedef struct {
    /* 0x00 */ u8 pad0[0x48];
    /* 0x48 */ f32 unk48;
    /* 0x4C */ u8 pad4C[0xC];
    /* 0x58 */ f32 unk58;
} KingjinjoActor;

void func_80800C18_chkingjinjo(Actor *);
void func_80800C60_chkingjinjo(Actor *, s32, s32);
void func_80800D80_chkingjinjo(Actor *);
void func_80800E58_chkingjinjo(Actor *);
void func_80800F74_chkingjinjo(Actor *, void *);
void func_80800B28_chkingjinjo(Actor *);
void func_80800CFC_chkingjinjo(Actor *, s32, s32);
void _suexpression_entrypoint_8(Actor *, u32);
void _capod_entrypoint_2(void *, s32, s32);
void _capod_entrypoint_3(u32);
void _capod_entrypoint_6(void *, s32, s32);
void _capod_entrypoint_7(s32, s32);
void _capod_entrypoint_8(s32);
s32 _subaddiedialog_entrypoint_7(Actor *, f32 *, s32 *);
s32 _gcdialogcamera_entrypoint_0(s32, s32);
void _gcdialogcamera_entrypoint_3(f32 *, f32);
void _gcdialogcamera_entrypoint_4(f32 *);
void _gcdialogcamera_entrypoint_5(f32 *);
void _gcdialogcamera_entrypoint_8(void);
s32 _glcutDll_entrypoint_20(void);
void func_800DF744(s32, s32);
void func_80101870(Actor *, void *);
void func_80102424(Actor *, s32);
s32 flag_getValue(s32);
s32 func_801022E4(Actor *);
void ml_vec3f_copy(f32 *, f32 *);
void ml_translateAngleDist(f32 *, f32, f32);
void _subaddieaudioquick_entrypoint_4(Actor *, f32 *, void *, void *);
void ml_vec3f_assign_value(f32 *, f32, f32, f32);
void ml_vec3f_apply_scale(f32 *, f32);
void ml_vec3f_add(f32 *, f32 *);
void _sudeflect_entrypoint_2(f32 *, f32 *, s32);
void* actor_getAdditionalMem(Actor *, u32);
s32 _subaddiemarker_entrypoint_1(Actor *, s32, s32, f32 *, s32);
f32 rand_fBounded(f32, f32);
s32 _subaddieDll_entrypoint_1(Actor *);
void _subaddierouteDll_entrypoint_3(Actor *, void *, f32 *);
s32 actor_enableCollision(Actor *);
s32 func_80104E78(Actor *);
void actor_mark_delete(Actor *);
void flag_setValueTrue(s32);
void _glcutDll_entrypoint_6(s32, s32);

extern f32 D_808012A0_chkingjinjo[];
extern f32 D_808012B0_chkingjinjo[];
extern f32 D_808012C0_chkingjinjo[];
extern f32 D_808012D0_chkingjinjo[];
extern f32 D_808012DC_chkingjinjo[];
extern f32 D_808012E8_chkingjinjo[];
extern f32 D_808012F8_chkingjinjo[];
extern f32 D_80801304_chkingjinjo[];

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/kingjinjo/func_80800018_chkingjinjo.s")
#else
// NONMATCHING: frame 8 bytes small, float temp slot sp+4, branch-likely vs beqz, register allocation
void func_80800018_chkingjinjo(Actor* arg0)
{
    void* mem;
    f32 sp2C[3];
    f32* pos;

    mem = actor_getAdditionalMem(arg0, 0);
    if (_glcutDll_entrypoint_20() != 0) {
        func_80102424(arg0, 0xB);
        *(u8*)((u8*)arg0 + 0x75) &= ~0x10;
        return;
    }
    if (flag_getValue(0x360) != 0) {
        _subaddiemarker_entrypoint_1(arg0, 0x154, 0x32, sp2C, 1);
        pos = arg0->position;
        ml_vec3f_copy(pos, sp2C);
        ((KingjinjoActor*)arg0)->unk48 = rand_fBounded(0.0f, 360.0f);
        _subaddieDll_entrypoint_1(arg0);
        _subaddierouteDll_entrypoint_3(arg0, mem, pos);
        func_80102424(arg0, 6);
        actor_enableCollision(arg0);
        func_80104E78(arg0);
        *(u8*)((u8*)arg0 + 0x75) |= 0x10;
        arg0->unk58 = rand_fBounded(8.0f, 12.0f);
        ((f32*)mem)[3] = rand_fBounded(4.0f, 6.0f);
        *(u8*)((u8*)arg0 + 0x7B) |= 2;
        return;
    }
    if (flag_getValue(0x3B) == 0) {
        *(u8*)((u8*)arg0 + 0x75) &= ~0x10;
        return;
    }
    if (flag_getValue(0x43) == 0) {
        actor_mark_delete(arg0);
        return;
    }
    func_80102424(arg0, 9);
    *(u8*)((u8*)arg0 + 0x75) &= ~0x10;
}
#endif

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/kingjinjo/func_80800194_chkingjinjo.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/kingjinjo/func_80800634_chkingjinjo.s")

void func_808009D0_chkingjinjo(Actor *arg0)
{
    func_80800C18_chkingjinjo(arg0);
    _suexpression_entrypoint_8(arg0, 1);
}

void func_808009FC_chkingjinjo(Actor *arg0, s32 arg1, s32 arg2)
{
    switch (arg1) {
    case 0x14FD:
        flag_setValueTrue(0x1A5);
        func_80800CFC_chkingjinjo(arg0, 1, 0x30);
        func_80102424(arg0, 5);
        arg0->unk58 = 0.4f;
        break;
    case 0x1535:
        func_80800C18_chkingjinjo(arg0);
        func_80102424(arg0, 2);
        _glcutDll_entrypoint_6(0x143, 0x65);
        break;
    default:
        if (flag_getValue(0x360) != 0) {
            return;
        }
        if (arg0->unk6C_0 != 0) {
            func_80800C18_chkingjinjo(arg0);
        }
        func_80102424(arg0, flag_getValue(0x3B) ? 9 : 3);
        break;
    }
}

void func_80800AE4_chkingjinjo(Actor *arg0, s32 arg1)
{
    s32 r;

    r = _subaddiedialog_entrypoint_7(arg0, arg0->position, (s32 *)arg1);
    if (r != 0 && r != 0x1208) {
        func_80800C60_chkingjinjo(arg0, 3, 0);
    }
}

void func_80800B28_chkingjinjo(Actor *arg0)
{
    f32 sp24[3];

    if (func_801022E4(arg0) == 0x3A9) {
        ml_vec3f_copy(sp24, arg0->position);
        ml_translateAngleDist(sp24, arg0->rotation[1], -50.0f);
        _gcdialogcamera_entrypoint_3(D_808012A0_chkingjinjo, arg0->scale);
        _gcdialogcamera_entrypoint_4(sp24);
        _gcdialogcamera_entrypoint_5(arg0->rotation);
    } else {
        _gcdialogcamera_entrypoint_3(D_808012B0_chkingjinjo, arg0->scale);
        _gcdialogcamera_entrypoint_4(arg0->position);
        _gcdialogcamera_entrypoint_5(arg0->rotation);
    }
}

s32 func_80800BBC_chkingjinjo(Actor *arg0, s32 arg1, s32 arg2)
{
    if (_gcdialogcamera_entrypoint_0(arg1, arg2) != 0) {
        if (arg0->unk6C_0 != 2) {
            func_80800C60_chkingjinjo(arg0, 2, 1);
        }
        return 2;
    }
    return 1;
}

void func_80800C18_chkingjinjo(Actor *arg0)
{
    if (arg0->unk6C_0 != 0) {
        _capod_entrypoint_3(0);
        arg0->unk6C_0 = 0;
    }
}

void func_80800C60_chkingjinjo(Actor *arg0, s32 arg1, s32 arg2)
{
    switch (arg0->unk6C_0) {
    case 0:
        _capod_entrypoint_2(arg0->unk0, 0x17, 0);
    case 1:
        _capod_entrypoint_8(1);
        arg0->unk6C_0 = 2;
        func_80800B28_chkingjinjo(arg0);
        _gcdialogcamera_entrypoint_8();
    case 2:
        _capod_entrypoint_7(arg1, arg2);
        return;
    }
}

void func_80800CFC_chkingjinjo(Actor *arg0, s32 arg1, s32 arg2)
{
    switch (arg0->unk6C_0) {
    case 0:
        _capod_entrypoint_2(arg0->unk0, 0x17, arg2);
    case 2:
        arg0->unk6C_0 = 1;
    case 1:
        _capod_entrypoint_6(arg0->unk0, arg1, arg2);
        break;
    }
}

void func_80800D80_chkingjinjo(Actor *arg0)
{
    if (_glcutDll_entrypoint_20() != 0) {
        arg0->unk64_19 = 1;
        arg0->unk6C_0 = 1;
        return;
    }
    if (flag_getValue(0x3B) != 0 && flag_getValue(0x43) == 0) {
        arg0->unk6C_0 = 1;
        return;
    }
    if (flag_getValue(0x360) != 0) {
        func_80102424(arg0, 2);
        arg0->unk64_19 = 0;
        arg0->unk6C_0 = 2;
    } else {
        arg0->unk64_19 = 1;
        arg0->unk6C_0 = 1;
    }
}

void func_80800E58_chkingjinjo(Actor *arg0)
{
    f32 sp34[3];
    f32 sp28[3];

    if (arg0->unk70_10 == 1) {
        if (arg0->unk64_19) {
            _subaddieaudioquick_entrypoint_4(arg0, arg0->position, D_808012C0_chkingjinjo, D_808012E8_chkingjinjo);
            _subaddieaudioquick_entrypoint_4(arg0, arg0->position, D_808012D0_chkingjinjo, D_808012F8_chkingjinjo);
            _subaddieaudioquick_entrypoint_4(arg0, arg0->position, D_808012DC_chkingjinjo, D_80801304_chkingjinjo);
        }
    }
    ml_vec3f_assign_value(sp34, -280.0f, 0.0f, -250.0f);
    ml_vec3f_assign_value(sp28, 170.0f, 400.0f, 80.0f);
    ml_vec3f_apply_scale(sp34, arg0->scale);
    ml_vec3f_apply_scale(sp28, arg0->scale);
    ml_vec3f_add(sp34, arg0->position);
    ml_vec3f_add(sp28, arg0->position);
    _sudeflect_entrypoint_2(sp34, sp28, 10);
}

s32 func_80800F60_chkingjinjo(s32 arg0, s32 arg1, s32 arg2) 
{
    return 0;
}

void func_80800F74_chkingjinjo(Actor *arg0, void *arg1)
{
    func_800DF744(3, arg0->unk6C_0);
    func_800DF744(4, arg0->unk64_19);
    func_80101870(arg0, arg1);
}
