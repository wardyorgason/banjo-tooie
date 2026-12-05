#include "common.h"

void _suexpression_entrypoint_8(Actor *, s32);
void _suexpression_entrypoint_18(s32, s32);
void func_80802728_sucoaster(Actor *, void *);

void *actor_getAdditionalMem(Actor *, u32);
s32 actor_disableCollision(Actor *);
s32 func_800CC338(f32 *, s32, s32);
s32 func_80101E14(Actor *, f32);
void func_80101CDC(Actor *, f32);
f32 func_8010203C(Actor *, s32);
f32 func_80103EAC(Actor *);
f32 ml_max_f(f32, f32);
void func_80107200(Actor *);
s32 func_801072A8(Actor *);
s32 func_801072E4(Actor *);
void func_8010D6E0(Actor *, f32 *, f32, f32);
f32 func_80107C00(void);
s32 _sucoasterdata_entrypoint_0(Actor *);
void func_80102BF8(Actor *, f32, f32, f32);
typedef struct {
    u8 pad0[0x4C];
    f32 unk4C;
    s16 unk50;
    s16 unk52;
} SuCoasterRace;
SuCoasterRace *_sucoasterdata_entrypoint_1(s32);
s32 _sucoasterdata_entrypoint_4(s32);
s32 _suexpression_entrypoint_1(s32);
void _suexpression_entrypoint_7(Actor *, u32, s16);
void _suexpression_entrypoint_12(void *, f32, f32);
void _suexpression_entrypoint_17(s32, s32);
s32 func_800F5C94(s32);
s32 func_800F52B8(s32, s32);
s32 character_includedInTransformMask(s32, s32);
f32 func_800F15F8(f32, f32, f32);
s32 func_800F20BC(f32, f32, f32);
void character_getCoords(s32, f32[3]);
s32 sucoaster_entrypoint_17(Actor *, s32);
s32 func_80802760_sucoaster(Actor *);

u32 *func_80100074(Actor *, u32, u32);
s32 _subaddiesect_entrypoint_1(Actor *);
void _subaddierouteDll_entrypoint_3(Actor *, void *, f32 *);
void func_80802130_sucoaster(Actor *, void *, s16);
s32 _suchase_entrypoint_1(Actor *);
s32 func_808015F8_sucoaster(Actor *, void *);
s32 func_8080202C_sucoaster(void *, void *);
s32 func_80802594_sucoaster(void *, void *);
f32 rand_fBounded(f32, f32);
s32 func_800D9058(f32);
void func_8010D640(f32 *);
void func_800C4104(s32, f32, s32, f32 *, f32, f32);
f32 ml_vec3f_distance_sq(f32[3], f32[3]);
void _subaddierouteDll_entrypoint_6(Actor *, void *, u16, u32, f32, s32, s32);
s32 sucoaster_entrypoint_9(Actor *, s32, s32);
f32 func_800F57F0(s32, f32 *);
f32 func_800EFC7C(f32 *, f32 *);
f32 time_getDelta(void);
f32 func_800F15F8(f32, f32, f32);

typedef struct {
    u8 pad0[0x18];
    u8 unk18_4 : 4;
    u8 unk18_0 : 4;
    u8 unk19;
} SuCoasterEntry0Mem;

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/su/coaster/sucoaster_entrypoint_0.s")
#else
// NONMATCHING: temp register numbers only (t3/t6/t7/t8 vs t2/t4/t5/t7)
s32 sucoaster_entrypoint_0(Actor *arg0, void *arg1)
{
    SuCoasterEntry0Mem *mem;

    mem = (SuCoasterEntry0Mem *)func_80100074(arg0, 0, (u32)((u8 *)arg1 + 0x1C));
    mem->unk18_4 = _sucoasterdata_entrypoint_0(arg0);
    *(u8 *)((u8 *)mem + 0x17) = _subaddiesect_entrypoint_1(arg0);
    _subaddierouteDll_entrypoint_3(arg0, mem, arg0->position);
    func_80802130_sucoaster(arg0, mem, 0x190);
    mem->unk19 |= 0x80;
    mem->unk19 |= 0x40;
    *(s16 *)((u8 *)mem + 0xC) = arg0->scale * 256.0f;
    func_80107200(arg0);
    return 1;
}
#endif

void sucoaster_entrypoint_1(Actor *arg0)
{
    void *mem = actor_getAdditionalMem(arg0, 0);
    func_80802728_sucoaster(arg0, mem);
}

s32 timer_reachedZero(f32 *);
s32 _subaddiesect_entrypoint_0(Actor *, s32, u32);
void _sucoasterplayer_entrypoint_0(Actor *);
void _suexpression_entrypoint_10(u32 *, Unk80132ED0 *, u32);
void func_8080027C_sucoaster(Actor *, void *);
void sucoaster_entrypoint_22(Actor *);

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/su/coaster/sucoaster_entrypoint_2.s")
#else
// NONMATCHING: temp register numbers only, and 1.8f loads from .rodata not R_808027B0
void sucoaster_entrypoint_2(Actor *arg0)
{
    u8 *mem;
    s32 v;
    s32 st;

    mem = actor_getAdditionalMem(arg0, 0);
    if (*(s8 *)(mem + 0x17) == -1 || _subaddiesect_entrypoint_0(arg0, *(s8 *)(mem + 0x17), 1)) {
        sucoaster_entrypoint_22(arg0);
        if ((*(s32 *)((u8 *)arg0 + 0x78) << 29) < 0) {
            return;
        }
        timer_reachedZero(&arg0->unk58);
        if (*(u8 *)(mem + 0x12) > 0) {
            *(u8 *)(mem + 0x12) = *(u8 *)(mem + 0x12) - 1;
        }
        if (*(u8 *)((u8 *)arg0 + 0x74) & 1) {
            st = (u32)*(u16 *)((u8 *)arg0 + 0x72) >> 10;
            if (st != 11 && st != 12 && st != 13) {
                if (*(u8 *)(mem + 0x13) > 0) {
                    *(u8 *)(mem + 0x13) = *(u8 *)(mem + 0x13) - 1;
                    if (*(u8 *)(mem + 0x13) == 0) {
                        sucoaster_entrypoint_17(arg0, 2);
                        *(u8 *)(mem + 0x13) = func_800D9058(1.8f);
                    }
                }
            }
        }
        v = func_80802760_sucoaster((Actor *)mem);
        if (v != -1) {
            character_getCoords(v, (f32 *)((u8 *)arg0 + 0x18));
        }
        if ((*(s32 *)((u8 *)arg0 + 0x64) << 2) < 0) {
            _sucoasterplayer_entrypoint_0(arg0);
        } else {
            func_8080027C_sucoaster(arg0, mem);
        }
        if (actor_getAdditionalMem(arg0, 1) != NULL) {
            _suexpression_entrypoint_10((u32 *)actor_getAdditionalMem(arg0, 1), arg0->unk0, 0);
        }
    }
}
#endif

