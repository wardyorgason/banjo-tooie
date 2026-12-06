#include "ch/fireicestorm.h"

void func_800C3FF0(s32, f32, s32);
s32 func_800BBCB8(f32[3], f32[3], f32, s32, s32*);
s32 _subaddiedialog_entrypoint_11(Unk80132ED0*, u32, u32, f32*, u32);
void func_80101FDC(Actor*, u32);
void func_80108B04(Actor*, u32);
s32 func_800A9C98();
f32 rand_fBounded(f32, f32);
void _chexploder_entrypoint_3(void*, void*, u32);
s32 func_800E1610(s32, f32, f32, f32*);
void func_80018820(s32, f32, f32);
void func_8010D930(s32, s32, f32*, s32*);
s32 func_800EA090(void);
s32 func_800BEA88(s32);
void _idworldmake_entrypoint_1(s32, s32, s32, s32);
void actor_mark_delete(Actor*);
void _subaddiemarker_entrypoint_1(Actor*, s32, s32, f32*, s32);
void func_80800558_chfireicestorm(Actor*, s32);
void func_80800608_chfireicestorm(Actor*);
Actor* func_808007EC_chfireicestorm(Actor*);
void ml_vec3f_copy(f32[3], f32[3]);
Actor* func_80108528(s32, f32[3], s32, Actor**);
void func_80102FDC(Actor*, f32);
s32 actor_disableCollision(Actor*);
void _subaddieDll_entrypoint_0(Actor*);
void ml_getdiff_vec3f(f32*, f32*, f32*);
void ml_vec3f_set_length(f32[3], f32);
void ml_vec3f_assign_value(f32[3], f32, f32, f32);
void func_80103140(Actor*, u32, u16);
void _capod_entrypoint_13(void*, s32, s32, s32);
extern s32 D_80800E80_chfireicestorm;
extern s32 D_80800E94_chfireicestorm;
f32 func_800F5BF0(s32, f32*);
void func_80800A50_chfireicestorm(Actor*);
void ml_getScaledVec3f(f32*, f32*, f32);
void ml_vec3f_sum(f32*, f32*, f32*);
s32 func_800C6A7C(f32*, f32*, f32*, s32);
f32 time_getDelta(void);
s32 timer_reachedZero(f32*);
void _subaddieaudioloop_entrypoint_5(Actor*, f32*, s32, s32, s32*);
s32 event_sendToActorsOfType(s32, s32, s32);
void _subaddiefade_entrypoint_3(Actor*);
void ml_vec3f_add(f32*, f32*);
void func_80800D0C_chfireicestorm(Actor*);
void func_80800DC8_chfireicestorm(Actor*);
void func_80800E08_chfireicestorm(Actor*);
extern s32 D_80800F38_chfireicestorm;
s32 func_80800BA4_chfireicestorm(Actor*, s32, Unk80132ED0*);
void* func_80101080(void);
Actor* func_80106790(Unk80132ED0*);
void _chexploder_entrypoint_9(Actor*, s32, s32);
s32 _capod_entrypoint_17(f32);
s32 func_800F6438(u32);
s32 func_800F6478(s32);
s32 func_800F7B9C(s32, u32);
extern f32 D_80800F4C_chfireicestorm;
extern f32 D_80800F54_chfireicestorm;

