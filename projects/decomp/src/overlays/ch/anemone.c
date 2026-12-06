#include "common.h"

extern ActorData D_808008D8_chanemone;
extern ActorData D_80800964_chanemone;
extern u8 D_80800920_chanemone[];
extern u8 D_80800934_chanemone[];
extern u8 D_80800944_chanemone[];
extern u8 D_80800954_chanemone[];

ActorData* chanemone_entrypoint_0()
{
    return &D_808008D8_chanemone;
}

void func_8080000C_chanemone(Actor*);
void func_80800260_chanemone(Actor*);
s32 func_808002E8_chanemone(Actor*, s32, s32);
void func_808003A8_chanemone(Actor*);
void func_808005A0_chanemone(Actor*, s32);
s32 func_80800648_chanemone(Unk80132ED0*, f32*, f32, s32, s32);
ActorData* chanemone_entrypoint_1(void);

s32 func_8010D23C();
void func_8010D254(f32*);
u32 character_getActiveIndex(void);
s32 character_includedInTransformMask(s32, s32);
void _sudeflect_entrypoint_0(f32*, f32, f32, s32);
void _sudeflect_entrypoint_1(f32*, f32, f32, f32, s32);
void _subaddieaudioloop_entrypoint_5(Actor*, s32, s32, s32, s32*);
s32 _subaddieaudioquick_entrypoint_3(Actor*, f32*, u32*, f32);
s32 func_80101DDC(Actor*);
void func_80102424(Actor*, s32);
void _subaddieDll_entrypoint_4(Actor*, u32);
s32 actor_enableCollision(Actor*);
s32 actor_disableCollision(Actor*);
void func_80102FDC(Actor*, f32);
f32 time_getDelta(void);
f32 ml_vec3f_distance_sq(f32[3], f32[3]);
void ml_vec3f_copy(f32*, f32*);
void ml_translateAngleDist(f32*, f32, f32);
void func_800F18FC(f32*, f32*, f32*);
s32 timer_reachedZero(f32*);
f32 ml_absNormalizeAngle_f(f32);
f32 ml_clamp_f(f32, f32, f32);
f32 func_800F1FF0(f32, f32, f32, f32, f32);
f32 rand_fBounded(f32, f32);
s32 _subaddiesect_entrypoint_1(Actor*);
void _subaddiesect_entrypoint_2(Actor*, s32, s32);
void _subaddieaudioquick_entrypoint_2(Actor*, f32*, s32*);
void _subaddiecustomhits_entrypoint_0(Actor*, void*);
s32 func_8010262C(Unk80132ED0*, s32);
void func_800E0AFC(void*, u8, f32, f32, f32, f32);
Actor* func_80106790(Unk80132ED0*);
s32 func_800CB854(s32*);
void ml_vec3s_to_vec3f(f32*, s16*);
void ml_vec3f_add(f32*, f32*);
int position_isWithinRangeOf(f32*, f32, f32[3]);
s32 func_80103D98(Unk80132ED0*);
s32 func_801040A8(Actor*);
s32 func_800B1F8C(s32, f32*, s32, f32, s32, s32, f32*, f32, s32, s32);
f32 func_800F1DF4(f32*, f32*);
f32 func_800F1DCC(f32, f32);
f32 ml_normalizeAngle_f(f32);

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/anemone/func_8080000C_chanemone.s")
#else
// NONMATCHING: frame 8 too large / locals 4 bytes off, float in .rodata not R_808008A0_chanemone
void func_8080000C_chanemone(Actor* arg0) {
    f32* pos;
    s32 sp34;
    s32 sp30;

    sp34 = 4;
    sp30 = ((u32)*(u16*)((u8*)arg0 + 0x72) >> 10) != 3;
    func_808003A8_chanemone(arg0);
    if (func_8010D23C()) {
        if (((u32)*(u16*)((u8*)arg0 + 0x72) >> 10) != 1) {
            sp34 = 0x1E;
        }
        if (character_includedInTransformMask(character_getActiveIndex(), 0x400)) {
            sp34 |= 2;
        }
    }
    pos = arg0->position;
    if (sp30) {
        _sudeflect_entrypoint_1(pos, arg0->scale * 850.0f, 0.0f, arg0->scale * 600.0f, sp34);
        _sudeflect_entrypoint_0(pos, arg0->scale * 800.0f, arg0->scale * 600.0f, sp34);
    } else {
        _sudeflect_entrypoint_0(pos, arg0->scale * 250.0f, arg0->scale * 700.0f, sp34);
    }
    _subaddieaudioloop_entrypoint_5(arg0, (s32)pos, ((u32)*(u16*)((u8*)arg0 + 0x72) >> 10) == 1, 0x7D0, (s32*)D_80800920_chanemone);
    switch ((u32)*(u16*)((u8*)arg0 + 0x72) >> 10) {
        case 2:
            _subaddieaudioquick_entrypoint_3(arg0, pos, (u32*)D_80800934_chanemone, 0.2f);
            if (func_80101DDC(arg0)) {
                func_80102424(arg0, 3);
                arg0->unk58 = 6.0f;
            }
            break;
        case 3:
            if (timer_reachedZero(&arg0->unk58)) {
                func_80102424(arg0, 4);
            }
            break;
        case 4:
            _subaddieaudioquick_entrypoint_3(arg0, pos, (u32*)D_80800944_chanemone, 0.6f);
            if (func_80101DDC(arg0)) {
                func_80102424(arg0, 1);
                _subaddieDll_entrypoint_4(arg0, 0);
                actor_enableCollision(arg0);
            }
            break;
    }
}
#endif

