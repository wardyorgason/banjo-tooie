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

void func_80800AE4_chkingjinjo(Actor *, s32);
extern u32 character_getActiveIndex(void);
extern s32 _subaddiedialog_entrypoint_11(void *, u32, u32, f32 *, u32);
extern u8 D_80801238_chkingjinjo[];
extern s16 D_80801254_chkingjinjo[];
extern s32 D_80801264_chkingjinjo[];
extern s32 D_80801274_chkingjinjo[];
extern u8 D_80801284_chkingjinjo[];
extern s32 timer_reachedZero(f32 *);
extern s32 timer_reachedZero_dupe(f32 *);
extern void character_getCoords(s32, f32 *);
extern void collectable_spawnItem(u32, u32, f32 *, u32, void *);
extern u8 _subaddieaudioquick_entrypoint_1(Actor *, f32 *);
extern void _subaddieaudioquick_entrypoint_2(Actor *, f32 *, s32 *);
extern u8 func_800C4350(u8, f32 *, s16 *);
extern s32 func_800C0638(void);
extern s32 func_8010CAC0(f32 *, u32);
extern s32 rand_iBounded(s32, s32);
extern s32 func_8010D248(void);
extern s32 func_8010C500(Actor *);
extern f32 func_8010CD28(Actor *);
extern void _subaddierouteDll_entrypoint_5(Actor *, void *, u16, f32, f32, f32);
extern void _subaddierouteDll_entrypoint_6(Actor *, void *, u16, u32, f32, s32, s32);
extern void _subaddierouteDll_entrypoint_7(Actor *, void *, f32, f32, f32, s32);
extern s32 func_8010B990(Actor *, s32);
extern s32 func_8010C9B0(f32 *, u32);
extern s32 func_8010CD88(Actor *, f32, f32);
extern s32 func_80101E14(Actor *, f32);
extern s32 func_80101DDC(Actor *);
extern void func_80102BF8(Actor *, f32, f32, f32);
extern s32 func_800C3D78(u8);
extern void func_800C3CE8(u8);
extern void func_800F4EC8(s32, f32 *, f32, s32, f32);
extern s32 func_80102320(Actor *, f32, f32);
extern s32 _suexpression_entrypoint_20(Actor *);
extern void _suexpression_entrypoint_18(s32, s32);
extern void _suexpression_entrypoint_10(s32, void *, u32);

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/kingjinjo/func_80800194_chkingjinjo.s")
#else
// NONMATCHING: frame 72 vs 80 (stack slots 8 lower), li vs move for a zero arg, jump-table/R_ labels
void func_80800194_chkingjinjo(Actor *arg0)
{
    u8 *mem;
    f32 sp40[3];

    mem = actor_getAdditionalMem(arg0, 0);
    switch (arg0->unk70_10) {
    case 3:
        func_80800AE4_chkingjinjo(arg0, (s32)D_80801238_chkingjinjo);
        break;
    case 5:
        if (timer_reachedZero(&arg0->unk58)) {
            character_getCoords(character_getActiveIndex(), sp40);
            sp40[1] += 200.0f;
            collectable_spawnItem(0x5A, 1, sp40, 1, 0);
            func_80102424(arg0, 4);
        }
        break;
    case 6:
        if (timer_reachedZero((f32 *)(mem + 0xC))) {
            if (arg0->unk5F == 0) {
                arg0->unk5F = _subaddieaudioquick_entrypoint_1(arg0, arg0->position);
            }
            arg0->unk5F = func_800C4350(arg0->unk5F, arg0->position, D_80801254_chkingjinjo);
            *(f32 *)(mem + 0xC) = rand_fBounded(4.0f, 6.0f);
        }
        if (!func_800C0638()) {
            if (func_8010CAC0(arg0->position, 0x3E8)) {
                if (timer_reachedZero_dupe(&arg0->unk58)) {
                    _subaddiedialog_entrypoint_11(arg0->unk0, rand_iBounded(0, 6) + 0x152F, 0x44, arg0->position, 0xA5);
                    arg0->unk58 = rand_fBounded(8.0f, 12.0f);
                }
            }
        }
        if (func_8010D248() && func_8010C500(arg0)) {
            arg0->unk54 = func_8010CD28(arg0);
        }
        *(f32 *)((u8 *)arg0 + 0x24) = arg0->scale * 60.0f;
        _subaddierouteDll_entrypoint_7(arg0, mem, arg0->rotation[1], arg0->unk54, 400.0f, 0x4000);
        _subaddierouteDll_entrypoint_6(arg0, mem, *(u16 *)(mem + 6), 0x7F, 0.2f, 0x14, 0x28);
        _subaddierouteDll_entrypoint_5(arg0, mem, *(u16 *)(mem + 6), 0.1f, 4.0f, 80.0f);
        func_8010B990(arg0, 0x1405);
        if (func_8010C9B0(arg0->position, 0xC8)) {
            if (func_8010CD88(arg0, 180.0f, 60.0f)) {
                func_80102424(arg0, 8);
            }
        }
        break;
    case 7:
        if (func_80101E14(arg0, 0.3f)) {
            if (arg0->unk5F != 0) {
                if (func_800C3D78(arg0->unk5F)) {
                    func_800C3CE8(arg0->unk5F);
                }
            }
            _subaddieaudioquick_entrypoint_2(arg0, arg0->position, D_80801264_chkingjinjo);
        }
        if (func_80101DDC(arg0)) {
            func_80102424(arg0, 6);
        }
        break;
    case 8:
        if (func_8010D248() && func_8010C500(arg0)) {
            arg0->unk54 = func_8010CD28(arg0);
        }
        func_80102BF8(arg0, 0.1f, 4.0f, 80.0f);
        if (func_80101E14(arg0, 0.3f)) {
            if (arg0->unk5F != 0) {
                if (func_800C3D78(arg0->unk5F)) {
                    func_800C3CE8(arg0->unk5F);
                }
            }
            _subaddieaudioquick_entrypoint_2(arg0, arg0->position, D_80801274_chkingjinjo);
        }
        if (func_80101DDC(arg0)) {
            func_80102424(arg0, 6);
        }
        break;
    case 9:
        func_80800AE4_chkingjinjo(arg0, (s32)D_80801284_chkingjinjo);
        break;
    case 4:
        break;
    }
    if (flag_getValue(0x360)) {
        func_800F4EC8(character_getActiveIndex(), arg0->position, arg0->scale * 300.0f, 0, arg0->scale * 90.0f);
    } else if (func_801022E4(arg0) == 0x3A9) {
        if (func_80102320(arg0, 0.55f, 0.95f)) {
            _suexpression_entrypoint_18(_suexpression_entrypoint_20(arg0), 1);
        }
    }
    _suexpression_entrypoint_10(_suexpression_entrypoint_20(arg0), arg0->unk0, 0);
}
#endif