typedef struct {
    u8 pad0[0x24];
    f32 unk24;
} CoasterC68Actor;

typedef struct {
    u8 pad0[0x18];
    u32 unk18;
} SuCoasterRaceArgs;

s32 sucoaster_entrypoint_7(Actor *, u32, f32);
s32 sucoaster_entrypoint_10(Actor *, s32);
void sucoaster_entrypoint_11(Actor *, f32);
s32 sucoaster_entrypoint_13(Actor *);
s32 sucoaster_entrypoint_14(Actor *);
void sucoaster_entrypoint_15(Actor *);
s32 sucoaster_entrypoint_16(Actor *, s32);
void sucoaster_entrypoint_19(Actor *);
void sucoaster_entrypoint_8(s32);
f32 func_8080264C_sucoaster(Actor *, void *);
f32 func_8080230C_sucoaster(Actor *, void *);
s32 func_80802550_sucoaster(void *, void *);
s32 func_80802400_sucoaster(CoasterC68Actor *, void *);
void func_808020B8_sucoaster(Actor *, SuCoasterRaceArgs *, f32);
s32 _subaddierouteDll_entrypoint_4(Actor *);
s32 _subaddierouteDll_entrypoint_7(Actor *, void *, f32, f32, f32, s32);
s32 func_80102CF4(Actor *, f32);
s32 func_80101DDC(Actor *);
s32 func_80107070(Actor *, s32);
void func_80102924(Actor *, f32);
s32 func_8001210C(s32);
int rand_percentChance(f32);
s32 _sucoasterdata_entrypoint_3(s32);
void _sucoasterhit_entrypoint_1(Actor *);
void _sucoasterhit_entrypoint_2(Actor *);
void _subaddiefade_entrypoint_3(Actor *);

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/su/coaster/func_8080027C_sucoaster.s")
#else
// NONMATCHING: frame 64 vs 80 (stack slots), temp registers, .rodata vs R_/jtbl_ labels, case 6 clear tail merged, case 18 (mem[0x16]==0) test and add.s operand order
void func_8080027C_sucoaster(Actor *arg0, void *arg1)
{
    u8 *mem = arg1;
    SuCoasterRace *d;
    f32 sign;

    d = _sucoasterdata_entrypoint_1(*(u32 *)(mem + 0x18) >> 28);
    switch (arg0->unk70_10) {
    case 1:
        if (!sucoaster_entrypoint_9(arg0, rand_percentChance(0.5f) ? 2 : 3, 0)) {
            sucoaster_entrypoint_9(arg0, 3, 0);
        }
        break;
    case 2:
        sucoaster_entrypoint_19(arg0);
        if (arg0->unk58 <= 0.0f) {
            if (rand_percentChance(0.03f)) {
                if ((*(s32 *)(mem + 0x18) << 6) < 0) {
                    sucoaster_entrypoint_9(arg0, 3, 2);
                    mem[0x18] &= 0xFFFD;
                } else if (sucoaster_entrypoint_9(arg0, 3, 0)) {
                    _subaddierouteDll_entrypoint_6(arg0, mem, *(u8 *)(mem + 0x16), 0, 1.0f, 10, 0x2D);
                }
            }
        }
        sucoaster_entrypoint_13(arg0);
        sucoaster_entrypoint_8((s32)arg0);
        break;
    case 3:
        _subaddierouteDll_entrypoint_6(arg0, mem, *(u8 *)(mem + 0x16), 7, 0.6f, 4, 8);
        if ((*(u8 *)(mem + 0x16) & 7) == 0 && arg0->unk58 <= 0.0f && rand_percentChance(0.01f)) {
            sucoaster_entrypoint_9(arg0, rand_percentChance(0.3f) ? 4 : 2, 0);
        }
        if (!sucoaster_entrypoint_7(arg0, 0x802, 30.0f)) {
            sucoaster_entrypoint_13(arg0);
        }
        break;
    case 4:
        _subaddierouteDll_entrypoint_6(arg0, mem, *(u8 *)(mem + 0x16), 7, 0.6f, 4, 8);
        if (arg0->unk58 <= 0.0f && rand_percentChance(0.02f)) {
            sucoaster_entrypoint_9(arg0, 3, 0);
        }
        if (!sucoaster_entrypoint_7(arg0, 0x802, 30.0f)) {
            sucoaster_entrypoint_13(arg0);
        }
        break;
    case 5:
        if (sucoaster_entrypoint_14(arg0)) {
            if (sucoaster_entrypoint_9(arg0, 2, 0)) {
                arg0->unk6C_0 = func_800D9058(2.0f);
            }
        } else if (!_subaddierouteDll_entrypoint_7(arg0, mem, arg0->unk54, func_8080264C_sucoaster(arg0, mem),
                                                   (f32)*(s16 *)(mem + 0x10), 0x5802)) {
            if (sucoaster_entrypoint_9(arg0, 2, 0)) {
                arg0->unk6C_0 = func_800D9058(2.0f);
            }
        } else {
            func_808020B8_sucoaster(arg0, (SuCoasterRaceArgs *)mem, 1.0f);
            if (func_80102CF4(arg0, 15.0f)) {
                sucoaster_entrypoint_9(arg0, mem[0x12] != 0 ? 8 : 7, 0);
            }
        }
        sucoaster_entrypoint_8((s32)arg0);
        break;
    case 6:
        func_80102BF8(arg0, d->unk4C, (f32)d->unk50, (f32)d->unk52);
        if (func_80102CF4(arg0, 20.0f)) {
            if (*(u8 *)((u8 *)arg0 + 0x74) & 1) {
                sucoaster_entrypoint_9(arg0, 0x12, 0);
            } else {
                sucoaster_entrypoint_9(arg0, 3, 2);
            }
            mem[0x18] &= 0xFFFD;
        }
        sucoaster_entrypoint_8((s32)arg0);
        break;
    case 7:
        sucoaster_entrypoint_16(arg0, 0);
        arg0->unk54 = func_8080264C_sucoaster(arg0, mem);
        func_808020B8_sucoaster(arg0, (SuCoasterRaceArgs *)mem, 1.0f);
        if (func_80101DDC(arg0)) {
            if (sucoaster_entrypoint_14(arg0)) {
                if (sucoaster_entrypoint_9(arg0, 3, 0)) {
                    _subaddierouteDll_entrypoint_6(arg0, mem, *(u8 *)(mem + 0x16), 0, 1.0f, 0x28, 0x46);
                    arg0->unk6C_0 = func_800D9058(2.0f);
                }
            } else {
                sucoaster_entrypoint_9(arg0, 8, 0);
            }
        }
        sucoaster_entrypoint_8((s32)arg0);
        break;
    case 8:
        sucoaster_entrypoint_11(arg0, (f32)_sucoasterdata_entrypoint_3(*(u32 *)(mem + 0x18) >> 28));
        if (sucoaster_entrypoint_14(arg0)) {
            sucoaster_entrypoint_15(arg0);
        } else {
            if (*(s8 *)(mem + 0x19) < 0 || _subaddierouteDll_entrypoint_4(arg0)) {
                arg0->unk54 = func_8080264C_sucoaster(arg0, mem);
            }
            if (*(u16 *)((u8 *)d + 0x4A) != 0) {
                if (func_80102CF4(arg0, 80.0f)) {
                    if (func_80802400_sucoaster((CoasterC68Actor *)arg0, mem)) {
                        sucoaster_entrypoint_9(arg0, 9, 0);
                    }
                }
            }
        }
        sucoaster_entrypoint_7(arg0, 0x5802, 30.0f);
        break;
    case 9:
        if (*(s8 *)(mem + 0x19) < 0 || _subaddierouteDll_entrypoint_4(arg0)) {
            arg0->unk54 = func_8080264C_sucoaster(arg0, mem);
        }
        sucoaster_entrypoint_7(arg0, 0x5802, 30.0f);
        sucoaster_entrypoint_16(arg0, 1);
        sucoaster_entrypoint_16(arg0, 6);
        if ((*(s32 *)(mem + 0x18) << 10) >= 0) {
            if (sucoaster_entrypoint_16(arg0, 5)) {
                _sucoasterhit_entrypoint_2(arg0);
            }
        }
        if (func_80101DDC(arg0)) {
            if (!sucoaster_entrypoint_13(arg0)) {
                sucoaster_entrypoint_9(arg0, 3, 0);
            }
        }
        break;
    case 10:
        sucoaster_entrypoint_11(arg0, (f32)_sucoasterdata_entrypoint_3(*(u32 *)(mem + 0x18) >> 28));
        if (func_80802550_sucoaster(arg0, mem)) {
            sucoaster_entrypoint_15(arg0);
        } else {
            if (*(s8 *)(mem + 0x19) < 0 || _subaddierouteDll_entrypoint_4(arg0)) {
                arg0->unk54 = func_8080230C_sucoaster(arg0, mem);
            }
        }
        sucoaster_entrypoint_7(arg0, 0x4802, 30.0f);
        break;
    case 11:
        sucoaster_entrypoint_16(arg0, 2);
        if (func_80101DDC(arg0)) {
            if ((*(s32 *)((u8 *)arg0 + 0x78) << 28) >= 0) {
                if (*(u8 *)((u8 *)arg0 + 0x74) & 1) {
                    sucoaster_entrypoint_9(arg0, 0x12, 0);
                } else {
                    sucoaster_entrypoint_9(arg0, 3, 0);
                }
            }
        }
        sucoaster_entrypoint_8((s32)arg0);
        break;
    case 12:
        sucoaster_entrypoint_19(arg0);
        if (func_80101DDC(arg0)) {
            if ((*(s32 *)((u8 *)arg0 + 0x78) << 28) >= 0) {
                if (!func_80107070(arg0, 2)) {
                    sucoaster_entrypoint_10(arg0, 0xD);
                    _subaddiefade_entrypoint_3(arg0);
                }
            }
        }
        sucoaster_entrypoint_16(arg0, 3);
        break;
    case 13:
        sucoaster_entrypoint_19(arg0);
        break;
    case 14:
        sucoaster_entrypoint_19(arg0);
        break;
    case 15:
        _sucoasterhit_entrypoint_1(arg0);
        break;
    case 16:
        break;
    case 17:
        sucoaster_entrypoint_19(arg0);
        break;
    case 18:
        sucoaster_entrypoint_11(arg0, (f32)_sucoasterdata_entrypoint_3(*(u32 *)(mem + 0x18) >> 28));
        if (*(u8 *)(mem + 0x16) == 0) {
            if (!func_8001210C(7)) {
                sign = (mem[0x18] & 1) ? 1.0f : -1.0f;
                func_80102924(arg0, arg0->unk54 + rand_fBounded(30.0f, 40.0f) * sign);
            }
        }
        if (!(*(u8 *)((u8 *)arg0 + 0x74) & 1)) {
            sucoaster_entrypoint_9(arg0, 3, 0);
        } else {
            sucoaster_entrypoint_7(arg0, 0x4000, 30.0f);
        }
        break;
    }
}
#endif

