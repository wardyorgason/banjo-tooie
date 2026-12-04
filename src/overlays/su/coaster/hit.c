#include "common.h"
#include "core2/1EDFED0.h"
#include "core2/1EBAA10.h"
#include "core2/1EDA900.h"
#include "core1/1E2F380.h"
#include "core2/1ED8C80.h"
#include "core2/1EB2840.h"
#include "su/baddierouteDll.h"

typedef struct {
    u8 pad0[0x18];
    s32 unk18;
} HitEntryData;

u8 *_sucoasterdata_entrypoint_1(s32);
void _subaddiejoy_entrypoint_10(Actor *, f32, f32);
s32 func_801021BC(Actor *);
s32 _subaddievolume_entrypoint_0(Actor *, f32 *, s32, s32, s32 *);
f32 func_80103F38(Actor *, f32 *);
s32 func_800B5BE4(s32);
s32 func_800BABB8(s32, f32 *, f32 *, f32, s32 *);

extern s32 D_80800CE8_sucoasterhit[];
extern s32 D_80800D14_sucoasterhit[];

s32 _sucoaster_entrypoint_9(Actor *, s32, s32);

typedef struct {
    u32 pad0 : 29;
    u32 unk2 : 1;
    u32 pad3 : 2;
} HitFlags;

extern s32 D_80800CB0_sucoasterhit[];

s32 func_800C2FDC(u8);
void func_800C301C(u8, s32);
void func_800C3058(u8, s32);
void func_800C31DC(u8, f32);
void func_800C3BDC(u8);
u8 func_800C4350(u8, f32 *, s16 *);
s32 func_8001210C(s32);
void _sucoaster_entrypoint_22(Actor *);
s32 func_80800AEC_sucoasterhit(Actor *, u8 *);
extern s16 D_80800CDC_sucoasterhit[];

s32 _glhittableDll_entrypoint_10(s32);
s32 _glhittableDll_entrypoint_7(s32);
s32 _glhittableDll_entrypoint_9(s32);
s32 _glhittableDll_entrypoint_6(s32);
s32 _glhittableDll_entrypoint_8(s32);
s32 func_800F70EC(s32);
s32 func_80800208_sucoasterhit(Unk80132ED0 *, Unk80132ED0 *, s32, s32 *, s32 *);
s32 _sueggmisc_entrypoint_0(Unk80132ED0 *);
void _suegg_entrypoint_18(Actor *, f32 *);
void _suegg_entrypoint_19(Actor *, f32 *);
void func_800EC398(Unk80132ED0 *, f32 *);
void func_80109600(Actor *, Unk80132ED0 *);
void func_8010965C(Actor *);
void _chflamer_entrypoint_1(Actor *, Unk80132ED0 *);
void _chfreezy_entrypoint_1(Actor *, s16 *);
void _chbounce_entrypoint_3(f32);
f32 func_800F1DF4(f32[3], f32[3]);
s32 func_800F1EA4(f32[3], f32 *);
void func_800EB860(s32, s32);
void func_800EB874(void);
f32 func_800EC708(Unk80132ED0 *);
void _chbaddiesetup_entrypoint_5(s32, s32, s32, s32, s32, s32);
void func_8010D930(s32, s32, f32 *, s32 *);
extern void func_80108EF4(void);
extern void _chbaddiesetup_entrypoint_10(void);
extern s32 D_80800CC4_sucoasterhit[];
void func_80800114_sucoasterhit(Unk80132ED0 *, Unk80132ED0 *);

s32 *sucoasterhit_entrypoint_0(void) {
    return D_80800CB0_sucoasterhit;
}