void func_808009FC_chkingjinjo(Actor *, s32, s32);
s32 func_80800BBC_chkingjinjo(Actor *, s32, s32);
extern Actor *_subaddiefind_entrypoint_2(s32, s32);
extern void func_801032B0(Actor *, s32, s32);
extern void _subaddierouteDll_entrypoint_1(Actor *);
extern u32 character_getActiveIndex(void);
extern void func_800F497C(s32);
extern void func_800F49A8(s32, s32);
extern void func_800F49D4(s32, void *, s32);
extern void func_800F4A58(s32, f32 *, f32);
extern s32 func_8010D5DC(s32, s32);
extern s32 _suexpression_entrypoint_7(Actor *, u32, s16);
extern void _suexpression_entrypoint_12(s32, f32, f32);
extern void _suexpression_entrypoint_17(s32, s32);
extern s32 _subaddiedialog_entrypoint_11(void *, u32, u32, f32 *, u32);
extern u32 _gcgoto_entrypoint_1(u32, u32);
extern s32 func_801015D0(Actor *);

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/kingjinjo/func_80800634_chkingjinjo.s")
#else
// NONMATCHING: arg0 kept on the stack instead of $s0, frame size, stack slots of locals
s32 func_80800634_chkingjinjo(Actor *arg0, s32 arg1, s32 arg2)
{
    Actor *found;
    s32 idx;
    f32 sp50[3];
    f32 sp34[3];

    switch (arg1) {
    case 0x2E:
        func_808009FC_chkingjinjo(arg0, ((s16 *)&arg2)[0], ((s16 *)&arg2)[1]);
        return 1;
    case 0x3F:
        if (arg0->unk70_10 != 7) {
            func_80102424(arg0, 7);
        }
        return 1;
    case 0x52:
        func_80800B28_chkingjinjo(arg0);
        return 1;
    case 0x95:
        found = _subaddiefind_entrypoint_2(0x147, 0);
        if (found != NULL) {
            *(s32 *)((u8 *)arg0 + 0x3C) = *(s32 *)found;
        } else {
            *(s32 *)((u8 *)arg0 + 0x3C) = 0;
        }
        if (flag_getValue(0x360)) {
            func_801032B0(arg0, 0x897, *(u16 *)((u8 *)arg0->unk0 + 0x16));
            _subaddierouteDll_entrypoint_1(arg0);
        } else {
            if (!flag_getValue(0x1A5) && !flag_getValue(0x3B) && !_glcutDll_entrypoint_20()) {
                idx = character_getActiveIndex();
                _subaddiemarker_entrypoint_1(arg0, 0x154, 0x33, sp50, 1);
                func_800F497C(idx);
                func_800F49A8(idx, 1);
                func_800F49D4(idx, (void *)func_8010D5DC, (s32)arg0->unk0);
                func_800F4A58(idx, sp50, 300.0f);
                func_80800CFC_chkingjinjo(arg0, 5, 0x20);
                func_80102424(arg0, 1);
            }
            func_801032B0(arg0, 0x896, *(u16 *)((u8 *)arg0->unk0 + 0x16));
        }
        if (arg0->unk70_10 == 2) {
            idx = character_getActiveIndex();
            _subaddiemarker_entrypoint_1(arg0, 0x154, 0x34, sp34, 1);
            func_800F497C(idx);
            func_800F49A8(idx, 1);
            func_800F49D4(idx, (void *)func_8010D5DC, (s32)arg0->unk0);
            func_800F4A58(idx, sp34, 300.0f);
            func_80800CFC_chkingjinjo(arg0, 0x17, 0x2020);
        }
        arg0 = (Actor *)_suexpression_entrypoint_7(arg0, 1, flag_getValue(0x360) ? 0xA5 : 0xAE);
        _suexpression_entrypoint_12((s32)arg0, 60.0f, 20.0f);
        _suexpression_entrypoint_17((s32)arg0, 0x5DC);
        return 1;
    case 0x57:
        return func_80800BBC_chkingjinjo(arg0, arg2 & 0xFFFF, (u32)(arg2 & 0xFFFF0000) >> 16);
    case 0xB:
        if (arg2 == 1) {
            func_80800C60_chkingjinjo(arg0, 3, 1);
            _subaddiedialog_entrypoint_11(arg0->unk0, 0x1535, 6, arg0->position, 0xAE);
            return 4;
        }
        return 3;
    case 0x32:
        if (arg0->unk70_10 == 1) {
            _subaddiedialog_entrypoint_11(arg0->unk0, 0x14FD, 0xE, arg0->position, 0xAE);
        } else if (arg0->unk70_10 == 2) {
            _gcgoto_entrypoint_1(0x142, 1);
        }
        return 1;
    case 0x1F:
        func_801015D0(arg0);
        func_800DF744(3, 0);
        return 1;
    case 0xC: case 0xD: case 0xE: case 0xF: case 0x10: case 0x11: case 0x12: case 0x13:
    case 0x14: case 0x15: case 0x16: case 0x17: case 0x18: case 0x19: case 0x1A: case 0x1B:
    case 0x1C: case 0x1D: case 0x1E: case 0x20: case 0x21: case 0x22: case 0x23: case 0x24:
    case 0x25: case 0x26: case 0x27: case 0x28: case 0x29: case 0x2A: case 0x2B: case 0x2C:
    case 0x2D: case 0x2F: case 0x30: case 0x31: case 0x33: case 0x34: case 0x35: case 0x36:
    case 0x37: case 0x38: case 0x39: case 0x3A: case 0x3B: case 0x3C: case 0x3D: case 0x3E:
    case 0x40: case 0x41: case 0x42: case 0x43: case 0x44: case 0x45: case 0x46: case 0x47:
    case 0x48: case 0x49: case 0x4A: case 0x4B: case 0x4C: case 0x4D: case 0x4E: case 0x4F:
    case 0x50: case 0x51: case 0x53: case 0x54: case 0x55: case 0x56:
    default:
        return 0;
    }
}
#endif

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