u8 *sucoaster_entrypoint_3(Actor *arg0)
{
    return (u8 *)actor_getAdditionalMem(arg0, 0) + 0x1C;
}

void sucoaster_entrypoint_4(Actor *arg0)
{
    u8 *mem = actor_getAdditionalMem(arg0, 0);
    if (mem != NULL) {
        mem[0x19] &= ~0x40;
    }
}

typedef struct {
    u8 pad0[0x18];
    u32 pad18 : 12;
    u32 unk18_19 : 1;
    u32 pad18_0 : 19;
} SuCoasterMem;

void sucoaster_entrypoint_5(Actor *arg0)
{
    SuCoasterMem *mem = actor_getAdditionalMem(arg0, 0);
    if (mem != NULL) {
        mem->unk18_19 = 1;
    }
}

typedef struct {
    u8 pad0[0xE];
    s16 unkE;
} CoasterC68Mem;

void func_80800C68_sucoaster(CoasterC68Actor *arg0, CoasterC68Mem *arg1, f32 arg2)
{
    if (arg0->unk24 > 0.6f * arg1->unkE && !func_800F20BC(((Actor *)arg0)->rotation[1], ((Actor *)arg0)->unk54, 60.0f)) {
        arg0->unk24 *= 0.95f;
    } else {
        arg0->unk24 = func_800F15F8(arg0->unk24, arg1->unkE, func_80107C00() * arg2);
    }
}

