#include "common.h"

void *actor_getAdditionalMem(Actor *, u32);
void func_800BD09C(void *);

typedef struct {
    /* 0x00 */ u8 pad0[0x14];
    /* 0x14 */ u8 unk14;
} ChStoneBallControlLocal;

typedef struct {
    /* 0x00 */ u8 pad0[0x24];
    /* 0x24 */ f32 unk24;
} ChStoneBallControlMem24;

extern f32 D_80804FFC_chstoneballcontrol[];
extern s32 D_80805038_chstoneballcontrol[][4];
extern s32 D_80805088_chstoneballcontrol[];

typedef struct {
    /* 0x00 */ Unk80132ED0 *unk0;
    /* 0x04 */ f32 unk4[3];
} ChStoneBallControlDialog;

s32 _subaddiedialog_entrypoint_11(Unk80132ED0*, u32, u32, f32*, u32);

/* prototypes for functions and data used below */
Actor *func_80106790(Unk80132ED0 *);
s32 map_getCurrent(void);
void func_800F82D4(s32, s32);
void *character_getPlayerState(s32);
void _baattach_entrypoint_6(void *, s32, s32, s32);
void character_getCoords(s32, f32[3]);
void func_800BD268(void *, s32);
s32 _sukickball_entrypoint_12(Actor *, s32);
void _sukickball_entrypoint_4(s32, f32 *);
s32 _sukickball_entrypoint_7(Actor *, s32);
int position_isWithinRangeOf(f32 *, f32, f32[3]);
f32 ml_vec3f_magnitude(f32 *);
void func_800F5D70(s32, f32 *);
void ml_translateAngleDist(f32 *, f32, f32);
s32 func_800F7700(u32, s32, f32 *);
s32 func_800F52B8(s32, Unk80132ED0 *);
f32 func_800F1DF4(f32[3], f32[3]);
Actor *_subaddiefind_entrypoint_0(f32 *, s32, s32, s32 *);
void ml_vec3f_add(f32[3], f32[3]);
s32 _sumultiscore_entrypoint_2(void *, s32 *, s32 *, s32, s32);
void func_80801734_chstoneballcontrol(Actor *, s32);
u32 func_800FDC28(u32);
void func_800FC6B0(u32);
s32 func_800D2054(s32, s32, s32);
void flag_setValueTrue(GameFlag);
void func_80804304_chstoneballcontrol(Actor *);
void func_80804D40_chstoneballcontrol(Actor *);
void func_80804DA0_chstoneballcontrol(Actor *);
f32 ml_normalizeAngle_f(f32);
typedef struct {
    s32 v[4];
} ChStoneBallV4;
extern ChStoneBallV4 D_808050BC_chstoneballcontrol;
void func_80801638_chstoneballcontrol(Actor *, s32 *);
void func_80801884_chstoneballcontrol(Actor *);
void func_800F4F98(s32 arg0, s32 arg1);
void _sukickball_entrypoint_11(Actor *arg0, s32 arg1);
void func_800B4470(f32 *, f32 *, s32 *, s32, f32, f32, s32, s32, s32);
void func_80101FDC(Actor *, u32);
void func_808024F8_chstoneballcontrol(Actor *);
void func_80802588_chstoneballcontrol(Actor *, s32);
extern s32 D_8080511C_chstoneballcontrol[];
extern f32 D_80805258_chstoneballcontrol[];
extern s32 D_808052A0_chstoneballcontrol[];
typedef struct {
    Unk80132ED0 *unk0;
    s32 unk4;
    u32 pad8_1 : 31;
    u32 unk8_0 : 1;
} ChStoneBallNode;
s32 *func_800BE3F8(f32 *);
ChStoneBallNode *func_800E9E88(s16 *);
ChStoneBallNode *func_800E9EB4(s16 *);
void func_80802D9C_chstoneballcontrol(Actor *, Actor *);
void func_80802E30_chstoneballcontrol(Actor *, s32);
void func_80802EA0_chstoneballcontrol(Actor *, Actor *);
typedef struct {
    f32 v[3];
} ChStoneBallV3;
extern ChStoneBallV3 D_808050B0_chstoneballcontrol;
extern ChStoneBallV3 D_8080541C_chstoneballcontrol;
extern ChStoneBallV3 D_80805428_chstoneballcontrol;
f32 func_80102D78();
void func_800EFCD8(f32[3], f32, f32);
void ml_vec3f_sum(f32[3], f32[3], f32[3]);
f32 ml_map_f(f32, f32, f32, f32, f32);
f32 func_800F5F24(u32);
void _sukickball_entrypoint_16(s32, f32 *);
f32 _sukickball_entrypoint_15(s32);
void func_800F832C(s32, f32 *);
void func_800F8294(s32, f32 *);
void *func_800BD0DC(s32);
void func_800BD28C(void *, s32);
u32 _gcstatusDll_entrypoint_11(void);
s32 _sukickball_entrypoint_13(f32 *, f32 *, f32);
extern f32 D_808051C0_chstoneballcontrol[];
extern f32 D_80805210_chstoneballcontrol[];

void func_80102424(Actor *, s32);
s32 func_800D395C();
void _chintrotext_entrypoint_1(s32, s32, s32, s32);
void _chintrotext_entrypoint_2(s32);
s32 func_800F6438(u32);
void func_800F4CC0(s32);
void flag_setValue(GameFlag, s32);
void _subaddieaudioquick_entrypoint_2(Actor*, f32[3], s32*);
void _subaddiefade_entrypoint_3(Actor*);
s32 func_800BABB8(s32, f32[3], f32[3], f32, s32[]);
void func_800BA670(void *, s32);
void func_800BA22C(s32, s32);
f32 rand_f(void);
f32 rand_fBounded(f32, f32);
void ml_vec3f_copy(f32[3], f32[3]);
s32 _sukickball_entrypoint_6(Actor *, s32);
Actor *_sukickball_entrypoint_8(Actor *, s32);
void func_80802F14_chstoneballcontrol(Actor *);
void func_80801944_chstoneballcontrol(Actor *, s32);
void func_80800DB4_chstoneballcontrol(Actor *, s32);
void func_80803538_chstoneballcontrol(Actor *);
void func_8080419C_chstoneballcontrol(Actor *, s32);
f32 time_getDelta(void);
s32 func_800F0064(f32 *, f32, f32 *);
s32 func_800F7B9C(s32, u32);
s32 rand_percentChance(f32);
s32 rand_iBounded(s32, s32);
void func_80801808_chstoneballcontrol(Actor *, s32, s32);
void func_80802648_chstoneballcontrol(f32 *);
extern f32 D_80804FD4_chstoneballcontrol[];
extern f32 D_80805134_chstoneballcontrol[];
extern f32 D_80804FE8_chstoneballcontrol[];

void func_80800B4C_chstoneballcontrol(Actor *arg0, s32 arg1);
s32 func_808026A0_chstoneballcontrol(Actor *);
void func_8080282C_chstoneballcontrol(Actor *, s32);

void _sukickball_entrypoint_17(Actor *);
s32 flag_getValue(GameFlag);
void _capod_entrypoint_14(void);
void func_800A54F8(s32);
void func_80108B04(Actor*, u32);
s32 actor_enableCollision(Actor*);

void func_80800000_chstoneballcontrol(ChStoneBallControlDialog *arg0, u32 arg1, u32 arg2)
{
    _subaddiedialog_entrypoint_11(arg0->unk0, arg1, arg2 | 0xE, arg0->unk4, 0x33);
}

f32 func_80800040_chstoneballcontrol(Actor *arg0)
{
    return D_80804FFC_chstoneballcontrol[((ChStoneBallControlLocal *)actor_getAdditionalMem(arg0, 0))->unk14];
}

f32 func_80800070_chstoneballcontrol(Actor *arg0)
{
    return func_80800040_chstoneballcontrol(arg0) * 0.75f;
}

f32 func_8080009C_chstoneballcontrol(Actor *arg0)
{
    return func_80800040_chstoneballcontrol(arg0) * 0.33f;
}

f32 func_808000C8_chstoneballcontrol(arg0)
Actor *arg0;
{
    return func_80800040_chstoneballcontrol(arg0) * 0.05f;
}

f32 func_808000F4_chstoneballcontrol()
{
    return func_808000C8_chstoneballcontrol();
}

s32 func_80800114_chstoneballcontrol(s32 arg0, s32 arg1)
{
    return D_80805038_chstoneballcontrol[arg0][arg1];
}

s32 func_80800130_chstoneballcontrol(s32 arg0)
{
    return D_80805088_chstoneballcontrol[arg0];
}

