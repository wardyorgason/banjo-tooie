#include "common.h"
#include "core1/1E29B60.h"
#include "core2/1E93440.h"
#include "core2/1EB2840.h"
#include "core2/1EB5980.h"
#include "core2/1EC8070.h"
#include "core2/1ECE0B0.h"
#include "core2/1ED8C80.h"
#include "core2/1EDB4D0.h"
#include "core2/1EE06E0.h"
#include "core2/1EE27C0.h"
#include "su/baddiefind.h"
#include "su/baddiejoy.h"
#include "su/baddierouteDll.h"
#include "core2/1E8DFA0.h"
#include "core2/1ECA640.h"
#include "core2/1ECD170.h"
#include "core2/1EDC070.h"
#include "core2/1EE1510.h"
#include "core2/1EE4270.h"
#include "core2/1EE5DF0.h"
#include "su/baddieaudioloop.h"
#include "su/baddieaudioquick.h"

extern s32 _subaddiefind_entrypoint_4(s32, Actor**, s32);
s32 func_800CC338(f32*, s32, s32);
extern Actor* func_80108528(s32, f32*, s32, Actor**);
extern void func_800C4140(u32, f32*, u32);

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/factory/drums/func_80800000_chfactorydrums.s")
#else
// NONMATCHING: register allocation and the loop base address reload (`addiu s0,sp,72` in the original).
s32 func_80800000_chfactorydrums(Actor *arg0)
{
    Actor *sp48[10];
    s32 count;
    Actor **end;
    Actor **p;
    s32 n;

    count = 0;
    n = _subaddiefind_entrypoint_4(0x3FF, sp48, 10);
    if (n > 0) {
        p = sp48;
        end = &sp48[n];
        do {
            if (func_800CC338(&(*p)->position[0], arg0->unk70_25 - 1, arg0->unk70_4 - 1)) {
                count++;
            }
            p++;
        } while (p < end);
    }
    n = _subaddiefind_entrypoint_4(0x3F0, sp48, 10);
    if (n > 0) {
        p = sp48;
        end = &sp48[n];
        do {
            if ((*p)->unk70_10 == 5 && func_800CC338(&(*p)->position[0], arg0->unk70_25 - 1, arg0->unk70_4 - 1)) {
                count++;
            }
            p++;
        } while (p < end);
    }
    return count < (s32)arg0->unk74_7 - 0x32;
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/factory/drums/func_80800130_chfactorydrums.s")
#else
// NONMATCHING: register allocation only (s6/s7/s8 and the sp+88/100/112 base regs differ).
s32 func_80800130_chfactorydrums(Actor *arg0)
{
    Actor *sp88[10];
    f32 sp70[3];
    f32 sp64[3];
    f32 sp58[3];
    s32 n;
    s32 i;
    s32 ret;

    ret = 1;
    n = _subaddiefind_entrypoint_4(0x3F0, sp88, 10);
    for (i = 0; i < n; i++) {
        if (sp88[i]->unk70_10 == 3 || sp88[i]->unk70_10 == 5) {
            if (arg0 == sp88[i]) {
                continue;
            }
            character_getCoords(character_getActiveIndex(), sp70);
            ml_vec3f_copy(sp58, sp88[i]->position);
            ml_vec3f_copy(sp64, arg0->position);
            ml_vec3f_subtract(sp58, sp70);
            ml_vec3f_subtract(sp64, sp70);
            ml_vec3f_normalizeMagnitude(sp58);
            ml_vec3f_normalizeMagnitude(sp64);
            ret = ret && (sp58[0] * sp64[0] + sp58[1] * sp64[1] + sp58[2] * sp64[2]) <= 0.0f;
            if (!ret) {
                return 0;
            }
        }
    }
    return ret;
}
#endif

void func_808002B8_chfactorydrums(Actor *arg0)
{
    if (arg0->unk64_29) {
        if (!func_8001210C(7) || arg0->unk74_7 == 0x32) {
            return;
        }
        if (func_80800000_chfactorydrums(arg0) && _subaddiejoy_entrypoint_6(arg0, 1)) {
            func_80102424(arg0, 5);
        }
    } else {
        if (!timer_reachedZero_dupe(&arg0->unk58) || !func_8001210C(7)) {
            return;
        }
        if (arg0->unk74_7 != 0x32) {
            if (func_80800000_chfactorydrums(arg0)) {
                func_80102424(arg0, 5);
            }
        }
        arg0->unk58 = rand_fBounded(3.0f, 5.0f);
    }
}

void func_808003A8_chfactorydrums(Actor *arg0)
{
    _subaddierouteDll_entrypoint_3(arg0, actor_getAdditionalMem(arg0, 0), (f32 *)((u8 *)arg0 + 4));
}

typedef struct {
    /* 0x00 */ u8 pad78[0x78];
    /* 0x78 */ u32 pad78_31_3 : 29;
    /* 0x78 */ u32 unk78_2 : 1;
    /* 0x78 */ u32 pad78_1_0 : 2;
} DrumsBits78;

extern u32 D_80801098_chfactorydrums;
extern u32 D_80801080_chfactorydrums;
extern s32 D_808011B8_chfactorydrums;
extern s32 D_8080117C_chfactorydrums;
extern s32 D_80801134_chfactorydrums;
extern s32 D_808010EC_chfactorydrums;
extern s32 D_808010B0_chfactorydrums[];
extern Vec3s32 D_8080108C_chfactorydrums;
extern Vec3s32 D_808010E0_chfactorydrums;
extern void _chfactorydrums_entrypoint_0(void);
extern void _chfactorydrums_entrypoint_1(void);
s32 func_8010BA80(Actor *, s32, s32);
f32 _subaddiejoy_entrypoint_3(Actor *);
void func_80800CD0_chfactorydrums(Actor *, s32);

#define DRUMS_F24(a) (*(f32 *)((u8 *)(a) + 0x24))

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/factory/drums/func_808003DC_chfactorydrums.s")
#else
// NONMATCHING: pos pointer spill slot sp+40 vs 44, (u32) float conversion temp move, delay-slot/scheduling, registers, jtbl/.rodata labels
void func_808003DC_chfactorydrums(Actor *arg0)
{
    Vec3s32 sp54;
    f32 sp50;
    u8 *sp4C;
    s32 sp48;
    s32 sp44;
    s32 sp40;
    f32 *sp2C;

    if (arg0->unk70_10 != 7) {
        func_8010C93C(arg0, arg0->position, 0.5f);
    }
    if (((DrumsBits78 *)arg0)->unk78_2) {
        return;
    }
    switch (arg0->unk70_10) {
    case 1:
        if (arg0->unk64_29) {
            if (_subaddiejoy_entrypoint_3(arg0) >= 0.1f) {
                func_80800CD0_chfactorydrums(arg0, 2);
            }
            func_808002B8_chfactorydrums(arg0);
        } else {
            if (!timer_reachedZero_dupe(&arg0->unk58)) {
                return;
            }
            if (!func_8010C500(arg0)) {
                return;
            }
            if (func_80800130_chfactorydrums(arg0)) {
                func_80800CD0_chfactorydrums(arg0, 2);
            }
        }
        break;
    case 2:
        _subaddieaudioquick_entrypoint_3(arg0, arg0->position, &D_80801098_chfactorydrums, 0.5f);
        if (func_80101DDC(arg0)) {
            func_80800CD0_chfactorydrums(arg0, 3);
            arg0->unk58 = rand_fBounded(3.0f, 5.0f);
        }
        if (arg0->unk64_29) {
            _subaddiejoy_entrypoint_3(arg0);
            func_80102BAC(arg0, 1.5f, 1.0f, 20.0f);
        }
        break;
    case 3:
        sp54 = D_8080108C_chfactorydrums;
        if (func_80101E4C(arg0, (f32 *)&sp54)) {
            sp2C = arg0->position;
            func_800C4140((((u32)(rand_fBounded(1.0f, 1.1f) * 1023.0f)) << 21) + 0xFA45A, sp2C, 0x4B000FA);
        }
        if (arg0->unk64_29) {
            sp50 = _subaddiejoy_entrypoint_3(arg0);
            func_80102BAC(arg0, 1.5f, 1.0f, 20.0f);
            DRUMS_F24(arg0) = sp50 * 600.0f;
            func_8010BA80(arg0, 0x201015, 0x20);
            func_80101CDC(arg0, ml_mapRange_f(DRUMS_F24(arg0), 500.0f, 600.0f, 0.467f, 0.35025f));
            func_808002B8_chfactorydrums(arg0);
        } else {
            sp4C = actor_getAdditionalMem(arg0, 0);
            if (_subaddierouteDll_entrypoint_4(arg0)) {
                if (func_8010C500(arg0) && func_80800130_chfactorydrums(arg0)) {
                    arg0->unk54 = func_8010CD50(arg0, character_getActiveIndex());
                } else {
                    func_80800CD0_chfactorydrums(arg0, 4);
                }
                _subaddierouteDll_entrypoint_7(arg0, sp4C, arg0->rotation[1], arg0->unk54, 200.0f, 0x4802);
                *(u16 *)((u8 *)arg0 + 0x6E) = (*(u16 *)(sp4C + 6) & 0x1FF) | (*(u16 *)((u8 *)arg0 + 0x6E) & 0xFE00);
            }
            DRUMS_F24(arg0) = func_800F15F8(DRUMS_F24(arg0), arg0->unk50, time_getDelta() * 500.0f);
            _subaddierouteDll_entrypoint_5(arg0, sp4C, arg0->unk6C_0, 0.3f, 1.0f, 200.0f);
            func_8010C3A8(arg0, 0x305425, func_800F3780(func_80101F24(arg0), D_808010B0_chfactorydrums, 6));
            func_801026CC(arg0, D_808010E0_chfactorydrums, DRUMS_F24(arg0));
            func_808002B8_chfactorydrums(arg0);
        }
        break;
    case 4:
        _subaddieaudioquick_entrypoint_3(arg0, arg0->position, &D_80801098_chfactorydrums, 0.5f);
        if (!func_80101DDC(arg0)) {
            return;
        }
        if (((DrumsBits78 *)arg0)->unk78_2) {
            return;
        }
        arg0->unk58 = 1.5f;
        func_80800CD0_chfactorydrums(arg0, 1);
        break;
    case 5:
        sp2C = arg0->position;
        _subaddieaudioloop_entrypoint_4(arg0, sp2C, (0.3f < func_80101F24(arg0)) && (func_80101F24(arg0) < 1.0f), &D_80801080_chfactorydrums);
        _subaddieaudioloop_entrypoint_0(arg0, ml_mapNormal_f(ml_map_f(func_80101F24(arg0), 0.3f, 1.0f, 0.0f, 1.0f), 1.2f, 0.9f));
        if (func_80101E14(arg0, 0.5f)) {
            func_80108B04(arg0, 0);
            return;
        }
        if (!func_80101DDC(arg0)) {
            return;
        }
        _subaddieaudioloop_entrypoint_2(arg0);
        if (arg0->unk64_29) {
            func_80800CD0_chfactorydrums(arg0, 3);
            return;
        }
        if (func_8010C500(arg0)) {
            func_80800CD0_chfactorydrums(arg0, 3);
        } else {
            func_80800CD0_chfactorydrums(arg0, 4);
        }
        break;
    case 6:
        sp2C = arg0->position;
        sp48 = func_800B53A4(2);
        sp44 = func_800B53A4(2);
        sp40 = func_800B53A4(6);
        func_800BABB8(sp48, sp2C, sp2C, 1.0f, &D_8080117C_chfactorydrums);
        func_800BA670((unkStruct800BA198 *)sp48, 0x88C);
        func_800BA4D0((unkStruct800BA198 *)sp48, (s16)(arg0->position[1] + 35.0f));
        func_800BA22C(sp48, 2);
        func_800BABB8(sp44, sp2C, sp2C, 1.0f, &D_8080117C_chfactorydrums);
        func_800BA670((unkStruct800BA198 *)sp44, 0x88D);
        func_800BA4D0((unkStruct800BA198 *)sp44, (s16)(arg0->position[1] + 35.0f));
        func_800BA22C(sp44, 2);
        func_800BABB8(sp40, sp2C, sp2C, 1.0f, &D_8080117C_chfactorydrums);
        func_800BA670((unkStruct800BA198 *)sp40, 0x88B);
        func_800BA544((unkStruct800BA198 *)sp40, (arg0->unk74_7 != 0x32) ? (s32)&_chfactorydrums_entrypoint_0 : (s32)&_chfactorydrums_entrypoint_1);
        func_800BA4D0((unkStruct800BA198 *)sp40, (s16)(arg0->position[1] + 35.0f));
        func_800BA22C(sp40, 6);
        _subaddieaudioquick_entrypoint_2(arg0, sp2C, &D_808011B8_chfactorydrums);
        if (arg0->unk74_7 != 0x32) {
            if (func_80800000_chfactorydrums(arg0)) {
                func_80108B04(arg0, 0);
            }
            func_800BBCB8(sp2C, 0, arg0->scale, 3, &D_80801134_chfactorydrums);
        } else {
            func_800BBCB8(sp2C, 0, arg0->scale, 3, &D_808010EC_chfactorydrums);
        }
        func_80800CD0_chfactorydrums(arg0, 7);
        break;
    case 7:
    case 8:
    case 9:
        break;
    }
}
#endif

extern s32 D_808011CC_chfactorydrums;
extern s32 D_80801208_chfactorydrums;

void chfactorydrums_entrypoint_0(Actor *arg0, f32 *arg1)
{
    func_800BBCB8(arg1, 0, 1.0f, 1, &D_808011CC_chfactorydrums);
}

void chfactorydrums_entrypoint_1(Actor *arg0, f32 *arg1)
{
    func_800BBCB8(arg1, 0, 1.0f, 1, &D_80801208_chfactorydrums);
}

void func_80800CD0_chfactorydrums(Actor *arg0, s32 arg1)
{
    switch (arg1) {
    case 1:
        actor_enableCollision(arg0);
        arg0->unk64_16 = 1;
        arg0->unk58 = rand_fBounded(0.5f, 2.0f);
        *(f32 *)((u8 *)arg0 + 0x24) = 0.0f;
        break;
    case 3:
        func_80101CDC(arg0, 0.467f);
        *(f32 *)((u8 *)arg0 + 0x24) = 0;
        arg0->unk50 = 500.0f;
        break;
    case 7:
        func_80107070(arg0, 3);
        break;
    }
    func_80102424(arg0, arg1);
}

extern s32 D_80801044_chfactorydrums;
extern s32 D_80801250_chfactorydrums;

s32 func_80800D90_chfactorydrums(Actor *arg0, s32 arg1, s32 arg2)
{
    Actor *sp1C;

    switch (arg1) {
    case 0x3E:
    case 0x3F:
        if (!arg0->unk64_29 && !((DrumsBits78 *)arg0)->unk78_2) {
            func_80800CD0_chfactorydrums(arg0, 4);
        }
        if (arg0->unk70_10 != 4) {
            func_800C4140(0x7FEFA417, arg0->position, 0x04B000FA);
        }
        return 1;
    case 0x40:
        func_80800CD0_chfactorydrums(arg0, 6);
        return 1;
    case 1:
        func_80800CD0_chfactorydrums(arg0, 2);
        return 1;
    case 2:
        func_80800CD0_chfactorydrums(arg0, 8);
        return 1;
    case 0x3D:
        sp1C = func_80108528(0x3FF, arg0->position, 0, &arg0);
        sp1C->position[1] += func_80103EF4(arg0);
        return 1;
    case 0x38:
        func_80101074(&D_80801044_chfactorydrums);
        return 5;
    case 0x39:
    case 0x3A:
    case 0x3B:
    case 0x3C:
        break;
    case 0x95:
        _subaddierouteDll_entrypoint_1(arg0);
        if (arg0->unk74_7 == 0x32) {
            func_80103140(arg0, 0x7D0, arg0->unk0->unk16);
        }
        func_80800CD0_chfactorydrums(arg0, 1);
        return 1;
    case 0x97:
        func_80101010(&D_80801250_chfactorydrums);
        return 1;
    }
    return 0;
}

extern ActorData D_8080125C_chfactorydrums;
ActorData* chfactorydrums_entrypoint_2()
{
    return &D_8080125C_chfactorydrums;
}