typedef struct {
    u8 pad0[0xC];
    s16 unkC;
    s16 unkE;
} SuCoasterScaleMem;

f32 func_80107C00(void);

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/su/coaster/sucoaster_entrypoint_6.s")
#else
// NONMATCHING: second mul.s has its source registers swapped
void sucoaster_entrypoint_6(Actor *arg0, f32 arg1)
{
    SuCoasterScaleMem *mem = actor_getAdditionalMem(arg0, 0);
    f32 f;

    f = func_80107C00();
    mem->unkE = f * (mem->unkC * 0.00390625f) * arg1;
}
#endif

typedef struct {
    u8 pad0[0xC];
    s16 unkC;
    s16 unkE;
    s16 unk10;
    u8 pad12[6];
    u32 unk18_28 : 4;
    u32 pad18_21 : 7;
    u32 unk18_20 : 1;
    u32 pad18_0 : 20;
} SuCoaster21A8Mem;

s32 func_8010BA80(void *, s32, s32);
s32 _subaddierouteDll_entrypoint_4(Actor *);
void _subaddierouteDll_entrypoint_5(Actor *, void *, u16, f32, f32, f32);
s32 _subaddierouteDll_entrypoint_7(Actor *, void *, f32, f32, f32, s32);
f32 func_808021A8_sucoaster(Actor *, SuCoaster21A8Mem *, u32);
void func_80800C68_sucoaster(CoasterC68Actor *, CoasterC68Mem *, f32);
s32 func_80802384_sucoaster(Actor *, void *, f32);
s32 sucoaster_entrypoint_9(Actor *, s32, s32);
void sucoaster_entrypoint_18(s32);
f32 ml_normalizeAngle_f(f32);
void func_8010AA54(f32[3]);
s32 func_800F1EA4(f32[3], f32 *);

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/su/coaster/sucoaster_entrypoint_7.s")
#else
// NONMATCHING: frame 88 vs 80, s0/s1 swapped, temp register numbers, add.s operand order
s32 sucoaster_entrypoint_7(Actor *arg0, u32 arg1, f32 arg2)
{
    u8 *mem;
    u8 *d;
    f32 f;
    f32 sp34[3];
    f32 sp30;
    s32 idx;
    s32 r;

    mem = actor_getAdditionalMem(arg0, 0);
    d = (u8 *)_sucoasterdata_entrypoint_1(*(u32 *)(mem + 0x18) >> 28);
    if (!(*(u32 *)(mem + 0x18) & 0x80000)) {
        idx = func_80802760_sucoaster((Actor *)mem);
        if (idx != -1 && character_includedInTransformMask(idx, *(u32 *)(d + 0x3C))) {
            arg1 |= 1;
        }
    }
    if (*(s8 *)(mem + 0x19) < 0 || _subaddierouteDll_entrypoint_4(arg0)) {
        f = func_808021A8_sucoaster(arg0, (SuCoaster21A8Mem *)mem, arg1);
        if (!_subaddierouteDll_entrypoint_7(arg0, mem, arg0->rotation[1], arg0->unk54, f, arg1)) {
            if (!(*(u32 *)(mem + 0x18) & 0x2000000)) {
                if (sucoaster_entrypoint_9(arg0, 6, 1)) {
                    func_80802384_sucoaster(arg0, mem, arg0->rotation[1] + 180.0f);
                }
            }
        }
        *(u8 *)(mem + 0x19) &= 0x7F;
        *(u8 *)(mem + 0x16) = *(u16 *)(mem + 6);
    }
    _subaddierouteDll_entrypoint_5(arg0, mem, *(u8 *)(mem + 0x16), *(f32 *)(d + 0x4C),
                                   (f32)*(s16 *)(d + 0x50), (f32)*(s16 *)(d + 0x52));
    func_80800C68_sucoaster((CoasterC68Actor *)arg0, (CoasterC68Mem *)mem, arg2);
    sucoaster_entrypoint_18((s32)arg0);
    r = func_8010BA80(arg0, 0x305425, 0x20);
    if (r & 0x20) {
        func_8010AA54(sp34);
        if (func_800F1EA4(sp34, &sp30)) {
            if (sucoaster_entrypoint_9(arg0, 6, 1)) {
                func_80802384_sucoaster(arg0, mem, sp30);
            }
        }
    } else if (r & 4) {
        if (sucoaster_entrypoint_9(arg0, 6, 1)) {
            arg0->unk54 = ml_normalizeAngle_f(rand_fBounded(140.0f, 220.0f) + arg0->rotation[1]);
        }
    }
    return r & 0x24;
}
#endif

void sucoaster_entrypoint_8(s32 arg0)
{
    func_8010BA80(arg0, 0x505410, 0x20);
}

s32 sucoaster_entrypoint_10(Actor *, s32);
s32 event_sendToActor(Actor *, s32, s32);