void func_80800144_chstoneballcontrol(Actor *arg0)
{
    u8 *mem;

    mem = actor_getAdditionalMem(arg0, 0);
    _sukickball_entrypoint_17(arg0);
    if (flag_getValue(0x6AD) != 0) {
        return;
    }
    if (arg0->unk79_4 == 1) {
        return;
    }
    if (arg0->unk64_20 != 0) {
        return;
    }
    if (arg0->unk79_4 == 2) {
        _capod_entrypoint_14();
    }
    if (mem[0x39] == 0 || mem[0x39] == 1 || mem[0x39] == 2) {
        func_800A54F8(0);
    }
    func_80800000_chstoneballcontrol((ChStoneBallControlDialog *)arg0, 0xF1C, 0);
    *(u8 *)((u8 *)arg0 + 0x72) = (*(u8 *)((u8 *)arg0 + 0x72) & 0xFF03) | 0xC;
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/stoneballcontrol/func_80800210_chstoneballcontrol.s")
#else
// NONMATCHING: v kept in s0 register vs spilled to stack sp+0x1C; branch-likely on case 6
Actor *func_801084B0(s32, Actor **);

void func_80800210_chstoneballcontrol(Actor *arg0, s32 arg1)
{
    Actor *v;

    switch (arg1) {
        case 1:
        case 6:
            v = func_801084B0(0x155, &arg0);
            break;
        case 3:
            v = func_801084B0(0x1B8, &arg0);
            break;
        case 2:
            v = func_801084B0(0x29E, &arg0);
            break;
    }
    if (map_getCurrent() != 0xBB) {
        *(f32 *)((u8 *)v + 4) = rand_fBounded(-470.0f, 470.0f);
        *(f32 *)((u8 *)v + 0xC) = rand_fBounded(-470.0f, 470.0f);
    } else if (arg1 != 6) {
        *(f32 *)((u8 *)v + 4) = rand_fBounded(-2850.0f, -1350.0f);
        *(f32 *)((u8 *)v + 0xC) = rand_fBounded(-1350.0f, -650.0f);
    } else {
        *(f32 *)((u8 *)v + 4) = -2100.0f;
        *(f32 *)((u8 *)v + 0xC) = -1000.0f;
    }
    *(s32 *)((u8 *)v + 0x3C) = arg0->unk0;
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/stoneballcontrol/func_80800360_chstoneballcontrol.s")
#else
// NONMATCHING: delay-slot filling / scheduling of arg loads in the arg1 compare chain, register numbers, jump table label
s32 _capod_entrypoint_17(f32);
void _capod_entrypoint_13(Unk80132ED0 *, s32, s32, s32);
s32 func_800DA9E4(s32, s32);
s32 func_800D211C(s32);
void _gcfrontend_entrypoint_10(void);
void _gcfrontend_entrypoint_11(void);
void _subaddiemulti_entrypoint_4(s32);
void func_800CE8D8(s32, f32, s32);
void func_800CE88C(s32, s32);
void func_80800210_chstoneballcontrol(Actor *, s32);
u32 _gcgoto_entrypoint_1(u32, u32);

s32 func_80800360_chstoneballcontrol(Actor *arg0, s32 arg1, s32 arg2)
{
    u8 *mem;
    f32 sp28;

    mem = actor_getAdditionalMem(arg0, 0);
    switch (arg1) {
    case 0xB:
        *(u8 *)((u8 *)arg0 + 0x79) = (*(u8 *)((u8 *)arg0 + 0x79) & 0xFF0F) | 0x20;
        return 3;
    case 0xE:
        switch (mem[0x39]) {
        case 0:
            sp28 = 0.5f;
            break;
        case 1:
            sp28 = 0.5f;
            break;
        case 2:
            sp28 = 0.5f;
            break;
        }
        if (_capod_entrypoint_17(sp28)) {
            _subaddiedialog_entrypoint_11(arg0->unk0, mem[0x39] + 0xF3E, 6, func_80106790((Unk80132ED0 *)_sukickball_entrypoint_8(arg0, mem[0x39] + 1))->position, 0);
            *(u8 *)((u8 *)arg0 + 0x65) |= 0x10;
        }
        return 3;
    case 0x2E:
        switch (((s16 *)&arg2)[0]) {
        case 0xF4D:
        case 0xF4E:
            if (func_800D2054(0, mem[0x39] + 0x8E, *(s32 *)(mem + 0x20)) == 1) {
                func_80800000_chstoneballcontrol((ChStoneBallControlDialog *)arg0, 0xF57, 0);
                return 1;
            }
        case 0xF57:
        case 0xF21:
        case 0xF22:
            func_80800000_chstoneballcontrol((ChStoneBallControlDialog *)arg0, 0xCEB, 0x40);
            return 1;
        case 0xF51:
        case 0xF52:
            _gcfrontend_entrypoint_10();
            return 1;
        case 0xCEB:
            if (func_800D395C()) {
                if (((s16 *)&arg2)[1] == 1) {
                    _gcfrontend_entrypoint_11();
                } else {
                    _gcfrontend_entrypoint_10();
                }
            } else if (((s16 *)&arg2)[1] == 1) {
                _gcgoto_entrypoint_1(map_getCurrent(), 1);
            } else {
                _gcgoto_entrypoint_1(0xBB, 4);
            }
            return 1;
        case 0xF1C:
            func_800FDC28(0xD);
            func_800CE8D8(0, (f32)func_80800130_chstoneballcontrol(mem[0x39]), (s32)(f32)func_80800130_chstoneballcontrol(mem[0x39]));
            func_800CE88C(0, 1);
            func_80801734_chstoneballcontrol(arg0, 0);
            *(u8 *)((u8 *)arg0 + 0x72) = (*(u8 *)((u8 *)arg0 + 0x72) & 0xFF03) | 0x10;
            break;
        case 0xF3E:
        case 0xF3F:
        case 0xF40:
            *(u8 *)((u8 *)arg0 + 0x65) &= 0xFFEF;
            break;
        case 0xF41:
        case 0xF42:
        case 0xF43:
        case 0xF44:
        case 0xF45:
        case 0xF46:
        case 0xF47:
        case 0xF48:
        case 0xF49:
        case 0xF4A:
        case 0xF4B:
        case 0xF4C:
        case 0xF4F:
        case 0xF50:
        case 0xF53:
        case 0xF54:
        case 0xF55:
        case 0xF56:
            break;
        }
        break;
    case 0x30:
        switch (((s16 *)&arg2)[0]) {
        case 0xF51:
            return mem[0x3B];
        case 0xF57:
            return func_800D211C(mem[0x39] + 0x8E);
        default:
            return 1;
        }
    case 0x3D:
        func_80800210_chstoneballcontrol(arg0, arg2);
        return 1;
    case 0x49:
        switch (mem[0x39]) {
        case 0:
        case 1:
        case 2:
            if (func_800D395C() == 0 && func_800DA9E4(mem[0x39] + 0x41C, 1) == 0) {
                _capod_entrypoint_13(arg0->unk0, 0, 1, 0x2020);
                *(u8 *)((u8 *)arg0 + 0x79) = (*(u8 *)((u8 *)arg0 + 0x79) & 0xFF0F) | 0x10;
            } else {
                func_800A54F8(0);
            }
            return 1;
        case 4:
            _subaddiemulti_entrypoint_4(0);
            return 1;
        case 3:
            break;
        }
        break;
    default:
        return 0;
    }
    return 1;
}
#endif

void func_8080145C_chstoneballcontrol(Actor *);
void func_80800908_chstoneballcontrol(Actor *);
void _sukickball_entrypoint_19(Actor *, s32, s32);
s32 func_800CEB54(s32, f32);
s32 func_800CEAD0(s32);
u32 _gcgoto_entrypoint_1(u32, u32);

void func_8080079C_chstoneballcontrol(Actor *arg0)
{
    u8 *mem;
    f32 dt;

    mem = actor_getAdditionalMem(arg0, 0);
    dt = time_getDelta();
    ((f32 *)mem)[0] -= dt;
    ((f32 *)mem)[1] -= dt;
    switch (arg0->unk70_10) {
    case 1:
        func_80800144_chstoneballcontrol(arg0);
        break;
    case 3:
        _sukickball_entrypoint_17(arg0);
        break;
    case 6:
        _sukickball_entrypoint_19(arg0, 1, mem[0x3A]);
        break;
    case 4:
        _sukickball_entrypoint_19(arg0, 0, mem[0x3A]);
        func_8080145C_chstoneballcontrol(arg0);
        if (func_800CEB54(0, 6.0f)) {
            func_800FDC28(0xE);
        } else if (func_800CEAD0(0)) {
            func_80800908_chstoneballcontrol(arg0);
        }
        break;
    case 7:
        func_8080145C_chstoneballcontrol(arg0);
        break;
    case 8:
        _sukickball_entrypoint_19(arg0, 1, mem[0x3A]);
        if (0.0f < arg0->unk58) {
            arg0->unk58 -= time_getDelta();
        } else {
            _gcgoto_entrypoint_1(0xBB, 4);
        }
        break;
    case 2:
    case 5:
        break;
    }
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/stoneballcontrol/func_80800908_chstoneballcontrol.s")
#else
// NONMATCHING: stack slot offsets of sp4C/sp3C arrays and id spill (+/-4/8 bytes) only
void func_80800908_chstoneballcontrol(Actor *arg0)
{
    u8 *mem;
    s32 ret;
    s32 sp4C[4];
    s32 sp3C[4];
    s32 i;
    s32 id;

    mem = actor_getAdditionalMem(arg0, 0);
    *(u8 *)((u8 *)arg0 + 0x72) = (*(u8 *)((u8 *)arg0 + 0x72) & 0xFF03) | 0x18;
    func_800FDC28(0);
    func_80801734_chstoneballcontrol(arg0, 1);
    ret = _sumultiscore_entrypoint_2(mem + 0x20, sp4C, sp3C, 0, mem[0x3A]);
    if (mem[0x39] < 3) {
        if (arg0->unk64_19) {
            switch (sp4C[0]) {
                case 1:
                    if (sp3C[0] == 0) {
                        func_800FC6B0(0x16);
                        func_80800000_chstoneballcontrol((ChStoneBallControlDialog *)arg0, 0xF4D, 0x200);
                        return;
                    }
                    /* fallthrough */
                case 2:
                case 3:
                case 4:
                    func_80800000_chstoneballcontrol((ChStoneBallControlDialog *)arg0, 0xF4E, 0x200);
                    func_800FC6B0(0x17);
                    return;
                default:
                    return;
            }
        } else {
            switch (sp4C[0]) {
                case 1:
                    if (sp3C[0] == 0) {
                        func_800D2054(0, mem[0x39] + 0x8E, *(s32 *)(mem + 0x20));
                        flag_setValueTrue(0x9CB);
                        func_800FC6B0(0x16);
                        func_80101FDC(arg0, 8);
                        *(f32 *)((u8 *)arg0 + 0x58) = 2.5f;
                        return;
                    }
                    /* fallthrough */
                case 2:
                case 3:
                    func_800FC6B0(0x17);
                    func_80800000_chstoneballcontrol((ChStoneBallControlDialog *)arg0, 0xF21, 0x200);
                    return;
                case 4:
                    func_80800000_chstoneballcontrol((ChStoneBallControlDialog *)arg0, 0xF22, 0x200);
                    func_800FC6B0(0x17);
                    return;
                default:
                    return;
            }
        }
    } else {
        for (i = 0; i < mem[0x3A]; i++) {
            if (sp4C[i] == 1) {
                mem[0x30 + i] = 1;
            } else {
                mem[0x30 + i] = 0;
            }
        }
        if (ret != 0) {
            id = 0xF51;
            mem[0x3B] = ret;
        } else {
            id = 0xF52;
        }
        func_800FC6B0(0x10);
        func_80800000_chstoneballcontrol((ChStoneBallControlDialog *)arg0, id, 0);
    }
}
#endif

void func_80800B4C_chstoneballcontrol(Actor *arg0, s32 arg1)
{
    s32 state;

    func_80102424(arg0, arg1);
    state = ((u32)*(u16 *)((u8 *)arg0 + 0x72)) >> 10;
    switch (state) {
    case 2:
        if (arg0->unk64_29 == 0) {
            break;
        }
        *(u8 *)((u8 *)arg0 + 0x72) = (*(u8 *)((u8 *)arg0 + 0x72) & 0xFF03) | 0x28;
        arg0->unk58 = 0.0f;
        break;
    case 8:
        arg0->unk50 = 0.0f;
        break;
    }
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/stoneballcontrol/func_80800BCC_chstoneballcontrol.s")
#else
// NONMATCHING: add.s operand order and spill slot sp+0x24 vs 0x28
void func_80800BCC_chstoneballcontrol(Actor *arg0, f32 *arg1)
{
    ChStoneBallV3 vec;
    f32 t;
    f32 x;

    vec = D_808050B0_chstoneballcontrol;
    if (arg1 == NULL) {
        x = rand_fBounded(110.0f, 250.0f) + *(f32 *)((u8 *)arg0 + 0x48);
    } else {
        t = func_80102D78(arg0, arg1);
        x = rand_fBounded(110.0f, 250.0f) + t;
    }
    func_800EFCD8(vec.v, x, 500.0f);
    ml_vec3f_sum((f32 *)((u8 *)arg0 + 0x18), (f32 *)((u8 *)arg0 + 4), vec.v);
    *(f32 *)((u8 *)arg0 + 0x24) = func_8080009C_chstoneballcontrol(arg0);
    if (*(f32 *)((u8 *)arg0 + 0x18) > 720.0f) {
        *(f32 *)((u8 *)arg0 + 0x18) = 720.0f;
    }
    if (*(f32 *)((u8 *)arg0 + 0x20) > 720.0f) {
        *(f32 *)((u8 *)arg0 + 0x20) = 720.0f;
    }
    if (*(f32 *)((u8 *)arg0 + 0x18) < -720.0f) {
        *(f32 *)((u8 *)arg0 + 0x18) = -720.0f;
    }
    if (*(f32 *)((u8 *)arg0 + 0x20) < -720.0f) {
        *(f32 *)((u8 *)arg0 + 0x20) = -720.0f;
    }
    *(f32 *)((u8 *)arg0 + 0x34) = rand_fBounded(0.25f, 1.0f);
    func_80800B4C_chstoneballcontrol(arg0, 7);
}
#endif

void func_80800D20_chstoneballcontrol(Actor *arg0)
{
    *(f32 *)((u8 *)arg0 + 0x24) = func_8080009C_chstoneballcontrol(arg0);
    *(f32 *)((u8 *)arg0 + 0x34) = rand_fBounded(0.9f, 1.1f) * 45.0f;
    if (rand_f() < 0.5f) {
        *(f32 *)((u8 *)arg0 + 0x34) = -*(f32 *)((u8 *)arg0 + 0x34);
    }
    func_80800B4C_chstoneballcontrol(arg0, 9);
    arg0->unk64_20 = 1;
}

void func_80800DB4_chstoneballcontrol(Actor *arg0, s32 arg1)
{
    u8 *mem;
    s32 i;
    f32 pos[3];
    Actor *a;

    mem = actor_getAdditionalMem(arg0, 0);
    for (i = 0; i < mem[0x3A]; i++) {
        if (_sukickball_entrypoint_6(arg0, i) != 0) {
            character_getCoords(i, pos);
            if (func_800F0064(pos, 200.0f, (f32 *)arg1) != 0) {
                func_800F7B9C(i, 0x38);
            }
        } else {
            a = func_80106790((Unk80132ED0 *)_sukickball_entrypoint_8(arg0, i));
            if (func_800F0064((f32 *)((u8 *)a + 4), 200.0f, (f32 *)arg1) != 0) {
                func_80800D20_chstoneballcontrol(a);
            }
        }
    }
}

void func_80800EBC_chstoneballcontrol(Actor *arg0, s32 arg1)
{
    switch (arg1) {
        case 0:
            func_800F82D4(arg0, 0);
            break;
        case 1:
            func_800F82D4(arg0, 2);
            _baattach_entrypoint_6(character_getPlayerState(arg0), 3, 0, 0);
            break;
    }
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/stoneballcontrol/func_80800F24_chstoneballcontrol.s")
#else
// NONMATCHING: temporary register numbers only (t7/t8/t9/t0 vs t8/t9/t0/t1)
void func_80800F24_chstoneballcontrol(Actor *arg0, s32 arg1, s32 arg2)
{
    if (arg1 != 0 || func_800D395C() != 0) {
        *(u8 *)((u8 *)arg0 + 0x65) |= 8;
        _chintrotext_entrypoint_1(0x18AF, arg2 + 0xF, 0, 0);
    } else {
        *(u8 *)((u8 *)arg0 + 0x65) &= 0xFFF7;
        _chintrotext_entrypoint_2(1);
    }
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/stoneballcontrol/func_80800F9C_chstoneballcontrol.s")
#else
// NONMATCHING: flag_setValue arg load scheduling (li a0/a1 swapped around the jal), jump table label
extern s32 D_8080509C_chstoneballcontrol[];
s32 _sukickball_entrypoint_3(void);
s32 activePlayer_includedInTransformMask(s32);
s32 collectable_isSpawned(s32, s32);
void func_800F4CEC(s32, u32);
void _sukickball_entrypoint_18(Actor *);
Actor *func_801084B0(s32, Actor **);
void func_80800F24_chstoneballcontrol(Actor *, s32, s32);
void func_8080128C_chstoneballcontrol(Actor *);
void func_80801330_chstoneballcontrol(Actor *, s32);
void actor_mark_delete(Actor *);

void func_80800F9C_chstoneballcontrol(Actor *arg0)
{
    u8 *mem;
    s32 i;
    Actor *obj;

    mem = actor_getAdditionalMem(arg0, 0);
    mem[0x39] = _sukickball_entrypoint_3();
    mem[0x3C] = 0;
    if (flag_getValue(0x667) != 0 || activePlayer_includedInTransformMask(0x80) == 0) {
        actor_mark_delete(arg0);
        return;
    }
    if (map_getCurrent() != 0xBB) {
        flag_setValue(0x65A, 1);
    }
    mem[0x3A] = D_8080509C_chstoneballcontrol[mem[0x39]];
    switch (mem[0x39]) {
    case 0:
        mem[0x39] = 0;
        func_80800F24_chstoneballcontrol(arg0, flag_getValue(0x5E), mem[0x39]);
        break;
    case 1:
        func_80800F24_chstoneballcontrol(arg0, flag_getValue(0x5F), mem[0x39]);
        break;
    case 2:
        func_80800F24_chstoneballcontrol(arg0, collectable_isSpawned(3, 1), mem[0x39]);
        break;
    case 4:
        for (i = 0; i != 8; i++) {
            if (func_800F6438(i)) {
                func_800F4CEC(i, 0);
            }
        }
        mem[0x3A] = _gcstatusDll_entrypoint_11();
        break;
    case 3:
        break;
    }
    func_8080128C_chstoneballcontrol(arg0);
    if (mem[0x39] == 4) {
        mem[0xA] = 1;
    } else {
        mem[0xA] = 2;
    }
    mem[0xB] = 1;
    mem[0xC] = 1;
    mem[0xD] = 1;
    for (i = 0; i < mem[0x3A]; i++) {
        switch (mem[0xA + i]) {
        case 1:
            obj = func_801084B0(0x1B6, &arg0);
            *(Unk80132ED0 **)(mem + 0x10 + i * 4) = obj->unk0;
            obj->unk3C = arg0->unk0;
            break;
        case 2:
            break;
        }
        func_80801330_chstoneballcontrol(arg0, i);
    }
    if (map_getCurrent() == 0xBB) {
        func_8080145C_chstoneballcontrol(arg0);
        *(u8 *)((u8 *)arg0 + 0x72) = (*(u8 *)((u8 *)arg0 + 0x72) & 0xFF03) | 0x1C;
    }
    _sukickball_entrypoint_18(arg0);
    mem[0x3C] = 1;
}
#endif

void func_8080120C_chstoneballcontrol(Actor *arg0)
{
    u8 *mem = actor_getAdditionalMem(arg0, 0);
    s32 i;

    if (mem[0x3C] == 0) {
        return;
    }
    flag_setValue(0x65A, 0);
    if (mem[0x39] == 4) {
        for (i = 0; i != 8; i++) {
            if (func_800F6438(i)) {
                func_800F4CC0(i);
            }
        }
    }
}

void func_8080128C_chstoneballcontrol(Actor *arg0)
{
    u8 *mem = actor_getAdditionalMem(arg0, 0);
    s32 i;

    for (i = 0; i < mem[0x3A]; i++) {
        mem[i + 0x34] = 0;
        ((s32 *)mem)[i + 4] = 0;
    }
}

void func_808012E0_chstoneballcontrol(Actor *arg0, s32 arg1)
{
    arg0->unk6C_0 = arg1;
    if (arg1 == 2) {
        arg0->unk64_24 = 1;
    } else {
        arg0->unk64_24 = 0;
    }
}

s32 func_80801320_chstoneballcontrol(Actor *arg0)
{
    return arg0->unk6C_0;
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/stoneballcontrol/func_80801330_chstoneballcontrol.s")
#else
// NONMATCHING: frame size/stack slots (vec local), store order of 0x48/0x54, addu operand order

void func_80801330_chstoneballcontrol(Actor *arg0, s32 arg1)
{
    u8 *mem;
    Actor *a;
    u8 *b;
    f32 vec[3];

    mem = actor_getAdditionalMem(arg0, 0);
    switch (mem[arg1 + 0xA]) {
        case 1:
            a = func_80106790(((Unk80132ED0 **)mem)[arg1 + 4]);
            b = actor_getAdditionalMem(a, 0);
            _sukickball_entrypoint_16(arg1, (f32 *)((u8 *)a + 4));
            ml_vec3f_copy((f32 *)(b + 8), (f32 *)((u8 *)a + 4));
            *(f32 *)((u8 *)a + 0x48) = *(f32 *)((u8 *)a + 0x54) = _sukickball_entrypoint_15(arg1);
            func_808012E0_chstoneballcontrol(a, arg1);
            break;
        case 2:
            if (map_getCurrent() != 0xBB) {
                func_800F82D4(arg1, 2);
                vec[0] = 0.0f;
                vec[1] = _sukickball_entrypoint_15(arg1);
                vec[2] = 0.0f;
                func_800F832C(arg1, vec);
                _sukickball_entrypoint_16(arg1, vec);
                func_800F8294(arg1, vec);
            }
            break;
    }
    mem[arg1 + 0x34] = 0;
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/stoneballcontrol/func_8080145C_chstoneballcontrol.s")
#else
// NONMATCHING: struct copy of D_808050BC scheduled/registered differently (t6/a1 vs t7/t6), t-reg numbering
void func_8080145C_chstoneballcontrol(Actor *arg0)
{
    u8 *mem;
    ChStoneBallV4 a;
    s32 idx;

    mem = actor_getAdditionalMem(arg0, 0);
    a = D_808050BC_chstoneballcontrol;
    idx = -1;
    func_80801638_chstoneballcontrol(arg0, a.v);
    if (mem[0x39] == 3) {
        if (flag_getValue(0x5F) != 0 || flag_getValue(0x9EA) != 0) {
            if (a.v[0] <= 0) {
                idx = 3;
            }
        } else if (flag_getValue(0x5E) != 0 || flag_getValue(0x9E9) != 0) {
            if (a.v[0] <= 0) {
                idx = 2;
            }
        } else if (a.v[0] <= 0) {
            idx = 1;
        }
        if (idx != -1) {
            func_80108B04(arg0, idx);
        }
    } else {
        if (a.v[1] < func_80800114_chstoneballcontrol(mem[0x39], 1)) {
            idx = 1;
        } else if (a.v[2] < func_80800114_chstoneballcontrol(mem[0x39], 2)) {
            idx = 2;
        } else if (a.v[3] < func_80800114_chstoneballcontrol(mem[0x39], 3)) {
            idx = 3;
        }
        if (idx >= 0) {
            func_80108B04(arg0, idx);
        } else if (a.v[0] < func_80800114_chstoneballcontrol(mem[0x39], 0)) {
            func_80801884_chstoneballcontrol(arg0);
        }
    }
}
#endif

typedef struct {
    /* 0x00 */ u32 unk0;
    /* 0x04 */ u32 unk4;
} ChStoneBallControlFind;

extern ChStoneBallControlFind D_808050CC_chstoneballcontrol;
s32 _subaddiefind_entrypoint_6(void *, Actor **, s32);

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/stoneballcontrol/func_80801638_chstoneballcontrol.s")
#else
// NONMATCHING: stack frame 8 bytes smaller, registers and loop setup scheduling
void func_80801638_chstoneballcontrol(Actor *arg0, s32 *arg1)
{
    Actor *sp38[0x14];
    ChStoneBallControlFind find;
    Actor **p;
    Actor **end;
    s32 n;

    find = D_808050CC_chstoneballcontrol;
    n = _subaddiefind_entrypoint_6(&find, sp38, 0x14);
    arg1[2] = 0;
    arg1[1] = 0;
    arg1[0] = 0;
    if (n > 0) {
        p = sp38;
        end = &sp38[n];
        do {
            switch ((*p)->unk6C_9) {
            case 0x155:
                arg1[1]++;
                break;
            case 0x29E:
                arg1[2]++;
                break;
            case 0x1B8:
                arg1[3]++;
                break;
            }
            p++;
        } while (p < end);
    }
    arg1[0] = arg1[3] + arg1[1] + arg1[2];
}
#endif

void func_80801734_chstoneballcontrol(Actor *arg0, s32 arg1)
{
    u8 *mem = actor_getAdditionalMem(arg0, 0);
    s32 i;

    for (i = 0; i < mem[0x3A]; i++) {
        func_80801808_chstoneballcontrol(arg0, i, arg1);
    }
}

void func_808017AC_chstoneballcontrol(Unk80132ED0 *arg0, s32 arg1)
{
    Actor *a = func_80106790(arg0);

    switch (arg1) {
        case 0:
            func_80800B4C_chstoneballcontrol(a, 2);
            break;
        case 1:
            func_80800B4C_chstoneballcontrol(a, 0xB);
            break;
    }
}

void func_80801808_chstoneballcontrol(Actor *arg0, s32 arg1, s32 arg2)
{
    u8 *mem = actor_getAdditionalMem(arg0, 0);
    u8 *p;
    u8 *q;

    p = mem;
    p += arg1;
    switch (p[0xA]) {
    case 0:
        break;
    case 2:
        func_80800EBC_chstoneballcontrol((Actor *)arg1, arg2);
        break;
    case 1:
        q = mem;
        q += arg1 * 4;
        func_808017AC_chstoneballcontrol(*(Unk80132ED0 **)(q + 0x10), arg2);
        break;
    }
}

extern f32 D_80805010_chstoneballcontrol[][2];

void func_80801884_chstoneballcontrol(Actor *arg0)
{
    u8 *mem;
    f32 r;
    s32 state;
    f32 *p;

    mem = actor_getAdditionalMem(arg0, 0);
    r = rand_f();
    if (map_getCurrent() == 0xBB && arg0->unk70_10 == 1) {
        return;
    }
    p = D_80805010_chstoneballcontrol[mem[0x39]];
    if (r < p[0]) {
        state = 1;
    } else if (r < p[1]) {
        state = 2;
    } else {
        state = 3;
    }
    func_80108B04(arg0, state);
}

extern ActorData D_808050D4_chstoneballcontrol;
ActorData* chstoneballcontrol_entrypoint_0()
{
    return &D_808050D4_chstoneballcontrol;
}
#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/stoneballcontrol/func_80801944_chstoneballcontrol.s")
#else
// NONMATCHING: beql operand order (t7,t6 vs t6,t7) only
void func_80801944_chstoneballcontrol(Actor *arg0, s32 arg1)
{
    u8 *mem;
    u32 state;
    Actor *a;

    mem = actor_getAdditionalMem(arg0, 0);
    state = (u32)*(u16 *)((u8 *)arg0 + 0x72) >> 10;
    if (state == 2) {
        if (arg1 != (s32)state) {
            if (arg0->unk3C != 0) {
                a = func_80106790(arg0->unk3C);
                if (_sukickball_entrypoint_6(a, mem[0x20]) != 0) {
                    func_800F4F98(mem[0x20], arg0->unk0);
                }
                a = func_80106790(arg0->unk3C);
                _sukickball_entrypoint_11(a, mem[0x20]);
                state = (u32)*(u16 *)((u8 *)arg0 + 0x72) >> 10;
            }
        }
    }
    if (state == 3) {
        if (arg1 == 2) {
            if (arg0->unk0->unk24_22 == 0x253) {
                *(f32 *)(mem + 0x14) = 20.0f;
                *(f32 *)(mem + 0x18) = 2.0f;
                _subaddiefade_entrypoint_3(arg0);
                func_808024F8_chstoneballcontrol(arg0);
                arg1 = 4;
            }
        }
    }
    func_80101FDC(arg0, arg1);
    if (((u32)*(u16 *)((u8 *)arg0 + 0x72) >> 10) == 6) {
        func_808024F8_chstoneballcontrol(arg0);
        _subaddiefade_entrypoint_3(arg0);
        func_800B4470((f32 *)((u8 *)arg0 + 4), NULL, D_8080511C_chstoneballcontrol, 1, 0.75f, 0.0f, 0x7D, 0xFA, 0);
        switch (arg0->unk0->unk24_22) {
            case 0x267:
                func_80802588_chstoneballcontrol(arg0, 1);
                break;
            case 0x254:
                func_80802588_chstoneballcontrol(arg0, 2);
                break;
        }
    }
}
#endif

typedef struct {
    /* 0x00 */ f32 unk0;
    /* 0x04 */ f32 unk4;
    /* 0x08 */ u8 pad8[0x18];
    /* 0x20 */ u8 unk20;
} ChStoneBallControlMem20;

void func_80801B00_chstoneballcontrol(Actor *arg0)
{
    ChStoneBallControlMem20 *mem = actor_getAdditionalMem(arg0, 0);

    mem->unk20 = 0x7F;
    mem->unk4 = 0.0f;
    mem->unk0 = 0;
    *(f32 *)((u8 *)arg0 + 0x24) = 0.0f;
}

void func_80801B44_chstoneballcontrol(Actor *arg0)
{
    *(u8 *)((u8 *)arg0 + 0x75) &= 0xFFFD;
    actor_enableCollision(arg0);
    arg0->scale = 1.5f;
    arg0->rotation[0] = rand_fBounded(0.0f, 45.0f);
    arg0->rotation[2] = rand_fBounded(0.0f, 45.0f);
    func_80801B00_chstoneballcontrol(arg0);
    if (map_getCurrent() != 0xBB) {
        arg0->position[1] = -75.0f;
    } else {
        arg0->position[1] = -425.0f;
    }
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/stoneballcontrol/func_80801BE0_chstoneballcontrol.s")
#else
// NONMATCHING: stack layout / frame (136 vs 144), 25.0f threshold constant reloaded instead of kept in f2, mul operand order, extra reload of angle before ml_sinf, jump table label
extern s32 D_80805120_chstoneballcontrol[];
f32 func_800EFBFC(f32 *, f32 *);
s32 timer_reachedZero(f32 *);
f32 ml_cosf(f32);
f32 ml_sinf(f32);
void func_8008FB58(f32 *, s32, f32);
void func_80803148_chstoneballcontrol(Actor *);
void func_80802C30_chstoneballcontrol(Actor *);
void func_808023AC_chstoneballcontrol(Actor *);
void func_80802418_chstoneballcontrol(Actor *);
void func_80802614_chstoneballcontrol(f32 *);

#define SB24 (*(f32 *)((u8 *)arg0 + 0x24))

void func_80801BE0_chstoneballcontrol(Actor *arg0)
{
    u8 *mem;
    Actor *a;
    Actor *b;
    f32 *pos;
    f32 vA[3];
    f32 vB[3];
    f32 vC[3];
    f32 f2;
    f32 c;
    f32 s;
    f32 ang;
    f32 vel;

    mem = actor_getAdditionalMem(arg0, 0);
    a = func_80106790((Unk80132ED0 *)arg0->unk3C);
    if (activePlayer_includedInTransformMask(0x80) == 0) {
        func_8008FB58(arg0->position, 0, 25.0f);
    }
    switch (arg0->unk70_10) {
    case 5:
        if (map_getCurrent() != 0xBB) {
            if (arg0->position[1] < 25.0f) {
                arg0->position[1] += 5.0f;
            }
            if ((f32)arg0->alpha < 240.0f) {
                arg0->alpha = (f32)arg0->alpha + 15.0f;
            } else if (25.0f <= arg0->position[1]) {
                arg0->alpha = 0xFF;
                *(u8 *)((u8 *)arg0 + 0x72) = (*(u8 *)((u8 *)arg0 + 0x72) & 0xFF03) | 4;
            }
        } else {
            if (arg0->position[1] < -325.0f) {
                arg0->position[1] += 5.0f;
            }
            if ((f32)arg0->alpha < 240.0f) {
                arg0->alpha = (f32)arg0->alpha + 15.0f;
            } else if (-325.0f <= arg0->position[1]) {
                arg0->alpha = 0xFF;
                *(u8 *)((u8 *)arg0 + 0x72) = (*(u8 *)((u8 *)arg0 + 0x72) & 0xFF03) | 4;
            }
        }
        break;
    case 1:
        func_80803148_chstoneballcontrol(arg0);
        func_80802C30_chstoneballcontrol(arg0);
        func_808023AC_chstoneballcontrol(arg0);
        break;
    case 2:
        pos = arg0->position;
        ml_vec3f_copy(vA, pos);
        func_80802C30_chstoneballcontrol(arg0);
        if (_sukickball_entrypoint_6(a, mem[0x20]) != 0) {
            character_getCoords(mem[0x20], vB);
            ang = func_800F5F24(mem[0x20]);
            arg0->unk54 = ang;
            arg0->position[1] = 0.0f;
            func_800EFCD8(pos, ang, 60.0f);
            ml_vec3f_add(pos, vB);
            func_800F5D70(mem[0x20], vC);
            arg0->unk50 = vC[2] * vC[2] + vC[0] * vC[0];
            ml_vec3f_copy((f32 *)arg0->actorData, vB);
        } else {
            b = func_80106790((Unk80132ED0 *)_sukickball_entrypoint_8(a, mem[0x20]));
            arg0->position[1] = 0.0f;
            func_800EFCD8(pos, b->rotation[1], 60.0f);
            ml_vec3f_add(pos, b->position);
            arg0->unk54 = b->rotation[1];
            vel = *(f32 *)((u8 *)b + 0x24);
            arg0->unk50 = vel * vel;
            ml_vec3f_copy((f32 *)arg0->actorData, b->position);
        }
        if (25.0f < func_800EFBFC(vA, pos)) {
            if (rand_f() < 0.1f) {
                func_800B4470(vA, NULL, D_80805120_chstoneballcontrol, 1, 0.75f, 0.0f, 0x4B, 0x96, 0);
            }
        }
        timer_reachedZero((f32 *)mem);
        func_80803148_chstoneballcontrol(arg0);
        if (_sukickball_entrypoint_7(a, mem[0x20]) != 0) {
            b = func_80106790((Unk80132ED0 *)_sukickball_entrypoint_8(a, mem[0x20]));
            if (b->unk64_20 == 1) {
                func_80803538_chstoneballcontrol(arg0);
                b->unk58 = 0.0f;
                *(u8 *)((u8 *)b + 0x65) &= 0xFFEF;
            }
        }
        func_808023AC_chstoneballcontrol(arg0);
        break;
    case 3:
        pos = arg0->position;
        func_80802C30_chstoneballcontrol(arg0);
        ml_translateAngleDist(pos, arg0->rotation[1], time_getDelta() * SB24);
        SB24 -= 6.0f;
        if (arg0->unk0->unk24_22 == 0x253) {
            if (SB24 < 600.0f) {
                ((f32 *)mem)[5] += ((f32 *)mem)[6];
                ((f32 *)mem)[6] += 0.5f;
            }
        }
        if (SB24 <= 0.0f) {
            func_80801944_chstoneballcontrol(arg0, 1);
            func_808024F8_chstoneballcontrol(arg0);
        }
        func_80803148_chstoneballcontrol(arg0);
        if (rand_f() < 0.15f) {
            if (120.0f < SB24) {
                func_800B4470(pos, NULL, D_80805120_chstoneballcontrol, 1, 0.75f, 0.0f, 0x32, 0x64, 0);
            }
        }
        func_808023AC_chstoneballcontrol(arg0);
        break;
    case 4:
        func_80802C30_chstoneballcontrol(arg0);
        func_80802418_chstoneballcontrol(arg0);
        break;
    case 6:
        SB24 -= 15.0f;
        func_80802418_chstoneballcontrol(arg0);
        break;
    }
    if (30.0f < SB24) {
        c = ml_cosf(arg0->rotation[1]);
        s = ml_sinf(arg0->rotation[1]);
        f2 = SB24;
        arg0->rotation[0] += c * f2 * 2.0f / 30.0f;
        arg0->rotation[2] -= s * f2 * 2.0f / 30.0f;
    }
    if (arg0->unk0->unk24_22 == 0x253) {
        if (arg0->unk70_10 != 4 && arg0->unk70_10 != 6 && arg0->unk7C_12) {
            if (rand_f() < 0.1f) {
                func_80802614_chstoneballcontrol((f32 *)(mem + 8));
            }
        }
    }
    if (0.0f < ((f32 *)mem)[7]) {
        ((f32 *)mem)[7] -= time_getDelta();
    }
}
#endif

void func_808023AC_chstoneballcontrol(Actor *arg0)
{
    s32 cur = func_808026A0_chstoneballcontrol(arg0);

    if (map_getCurrent() != 0xBB) {
        arg0->position[1] = 30.0f;
    } else {
        arg0->position[1] = -320.0f;
    }
    if (cur != -1) {
        func_8080282C_chstoneballcontrol(arg0, cur);
    }
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/stoneballcontrol/func_80802418_chstoneballcontrol.s")
#else
// NONMATCHING: register numbers only (alpha conversion uses t6/t8 in the original, v0 in ours)
void func_80802418_chstoneballcontrol(Actor *arg0)
{
    u32 a;

    arg0->position[1] -= 5.0f;
    a = arg0->alpha;
    a = (u32)((f32)a * 0.7f);
    arg0->alpha = a;
    arg0->scale *= 0.95f;
}
#endif

void func_808024F8_chstoneballcontrol(Actor *arg0)
{
    Actor *a = func_80106790(arg0->unk3C);

    if (arg0->unk0->unk24_22 == 0x253) {
        func_80802648_chstoneballcontrol(arg0->position);
        func_80802F14_chstoneballcontrol(arg0);
        _subaddieaudioquick_entrypoint_2(arg0, arg0->position, (s32 *)D_80804FD4_chstoneballcontrol);
        _subaddiefade_entrypoint_3(arg0);
        func_80801944_chstoneballcontrol(arg0, 4);
        func_80800DB4_chstoneballcontrol(a, (s32)arg0->position);
    }
}

void func_80802588_chstoneballcontrol(Actor *arg0, s32 arg1)
{
    s32 handle;
    s32 arg2;

    handle = func_800BABB8(0, arg0->position, NULL, 1.0f, D_80805134_chstoneballcontrol);
    if (arg1 == 1) {
        arg2 = 0x679;
    } else {
        arg2 = 0x67A;
    }
    func_800BA670((void *)handle, arg2);
    func_800BA22C(handle, 0xA);
    _subaddieaudioquick_entrypoint_2(arg0, arg0->position, (s32 *)D_80804FE8_chstoneballcontrol);
}

s32 func_800BBCB8(f32[3], f32[3], f32, s32, s32*);
extern s32 D_80805178_chstoneballcontrol[];

void func_80802614_chstoneballcontrol(f32 *arg0)
{
    func_800BBCB8(arg0, NULL, 1.0f, 2, D_80805178_chstoneballcontrol);
}

void func_80802648_chstoneballcontrol(f32 *arg0)
{
    func_800BBCB8(arg0, NULL, 1.0f, 10, (s32 *)D_808051C0_chstoneballcontrol);
    func_800BBCB8(arg0, NULL, 1.0f, 5, (s32 *)D_80805210_chstoneballcontrol);
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/stoneballcontrol/func_808026A0_chstoneballcontrol.s")
#else
// NONMATCHING: arg0 kept in s2 vs spilled to stack/a0; rodata vs R_ labels
s32 func_808026A0_chstoneballcontrol(Actor *arg0)
{
    f32 *p;
    f32 *pos;

    if (map_getCurrent() == 0xBB) {
        if (*(f32 *)((u8 *)arg0 + 4) < -3055.0f) {
            return 2;
        }
        if (*(f32 *)((u8 *)arg0 + 4) > -1145.0f) {
            return 0;
        }
        if (*(f32 *)((u8 *)arg0 + 0xC) < -1555.0f) {
            return 3;
        }
        if (*(f32 *)((u8 *)arg0 + 0xC) > -445.0f) {
            return 1;
        }
        pos = (f32 *)((u8 *)arg0 + 4);
        for (p = D_80805258_chstoneballcontrol; p != (f32 *)D_808052A0_chstoneballcontrol; p += 3) {
            if (func_800F0064(pos, 100.0f, p) != 0) {
                return 1;
            }
        }
        return -1;
    }
    if (*(f32 *)((u8 *)arg0 + 4) < -675.0f) {
        return 2;
    }
    if (*(f32 *)((u8 *)arg0 + 4) > 675.0f) {
        return 0;
    }
    if (*(f32 *)((u8 *)arg0 + 0xC) < -675.0f) {
        return 3;
    }
    if (*(f32 *)((u8 *)arg0 + 0xC) > 675.0f) {
        return 1;
    }
    return -1;
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/stoneballcontrol/func_8080282C_chstoneballcontrol.s")
#else
// NONMATCHING: float-const load / store scheduling around the lui+lwc1 pair, rodata vs R_ label
void func_80802FBC_chstoneballcontrol(Actor *, s32);

void func_8080282C_chstoneballcontrol(Actor *arg0, s32 arg1)
{
    if (map_getCurrent() != 0xBB) {
        switch (arg1) {
        case 0:
            if (-183.0f < arg0->position[2] && arg0->position[2] < 183.0f) {
                if (arg0->unk70_10 != 4 && 720.0f < arg0->position[0]) {
                    func_80802FBC_chstoneballcontrol(arg0, 0);
                }
                if (801.0f < arg0->position[0]) {
                    *(f32 *)((u8 *)arg0 + 0x24) = 0.0f;
                    arg0->position[0] = 846.0f;
                }
            } else {
                arg0->position[0] = 720.0f;
                *(f32 *)((u8 *)arg0 + 0x24) = 0.0f;
                func_80801944_chstoneballcontrol(arg0, 6);
            }
            break;
        case 1:
            if (arg0->position[0] < 183.0f && -183.0f < arg0->position[0]) {
                if (arg0->unk70_10 != 4 && 720.0f < arg0->position[2]) {
                    func_80802FBC_chstoneballcontrol(arg0, 1);
                }
                if (801.0f < arg0->position[2]) {
                    *(f32 *)((u8 *)arg0 + 0x24) = 0.0f;
                    arg0->position[2] = 846.0f;
                }
            } else {
                arg0->position[2] = 720.0f;
                *(f32 *)((u8 *)arg0 + 0x24) = 0.0f;
                func_80801944_chstoneballcontrol(arg0, 6);
            }
            break;
        case 2:
            if (arg0->position[2] < 183.0f && -183.0f < arg0->position[2]) {
                if (arg0->unk70_10 != 4 && arg0->position[0] < -720.0f) {
                    func_80802FBC_chstoneballcontrol(arg0, 2);
                }
                if (arg0->position[0] < -801.0f) {
                    *(f32 *)((u8 *)arg0 + 0x24) = 0.0f;
                    arg0->position[0] = -846.0f;
                }
            } else {
                arg0->position[0] = -720.0f;
                *(f32 *)((u8 *)arg0 + 0x24) = 0.0f;
                func_80801944_chstoneballcontrol(arg0, 6);
            }
            break;
        case 3:
            if (-183.0f < arg0->position[0] && arg0->position[0] < 183.0f) {
                if (arg0->unk70_10 != 4 && arg0->position[2] < -720.0f) {
                    func_80802FBC_chstoneballcontrol(arg0, 3);
                }
                if (arg0->position[2] < -801.0f) {
                    *(f32 *)((u8 *)arg0 + 0x24) = 0.0f;
                    arg0->position[2] = -846.0f;
                }
            } else {
                arg0->position[2] = -720.0f;
                *(f32 *)((u8 *)arg0 + 0x24) = 0.0f;
                func_80801944_chstoneballcontrol(arg0, 6);
            }
            break;
        }
    } else {
        if (-1145.0f < arg0->position[0] || arg0->position[0] < -3255.0f || -745.0f < arg0->position[2] || arg0->position[2] < -1255.0f) {
            *(f32 *)((u8 *)arg0 + 0x24) = 0.0f;
            func_80801944_chstoneballcontrol(arg0, 6);
        }
    }
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/stoneballcontrol/func_80802C30_chstoneballcontrol.s")
#else
// NONMATCHING: list element held in v0 instead of a0 (register only)
void func_80802C30_chstoneballcontrol(Actor *arg0)
{
    s32 *list;
    ChStoneBallNode *p;
    ChStoneBallNode *end;
    Unk80132ED0 *prop;

    list = func_800BE3F8((f32 *)((u8 *)arg0 + 4));
    while (*list != 0) {
        p = func_800E9E88((s16 *)*list);
        end = func_800E9EB4((s16 *)*list);
        for (; p < end; p++) {
            if (!p->unk8_0) {
                continue;
            }
            prop = p->unk0;
            if (prop == arg0->unk0) {
                continue;
            }
            if (prop->unk24_22 == 0x267 || prop->unk24_22 == 0x253 || prop->unk24_22 == 0x254) {
                func_80802D9C_chstoneballcontrol(arg0, func_80106790(prop));
            }
            if (prop->unk24_22 == 0) {
                func_80802E30_chstoneballcontrol(arg0, (u32)*(u16 *)((u8 *)prop + 0x1A) >> 5);
            }
            if (prop->unk24_22 == 0x237) {
                func_80802EA0_chstoneballcontrol(arg0, func_80106790(prop));
            }
        }
        list++;
    }
}
#endif

void func_800C4140(u32, f32 *, u32);

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/stoneballcontrol/func_80802D9C_chstoneballcontrol.s")
#else
// NONMATCHING: stack frame 8 bytes larger (40 vs 32), slot offsets
void func_80802D9C_chstoneballcontrol(Actor *arg0, Actor *arg1)
{
    u8 *mem;
    f32 *pos;

    mem = actor_getAdditionalMem(arg0, 0);
    pos = (f32 *)((u8 *)arg0 + 4);
    if (_sukickball_entrypoint_13(pos, arg1->position, 60.0f) != 0) {
        if (*(f32 *)(mem + 0x1C) <= 0.0f) {
            func_800C4140(0x7FFF4482, pos, 0x138801F4);
            *(f32 *)(mem + 0x1C) = 0.75f;
        }
    }
}
#endif

void func_80802E30_chstoneballcontrol(Actor *arg0, s32 arg1)
{
    Actor *a = func_80106790(arg0->unk3C);
    f32 vec[3];

    if (((u32)*(u16 *)((u8 *)arg0 + 0x72) >> 10) == 2) {
        return;
    }
    if (_sukickball_entrypoint_12(a, arg1)) {
        character_getCoords(arg1, vec);
        _sukickball_entrypoint_13(vec, arg0->position, 60.0f);
    }
}

void func_80802EA0_chstoneballcontrol(Actor *arg0, Actor *arg1)
{
    Actor *a = func_80106790(arg0->unk3C);

    if (((u32)*(u16 *)((u8 *)arg0 + 0x72) >> 10) == 2) {
        return;
    }
    if (_sukickball_entrypoint_12(a, func_80801320_chstoneballcontrol(arg1))) {
        _sukickball_entrypoint_13(arg1->position, arg0->position, 60.0f);
    }
}


void func_80802F14_chstoneballcontrol(Actor *arg0)
{
    u8 *mem;
    Actor *a;

    mem = actor_getAdditionalMem(arg0, 0);
    a = func_80106790(arg0->unk3C);
    if (mem[0x20] == 0x7F) {
        return;
    }
    if (_sukickball_entrypoint_6(a, mem[0x20])) {
        func_800F4F98(mem[0x20], arg0->unk0);
        _sukickball_entrypoint_11(a, mem[0x20]);
    } else {
        _sukickball_entrypoint_11(a, mem[0x20]);
    }
    mem[0x20] = 0x7F;
    *(f32 *)mem = 10000000.0f;
}

void _sukickball_entrypoint_9(Actor *, s32, s32);

void func_80802FBC_chstoneballcontrol(Actor *arg0, s32 arg1)
{
    Actor *a;
    s32 sel;

    a = func_80106790(arg0->unk3C);
    func_80802F14_chstoneballcontrol(arg0);
    sel = (arg0->unk0->unk24_22);
    switch (sel) {
    case 0x267:
        _sukickball_entrypoint_9(a, D_808052A0_chstoneballcontrol[arg1], 1);
        break;
    case 0x253:
        _sukickball_entrypoint_9(a, D_808052A0_chstoneballcontrol[arg1], 3);
        break;
    case 0x254:
        _sukickball_entrypoint_9(a, D_808052A0_chstoneballcontrol[arg1], 2);
        break;
    }
    *(u8 *)((u8 *)arg0 + 0x72) = (*(u8 *)((u8 *)arg0 + 0x72) & 0xFF03) | 0x10;
    _subaddiefade_entrypoint_3(arg0);
}

void chstoneballcontrol_entrypoint_1(Actor *arg0, s32 arg1, u32 arg2, s32 arg3)
{
    Actor *a;
    u8 *mem;

    a = func_80106790((Unk80132ED0 *)arg0);
    mem = actor_getAdditionalMem(a, 0);
    switch (arg1) {
    case 3:
        func_80801944_chstoneballcontrol(a, 1);
        break;
    case 1:
        *(f32 *)(mem + 4) = time_getDelta() * arg2;
        func_80803538_chstoneballcontrol(a);
        break;
    }
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/stoneballcontrol/func_80803148_chstoneballcontrol.s")
#else
// NONMATCHING: saved-reg assignment (const 2 in s7 vs a2), stack slot offsets, rodata vs R_ label, 1.5f/andi scheduling
typedef struct {
    f32 v[4];
} ChStoneBallF4;
extern ChStoneBallF4 D_808052B0_chstoneballcontrol;
extern ChStoneBallV3 D_808052C0_chstoneballcontrol;
s32 character_isStable(s32);
s32 character_getTransform(s32);
void func_800F4950(s32, Unk80132ED0 *, void *);
void _sukickball_entrypoint_10(Actor *, s32, s32);
f32 ml_vec3f_distance_sq(f32[3], f32[3]);
void _chstoneballcontrol_entrypoint_1(void);

void func_80803148_chstoneballcontrol(Actor *arg0)
{
    u8 *mem;
    u8 *m2;
    Actor *s4;
    f32 *s2;
    f32 f22;
    f32 f0;
    s32 i;
    s32 best;
    ChStoneBallF4 dist;
    ChStoneBallV3 vec;

    mem = actor_getAdditionalMem(arg0, 0);
    dist = D_808052B0_chstoneballcontrol;
    s4 = func_80106790((Unk80132ED0 *)arg0->unk3C);
    m2 = actor_getAdditionalMem(s4, 0);
    if (s4->unk70_10 != 4 && s4->unk70_10 != 7) {
        return;
    }
    if (*(f32 *)mem != 0.0f && arg0->unk70_10 != 1) {
        return;
    }
    best = 0x7F;
    f22 = 10000000.0f;
    for (i = 0; i < m2[0x3A]; i++) {
        if (!(arg0->unk70_10 == 2 && i == mem[0x20])) {
            if (_sukickball_entrypoint_12(s4, i) == 0) {
                vec = D_808052C0_chstoneballcontrol;
                if (_sukickball_entrypoint_6(s4, i) != 0) {
                    if (character_isStable(i) != 0) {
                        if (character_getTransform(i) == 8) {
                            s2 = arg0->position;
                            character_getCoords(i, vec.v);
                            if (position_isWithinRangeOf(s2, 65.0f, vec.v) != 0) {
                                dist.v[i] = ml_vec3f_distance_sq(s2, vec.v);
                            }
                        }
                    }
                } else {
                    s2 = arg0->position;
                    ml_vec3f_copy(vec.v, func_80106790((Unk80132ED0 *)_sukickball_entrypoint_8(s4, i))->position);
                    if (position_isWithinRangeOf(s2, 65.0f, vec.v) != 0) {
                        dist.v[i] = ml_vec3f_distance_sq(s2, vec.v);
                    }
                }
            }
        }
    }
    for (i = 0; i < m2[0x3A]; i++) {
        if (!(arg0->unk70_10 == 2 && i == mem[0x20])) {
            f0 = dist.v[i];
            if (f0 < f22) {
                f22 = f0;
                best = i;
            }
        }
    }
    if (best == 0x7F) {
        return;
    }
    if (mem[0x20] != 0x7F) {
        if (_sukickball_entrypoint_7(s4, mem[0x20]) != 0) {
            _sukickball_entrypoint_11(s4, mem[0x20]);
        } else {
            func_800F4F98(mem[0x20], (s32)arg0->unk0);
            _sukickball_entrypoint_11(s4, mem[0x20]);
        }
    }
    mem[0x20] = best;
    *(f32 *)mem = 1.5f;
    if (_sukickball_entrypoint_6(s4, best & 0xFF) != 0) {
        func_800F4950(mem[0x20], arg0->unk0, _chstoneballcontrol_entrypoint_1);
    } else {
        *(u8 *)((u8 *)func_80106790((Unk80132ED0 *)_sukickball_entrypoint_8(s4, mem[0x20])) + 0x65) &= 0xFFEF;
    }
    switch (arg0->unk0->unk24_22) {
    case 0x267:
        _sukickball_entrypoint_10(s4, mem[0x20], 1);
        break;
    case 0x253:
        _sukickball_entrypoint_10(s4, mem[0x20], 3);
        break;
    case 0x254:
        _sukickball_entrypoint_10(s4, mem[0x20], 2);
        break;
    }
    func_80801944_chstoneballcontrol(arg0, 2);
    *(f32 *)((u8 *)arg0 + 0x24) = 0.0f;
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/stoneballcontrol/func_80803538_chstoneballcontrol.s")
#else
// NONMATCHING: frame size 0x40 vs 0x38 and spill slot of b (sp+0x34 vs 0x30)
void func_80803538_chstoneballcontrol(Actor *arg0)
{
    Actor *a;
    Actor *b;
    u8 *mem;

    a = func_80106790(arg0->unk3C);
    mem = actor_getAdditionalMem(arg0, 0);
    if (_sukickball_entrypoint_6(a, mem[0x20]) != 0) {
        *(f32 *)((u8 *)arg0 + 0x48) = func_800F5F24(mem[0x20]);
        *(f32 *)((u8 *)arg0 + 0x24) = ml_map_f(*(f32 *)(mem + 4), 0.0f, 1.0f, 450.0f, 900.0f);
        func_800F4F98(mem[0x20], arg0->unk0);
        _sukickball_entrypoint_11(a, mem[0x20]);
    } else {
        b = func_80106790((Unk80132ED0 *)_sukickball_entrypoint_8(a, mem[0x20]));
        *(f32 *)((u8 *)arg0 + 0x48) = *(f32 *)((u8 *)b + 0x48);
        *(f32 *)((u8 *)arg0 + 0x24) = ml_map_f(*(f32 *)((u8 *)b + 0x58), 8.0f, 16.0f, 450.0f, 900.0f);
        *(f32 *)((u8 *)b + 0x58) = 0.0f;
        _sukickball_entrypoint_11(a, mem[0x20]);
    }
    *(u8 *)((u8 *)arg0 + 0x72) = (*(u8 *)((u8 *)arg0 + 0x72) & 0xFF03) | 0xC;
    mem[0x20] = 0x7F;
    *(f32 *)mem = 0.0f;
    func_800C4140(0x7FFF453C, (f32 *)((u8 *)arg0 + 4), 0x3E800640);
}
#endif

void func_8080367C_chstoneballcontrol(s32 arg0)
{
    func_80801944_chstoneballcontrol(arg0,0);
}

extern ActorData D_808052CC_chstoneballcontrol;
ActorData* chstoneballcontrol_entrypoint_2()
{
    return &D_808052CC_chstoneballcontrol;
}
extern ActorData D_80805314_chstoneballcontrol;
ActorData* chstoneballcontrol_entrypoint_3()
{
    return &D_80805314_chstoneballcontrol;
}
extern ActorData D_8080535C_chstoneballcontrol;
ActorData* chstoneballcontrol_entrypoint_4()
{
    return &D_8080535C_chstoneballcontrol;
}
#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/stoneballcontrol/func_808036C0_chstoneballcontrol.s")
#else
// NONMATCHING: bnel vs plain bne (delay slot filled with move v0,zero), and the trailing move v0,zero
s32 func_808036C0_chstoneballcontrol(Actor *arg0, s32 arg1, s32 arg2)
{
    void *mem = actor_getAdditionalMem(arg0, 0);

    if (arg1 == 1) {
        func_800BD268(*(void **)mem, (*(u32 *)((u8 *)arg0 + 0x64) << 3) >> 30);
        return 1;
    }
    return 0;
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/stoneballcontrol/func_80803724_chstoneballcontrol.s")
#else
// NONMATCHING: frame 112 vs 104 (local n/pm slots), scheduling and registers, 0.0f rematerialised, beqz vs beqzl, jtbl/R_ rodata labels
extern s32 D_80805418_chstoneballcontrol[];
extern ChStoneBallV3 D_8080540C_chstoneballcontrol;
f32 _subaddiejoy_entrypoint_3(Actor *);
void _sukickball_entrypoint_2(Actor *, f32, f32);
void _sukickball_entrypoint_14(Actor *);
s32 _sukickball_entrypoint_5(Actor *, f32 *);
void ml_vec3f_getVecFromYaw(f32 *, f32, f32);
void func_800BD2D0(s32);
s32 func_800BCFC4(s32, s32);
s32 func_800BCD78(s32, s32, s32);
s32 func_800BD030(s32, s32);
void *func_80104248(Actor *);
void anctrl_setPlaybackType(void *, s32);
s32 func_80101E14(Actor *, f32);
void func_80804B60_chstoneballcontrol(Actor *);
Actor *func_80804810_chstoneballcontrol(Actor *);
void func_808040B8_chstoneballcontrol(Actor *);
void func_80804218_chstoneballcontrol(Actor *);
s32 func_80102CF4(Actor *, f32);
void func_80102B2C(Actor *, f32);

#define SBF(o) (*(f32 *)((u8 *)arg0 + (o)))

void func_80803724_chstoneballcontrol(Actor *arg0)
{
    u8 *mem;
    Actor *other;
    f32 dt;
    ChStoneBallV3 v;
    f32 *pm;
    s32 n;

    mem = actor_getAdditionalMem(arg0, 0);
    dt = time_getDelta();
    other = func_80106790(arg0->unk3C);
    func_800BD2D0(*(s32 *)mem);
    *(f32 *)(mem + 4) = *(f32 *)(mem + 4) - dt;
    switch (arg0->unk70_10) {
    case 10:
        SBF(0x2C) = 0.0f;
        SBF(0x24) = _subaddiejoy_entrypoint_3(arg0);
        if (_sukickball_entrypoint_12(other, arg0->unk6C_0)) {
            SBF(0x24) = ml_map_f(SBF(0x24), 0.0f, 1.0f, 0.0f, func_80800070_chstoneballcontrol(arg0));
        } else {
            SBF(0x24) = ml_map_f(SBF(0x24), 0.0f, 1.0f, 0, func_80800040_chstoneballcontrol(arg0));
        }
        if (_sukickball_entrypoint_12(other, arg0->unk6C_0)) {
            if (func_800BCFC4(*(s32 *)mem, 1)) {
                n = func_800BCD78(*(s32 *)mem, 1, 1);
                SBF(0x58) = ml_map_f(time_getDelta() * (f32)n, 0.0f, 1.0f, 450.0f, 900.0f);
                *(u8 *)((u8 *)arg0 + 0x65) |= 0x10;
            }
        }
        func_80804B60_chstoneballcontrol(arg0);
        _sukickball_entrypoint_2(arg0, func_8080009C_chstoneballcontrol(arg0), func_80800040_chstoneballcontrol(arg0));
        if (func_800BD030(*(s32 *)mem, 9)) {
            func_80800B4C_chstoneballcontrol(arg0, 8);
        }
        break;
    case 8:
        if (SBF(0x50) == 0.0f) {
            if (func_80101E14(arg0, 0.3077f)) {
                anctrl_setPlaybackType(func_80104248(arg0), 3);
                SBF(0x50) = 1.0f;
                SBF(0x24) = 1050.0f;
                func_800B4470(arg0->position, 0, D_80805418_chstoneballcontrol, 1, 0.75f, 0.0f, 0x7D, 0xFA, 0);
            }
        } else if (SBF(0x50) != 0.0f) {
            SBF(0x50) = SBF(0x50) + dt;
            if (2.5f < SBF(0x50) || SBF(0x24) < 150.0f) {
                func_80800B4C_chstoneballcontrol(arg0, 2);
                SBF(0x24) = func_8080009C_chstoneballcontrol(arg0);
            } else {
                SBF(0x24) = SBF(0x24) * 0.9f;
            }
        }
        SBF(0x2C) = 0.0f;
        ml_vec3f_getVecFromYaw((f32 *)((u8 *)arg0 + 0x28), SBF(0x48), SBF(0x24) * dt);
        ml_vec3f_add(arg0->position, (f32 *)((u8 *)arg0 + 0x28));
        if ((s32)(*(u32 *)((u8 *)arg0 + 0x64) << 2) < 0) {
            _subaddiejoy_entrypoint_3(arg0);
            if (!func_80102CF4(arg0, 8.0f)) {
                func_80102B2C(arg0, 8.0f);
            }
        }
        func_80804304_chstoneballcontrol(arg0);
        break;
    case 12:
        if (SBF(0x24) < 150.0f) {
            func_80800B4C_chstoneballcontrol(arg0, 2);
            SBF(0x24) = func_8080009C_chstoneballcontrol(arg0);
        } else {
            SBF(0x24) = SBF(0x24) * 0.9f;
        }
        SBF(0x2C) = 0.0f;
        ml_vec3f_getVecFromYaw((f32 *)((u8 *)arg0 + 0x28), SBF(0x54), SBF(0x24) * dt);
        ml_vec3f_add(arg0->position, (f32 *)((u8 *)arg0 + 0x28));
        break;
    case 2:
        if ((s32)(*(u32 *)((u8 *)arg0 + 0x64) << 2) < 0) {
            *(u8 *)((u8 *)arg0 + 0x72) = (*(u8 *)((u8 *)arg0 + 0x72) & 0xFF03) | 0x28;
            SBF(0x58) = 0.0f;
        }
        if (!func_80804810_chstoneballcontrol(arg0)) {
            func_80800B4C_chstoneballcontrol(arg0, 1);
        }
        if (_sukickball_entrypoint_12(other, arg0->unk6C_0)) {
            if (rand_f() < 0.95f) {
                func_80800B4C_chstoneballcontrol(arg0, 5);
            } else {
                SBF(0x34) = rand_fBounded(0.0f, 2.5f);
                func_80800B4C_chstoneballcontrol(arg0, 4);
            }
        }
        func_80804B60_chstoneballcontrol(arg0);
        _sukickball_entrypoint_2(arg0, func_8080009C_chstoneballcontrol(arg0), func_80800040_chstoneballcontrol(arg0));
        break;
    case 1:
        _sukickball_entrypoint_16(arg0->unk6C_0, (f32 *)((u8 *)arg0 + 0x18));
        func_80804B60_chstoneballcontrol(arg0);
        _sukickball_entrypoint_2(arg0, func_8080009C_chstoneballcontrol(arg0), func_80800040_chstoneballcontrol(arg0));
        if (func_80804810_chstoneballcontrol(arg0)) {
            func_80800B4C_chstoneballcontrol(arg0, 2);
        }
        if (position_isWithinRangeOf(arg0->position, 50.0f, (f32 *)((u8 *)arg0 + 0x18))) {
            func_80800B4C_chstoneballcontrol(arg0, 3);
        }
        break;
    case 3:
        if (func_80804810_chstoneballcontrol(arg0)) {
            func_80800B4C_chstoneballcontrol(arg0, 2);
        }
        _sukickball_entrypoint_14(arg0);
        _sukickball_entrypoint_2(arg0, func_8080009C_chstoneballcontrol(arg0), func_80800040_chstoneballcontrol(arg0));
        break;
    case 4:
        v = D_8080540C_chstoneballcontrol;
        if (0.0f < SBF(0x34)) {
            SBF(0x34) = SBF(0x34) - dt;
        } else {
            func_80800B4C_chstoneballcontrol(arg0, 5);
        }
        if (!_sukickball_entrypoint_12(other, arg0->unk6C_0)) {
            func_80800B4C_chstoneballcontrol(arg0, 1);
        }
        _sukickball_entrypoint_16(arg0->unk6C_0, (f32 *)((u8 *)arg0 + 0x18));
        func_800EFCD8(v.v, _sukickball_entrypoint_15(arg0->unk6C_0), 250.0f);
        ml_vec3f_add((f32 *)((u8 *)arg0 + 0x18), v.v);
        if (func_800F0064(arg0->position, 100.0f, (f32 *)((u8 *)arg0 + 0x18)) || _sukickball_entrypoint_12(other, arg0->unk6C_0) == 3) {
            func_80800B4C_chstoneballcontrol(arg0, 5);
        }
        func_80804B60_chstoneballcontrol(arg0);
        _sukickball_entrypoint_2(arg0, func_8080009C_chstoneballcontrol(arg0), func_80800040_chstoneballcontrol(arg0));
        break;
    case 5:
        func_808040B8_chstoneballcontrol(arg0);
        func_80804218_chstoneballcontrol(arg0);
        func_80800B4C_chstoneballcontrol(arg0, 6);
        break;
    case 6:
        if (_sukickball_entrypoint_12(other, arg0->unk6C_0)) {
            func_80804218_chstoneballcontrol(arg0);
        } else {
            func_80800B4C_chstoneballcontrol(arg0, 2);
        }
        break;
    case 7:
        if (0.0f < SBF(0x34)) {
            SBF(0x34) = SBF(0x34) - dt;
        } else {
            func_80800B4C_chstoneballcontrol(arg0, 2);
        }
        func_80804B60_chstoneballcontrol(arg0);
        _sukickball_entrypoint_2(arg0, func_8080009C_chstoneballcontrol(arg0), func_80800040_chstoneballcontrol(arg0));
        break;
    case 9:
        *(u8 *)((u8 *)arg0 + 0x65) &= ~0x10;
        SBF(0x58) = 0.0f;
        SBF(0x48) = SBF(0x48) + SBF(0x34);
        if (1.0f < SBF(0x34)) {
            SBF(0x34) = SBF(0x34) * 0.95f;
        } else if (SBF(0x34) < -1.0f) {
            SBF(0x34) = SBF(0x34) * 0.95f;
        } else {
            func_80800B4C_chstoneballcontrol(arg0, 2);
            SBF(0x34) = 0.0f;
        }
        break;
    }
    pm = (f32 *)(mem + 8);
    if (_sukickball_entrypoint_5(arg0, pm)) {
        if (arg0->unk70_10 == 8) {
            func_80800B4C_chstoneballcontrol(arg0, 2);
        } else if ((s32)(*(u32 *)((u8 *)arg0 + 0x64) << 2) >= 0) {
            func_80800BCC_chstoneballcontrol(arg0, 0);
        }
    } else {
        ml_vec3f_copy(pm, arg0->position);
    }
}
#undef SBF
#endif

s32 func_80803FF4_chstoneballcontrol(s32 arg0, s32 arg1)
{
    s32 ret;

    ret = arg0;
    switch (arg1) {
    case 0:
        if (rand_percentChance(0.1499938965f)) {
            return 0;
        }
        break;
    case 1:
        if (rand_percentChance(0.2249908447f)) {
            return 0;
        }
        break;
    case 2:
        if (rand_percentChance(0.299987793f)) {
            return 0;
        }
        break;
    }
    while (ret == arg0) {
        ret = rand_iBounded(1, 4);
    }
    return ret;
}

void func_808040B8_chstoneballcontrol(Actor *arg0)
{
    Actor *a;
    u8 *mem;
    s32 r;

    a = func_80106790(arg0->unk3C);
    mem = actor_getAdditionalMem(a, 0);
    r = _sukickball_entrypoint_12(a, arg0->unk6C_0);
    switch (r) {
    case 0:
        break;
    case 1:
        _sukickball_entrypoint_4(arg0->unk6C_0, (f32 *)((u8 *)arg0 + 0x18));
        break;
    case 3:
        func_8080419C_chstoneballcontrol(arg0, func_80803FF4_chstoneballcontrol(arg0->unk6C_0, mem[0x39]));
        break;
    case 2:
        _sukickball_entrypoint_4(func_80803FF4_chstoneballcontrol(arg0->unk6C_0, mem[0x39]), (f32 *)((u8 *)arg0 + 0x18));
        break;
    }
}

void func_8080419C_chstoneballcontrol(Actor *arg0, s32 arg1)
{
    Actor *a = func_80106790(arg0->unk3C);
    Actor *b;

    if (_sukickball_entrypoint_6(a, arg1)) {
        character_getCoords(arg1, (f32 *)((u8 *)arg0 + 0x18));
    } else {
        b = func_80106790(_sukickball_entrypoint_8(a, arg1));
        ml_vec3f_copy((f32 *)((u8 *)arg0 + 0x18), b->position);
    }
}

f32 func_80102D78(Actor *, f32 *);
s32 func_80102CF4(Actor *, f32);
void func_80102B2C(Actor *, f32);

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/stoneballcontrol/func_80804218_chstoneballcontrol.s")
#else
// NONMATCHING: register numbers only (t9/t0 in the original, t8/t9 in ours)
void func_80804218_chstoneballcontrol(Actor *arg0)
{
    Actor *a;
    s32 r;

    a = func_80106790(arg0->unk3C);
    r = _sukickball_entrypoint_12(a, arg0->unk6C_0);
    if (r == 1) {
        _sukickball_entrypoint_4(arg0->unk6C_0, (f32 *)((u8 *)arg0 + 0x18));
    }
    arg0->unk54 = func_80102D78(arg0, (f32 *)((u8 *)arg0 + 0x18));
    if (!func_80102CF4(arg0, 16.0f)) {
        func_80102B2C(arg0, 16.0f);
    } else if (!func_80102CF4(arg0, 4.0f)) {
        func_80102B2C(arg0, 4.0f);
    } else {
        arg0->unk58 = rand_fBounded(10.0f, 16.0f);
        *(u8 *)((u8 *)arg0 + 0x65) |= 0x10;
        func_80800B4C_chstoneballcontrol(arg0, 2);
    }
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/stoneballcontrol/func_80804304_chstoneballcontrol.s")
#else
// NONMATCHING: stack slot offsets (+4/-12) and temp register numbers only
void func_80804304_chstoneballcontrol(Actor *arg0)
{
    Actor *b;
    Actor *a;
    u8 *mem;
    s32 i;
    f32 *pos;
    f32 mag;
    f32 step;
    f32 m2;
    f32 vecC0[3];
    f32 vecAC[3];
    ChStoneBallV3 vecA0;
    f32 vec94[3];
    f32 vec84[3];

    b = NULL;
    mem = actor_getAdditionalMem(func_80106790(arg0->unk3C), 0);
    for (i = 0; i < mem[0x3A]; i++) {
        pos = (f32 *)((u8 *)arg0 + 4);
        if (i != (*(u32 *)((u8 *)arg0 + 0x6C) & 0x1FF)) {
        a = func_80106790(arg0->unk3C);
        if (_sukickball_entrypoint_7(a, i) != 0) {
            b = func_80106790((Unk80132ED0 *)_sukickball_entrypoint_8(a, i));
            vecC0[0] = *(f32 *)((u8 *)b + 4);
            vecC0[1] = *(f32 *)((u8 *)b + 8);
            vecC0[2] = *(f32 *)((u8 *)b + 0xC);
        } else {
            character_getCoords(i, vecC0);
        }
        if (position_isWithinRangeOf(pos, 90.0f, vecC0) != 0) {
        mag = ml_vec3f_magnitude((f32 *)((u8 *)arg0 + 0x28));
        if (_sukickball_entrypoint_6(a, i) != 0) {
            func_800F5D70(i, vecAC);
            m2 = ml_vec3f_magnitude(vecAC);
            step = time_getDelta() * m2;
        } else {
            m2 = ml_vec3f_magnitude((f32 *)((u8 *)b + 0x28));
            step = time_getDelta() * m2;
        }
        if (step < mag) {
            if (_sukickball_entrypoint_6(a, i) != 0) {
                _sukickball_entrypoint_13(pos, vecC0, 60.0f);
                func_800F8294(i, vecC0);
                if (((u32)*(u16 *)((u8 *)arg0 + 0x72) >> 10) == 8) {
                    vecA0 = D_8080541C_chstoneballcontrol;
                    character_getCoords(i, vec94);
                    ml_translateAngleDist(vecA0.v, func_80102D78(arg0, vec94), 150.0f);
                    func_800F7700(i, 3, pos);
                }
            } else {
                a = (Actor *)((u8 *)b + 4);
                _sukickball_entrypoint_13(pos, (f32 *)a, 60.0f);
                if (((u32)*(u16 *)((u8 *)arg0 + 0x72) >> 10) == 8) {
                    *(u8 *)((u8 *)b + 0x65) |= 0x10;
                    *(f32 *)((u8 *)b + 0x58) = 1.5f;
                    func_80800B4C_chstoneballcontrol(b, 0xC);
                    *(f32 *)((u8 *)b + 0x24) = *(f32 *)((u8 *)arg0 + 0x24) * 0.75f;
                    *(f32 *)((u8 *)b + 0x54) = func_80102D78(arg0, (f32 *)a);
                    *(f32 *)((u8 *)arg0 + 0x24) = *(f32 *)((u8 *)arg0 + 0x24) * 0.5f;
                }
            }
        } else {
            _sukickball_entrypoint_13(vecC0, pos, 60.0f);
            if (rand_f() < 0.5f) {
                if (_sukickball_entrypoint_12(a, *(u32 *)((u8 *)arg0 + 0x6C) & 0x1FF) == 0) {
                    func_80800BCC_chstoneballcontrol(arg0, (f32 *)vecC0);
                }
            }
            if (_sukickball_entrypoint_6(a, i) != 0) {
                if (func_800F52B8(i, arg0->unk0) == 2) {
                    character_getCoords(i, vec84);
                    *(f32 *)((u8 *)arg0 + 0x54) = func_800F1DF4(vec84, pos);
                    func_80800B4C_chstoneballcontrol(arg0, 0xC);
                    *(f32 *)((u8 *)arg0 + 0x24) = (step * 0.75f) / time_getDelta();
                }
            }
            *(u8 *)((u8 *)arg0 + 0x65) |= 0x10;
            *(f32 *)((u8 *)arg0 + 0x58) = 1.5f;
        }
        }
        }
    }
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/stoneballcontrol/func_808046C4_chstoneballcontrol.s")
#else
// NONMATCHING: temporary register numbers only

void func_808046C4_chstoneballcontrol(Actor *arg0)
{
    u8 *mem;

    mem = actor_getAdditionalMem(arg0, 0);
    *(u8 *)((u8 *)arg0 + 0x64) |= 0x80;
    *(f32 *)((u8 *)arg0 + 0x38) = 0.5f;
    actor_enableCollision(arg0);
    switch (map_getCurrent()) {
        case 0xC6:
            mem[0x14] = 0;
            break;
        case 0xC8:
            mem[0x14] = 1;
            break;
        case 0xC9:
            mem[0x14] = 2;
            break;
        case 0xBB:
            mem[0x14] = 3;
            break;
        case 0x17F:
            mem[0x14] = 4;
            if ((*(u32 *)((u8 *)arg0 + 0x6C) & 0x1FF) < _gcstatusDll_entrypoint_11()) {
                *(u8 *)((u8 *)arg0 + 0x64) |= 0x20;
                *(u8 *)((u8 *)arg0 + 0x64) = (*(u8 *)((u8 *)arg0 + 0x64) & 0xE7) | (((*(u32 *)((u8 *)arg0 + 0x6C) & 0x1FF) << 3) & 0x18);
            }
            break;
    }
    *(void **)mem = func_800BD0DC(2);
    func_800BD268(*(void **)mem, *(u32 *)((u8 *)arg0 + 0x6C) & 0x1FF);
    func_800BD28C(*(void **)mem, 2);
}
#endif

void func_808047E8_chstoneballcontrol(Actor *arg0)
{
    func_800BD09C(*(void **)actor_getAdditionalMem(arg0, 0));
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/stoneballcontrol/func_80804810_chstoneballcontrol.s")
#else
// NONMATCHING: f32 locals x/y spilled to stack vs kept in f2/f12, frame 88 vs 72, scheduling; rodata vs R_ labels
#define CH_STATE(a) ((u32)*(u16 *)((u8 *)(a) + 0x72) >> 10)
Actor *func_80804810_chstoneballcontrol(Actor *arg0)
{
    f32 *pos;
    s32 sp40;
    Actor *s;
    Actor *v1;
    f32 *spos;
    f32 *sang;
    f32 x;
    f32 y;

    pos = (f32 *)((u8 *)arg0 + 4);
    s = _subaddiefind_entrypoint_0(pos, 0x155, -1, &sp40);
    if (s == NULL) {
        s = _subaddiefind_entrypoint_0(pos, 0x29E, -1, &sp40);
        if (s == NULL) {
            s = _subaddiefind_entrypoint_0(pos, 0x1B8, -1, &sp40);
            if (s == NULL) {
                return NULL;
            }
        }
    } else {
        if (CH_STATE(s) != 2 || func_800F0064(pos, 100.0f, (f32 *)((u8 *)s + 4)) != 0) {
            if (CH_STATE(s) != 6 && CH_STATE(s) != 4 && CH_STATE(s) != 3) {
                goto check;
            }
        }
        switch (CH_STATE(s)) {
            case 2:
                v1 = _subaddiefind_entrypoint_0(pos, 0x155, 2, &sp40);
                break;
            case 3:
                v1 = _subaddiefind_entrypoint_0(pos, 0x155, 3, &sp40);
                break;
            case 6:
                v1 = _subaddiefind_entrypoint_0(pos, 0x155, 6, &sp40);
                break;
            case 4:
                v1 = _subaddiefind_entrypoint_0(pos, 0x155, 4, &sp40);
                break;
        }
        if (v1 != NULL) {
            if (CH_STATE(v1) == 1 || CH_STATE(v1) == 3) {
                s = v1;
            }
        }
    }
check:
    spos = (f32 *)((u8 *)s + 4);
    if (CH_STATE(s) == 2) {
    sang = (f32 *)((u8 *)s + 0x18);
    x = 0.0f;
    y = ml_normalizeAngle_f(*(f32 *)((u8 *)s + 0x54) - func_80102D78(arg0, sang));
    if (y < 90.0f) {
        y = *(f32 *)((u8 *)s + 0x54) + 65.0f;
        x = *(f32 *)((u8 *)s + 0x50) * 0.006666667f;
    } else if (y > 270.0f) {
        y = *(f32 *)((u8 *)s + 0x54) - 65.0f;
        x = *(f32 *)((u8 *)s + 0x50) * 0.006666667f;
    } else {
        if (*(f32 *)((u8 *)s + 0x50) > 10.0f) {
            x = *(f32 *)((u8 *)s + 0x50) * 0.002857142827f;
        }
    }
    if (x < 25.0f) {
        x = 25.0f;
    }
    if (x < 30.0f) {
        *(f32 *)((u8 *)arg0 + 0x54) = func_80102D78(arg0, sang);
        if (func_80102CF4(arg0, 45.0f) == 0 && func_80102CF4(arg0, 90.0f) != 0) {
            if (rand_f() < 0.8f) {
                func_80800B4C_chstoneballcontrol(arg0, 8);
            }
        }
    }
    func_800EFCD8((f32 *)((u8 *)arg0 + 0x18), y, x);
    ml_vec3f_add((f32 *)((u8 *)arg0 + 0x18), spos);
    return s;
    }
    ml_vec3f_copy((f32 *)((u8 *)arg0 + 0x18), spos);
    return s;
}
#endif

void func_80804B60_chstoneballcontrol(Actor *arg0)
{
    ChStoneBallV3 vec;
    Actor *a;

    vec = D_80805428_chstoneballcontrol;
    a = func_80106790(arg0->unk3C);
    if (((u32)*(u16 *)((u8 *)arg0 + 0x72) >> 10) != 10) {
        *(f32 *)((u8 *)arg0 + 0x54) = func_80102D78(arg0, (f32 *)((u8 *)arg0 + 0x18));
        if (!func_80102CF4(arg0, 240.0f)) {
            func_80804DA0_chstoneballcontrol(arg0);
        } else {
            func_80804D40_chstoneballcontrol(arg0);
        }
        if (!func_80102CF4(arg0, 16.0f)) {
            func_80102B2C(arg0, 16.0f);
        } else if (!func_80102CF4(arg0, 4.0f)) {
            func_80102B2C(arg0, 4.0f);
        }
    } else {
        if (!func_80102CF4(arg0, 32.0f)) {
            func_80102B2C(arg0, 32.0f);
        } else if (!func_80102CF4(arg0, 16.0f)) {
            func_80102B2C(arg0, 16.0f);
        } else if (!func_80102CF4(arg0, 4.0f)) {
            func_80102B2C(arg0, 4.0f);
        }
    }
    if (_sukickball_entrypoint_12(a, *(u32 *)((u8 *)arg0 + 0x6C) & 0x1FF) != 0) {
        if (func_80800070_chstoneballcontrol(arg0) < *(f32 *)((u8 *)arg0 + 0x24)) {
            *(f32 *)((u8 *)arg0 + 0x24) = func_80800070_chstoneballcontrol(arg0);
        }
    }
    func_800EFCD8((f32 *)((u8 *)arg0 + 0x28), *(f32 *)((u8 *)arg0 + 0x48), *(f32 *)((u8 *)arg0 + 0x24) * time_getDelta());
    ml_vec3f_sum((f32 *)((u8 *)arg0 + 4), (f32 *)((u8 *)arg0 + 4), (f32 *)((u8 *)arg0 + 0x28));
    func_80804304_chstoneballcontrol(arg0);
    *(f32 *)((u8 *)arg0 + 0x48) = ml_normalizeAngle_f(*(f32 *)((u8 *)arg0 + 0x48));
}

void func_80804D40_chstoneballcontrol(Actor *arg0)
{
    ChStoneBallControlMem24 *s = (ChStoneBallControlMem24 *)arg0;

    if (s->unk24 < func_80800040_chstoneballcontrol(arg0)) {
        s->unk24 += func_808000C8_chstoneballcontrol(arg0);
    } else {
        s->unk24 = func_80800040_chstoneballcontrol(arg0);
    }
}

void func_80804DA0_chstoneballcontrol(Actor *arg0)
{
    ChStoneBallControlMem24 *s = (ChStoneBallControlMem24 *)arg0;

    if (func_8080009C_chstoneballcontrol(arg0) < s->unk24) {
        s->unk24 -= func_808000F4_chstoneballcontrol(arg0);
    }
}

extern ActorData D_80805434_chstoneballcontrol;
ActorData* chstoneballcontrol_entrypoint_5()
{
    return &D_80805434_chstoneballcontrol;
}