void func_80800260_chanemone(Actor* arg0) {
    s32 sect;

    func_80102FDC(arg0, arg0->scale * 0.5f);
    arg0->unk54 = 0.0f;
    *(f32*)((u8*)arg0 + 0x28) = 0.0f;
    arg0->unk50 = 0.0f;
    *(f32*)((u8*)arg0 + 0x2C) = 0.0f;
    *(f32*)((u8*)arg0 + 0x34) = rand_fBounded(0.5f, 2.0f);
    sect = _subaddiesect_entrypoint_1(arg0);
    arg0->actorData[6] = sect;
    _subaddiesect_entrypoint_2(arg0, sect, 0);
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/anemone/func_808002E8_chanemone.s")
#else
// NONMATCHING: arg2 spilled to stack by original (a2 in register here), beql vs beq, dead b/move tail
extern void _chanemone_entrypoint_1(void);
s32 func_808002E8_chanemone(Actor* arg0, s32 arg1, s32 arg2) {
    s32 r;

    switch (arg1) {
        case 0x3F:
            func_808005A0_chanemone(arg0, arg2);
            return 1;
        case 0x95:
            _subaddiecustomhits_entrypoint_0(arg0, _chanemone_entrypoint_1);
            return 1;
        case 0x9C:
            r = func_8010262C(arg0->unk0, 1);
            if (r) {
                func_800E0AFC((void*)r, 0x64, 1.0f, *(f32*)((u8*)arg0 + 0x2C), *(f32*)((u8*)arg0 + 0x28), 0.0f);
            }
            return 1;
    }
    return 0;
}
#endif

void func_808003A8_chanemone(Actor* arg0) {
    f32 delta;
    f32 sp48[3];
    f32 sp3C[3];
    f32 sp34[2];

    delta = time_getDelta();
    if (func_8010D23C()) {
        func_8010D254(sp48);
        ml_vec3f_copy(sp3C, arg0->position);
        sp3C[1] += arg0->scale + 200.0f;
        ml_translateAngleDist(sp3C, arg0->rotation[1], arg0->scale * 300.0f);
        if (ml_vec3f_distance_sq(sp48, sp3C) < 2250000.0f) {
            func_800F18FC(sp3C, sp48, sp34);
            arg0->unk54 = sp34[1] - arg0->rotation[1];
            arg0->unk50 = -sp34[0];
        } else if (timer_reachedZero((f32*)&arg0->actorData[7])) {
            arg0->unk54 = rand_fBounded(-60.0f, 60.0f);
            arg0->unk50 = rand_fBounded(-50.0f, 50.0f);
            *(f32*)&arg0->actorData[7] = rand_fBounded(0.5f, 2.0f);
        }
    } else {
        arg0->unk54 = 0.0f;
        arg0->unk50 = 0.0f;
    }
    arg0->unk54 = ml_clamp_f(ml_absNormalizeAngle_f(arg0->unk54), -60.0f, 60.0f);
    arg0->unk50 = ml_clamp_f(ml_absNormalizeAngle_f(arg0->unk50), -50.0f, 50.0f);
    *(f32*)((u8*)arg0 + 0x28) = func_800F1FF0(*(f32*)((u8*)arg0 + 0x28), arg0->unk54, 0.1f, 4.0f * delta, 60.0f * delta);
    *(f32*)((u8*)arg0 + 0x2C) = func_800F1FF0(*(f32*)((u8*)arg0 + 0x2C), arg0->unk50, 0.1f, 4.0f * delta, 60.0f * delta);
}

void func_808005A0_chanemone(Actor* arg0, s32 arg1) {
    s32 state;

    if ((*(u32*)((u8*)arg0 + 0x6C) & 0x1FF) != 1) {
        return;
    }
    state = (u32)*(u16*)((u8*)arg0 + 0x72) >> 10;
    switch (state) {
        case 1:
        case 4:
            _subaddieaudioquick_entrypoint_2(arg0, arg0->position, (s32*)D_80800954_chanemone);
            func_80102424(arg0, 2);
            _subaddieDll_entrypoint_4(arg0, 1);
            actor_disableCollision(arg0);
            break;
        case 3:
            arg0->unk58 = 6.0f;
            break;
    }
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/anemone/func_80800648_chanemone.s")
#else
// NONMATCHING: stack slot offsets of locals, tail register numbers, dead b before li 0x12, .rodata vs R_ label
s32 func_80800648_chanemone(Unk80132ED0* arg0, f32* arg1, f32 arg2, s32 arg3, s32 arg4) {
    Actor* s0;
    s32 sp64;
    f32 sp58[3];
    s32 tmp;
    s32 tmp2;
    s32 hit;
    f32 angle;

    s0 = func_80106790(arg0);
    switch (func_800CB854(&sp64)) {
        case 2:
            ml_vec3s_to_vec3f(sp58, (s16*)((u8*)arg0 + 0x1E));
            ml_vec3f_add(sp58, s0->position);
            return position_isWithinRangeOf(sp58, arg2 + (f32)(u32)*(u16*)((u8*)s0 + 0x68) * 0.8f * s0->scale, arg1);
        case 5:
            tmp = func_80103D98(arg0);
            if (!tmp) {
                return 0;
            }
            hit = func_800B1F8C(tmp, s0->position, (s32)s0->rotation, s0->scale, 0, func_801040A8(s0), arg1, arg2, arg3, 0x1E);
            break;
        default:
            tmp2 = func_80103D98(arg0);
            if (!tmp2) {
                return 0;
            }
            angle = ml_normalizeAngle_f(func_800F1DCC(func_800F1DF4(s0->position, arg1), s0->rotation[1]));
            if (angle < 90.0f) {
                arg4 = 0xC;
            } else if (angle < 180.0f) {
                arg4 = 0x18;
            } else {
                arg4 = 6;
                if (angle < 270.0f) {
                    arg4 = 0x12;
                }
            }
            hit = func_800B1F8C(tmp2, s0->position, (s32)s0->rotation, s0->scale, 0, func_801040A8(s0), arg1, arg2, arg3, arg4);
            break;
    }
    if (hit) {
        *(u16*)((u8*)s0 + 0x6E) = (hit & 0x1FF) | (*(u16*)((u8*)s0 + 0x6E) & 0xFE00);
    }
    return hit;
}
#endif

ActorData* chanemone_entrypoint_1(void) {
    return &D_80800964_chanemone;
}