typedef union {
    struct {
        s16 unk0;
        s8 unk2;
        u8 pad3;
    } s;
    s32 w;
} SuCoasterArgs;

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/su/coaster/sucoaster_entrypoint_9.s")
#else
// NONMATCHING: argument local at sp+0x1C instead of sp+0x18 (store order sh/sb swapped)
s32 sucoaster_entrypoint_9(Actor *arg0, s32 arg1, s32 arg2)
{
    SuCoasterArgs args;

    args.s.unk0 = arg1;
    args.s.unk2 = arg2;
    if (event_sendToActor(arg0, 0x42, args.w) > 0) {
        sucoaster_entrypoint_10(arg0, arg1);
        return 1;
    }
    return 0;
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/su/coaster/sucoaster_entrypoint_10.s")
#else
// NONMATCHING: temp register numbers and .rodata vs jtbl_/R_ labels only
void sucoaster_entrypoint_11(Actor *, f32);
f32 func_8080264C_sucoaster(Actor *, void *);
void func_80802260_sucoaster(Actor *, void *);
f32 func_8080230C_sucoaster(Actor *, void *);
void _subaddiefade_entrypoint_5(Actor *);
void func_80102424(Actor *, s32);
int rand_percentChance(f32);
s32 _sucoasterdata_entrypoint_2(s32);
s32 _sucoasterdata_entrypoint_3(s32);
void sucoaster_entrypoint_6(Actor *, f32);

s32 sucoaster_entrypoint_10(Actor *arg0, s32 arg1)
{
    u8 *mem;
    s32 a;
    s32 b;
    s32 c;
    s32 e;

    mem = actor_getAdditionalMem(arg0, 0);
    func_80102424(arg0, arg1);
    mem[0x19] |= 0x80;
    switch (arg1) {
    case 2:
        arg0->unk58 = 2.0f;
        if ((*(s32 *)(mem + 0x18) << 6) < 0) {
            arg0->unk58 = arg0->unk58 * 0.7f;
        }
        sucoaster_entrypoint_6(arg0, 0.0f);
        break;
    case 3:
        a = _sucoasterdata_entrypoint_2(*(u32 *)(mem + 0x18) >> 28);
        b = _sucoasterdata_entrypoint_3(*(u32 *)(mem + 0x18) >> 28);
        sucoaster_entrypoint_6(arg0, rand_fBounded((f32)a, (f32)b));
        arg0->unk58 = 4.0f;
        sucoaster_entrypoint_11(arg0, (f32)_sucoasterdata_entrypoint_2(*(u32 *)(mem + 0x18) >> 28));
        break;
    case 4:
        c = _sucoasterdata_entrypoint_3(*(u32 *)(mem + 0x18) >> 28);
        e = _sucoasterdata_entrypoint_4(*(u32 *)(mem + 0x18) >> 28);
        sucoaster_entrypoint_6(arg0, rand_fBounded((f32)c, (f32)e));
        arg0->unk58 = 4.0f;
        sucoaster_entrypoint_11(arg0, (f32)_sucoasterdata_entrypoint_3(*(u32 *)(mem + 0x18) >> 28));
        break;
    case 5:
        sucoaster_entrypoint_6(arg0, 0.0f);
        arg0->unk54 = func_8080264C_sucoaster(arg0, mem);
        break;
    case 6:
        arg0->unk6C_0 = func_800D9058(2.0f);
        *(f32 *)((u8 *)arg0 + 0x24) = 0.0f;
        mem[0x18] |= 2;
        sucoaster_entrypoint_6(arg0, 0.0f);
        mem[0x16] = 0;
        break;
    case 7:
        sucoaster_entrypoint_6(arg0, 0.0f);
        break;
    case 8:
        sucoaster_entrypoint_6(arg0, (f32)_sucoasterdata_entrypoint_4(*(u32 *)(mem + 0x18) >> 28));
        sucoaster_entrypoint_11(arg0, (f32)_sucoasterdata_entrypoint_3(*(u32 *)(mem + 0x18) >> 28));
        if ((*(s32 *)((u8 *)arg0 + 0x64) << 2) >= 0) {
            arg0->unk54 = func_8080264C_sucoaster(arg0, mem);
        }
        break;
    case 9:
        mem[0x19] &= 0xFFDF;
        sucoaster_entrypoint_6(arg0, 0.0f);
        break;
    case 10:
        sucoaster_entrypoint_6(arg0, (f32)_sucoasterdata_entrypoint_4(*(u32 *)(mem + 0x18) >> 28));
        sucoaster_entrypoint_11(arg0, (f32)_sucoasterdata_entrypoint_3(*(u32 *)(mem + 0x18) >> 28));
        arg0->unk54 = func_8080230C_sucoaster(arg0, mem);
        break;
    case 11:
        *(f32 *)((u8 *)arg0 + 0x24) = 0.0f;
        break;
    case 12:
        func_80802260_sucoaster(arg0, mem);
        break;
    case 14:
        actor_disableCollision(arg0);
        sucoaster_entrypoint_6(arg0, 0.0f);
        mem[0x18] |= 4;
        *(u8 *)((u8 *)arg0 + 0x64) &= 0xFFFE;
        *(f32 *)((u8 *)arg0 + 0x24) = 0.0f;
        arg0->unk58 = 3.0f;
        _subaddiefade_entrypoint_5(arg0);
        break;
    case 15:
        *(f32 *)((u8 *)arg0 + 0x24) = 0.0f;
        arg0->unk58 = 0.7f;
        mem[0x14] = 0;
        break;
    case 18:
        a = rand_percentChance(0.5f);
        mem[0x18] = (mem[0x18] & 0xFFFE) | (a & 1);
        *(f32 *)((u8 *)arg0 + 0x24) = 0.0f;
        sucoaster_entrypoint_6(arg0, (f32)_sucoasterdata_entrypoint_4(*(u32 *)(mem + 0x18) >> 28) * 1.2f);
        sucoaster_entrypoint_11(arg0, (f32)_sucoasterdata_entrypoint_3(*(u32 *)(mem + 0x18) >> 28));
        break;
    default:
        break;
    }
    return 1;
}
#endif

void sucoaster_entrypoint_11(Actor *arg0, f32 arg1)
{
    u8 *mem;
    f32 r;
    f32 v;

    mem = actor_getAdditionalMem(arg0, 0);
    v = func_8010203C(arg0, arg0->unk70_10);
    arg1 *= (f32)*(s16 *)(mem + 0xC) * 0.00390625f;
    if (0.0f != *(s16 *)(mem + 0xE)) {
        r = arg1 / *(s16 *)(mem + 0xE);
        if (r < 0.4f) {
            r = 0.4f;
        }
        func_80101CDC(arg0, v * r);
    }
}

s32 _subaddierouteDll_entrypoint_4(Actor *);
s32 _subaddierouteDll_entrypoint_7(Actor *, void *, f32, f32, f32, s32);

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/su/coaster/sucoaster_entrypoint_12.s")
#else
// NONMATCHING: temp register numbers only
s32 sucoaster_entrypoint_12(Actor *arg0)
{
    void *mem = actor_getAdditionalMem(arg0, 0);

    if (*(s8 *)((u8 *)mem + 0x19) >= 0 && !_subaddierouteDll_entrypoint_4(arg0)) {
        return 0;
    }
    return _subaddierouteDll_entrypoint_7(arg0, mem, arg0->rotation[1], arg0->rotation[1],
                                          (f32)*(s16 *)((u8 *)mem + 0x10), 0x102);
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/su/coaster/func_808015F8_sucoaster.s")
#else
// NONMATCHING: coord temp at sp+0x18 instead of sp+0x1C, plus two temp registers
s32 func_808015F8_sucoaster(Actor *arg0, void *arg1)
{
    f32 sp24[3];
    s32 idx;
    s32 v;
    s32 sel;

    idx = func_80802760_sucoaster((Actor *)arg1);
    v = *(u8 *)((u8 *)arg1 + 0x15);
    sel = (v != 0) ? v : arg0->unk70_4;
    character_getCoords(idx, sp24);
    idx = func_800CC338(sp24, arg0->unk70_25 - 1, sel - 1) + 1;
    *(u8 *)((u8 *)arg1 + 0x15) = idx;
    return (u8)idx != 0;
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/su/coaster/sucoaster_entrypoint_13.s")
#else
// NONMATCHING: register numbers only (temp registers shifted)
s32 func_800DB9B0(void);

s32 sucoaster_entrypoint_13(Actor *arg0)
{
    u8 *mem;

    mem = actor_getAdditionalMem(arg0, 0);
    if (arg0->unk6C_0) {
        arg0->unk6C_0 = arg0->unk6C_0 - 1;
    }
    if (func_800DB9B0()) {
        return 0;
    }
    if (func_801072A8(arg0)) {
        return 0;
    }
    if (func_80802760_sucoaster((Actor *)mem) == -1) {
        return 0;
    }
    if (func_8080202C_sucoaster(arg0, mem)) {
        if (func_80802594_sucoaster(arg0, mem)) {
            sucoaster_entrypoint_9(arg0, 10, 0);
            return 2;
        }
        if (arg0->unk6C_0) {
            return 0;
        }
        if (func_808015F8_sucoaster(arg0, mem) && _suchase_entrypoint_1(arg0)) {
            if (arg0->unk70_10 != 9 || !sucoaster_entrypoint_9(arg0, 8, 0)) {
                sucoaster_entrypoint_9(arg0, 5, 0);
            }
            return 1;
        }
    }
    return 0;
}
#endif

s32 sucoaster_entrypoint_14(Actor *arg0)
{
    u8 *mem;

    mem = actor_getAdditionalMem(arg0, 0);
    if (func_80802594_sucoaster(arg0, mem)) {
        mem[0x12] = func_800D9058(rand_fBounded(5.0f, 8.0f));
        return 1;
    }
    if (func_8080202C_sucoaster(arg0, mem)) {
        if (func_808015F8_sucoaster(arg0, mem) && _suchase_entrypoint_1(arg0)) {
            return 0;
        }
    }
    mem[0x12] = func_800D9058(rand_fBounded(5.0f, 8.0f));
    return 1;
}

void sucoaster_entrypoint_15(Actor *arg0)
{
    u8 *mem;

    mem = actor_getAdditionalMem(arg0, 0);
    if (func_80802594_sucoaster(arg0, mem)) {
        sucoaster_entrypoint_9(arg0, 10, 0);
    } else if (arg0->unk70_10 == 8) {
        sucoaster_entrypoint_9(arg0, 4, 0);
        arg0->unk58 = rand_fBounded(2.0f, 4.0f);
    } else {
        sucoaster_entrypoint_9(arg0, 3, 0);
    }
    mem[0x12] = func_800D9058(rand_fBounded(5.0f, 8.0f));
    arg0->unk6C_0 = func_800D9058(2.0f);
    _subaddierouteDll_entrypoint_6(arg0, mem, *(u8 *)(mem + 0x16), 0, 1.0f, 0x28, 0x3C);
}

s32 sucoaster_entrypoint_16(Actor *arg0, s32 arg1)
{
    u8 *d;
    s32 off;
    f32 f;

    d = (u8 *)_sucoasterdata_entrypoint_1(*(u32 *)((u8 *)actor_getAdditionalMem(arg0, 0) + 0x18) >> 28);
    off = arg1 * 8;
    if (*(s16 *)(d + off + 4) == 0) {
        return 0;
    }
    f = (f32)*(s16 *)(d + off + 0xA) * 0.00390625f;
    if (func_80101E14(arg0, f)) {
        sucoaster_entrypoint_17(arg0, arg1);
        return 1;
    }
    return 0;
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/su/coaster/sucoaster_entrypoint_17.s")
#else
// NONMATCHING: stack slots (vec at sp+0x30 vs 0x28, d 4 off), guard branch shape, addu operand order, .rodata vs R_ labels
s32 sucoaster_entrypoint_17(Actor *arg0, s32 arg1)
{
    u8 *d;
    f32 sp28[3];

    d = (u8 *)_sucoasterdata_entrypoint_1(*(u32 *)((u8 *)actor_getAdditionalMem(arg0, 0) + 0x18) >> 28);
    if (*(s16 *)(d + arg1 * 8 + 4) == 0) {
        return 0;
    }
    func_8010D640(sp28);
    if (6250000.0f <= ml_vec3f_distance_sq(sp28, arg0->position)) {
        return 0;
    }
    func_800C4104(*(s16 *)(d + arg1 * 8 + 4),
                  rand_fBounded(-0.05f, 0.05f) + (f32)*(s16 *)(d + arg1 * 8 + 8) * 0.00390625f,
                  *(s16 *)(d + arg1 * 8 + 6), arg0->position, 1250.0f, 2500.0f);
    return 1;
}
#endif

void sucoaster_entrypoint_18(s32 arg0)
{
    func_80105230(arg0,0);
}

void sucoaster_entrypoint_19(Actor *arg0)
{
    if (actor_getAdditionalMem(arg0, 1) != NULL) {
        _suexpression_entrypoint_18(actor_getAdditionalMem(arg0, 1), 1);
    }
}

void sucoaster_entrypoint_20()
{
    func_80101870();
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/su/coaster/sucoaster_entrypoint_21.s")
#else
// NONMATCHING: frame 80 vs 56, temp registers, .rodata vs jtbl_/R_ labels, bnel vs beq+nop, 0x8F branch inverted, tail duplicated
void _sucoasterplayer_entrypoint_1(Actor *);
void _subaddierouteDll_entrypoint_1(Actor *);
void _subaddieDll_entrypoint_4(Actor *, u32);
void _suexpression_entrypoint_13(void *, f32 *, f32 *);
u8 *sucoasterdata_entrypoint_5(s32, s32, s32 *);
s32 func_80107070(Actor *, s32);
s32 actor_enableCollision(Actor *);
void func_80101010(f32 *);
void func_80101074(void *);
void func_80802690_sucoaster(Actor *, void *);
void func_80802728_sucoaster(Actor *, void *);

s32 sucoaster_entrypoint_21(Actor *arg0, s32 arg1, s32 arg2)
{
    u8 *mem;
    u8 *d;
    s32 sp20;
    f32 sp[3];

    switch (arg1) {
    case 1:
    case 2:
        if ((*(s32 *)((u8 *)arg0 + 0x78) << 29) < 0) {
            break;
        }
        _sucoasterplayer_entrypoint_1(arg0);
        break;
    case 3:
        arg0->unk64_30 = 0;
        arg0->unk64_24 = 0;
        break;
    case 4:
        arg0->unk64_30 = 1;
        arg0->unk64_24 = 1;
        break;
    case 0x2B:
        mem = actor_getAdditionalMem(arg0, 0);
        arg0->unk64_30 = (arg2 == 0);
        arg0->unk64_24 = (arg2 == 0);
        if (arg2 != 0) {
            mem[0x13] = func_800D9058(1.8f);
        }
        break;
    case 0x50:
        if ((u32)*(u16 *)((u8 *)arg0 + 0x72) >> 10 == 9) {
            mem = actor_getAdditionalMem(arg0, 0);
            if ((*(s32 *)(mem + 0x18) << 10) < 0) {
                d = (u8 *)_sucoasterdata_entrypoint_1(*(u32 *)(mem + 0x18) >> 28);
                return *(s16 *)(d + 0x58) + ((arg2 >> 16) & 0xFFFF) + 1;
            }
        }
        return 0;
    case 0x4D:
        if (func_80107070(arg0, 3)) {
            return 1;
        }
        return 0;
    case 0x8F:
        if (arg2 == 0) {
            actor_enableCollision(arg0);
            sucoaster_entrypoint_9(arg0, 2, 8);
        } else if (arg2 != 4) {
            return 1;
        }
        *(u8 *)((u8 *)arg0 + 0x77) = (*(u8 *)((u8 *)arg0 + 0x77) & 0xFFF0) | 1;
        break;
    case 0x29:
        func_80802690_sucoaster(arg0, actor_getAdditionalMem(arg0, 0));
        break;
    case 0x2A:
        func_80802728_sucoaster(arg0, actor_getAdditionalMem(arg0, 0));
        break;
    case 0x94:
        if (actor_getAdditionalMem(arg0, 1) == NULL) {
            return 0;
        }
        sp[2] = 0.0f;
        _suexpression_entrypoint_13(actor_getAdditionalMem(arg0, 1), &sp[1], sp);
        func_80101010(sp);
        break;
    case 0x95:
        _subaddierouteDll_entrypoint_1(arg0);
        break;
    case 0x38:
        mem = actor_getAdditionalMem(arg0, 0);
        d = _sucoasterdata_entrypoint_5(*(u32 *)(mem + 0x18) >> 28, arg0->unk6C_9, &sp20);
        func_80101074(d);
        return sp20;
    case 0x9A:
        if ((u32)*(u16 *)((u8 *)arg0 + 0x72) >> 10 != 12) {
            sucoaster_entrypoint_10(arg0, 0xC);
            _subaddieDll_entrypoint_4(arg0, 1);
        }
        break;
    case 0x42:
        break;
    default:
        return 0;
    }
    return 1;
}
#endif

void sucoaster_entrypoint_22(Actor *arg0)
{
    u8 *mem;
    u8 *d;
    f32 f;
    f32 a;
    f32 b;

    mem = actor_getAdditionalMem(arg0, 0);
    if (func_801072A8(arg0)) {
        if (func_801072E4(arg0) == 0) {
            return;
        }
    }
    d = (u8 *)_sucoasterdata_entrypoint_1(*(u32 *)(mem + 0x18) >> 28);
    f = (f32)*(s16 *)(mem + 0xC) * 0.00390625f;
    a = (f32)*(s16 *)(d + 0x54) * f;
    b = (f32)*(s16 *)(d + 0x56) * f;
    func_8010D6E0(arg0, arg0->position, b, a);
}

typedef struct {
    u8 pad0[0x18];
    u32 unk18;
} SuCoasterFunc202CArgs;

s32 func_80802760_sucoaster(Actor *);
void character_getCoords(s32, f32[3]);
int position_isWithinRangeOf(f32 *, f32, f32[3]);

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/su/coaster/func_8080202C_sucoaster.s")
#else
// NONMATCHING: frame size (-40 vs -48), spill slot placement and one temp register
s32 func_8080202C_sucoaster(void *arg0, void *arg1)
{
    SuCoasterFunc202CArgs *args = arg1;
    s32 sp24;
    f32 sp18[3];
    s32 temp_v0;

    temp_v0 = func_80802760_sucoaster((Actor *)arg1);
    if (temp_v0 == -1) {
        return 0;
    }
    sp24 = temp_v0;
    if (func_800F6478(temp_v0) == 0) {
        return 0;
    }
    if (!(args->unk18 & 0x400000)) {
        return 1;
    }
    character_getCoords(temp_v0, sp18);
    return position_isWithinRangeOf((f32 *)((u8 *)arg0 + 4), 1800.0f, sp18);
}
#endif


void func_808020B8_sucoaster(Actor *arg0, SuCoasterRaceArgs *arg1, f32 arg2)
{
    SuCoasterRace *e = _sucoasterdata_entrypoint_1(arg1->unk18 >> 28);

    func_80102BF8(arg0, e->unk4C * arg2, (f32)e->unk50 * arg2, (f32)e->unk52 * arg2);
}

typedef struct {
    u8 pad0[0x10];
    s16 unk10;
    u8 pad12[7];
    u8 unk19;
} SuCoasterStepMem;

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/su/coaster/func_80802130_sucoaster.s")
#else
// NONMATCHING: temp registers and placement of the bit-0x10 clear block
void func_80802130_sucoaster(Actor *arg0, void *arg1p, s16 arg2)
{
    SuCoasterStepMem *arg1 = arg1p;
    u32 x;

    if ((*(s32 *)((u8 *)arg0 + 0x78) << 26) < 0) {
        x = arg0->unk74_7;
        if (x != 0x32) {
            arg1->unk10 = x;
            arg1->unk19 |= 0x10;
            return;
        }
    }
    arg1->unk19 &= ~0x10;
    arg1->unk10 = arg0->scale * (f32)arg2;
}
#endif

f32 func_808021A8_sucoaster(Actor *arg0, SuCoaster21A8Mem *arg1, u32 arg2)
{
    f32 f;

    if ((arg2 & 0x1000) || arg1->unk18_20) {
        return arg1->unk10;
    }
    f = (arg1->unkE / (f32)_sucoasterdata_entrypoint_4(arg1->unk18_28)) * (arg1->unkC * 0.00390625f) * arg1->unk10;
    return ml_max_f(func_80103EAC(arg0) + 50.0f, f);
}

void func_80802260_sucoaster(Actor *arg0, void *arg1)
{
    actor_disableCollision(arg0);
    arg0->unk64_24 = 0;
    arg0->unk70_4 = 0;
    arg0->unk70_25 = arg0->unk70_4;
    arg0->unk64_30 = 0;
    arg0->unk64_31 = arg0->unk64_30;
    arg0->unk14 &= ~0x80000;
    arg0->unk74_0 = 2;
}

f32 func_80102D78(Actor *, f32 *);
f32 func_800F1DCC(f32, f32);
f32 ml_normalizeAngle_f(f32);

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/su/coaster/func_8080230C_sucoaster.s")
#else
// NONMATCHING: lui/lwc1 pair emitted in the opposite order
f32 func_8080230C_sucoaster(Actor *arg0, void *arg1)
{
    f32 a;
    f32 ang;

    ang = func_80102D78(arg0, (f32 *)((u8 *)arg0 + 0x18));
    if (0.0f < func_800F1DCC(arg0->rotation[1], ang)) {
        a = 110.0f;
    } else {
        a = -110.0f;
    }
    return ml_normalizeAngle_f(a + ang);
}
#endif

s32 func_80802384_sucoaster(Actor *arg0, void *arg1, f32 arg2) {
    f32 ang;

    ang = ml_normalizeAngle_f(rand_fBounded(-20.0f, 20.0f) + arg2);
    if (!_subaddierouteDll_entrypoint_7(arg0, arg1, ang, ang, (f32)*(s16 *)((u8 *)arg1 + 0x10), 2)) {
        return 0;
    } else {
        return 1;
    }
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/su/coaster/func_80802400_sucoaster.s")
#else
// NONMATCHING: temp block 4 bytes high (sp+0x54/0x58 vs sp+0x50/0x54) and mul.s operand order
s32 func_80802400_sucoaster(CoasterC68Actor *arg0, void *arg1)
{
    u8 *d;
    f32 sp54[3];
    f32 sp50;
    f32 f24;
    f32 f20;
    f32 f26;

    d = (u8 *)_sucoasterdata_entrypoint_1(*(u32 *)((u8 *)arg1 + 0x18) >> 28);
    sp50 = func_800F57F0(func_80802760_sucoaster((Actor *)arg1), sp54);
    f24 = (f32)*(s16 *)((u8 *)arg1 + 0xC) * 0.00390625f * (f32)*(u16 *)(d + 0x4A);
    f20 = arg0->unk24;
    f26 = time_getDelta();
    while (0.0f < f20) {
        f24 += f26 * f20;
        f20 = func_800F15F8(f20, 0.0f, func_80107C00() * 30.0f);
    }
    f24 += sp50;
    return func_800EFC7C(((Actor *)arg0)->position, sp54) < f24 * f24;
}
#endif

s32 func_8080202C_sucoaster(void *, void *);
s32 func_80802594_sucoaster(void *, void *);

s32 func_80802550_sucoaster(void *arg0, void *arg1)
{
    if (func_8080202C_sucoaster(arg0, arg1)) {
        return func_80802594_sucoaster(arg0, arg1) == 0;
    }
    return 1;
}

s32 func_80802594_sucoaster(void *arg0, void *arg1)
{
    void *d;
    s32 idx;
    s32 st;

    d = _sucoasterdata_entrypoint_1(*(u32 *)((u8 *)arg1 + 0x18) >> 28);
    idx = func_80802760_sucoaster((Actor *)arg1);
    if (idx == -1) {
        return 0;
    }
    if (character_includedInTransformMask(idx, *(u32 *)((u8 *)d + 0x40))) {
        return 1;
    }
    if (func_800F5C94(idx) == 3) {
        return 1;
    }
    st = func_800F52B8(idx, *(u32 *)arg0);
    if (st == 0xF || st == 0x19) {
        return 1;
    }
    return 0;
}

s32 func_80802760_sucoaster(Actor *);
f32 func_8010CD50(Actor *, u32);

f32 func_8080264C_sucoaster(Actor *arg0, void *arg1)
{
    s32 idx;

    idx = func_80802760_sucoaster(arg1);
    if (idx == -1) {
        return arg0->rotation[1];
    }
    return func_8010CD50(arg0, idx);
}

typedef struct {
    u8 pad0[0x2];
    s16 unk2;
} SuCoasterData26;

void func_80802690_sucoaster(Actor *arg0, void *arg1)
{
    SuCoasterData26 *d;

    d = (SuCoasterData26 *)_sucoasterdata_entrypoint_1(*(u32 *)((u8 *)arg1 + 0x18) >> 28);
    if (actor_getAdditionalMem(arg0, 1) == NULL) {
        if (_suexpression_entrypoint_1(((u8 *)d)[3])) {
            _suexpression_entrypoint_7(arg0, 1, d->unk2);
            _suexpression_entrypoint_12(actor_getAdditionalMem(arg0, 1), 60.0f, 40.0f);
            _suexpression_entrypoint_17(actor_getAdditionalMem(arg0, 1), 0x960);
        }
    }
}

void func_80802728_sucoaster(Actor *arg0, void *arg1)
{
    if (actor_getAdditionalMem(arg0, 1) != NULL) {
        _suexpression_entrypoint_8(arg0, 1);
    }
}

typedef struct {
    u8 pad0[0x3C];
    s32 unk3C;
} SuCoasterDataEntry;

s32 func_8010D290(s32);
u32 character_getActiveIndex(void);

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/su/coaster/func_80802760_sucoaster.s")
#else
// NONMATCHING: temp register for (actorData[0] << 12) is $t6, original $t7
s32 func_80802760_sucoaster(Actor *arg0)
{
    if ((s32)(arg0->actorData[0] << 12) < 0) {
        return character_getActiveIndex();
    }
    return func_8010D290(((SuCoasterDataEntry *)_sucoasterdata_entrypoint_1(arg0->actorData[0] >> 28))->unk3C);
}
#endif