extern ActorData D_80800EA8_chfireicestorm;
ActorData* chfireicestorm_entrypoint_0()
{
    return &D_80800EA8_chfireicestorm;
}
extern ActorData D_80800EF0_chfireicestorm;
ActorData* chfireicestorm_entrypoint_1()
{
    return &D_80800EF0_chfireicestorm;
}
#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/fire/icestorm/func_80800018_chfireicestorm.s")
#else
// NONMATCHING: only frame size (0x50 vs 0x48), spill slot offsets and the order of two `li`s differ
void func_80800018_chfireicestorm(Actor* arg0)
{
    s32 sp34;
    s32 sp30;
    f32 sp38[3];

    flag_setValueFalse(FLAG3_9FB_UNK);
    if (((u32)*(u16*)((u8*)arg0 + 0x76) >> 7) != 0x32)
    {
        arg0->unk64_20 = 1;
    }
    else
    {
        arg0->unk64_20 = 0;
    }
    sp34 = arg0->unk64_20 ? 0x1D5 : 0x1D6;
    sp30 = arg0->unk64_20 ? 0x43E : 0x43F;
    if (func_800A9C98())
    {
        flag_setValueFalse(sp34);
        flag_setValueTrue(sp30);
    }
    if (flag_getValue(sp34))
    {
        actor_mark_delete(arg0);
        return;
    }
    if (func_800A9C98())
    {
        arg0->unk58 = 5.0f;
    }
    else
    {
        arg0->unk58 = 30.0f;
    }
    if (flag_getValue(sp30))
    {
        func_80800558_chfireicestorm(arg0, 3);
    }
    arg0->unk64_19 = flag_getValue(0x49) || arg0->unk64_20;
    if (!arg0->unk64_19)
    {
        _subaddiemarker_entrypoint_1(arg0, 0x320, 0x32, sp38, 1);
        ml_vec3f_copy((f32*)arg0->actorData, sp38);
        _subaddiemarker_entrypoint_1(arg0, 0x320, 0x33, sp38, 1);
        ml_vec3f_copy((f32*)(arg0->actorData + 4), sp38);
    }
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/fire/icestorm/func_808001CC_chfireicestorm.s")
#else
// NONMATCHING: lhu of 0x72 into a1 instead of v0 (register only); func_80800980 now returns s32
s32 func_80800980_chfireicestorm(Actor*, u32, u32);
void func_80800940_chfireicestorm(s32);
s32 func_808009C8_chfireicestorm(Actor*);

void func_808001CC_chfireicestorm(Actor* arg0)
{
    s32 idx;

    idx = character_getActiveIndex();
    if (!func_800F6478(idx)) {
        return;
    }
    if (func_800F55FC(idx) & 0x20000000) {
        return;
    }
    switch (arg0->unk70_10) {
    case 1:
        if (!timer_reachedZero_dupe(&arg0->unk58)) {
            return;
        }
        if (_subaddiedialog_entrypoint_16()) {
            if (!func_80800980_chfireicestorm(arg0, arg0->unk64_20 ? 0x12D0 : 0x12CF, 4)) {
                return;
            }
            func_80800940_chfireicestorm(arg0);
            func_80800558_chfireicestorm(arg0, 2);
        }
        break;
    case 3:
        if (!timer_reachedZero(&arg0->unk58)) {
            return;
        }
        func_80800940_chfireicestorm(arg0);
        func_80800558_chfireicestorm(arg0, 4);
        break;
    case 4:
        if (flag_getValue(0x6CD)) {
            return;
        }
        if (func_800A9C98()) {
            return;
        }
        if (timer_reachedZero(&arg0->unk58)) {
            func_80800558_chfireicestorm(arg0, 3);
            return;
        }
        if (!timer_reachedZero((f32*)((u8*)arg0 + 0x24))) {
            return;
        }
        if (func_808009C8_chfireicestorm(arg0)) {
            break;
        }
        func_80108B04(arg0, 0);
        *(f32*)((u8*)arg0 + 0x24) = rand_fBounded(3.0f, 4.0f);
        break;
    }
}
#endif

void func_80800360_chfireicestorm(s32 arg0)
{
    flag_setValueFalse(FLAG3_9FB_UNK);
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/fire/icestorm/func_80800384_chfireicestorm.s")
#else
// NONMATCHING: the inner s16 switch value is loaded into v1 instead of v0 (register only)
void func_80800558_chfireicestorm(Actor*, s32);
void func_80800608_chfireicestorm(Actor*);
Actor* func_808007EC_chfireicestorm(Actor*);
void func_8080048C_chfireicestorm(Actor*);

s32 func_80800384_chfireicestorm(Actor* arg0, s32 arg1, s32 arg2)
{
    switch (arg1) {
        case 0x2E:
            switch (*(s16 *)&arg2) {
                case 0x12CF:
                    flag_setValueTrue(0x43F);
                    break;
                case 0x12D0:
                    flag_setValueTrue(0x43E);
                    break;
            }
            func_80800558_chfireicestorm(arg0, 4);
            break;
        case 0x3D:
            switch (*(s32 *)&arg2) {
                case 0:
                    if (!flag_getValue(0x6CD)) {
                        func_80800608_chfireicestorm(arg0);
                    }
                    break;
                case 1:
                    func_808007EC_chfireicestorm(arg0);
                    break;
            }
            break;
        case 0x95:
            func_8080048C_chfireicestorm(arg0);
            break;
        default:
            return 0;
    }
    return 1;
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/fire/icestorm/func_8080048C_chfireicestorm.s")
#else
// NONMATCHING: only frame size (0x30 vs 0x28) and spill slot offsets differ
void func_8080048C_chfireicestorm(Actor* arg0)
{
    s32 sp2C;
    s32 v;
    s32 a;
    s32 b;
    s32 r;

    sp2C = 0;
    v = 0;
    r = func_800EA090();
    if (arg0->unk64_20) {
        if (r == 6) {
            sp2C = 1;
        }
        if (r == 10) {
            sp2C = 1;
            v = 1;
        }
    }
    if (v) {
        a = func_800BEA88(0);
        b = func_800BEA88(1);
        if (a) {
            _idworldmake_entrypoint_1(a, 0x596, 1, 1);
        }
        if (b) {
            _idworldmake_entrypoint_1(b, 0x65E, 2, 1);
        }
    }
    if (sp2C) {
        actor_mark_delete(arg0);
    }
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/fire/icestorm/func_80800558_chfireicestorm.s")
#else
// NONMATCHING: only instruction scheduling differs around the rand_fBounded call
void func_80800558_chfireicestorm(Actor* arg0, s32 arg1)
{
    s32 sp24;

    sp24 = 0;
    func_80101FDC(arg0, arg1);
    switch (arg1) {
        case 3:
            if (func_800A9C98()) {
                arg0->unk58 = 5.0f;
            } else {
                arg0->unk58 = 30.0f;
            }
            break;
        case 4:
            arg0->unk58 = 15.0f;
            sp24 = 1;
            *(f32 *)&arg0->actorData[3] = rand_fBounded(3.0f, 4.0f);
            break;
    }
    flag_setValue(0x9FB, sp24);
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/fire/icestorm/func_80800608_chfireicestorm.s")
#else
// NONMATCHING: stack slots 4 bytes higher and float constants as .rodata instead of R_ labels
void func_80800608_chfireicestorm(Actor* arg0)
{
    f32 sp40[3];
    f32 sp34[3];
    Actor* a;
    f32 t;

    func_800F5BF0(character_getActiveIndex(), sp40);
    ml_vec3f_copy(sp34, sp40);
    sp34[0] += rand_fBounded(-100.0f, 100.0f);
    sp34[1] += 2500.0f;
    sp34[2] += rand_fBounded(-100.0f, 100.0f);
    a = func_80108528(0x4FD, sp34, 0, &arg0);
    a->unk64_20 = arg0->unk64_20;
    func_80102FDC(a, rand_fBounded(0.95f, 1.25f));
    ml_getdiff_vec3f((f32*)(a->actorData + 4), sp40, sp34);
    ml_vec3f_set_length((f32*)(a->actorData + 4), rand_fBounded(2750.0f, 3250.0f));
    t = rand_fBounded(50.0f, 100.0f);
    ml_vec3f_assign_value((f32*)a->actorData, t, 0.0f, rand_fBounded(5.0f, 10.0f));
    func_80103140(a, arg0->unk64_20 ? 0x814 : 0x815, a->unk0->unk16);
    func_8010D930(4, a->unk70_0 & 1, sp34,
                  arg0->unk64_20 ? &D_80800E94_chfireicestorm : &D_80800E80_chfireicestorm);
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/fire/icestorm/func_808007EC_chfireicestorm.s")
#else
// NONMATCHING: vec3f locals 4 bytes off in the frame; likely-branch/load hoist scheduling
Actor* func_808007EC_chfireicestorm(Actor* arg0)
{
    f32 sp38[3];
    f32 sp2C[3];
    Actor* a;

    ml_vec3f_copy(sp2C, (f32*)((u8*)arg0 + 0x18));
    ml_vec3f_copy(sp38, (f32*)((u8*)arg0 + 0x28));
    a = func_80108528(0x4FD, sp2C, 0, &arg0);
    a->unk3C = arg0->unk0;
    a->unk64_20 = 0;
    a->unk64_19 = 1;
    func_80102FDC(a, 2.0f);
    actor_disableCollision(a);
    _subaddieDll_entrypoint_0(a);
    ml_getdiff_vec3f((f32*)((u8*)a + 0x28), sp38, sp2C);
    ml_vec3f_set_length((f32*)((u8*)a + 0x28), 2000.0f);
    ml_vec3f_assign_value((f32*)((u8*)a + 0x18), rand_fBounded(50.0f, 100.0f), 0.0f, rand_fBounded(5.0f, 10.0f));
    func_80103140(a, 0x815, a->unk0->unk16);
    if (a->unk64_19 == 0) {
        func_8010D930(4, a->unk70_0 & 1, sp2C, &D_80800E80_chfireicestorm);
    }
    _capod_entrypoint_13(a->unk0, 0, 0x27, 0x10);
    return arg0;
}
#endif

void func_80800940_chfireicestorm(s32 arg0)
{
    func_800C3FF0(0x605, 0.8f, 0x7FFF);
    func_800C3FF0(0x604, 1.0f, 0x7FFF);
}

s32 func_80800980_chfireicestorm(Actor* arg0, u32 arg1, u32 arg2)
{
    s32 sp10;

    if (arg0->unk64_20) {
        sp10 = 0x75;
    } else {
        sp10 = 0x76;
    }
    return _subaddiedialog_entrypoint_11(arg0->unk0, arg1, arg2, NULL, sp10);
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/fire/icestorm/func_808009C8_chfireicestorm.s")
#else
// NONMATCHING: only register names differ (v1/t0 vs t0/t1) in the final byte-flag update
s32 func_808009C8_chfireicestorm(Actor* arg0)
{
    if (arg0->unk64_19) {
        return 0;
    }
    if (flag_getValue(0xA24)) {
        func_80101FDC(arg0, 5);
        func_80108B04(arg0, 1);
        *(u8 *)((u8 *)arg0 + 0x65) |= 8;
        return 1;
    }
    return 0;
}
#endif

void func_80800A40_chfireicestorm(Actor* arg0)
{
    arg0->unk58 = 8.0f;
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/fire/icestorm/func_80800A50_chfireicestorm.s")
#else
// NONMATCHING: pos/delta spill slots 4 bytes lower (sp+0x28/0x2C vs 0x2C/0x30)
void func_80800A50_chfireicestorm(Actor* arg0)
{
    s32 sp64;
    f32 sp58[3];
    f32 sp4C[3];
    f32 sp40[3];
    f32 sp34[3];
    f32* pos;
    f32 delta;

    if (arg0->unk70_10 != 1) {
        return;
    }
    delta = time_getDelta();
    ml_getScaledVec3f(sp58, (f32*)((u8*)arg0 + 0x28), delta);
    pos = arg0->position;
    ml_vec3f_sum(sp4C, pos, sp58);
    sp64 = func_800C6A7C(pos, sp4C, sp34, 0x20020);
    ml_vec3f_copy(pos, sp4C);
    if (arg0->unk64_19) {
        _subaddieaudioloop_entrypoint_5(arg0, pos, 1, 0x5DC, &D_80800F38_chfireicestorm);
    }
    if (sp64) {
        if (arg0->unk64_19) {
            event_sendToActorsOfType(0x4A4, 0x40, 0);
        }
        func_80800D0C_chfireicestorm(arg0);
    } else if (timer_reachedZero(&arg0->unk58)) {
        _subaddiefade_entrypoint_3(arg0);
    }
    ml_getScaledVec3f(sp40, (f32*)((u8*)arg0 + 0x18), delta);
    ml_vec3f_add((f32*)((u8*)arg0 + 0x44), sp40);
    if (arg0->unk64_20) {
        func_80800E08_chfireicestorm(arg0);
    } else {
        func_80800DC8_chfireicestorm(arg0);
    }
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/fire/icestorm/func_80800BA4_chfireicestorm.s")
#else
// NONMATCHING: arg2 kept in s1 instead of spilled; delay-slot/branch-likely scheduling; reg numbers
s32 func_80800BA4_chfireicestorm(Actor* arg0, s32 arg1, Unk80132ED0* arg2)
{
    Actor* a;
    f32* p;
    f32* end;
    u32 idx;

    switch (arg1) {
    case 0x90:
        a = func_80106790((Unk80132ED0*)func_80101080());
        _chexploder_entrypoint_9(a, 1, 2);
        _subaddiefade_entrypoint_3(a);
        return 1;
    case 0x3E:
        func_80800D0C_chfireicestorm(arg0);
        if (arg2->unk24_22 == 0) {
            idx = (u32)*(u16*)((u8*)arg2 + 0x1A) >> 5;
            if (func_800F6438(idx)) {
                if (func_800F6478(idx)) {
                    func_800F7B9C(idx, 0x51);
                }
            }
        }
        return 1;
    case 0xE:
        p = &D_80800F4C_chfireicestorm;
        end = &D_80800F54_chfireicestorm;
        do {
            if (_capod_entrypoint_17(*p)) {
                func_8010D930(4, arg0->unk70_0 & 1, arg0->position, &D_80800F54_chfireicestorm);
                return 3;
            }
            p++;
        } while (p != end);
        return 3;
    case 0xB:
        a = func_80106790(arg0->unk3C);
        func_80800558_chfireicestorm(a, 4);
        actor_mark_delete(arg0);
        return 3;
    }
    return 0;
}
#endif

extern s32 D_80800F68_chfireicestorm;
extern s32 D_80800F7C_chfireicestorm;

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/fire/icestorm/func_80800D0C_chfireicestorm.s")
#else
// NONMATCHING: only the stack slot of the saved position pointer differs (36 vs 32)
void func_80800D0C_chfireicestorm(Actor* arg0)
{
    s32 n;
    f32* pos;

    n = 0x14;
    if (!arg0->unk64_19) {
        n = 0x1C;
    }
    pos = arg0->position;
    _chexploder_entrypoint_3(arg0, pos, n);
    func_800E1610(2, 150.0f, 0.85f, pos);
    func_80018820(0, 2.0f, 0.3f);
    func_8010D930(4, arg0->unk70_0, pos,
                  arg0->unk64_20 ? &D_80800F68_chfireicestorm : &D_80800F7C_chfireicestorm);
    func_80101FDC(arg0, 2);
}
#endif

extern s32 D_80800F94_chfireicestorm;

void func_80800DC8_chfireicestorm(Actor* arg0)
{
    func_800BBCB8(arg0->position, NULL, arg0->scale, 1, &D_80800F94_chfireicestorm);
}

extern s32 D_80800FCC_chfireicestorm;
extern s32 D_80800FFC_chfireicestorm;

void func_80800E08_chfireicestorm(Actor* arg0)
{
    func_800BBCB8(arg0->position, NULL, arg0->scale, 1, &D_80800FCC_chfireicestorm);
    func_800BBCB8(arg0->position, NULL, arg0->scale, 2, &D_80800FFC_chfireicestorm);
}
