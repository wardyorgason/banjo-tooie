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
void ml_vec3f_copy(f32 dst[3], f32 src[3]);
void ml_translateAngleDist(f32*, f32, f32);
void func_8010A63C(Actor*);
void* actor_getAdditionalMem(Actor*, u32);
s32 func_80104004(Actor*, f32*, f32*);
void func_800EF934(f32[3], f32[3], f32);
f32 ml_max_f(f32, f32);
f32 ml_min_f(f32, f32);
void func_80101FDC(Actor*, u32);
void func_80103110(Actor*, u32);
void func_80800018_chfactorycrusher(Actor* arg0) {
    f32* mem;
    f32 sp50[3];
    f32 sp44[3];
    s32 i;

    ml_vec3f_copy((f32*)arg0->actorData, arg0->position);
    ml_vec3f_copy((f32*)&arg0->actorData[4], arg0->position);
    ml_translateAngleDist((f32*)&arg0->actorData[4], arg0->rotation[1], 500.0f);
    arg0->unk58 = 0.0f;
    func_8010A63C(arg0);
    mem = actor_getAdditionalMem(arg0, 0);
    if (func_80104004(arg0, sp50, sp44)) {
        func_800EF934(sp50, sp50, arg0->rotation[1]);
        func_800EF934(sp44, sp44, arg0->rotation[1]);
        for (i = 0; i < 3; i++) {
            mem[i] = ml_min_f(sp50[i], sp44[i]);
            mem[i + 3] = ml_max_f(sp50[i], sp44[i]);
        }
    }
    if (arg0->unk74_7 != 0x32) {
        func_80101FDC(arg0, 6);
        func_80103110(arg0, 0);
    }
}

s32 flag_getValue(s32);
s32 timer_reachedZero(f32*);
s32 timer_reachedZero_dupe(f32*);
s32 func_80800738_chfactorycrusher(Actor* arg0, f32* arg1);
s32 func_80800800_chfactorycrusher(Actor* arg0);
Actor* func_80800898_chfactorycrusher(Actor* arg0);
void func_808008B8_chfactorycrusher(Actor* arg0, f32 arg1);
void func_808008F0_chfactorycrusher(Actor* arg0);
void func_808006CC_chfactorycrusher(Actor* arg0);
s32 character_getCurrentHealth(s32);
s32 character_includedInTransformMask(s32, s32);
u32 character_getActiveIndex(void);
void func_800F7F98(u32, s32);
s32 event_sendToActorsOfType(s32, s32, s32);
void func_8010A624(Actor*);
u32 func_8010A654(Actor*, s32);
void _capod_entrypoint_13(Unk80132ED0*, Unk80132ED0*, u32, u32);
f32 func_800F12D4(f32, f32, f32, f32, f32);
s32 func_800E1610(s32, f32, f32, f32*);
void func_800E148C(s32, f32, f32);
void func_8010D640(f32*);
f32 mlAbsF(f32);
void func_80018820(s32, f32, f32);
void _subaddieaudioquick_entrypoint_2(Actor*, f32[3], s32*);
extern s32 D_80800AE0_chfactorycrusher[];

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/factory/crusher/func_80800150_chfactorycrusher.s")
#else
// NONMATCHING: frame size / stack slots (original keeps separate slots per case), a1/a3 setup scheduling, .rodata vs R_ label
void func_80800150_chfactorycrusher(Actor* arg0) {
    f32 sp5C;
    f32 sp48[3];
    s32 done;
    f32 r;
    f32 f2;
    s32* mem;
    Actor* other;

    mem = actor_getAdditionalMem(arg0, 0);
    other = func_80800898_chfactorycrusher(arg0);
    switch (arg0->unk70_10) {
    case 1:
        if (!flag_getValue(0x329) && !arg0->unk64_19 && mem[6] == 0 && timer_reachedZero_dupe(&arg0->unk58)) {
            arg0->unk64_20 = 0;
            if (func_80800738_chfactorycrusher(arg0, &sp5C)) {
                if (character_includedInTransformMask(character_getActiveIndex(), 0x10000) || character_getCurrentHealth(character_getActiveIndex()) >= 2) {
                    _capod_entrypoint_13(arg0->unk0, NULL, ((f32*)arg0->actorData)[0] < sp5C ? 0x22 : 0x1E, 0);
                    arg0->unk64_19 = 1;
                }
                func_800F7F98(character_getActiveIndex(), 1);
                arg0->unk64_20 = 1;
                event_sendToActorsOfType(0x3EE, 0xB9, 0);
                func_8010A624(arg0);
                func_8010A624(other);
            }
            func_80101FDC(arg0, 2);
            arg0->unk58 = 0.25f;
        }
        ((f32*)arg0->actorData)[7] = 0.0f;
        break;
    case 2:
        done = timer_reachedZero(&arg0->unk58);
        r = func_800F12D4(arg0->unk58, 0.0f, 0.25f, 1.0f, 0.0f);
        ((f32*)arg0->actorData)[7] = r;
        func_808008B8_chfactorycrusher(arg0, r);
        func_808008B8_chfactorycrusher(other, ((f32*)arg0->actorData)[7]);
        if (arg0->unk64_20) {
            func_808008F0_chfactorycrusher(arg0);
        }
        if (done) {
            if (arg0->unk74_7 == 0x32) {
                func_800E148C(func_800E1610(2, 80.0f, 0.85f, (f32*)&arg0->actorData[4]), 2000.0f, 8000.0f);
                func_8010D640(sp48);
                f2 = 800.0f / ml_max_f(800.0f, mlAbsF(sp48[2] - 4000.0f)) * 2.75f;
                if (0.25f < f2) {
                    func_80018820(0, f2, 0.35f);
                }
                _subaddieaudioquick_entrypoint_2(arg0, arg0->position, D_80800AE0_chfactorycrusher);
            }
            func_80800800_chfactorycrusher(arg0);
            func_80101FDC(arg0, 3);
            arg0->unk58 = 0.35f;
        }
        break;
    case 3:
        if (timer_reachedZero_dupe(&arg0->unk58)) {
            func_80101FDC(arg0, 4);
            arg0->unk58 = 1.5f;
        }
        ((f32*)arg0->actorData)[7] = 1.0f;
        break;
    case 4:
        done = timer_reachedZero(&arg0->unk58);
        r = func_800F12D4(arg0->unk58, 0.0f, 1.5f, 0.0f, 1.0f);
        ((f32*)arg0->actorData)[7] = r;
        func_808008B8_chfactorycrusher(arg0, r);
        func_808008B8_chfactorycrusher(other, ((f32*)arg0->actorData)[7]);
        if (done) {
            func_80101FDC(arg0, 1);
            if (arg0->unk64_20) {
                arg0->unk58 = 2.0f;
            } else {
                arg0->unk58 = 0.0f;
            }
            arg0->unk64_20 = 0;
        }
        break;
    case 5:
        func_808008B8_chfactorycrusher(arg0, ((f32*)arg0->actorData)[7]);
        func_808008B8_chfactorycrusher(other, ((f32*)arg0->actorData)[7]);
        break;
    }
    if (!arg0->unk64_19) {
        func_808006CC_chfactorycrusher(arg0);
        func_808006CC_chfactorycrusher(other);
        if (!arg0->unk64_20) {
            func_8010A654(arg0, arg0->unk7C_12);
            func_8010A654(other, other->unk7C_12);
        }
    }
}
#endif