void func_8080000C_sucoasterhit(Unk80132ED0 *arg0, Unk80132ED0 *arg1) {
    Actor *actor;
    u8 *mem;
    s32 mode;

    actor = func_80106790(arg0);
    mem = actor_getAdditionalMem(actor, 0);
    if (((HitFlags *)((u8 *)actor + 0x78))->unk2) {
        return;
    }
    if (*(u8 *)((u8 *)actor + 0x74) & 1) {
        return;
    }
    actor->unk6C_0 = func_800D9058(2.0f);
    mode = ((u32)(*(u16 *)((u8 *)actor + 0x72)) >> 10);
    if ((mode == 2) || (mode == 9) || (mode == 0xE)) {
        return;
    }
    if (actor->unk64_29) {
        return;
    }
    if (_sucoaster_entrypoint_9(actor, 3, 3) != 0) {
        if (arg1->unk24_22 == 0) {
            _subaddierouteDll_entrypoint_6(actor, mem, *(u8 *)(mem + 0x16), 0, 1.0f, 0x46, 0x78);
        }
    }
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/su/coaster/hit/func_80800114_sucoasterhit.s")
#else
// NONMATCHING: extra hoisted `li a1,11` and register numbering only
void func_80800114_sucoasterhit(Unk80132ED0 *arg0, Unk80132ED0 *arg1) {
    Actor *actor;
    u8 *mem;

    actor = func_80106790(arg0);
    if (!((HitFlags *)((u8 *)actor + 0x78))->unk2) {
        mem = actor_getAdditionalMem(actor, 0);
        if (arg1->unk24_22 == 0x27D) {
            if (((u32)(*(u16 *)((u8 *)actor + 0x72)) >> 10) != 0xF) {
                _sucoaster_entrypoint_9(actor, 0xF, 4);
            }
            mem[0x18] |= 8;
        } else if (func_801021BC(actor) != 0) {
            _sucoaster_entrypoint_9(actor, 0xB, 4);
        }
    }
}
#endif

void func_808001C8_sucoasterhit(Unk80132ED0 *arg0, s32 arg1) {
    Actor *actor;

    actor = func_80106790(arg0);
    if (!((HitFlags *)((u8 *)actor + 0x78))->unk2) {
        _sucoaster_entrypoint_9(actor, 0xC, 5);
    }
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/su/coaster/hit/func_80800208_sucoasterhit.s")
#else
// NONMATCHING: register numbers, isZero sltiu sunk late, last test laid out bnez/b instead of beqzl
s32 ml_max_i(s32, s32);

s32 func_80800208_sucoasterhit(Unk80132ED0 *arg0, Unk80132ED0 *arg1, s32 arg2, s32 *arg3, s32 *arg4) {
    s32 id;
    s32 isZero;

    id = arg1->unk24_22;
    isZero = !id;
    if (!(id ^ 0x27D)) {
        *arg3 = *arg3 * 2;
        return 7;
    }
    if (*arg4 == 0) {
        if ((*arg3 == 0) && !isZero) {
            *arg3 = 0;
        } else {
            *arg3 = ml_max_i(1, *arg3);
        }
    }
    return 0;
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/su/coaster/hit/func_80800294_sucoasterhit.s")
#else
// NONMATCHING: frame 152 vs 160, every spill slot 8 lower, scratch registers, and the hit6 dispatch laid out as inline compares instead of beq chain
void func_80800294_sucoasterhit(Unk80132ED0 *arg0, Unk80132ED0 *arg1, s32 arg2) {
    Actor *actor;
    s32 hit10;
    s32 hit7;
    s32 hit9;
    s32 hit6;
    s32 ret;
    s32 f84;
    s32 f80;
    s32 isZero;
    u8 *mem;
    s32 idx;
    f32 f6C;
    f32 sp60[3];
    f32 sp54[3];
    f32 f50;
    f32 f4C;
    Actor *egg;
    s16 sp3C[3];
    f32 f38;
    f32 f34;
    u8 *p;
    s32 dmg;

    actor = func_80106790(arg0);
    hit10 = _glhittableDll_entrypoint_10(arg2);
    hit7 = _glhittableDll_entrypoint_7(arg2);
    hit9 = _glhittableDll_entrypoint_9(arg2);
    hit6 = _glhittableDll_entrypoint_6(arg2);
    isZero = (arg1->unk24_22 == 0);
    mem = actor_getAdditionalMem(actor, 0);
    if (isZero) {
        idx = (u32)*(u16 *)((u8 *)arg1 + 0x1A) >> 5;
        if (!(func_800F70EC(idx) && func_800F6C1C(idx))) {
            if (_glhittableDll_entrypoint_8(arg2) != 0) {
                return;
            }
        }
    }
    ret = func_80800208_sucoasterhit(actor, arg1, (s32)&hit7, &hit9, &hit6);
    if (hit9 == 0) {
        return;
    }
    if (ret & 1) {
        dmg = hit9;
    } else {
        dmg = 100 / hit9;
    }
    actor->unk5C[hit6] = ml_max_i(0, actor->unk5C[hit6] - dmg);
    p = (u8 *)actor + hit6;
    if ((p[0x5C] != 0) && !(ret & 1) && (hit9 >= 2)) {
        hit7 /= 2;
    }
    if (hit6 == 2) {
        f84 = (p[0x5C] == 0);
    } else {
        f84 = 0;
    }
    if ((ret & 4) && !f84) {
        hit7 = 0;
    }
    if (hit7 != 0) {
        if (_sueggmisc_entrypoint_0(arg1) != 0) {
            egg = func_80106790(arg1);
            _suegg_entrypoint_18(egg, sp60);
            _suegg_entrypoint_19(egg, sp54);
        } else if (isZero) {
            idx = (u32)*(u16 *)((u8 *)arg1 + 0x1A) >> 5;
            func_800F57F0(idx, sp60);
            func_800F5D70(idx, sp54);
            if (ml_vec3f_magnitude_sq(sp54) < 100.0f) {
                ml_vec3f_getVecFromYaw(sp54, func_800F5F24(idx), 200.0f);
            }
        } else {
            func_800EC398(arg1, sp60);
            ml_vec3f_clear(sp54);
        }
        f4C = func_800F1DF4(sp60, actor->position);
        if (func_800F1EA4(sp54, &f50) == 0) {
            f50 = f4C;
        }
        f50 = f50 + rand_fBounded(-30.0f, 30.0f);
        f6C = ml_normalizeAngle_f(f50);
        _chbounce_entrypoint_3(f6C);
        _chbounce_entrypoint_2(f6C);
        _chbounce_entrypoint_5(hit7 + 15, (s32)actor);
        actor->unk54 = ml_normalizeAngle_f(f6C + 180.0f);
        actor->rotation[1] = actor->unk54;
    }
    if ((ret & 2) == 0) {
        f80 = 1;
    } else {
        f80 = (f84 != 0);
    }
    if (f80) {
        if (hit6 == 1) {
            func_80109600(actor, arg1);
            if (arg1->unk24_22 == 0x26E) {
                func_800EC370(arg1, sp3C);
                _chfreezy_entrypoint_1(actor, sp3C);
            }
        } else if (hit6 == 2) {
            func_80109600(actor, arg1);
            if (arg1->unk24_22 == 0x26D) {
                _chflamer_entrypoint_1(actor, arg1);
            }
        }
    }
    if ((hit9 != 0) && ((u32)*(u16 *)((u8 *)actor + 0x72) >> 10) == 9 &&
        (((*(u32 *)((u8 *)actor->unk0 + 0x18) << 11) >> 28) == 1)) {
        func_8010965C(actor);
        mem[0x19] |= 0x20;
    }
    if ((p[0x5C] == 0) || (hit6 != 0)) {
        if (p[0x5C] != 0) {
            hit6--;
            p--;
        }
        if (hit6 != 2) {
            p[0x5C] = 0x63;
        }
        if ((hit6 == 2) && (hit10 != 0) && (func_8010A430(actor) != 0)) {
            f38 = func_800F5F24(character_getActiveIndex());
            func_800EB860((s32)&func_80108EF4, (s32)actor);
            f34 = func_800EC708(arg0) + actor->position[1];
            _chbaddiesetup_entrypoint_5((s32)&_chbaddiesetup_entrypoint_10, hit10 + 2,
                                        *(s32 *)&actor->position[0], *(s32 *)&f34,
                                        *(s32 *)&actor->position[2], *(s32 *)&f38);
            func_800EB874();
        }
        if (hit6 == 0) {
            func_8080000C_sucoasterhit(actor->unk0, arg1);
        } else if (hit6 == 1) {
            func_80800114_sucoasterhit(actor->unk0, arg1);
        } else if (hit6 == 2) {
            func_808001C8_sucoasterhit(actor->unk0, (s32)arg1);
        }
    }
    if (f80) {
        func_8010D930(1, actor->unk70_0, actor->position, (s32 *)D_80800CC4_sucoasterhit);
        _subaddiejoy_entrypoint_10(actor, 1.0f, 0.25f);
    }
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/su/coaster/hit/func_80800870_sucoasterhit.s")
#else
// NONMATCHING: frame 8 too big, stack slots shifted, float constants in .rodata not R_ label
void func_80800870_sucoasterhit(Actor *arg0, Unk80132ED0 *arg1, s32 arg2, s32 arg3) {
    u8 *d;
    s32 off;
    f32 f;

    d = _sucoasterdata_entrypoint_1(*(u32 *)((u8 *)arg1 + 0x18) >> 28);
    off = arg2 * 8;
    if (*(s16 *)(d + off + 4) != 0) {
        if (arg3 != 0) {
            if (arg0->unk5F == 0) {
                arg0->unk5F = func_800C4350(arg0->unk5F, arg0->position, D_80800CDC_sucoasterhit);
                f = rand_fBounded(-0.05f, 0.05f) + (f32)*(s16 *)(d + off + 8) * 0.00390625f;
                func_800C301C(arg0->unk5F, *(s16 *)(d + off + 4));
                func_800C3058(arg0->unk5F, *(s16 *)(d + off + 6));
                func_800C31DC(arg0->unk5F, f);
            }
            if (arg0->unk5F != 0) {
                func_800C4350(arg0->unk5F, arg0->position, NULL);
                func_800C3BDC(arg0->unk5F);
            }
        } else if (arg0->unk5F != 0) {
            func_800C2FDC(arg0->unk5F);
            arg0->unk5F = 0;
        }
    }
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/su/coaster/hit/sucoasterhit_entrypoint_1.s")
#else
// NONMATCHING: frame 8 too small, one stack slot and scratch registers differ, 0.7f in .rodata
s32 sucoasterhit_entrypoint_1(Actor *arg0) {
    u8 *mem;
    s32 flag;
    u32 hi;
    f32 f;
    u8 t;

    mem = actor_getAdditionalMem(arg0, 0);
    hi = *(u32 *)(mem + 0x18) << 4;
    hi >>= 31;
    flag = (hi != 0);
    if (!flag) {
        flag = 0;
        if (0.0f < arg0->unk58) {
            flag = 1;
        }
    }
    if (hi) {
        arg0->unk58 = 0.7f;
    }
    t = *(u8 *)(mem + 0x18) & 0xFFF7;
    *(u8 *)(mem + 0x18) = t;
    func_80800870_sucoasterhit(arg0, mem, 4, flag);
    if (!flag) {
        func_80102190(arg0, 0);
        _sucoaster_entrypoint_9(arg0, 3, 9);
        return 1;
    }
    f = func_8001210C(1) ? -10.0f : 10.0f;
    arg0->position[0] += f;
    f = func_8001210C(1) ? 10.0f : -10.0f;
    arg0->position[2] += f;
    _sucoaster_entrypoint_22(arg0);
    func_80800AEC_sucoasterhit(arg0, mem);
    return 0;
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/su/coaster/hit/func_80800AEC_sucoasterhit.s")
#else
// NONMATCHING: local stack slot offsets only (array placed at 0x54, original 0x60)
s32 func_80800AEC_sucoasterhit(Actor *arg0, u8 *arg1) {
    s32 sp44;
    s32 sp48;
    f32 sp54[3];
    f32 sp60[20][3];
    s32 count;
    s32 i;

    sp44 = arg1[0x14];
    count = _subaddievolume_entrypoint_0(arg0, sp60[0], 1, 5, &sp44);
    arg1[0x14] = sp44;
    if (count > 0) {
        func_80103F38(arg0, sp54);
        sp48 = func_800B5BE4(0x12);
        func_800BABB8(sp48, NULL, NULL, 1.0f, D_80800CE8_sucoasterhit);
    }
    for (i = 0; i < count; i++) {
        func_800BABB8(sp48, sp60[i], sp54, 1.0f, D_80800D14_sucoasterhit);
    }
    return count >= 0;
}
#endif


void sucoasterhit_entrypoint_2(Actor *arg0) {
    u8 *mem;
    u8 *data;

    mem = actor_getAdditionalMem(arg0, 0);
    data = (u8 *)_sucoasterdata_entrypoint_1(*(u32 *)(mem + 0x18) >> 28);
    if (*(u32 *)(data + 0x44) & 2) {
        func_800E1610(0, 12.0f, 0.85f, &arg0->position[0]);
        func_80018820(0, 1.5f, 0.4f);
        _subaddiejoy_entrypoint_10(arg0, 1.5f, 0.6f);
        event_sendToActor(arg0, 0xB6, 0);
    }
}