Actor* func_80800898_chfactorycrusher(Actor* arg0);
Actor* _subaddiefind_entrypoint_1(Actor*, u32, s32, s32);
u32 character_getActiveIndex(void);
void func_800F7F98(u32, s32);
s32 event_sendToActorsOfType(s32, s32, s32);
s32 func_80800580_chfactorycrusher(Actor* arg0, s32 arg1, s32 arg2) {
    s32* mem;
    Actor* other;

    mem = actor_getAdditionalMem(arg0, 0);
    switch (arg1) {
    case 0x95:
        other = _subaddiefind_entrypoint_1(arg0, 0x3BA, -1, 0);
        if (other != NULL) {
            arg0->unk3C = other->unk0;
        }
        mem[6] = 0;
        break;
    case 0xB:
        if (arg2 == 0x1E || arg2 == 0x22) {
            other = func_80800898_chfactorycrusher(arg0);
            arg0->unk64_19 = 0;
            other->unk64_19 = arg0->unk64_19;
            func_800F7F98(character_getActiveIndex(), 0);
            event_sendToActorsOfType(0x3EE, 0xBA, 0);
        }
        return 3;
    default:
        return 0;
    }
    return 1;
}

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

void func_800F8418(s32, f32*);
#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/factory/crusher/func_808008F0_chfactorycrusher.s")
#else
// NONMATCHING: register numbers (f0/f2 swapped) and stack slots (coords at 0x2C vs 0x24); same jal list
void func_808008F0_chfactorycrusher(Actor* arg0) {
    f32 coords[3];
    Actor* other;
    u32 idx;
    f32 otherZ;
    f32 thisZ;

    idx = character_getActiveIndex();
    other = func_80800898_chfactorycrusher(arg0);
    otherZ = other->position[2];
    thisZ = arg0->position[2];
    character_getCoords(idx, coords);
    if (coords[2] < otherZ) {
        coords[2] = otherZ;
        func_800F8418(idx, coords);
    } else if (thisZ < coords[2]) {
        coords[2] = thisZ;
        func_800F8418(idx, coords);
    }
}
#endif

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
