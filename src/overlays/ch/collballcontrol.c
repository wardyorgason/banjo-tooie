#define collectable_isSpawned collectable_isSpawned_header_proto
#define _subaddiefind_entrypoint_0 _subaddiefind_entrypoint_0_header_proto
#include "common.h"
#include "core2/1E93440.h"
#include "core2/1E965B0.h"
#include "core2/1ED8C80.h"
#include "su/baddiedialog.h"
#undef collectable_isSpawned
#undef _subaddiefind_entrypoint_0
Actor *_subaddiefind_entrypoint_0(f32 *, s32, s32, s32 *);

/* prototypes and data for this worker's functions */
void func_8080014C_chcollballcontrol(Actor *arg0);
void func_80800CF8_chcollballcontrol(s32 arg0, s32 arg1);
void func_80800D60_chcollballcontrol(Actor *arg0, s32 arg1, s32 arg2);
void func_80801500_chcollballcontrol(Actor *arg0, s32 arg1);
void func_80801578_chcollballcontrol(Unk80132ED0 *arg0, s32 arg1);
void func_808015D4_chcollballcontrol(Actor *arg0, s32 arg1, s32 arg2);
void func_80802964_chcollballcontrol(Actor *arg0, s32 arg1);
void func_808029D8_chcollballcontrol(Actor *arg0, Actor *arg1);
s32 func_80803420_chcollballcontrol(Actor *arg0, s32 arg1, s32 arg2);
void func_80804A48_chcollballcontrol(Actor *arg0);
void func_808030D0_chcollballcontrol(Actor *arg0);

void func_8080324C_chcollballcontrol(Actor *arg0, s32 arg1);
void func_800F82D4(s32 arg0, s32 arg1);
void _baattach_entrypoint_6(PlayerState *arg0, s32 arg1, s32 arg2, s32 arg3);
void _chintrotext_entrypoint_1(s32 arg0, s32 arg1, s32 arg2, s32 arg3);
void _chintrotext_entrypoint_2(s32 arg0);
s32 _sukickball_entrypoint_12(Actor *arg0, s32 arg1);
s32 _sukickball_entrypoint_13(f32 *arg0, f32 *arg1, f32 arg2);
s32 _sukickball_entrypoint_6(Actor *, s32);
Actor *_sukickball_entrypoint_8(Actor *, s32);

f32 func_80800040_chcollballcontrol(Actor *);
f32 func_80800070_chcollballcontrol(Actor *);
f32 func_8080009C_chcollballcontrol(Actor *arg0);
f32 func_808000C8_chcollballcontrol();
f32 func_808000F4_chcollballcontrol(void);
void func_808010B8_chcollballcontrol(Actor *arg0, s32 arg1);
void func_80801920_chcollballcontrol(Actor *arg0);
void func_808020B0_chcollballcontrol(Actor *arg0);
s32 func_808022F0_chcollballcontrol(Actor *arg0);
void func_80802324_chcollballcontrol(Actor *arg0);
void func_80800BF0_chcollballcontrol(Actor *arg0, f32 *arg1);
void func_80801764_chcollballcontrol(Actor *arg0, s32 arg1);
void func_80802A50_chcollballcontrol(Actor *arg0);
void func_800F4F98(s32 arg0, s32 arg1);
void _sukickball_entrypoint_11(Actor *arg0, s32 arg1);
s32 actor_enableCollision(Actor *arg0);
f32 rand_fBounded(f32, f32);
s32 rand_iBounded(s32, s32);
int rand_percentChance(f32);
s32 _sukickball_entrypoint_3(void);
s32 _gcstatusDll_entrypoint_11(void);
void _sukickball_entrypoint_4(s32 arg0, f32 *arg1);
f32 _sukickball_entrypoint_15(s32 arg0);
Actor *_sukickball_entrypoint_16(s32 arg0, f32 *arg1);
void func_800F832C(s32 arg0, f32 *arg1);
void func_800F8294(s32 arg0, f32 *arg1);
void func_80801108_chcollballcontrol(Actor *arg0, s32 arg1);
s32 func_80803D54_chcollballcontrol(s32 arg0, s32 arg1);
void func_80803E18_chcollballcontrol(Actor *arg0);
void func_80803EF4_chcollballcontrol(Actor *arg0, s32 arg1);
void func_80804420_chcollballcontrol(Actor *arg0);
/* file-local view of the Actor flags word at 0x64: 2-bit field at bits 28..27 */
typedef struct {
    /* 0x00 */ u8 pad64[0x64];
    /* 0x64 */ u32 unk64_31 : 1;
    /* 0x64 */ u32 unk64_30 : 1;
    /* 0x64 */ u32 unk64_29 : 1;
    /* 0x64 */ u32 unk64_28_27 : 2;
} CollBallFlags;
extern f32 D_80804C64_chcollballcontrol[];
extern f32 D_80804C84_chcollballcontrol[];

typedef struct {
    f32 zero;
    f32 pad[8];
    /* 0x24 */ f32 unk24;
    f32 pad28[3];
    /* 0x34 */ f32 unk34;
} CollBallSpin;
s32 func_8080237C_chcollballcontrol(Actor *arg0);
void func_808023FC_chcollballcontrol(Actor *arg0, s32 arg1);
void func_80804AA8_chcollballcontrol(Actor *arg0);

extern f32 D_80804CB4_chcollballcontrol[];
extern f32 D_80804E4C_chcollballcontrol[];
extern f32 D_80804E94_chcollballcontrol[];
extern f32 D_80804EE4_chcollballcontrol[];

void func_80800000_chcollballcontrol(Actor *arg0, s32 arg1, s32 arg2)
{
    s32 new_var;

    new_var = arg2 | 0xE;
    _subaddiedialog_entrypoint_11(arg0->unk0, arg1, new_var, arg0->position, 0x33);
}

f32 func_80800040_chcollballcontrol(Actor *arg0)
{
    return D_80804CB4_chcollballcontrol[*(u8 *)((u8 *)actor_getAdditionalMem(arg0, 0) + 0x14)];
}

f32 func_80800070_chcollballcontrol(Actor *arg0)
{
    return func_80800040_chcollballcontrol(arg0) * 0.75f;
}

f32 func_8080009C_chcollballcontrol(Actor *arg0)
{
    return func_80800040_chcollballcontrol(arg0) * 0.33f;
}

f32 func_808000C8_chcollballcontrol(arg0) Actor *arg0;
{
    return func_80800040_chcollballcontrol(arg0) * 0.05f;
}

f32 func_808000F4_chcollballcontrol()
{
    return func_808000C8_chcollballcontrol();
}

extern s32 D_80804CF0_chcollballcontrol[][6];
s32 func_80800114_chcollballcontrol(s32 arg0, s32 arg1)
{
    return D_80804CF0_chcollballcontrol[arg0][arg1];
}

extern s32 D_80804D68_chcollballcontrol[];
s32 func_80800138_chcollballcontrol(s32 arg0)
{
    return D_80804D68_chcollballcontrol[arg0];
}

void func_8080014C_chcollballcontrol(Actor *arg0)
{
    u8 *p;
    s32 i;

    p = actor_getAdditionalMem(arg0, 0);
    for (i = 0; i < p[0x3A]; i++) {
        if (p[0x39] == 1) {
            *(s32 *)(p + i * 4 + 0x20) = 0x32;
        } else {
            *(s32 *)(p + i * 4 + 0x20) = 0;
        }
    }
}

Actor *func_801084B0(s32, Actor **);
void func_808011E8_chcollballcontrol(Actor *);
void func_808008FC_chcollballcontrol(Actor *);
void _sukickball_entrypoint_17(Actor *);
void _sukickball_entrypoint_19(Actor *, s32, s32);
s32 func_800CEB54(s32, f32);
s32 func_800CEAD0(s32);
void func_800A54F8(s32);
void _capod_entrypoint_14(void);
u32 _gcgoto_entrypoint_1(u32, u32);

void func_808001B8_chcollballcontrol(Actor *arg0, s32 arg1)
{
    Actor *other;

    switch (arg1) {
        case 1:
        case 6:
            other = func_801084B0(0x1A1, &arg0);
            break;
        case 5:
            other = func_801084B0(0x1A1, &arg0);
            other->unk64_19 = 1;
            break;
        case 3:
            other = func_801084B0(0x1A3, &arg0);
            break;
        case 2:
            other = func_801084B0(0x1A2, &arg0);
            break;
        case 4:
            other = func_801084B0(0x1A2, &arg0);
            other->unk64_19 = 1;
            break;
    }
    other->position[0] = rand_fBounded(-470.0f, 470.0f);
    other->position[2] = rand_fBounded(-470.0f, 470.0f);
    other->unk3C = arg0->unk0;
}

s32 _capod_entrypoint_17(f32);
void func_800CE8D8(s32, f32, s32);
Actor *func_80106790(Unk80132ED0 *);
s32 func_80800138_chcollballcontrol(s32);
void func_80801500_chcollballcontrol(Actor *, s32);
void func_8080014C_chcollballcontrol(Actor *);

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/collballcontrol/func_808002B8_chcollballcontrol.s")
#else
// NONMATCHING: instruction scheduling / delay slots, addu operand order, a dead move v0,zero, jump table label (.rodata)
s32 func_808002B8_chcollballcontrol(Actor *arg0, s32 arg1, s32 arg2)
{
    u8 *mem;
    f32 x;

    mem = actor_getAdditionalMem(arg0, 0);
    switch (arg1) {
        case 0xB:
            arg0->unk79_4 = 2;
            return 3;
        case 0xE:
            switch (mem[0x39]) {
                case 0:
                    x = 0.5f;
                    break;
                case 1:
                    x = 0.5f;
                    break;
                case 2:
                    x = 0.5f;
                    break;
            }
            if (_capod_entrypoint_17(x) != 0) {
                _subaddiedialog_entrypoint_11(arg0->unk0, mem[0x39] + 0x12C7, 6, func_80106790(*(Unk80132ED0 **)(mem + mem[0x39] * 4 + 0x14))->position, 0);
                arg0->unk64_20 = 1;
            }
            return 3;
        case 0x2E:
            switch (((s16 *)&arg2)[0]) {
                case 0x12CC:
                case 0x12CD:
                    if (func_800D2054(1, mem[0x39] + 0x91, *(s32 *)(mem + 0x20) + 0x3E80) == 1) {
                        func_80800000_chcollballcontrol(arg0, 0x12D4, 0x200);
                        return 1;
                    }
                case 0x127F:
                case 0x1280:
                case 0x12D4:
                    func_80800000_chcollballcontrol(arg0, 0xCEB, 0x240);
                    return 1;
                case 0xCEB:
                    if (func_800D395C() != 0) {
                        if (((s16 *)&arg2)[1] == 1) {
                            _gcfrontend_entrypoint_11();
                        } else {
                            _gcfrontend_entrypoint_10();
                        }
                        return 1;
                    }
                    if (((s16 *)&arg2)[1] == 1) {
                        _gcgoto_entrypoint_1(map_getCurrent(), 1);
                    } else {
                        _gcgoto_entrypoint_1(0x12D, 5);
                    }
                    return 1;
                case 0x127A:
                    func_800FDC28(0xF);
                    func_8080014C_chcollballcontrol(arg0);
                    func_800CE8D8(0, (f32)func_80800138_chcollballcontrol(mem[0x39]), func_80800138_chcollballcontrol(mem[0x39]));
                    func_800CE88C(0, 1);
                    func_80801500_chcollballcontrol(arg0, 0);
                    arg0->unk70_10 = 4;
                    break;
                case 0x12D1:
                case 0x12D2:
                    _gcfrontend_entrypoint_10();
                    return 1;
                case 0x12C7:
                case 0x12C8:
                case 0x12C9:
                    arg0->unk64_20 = 0;
                    break;
                case 0x12CA:
                case 0x12CB:
                case 0x12CE:
                case 0x12CF:
                case 0x12D0:
                case 0x12D3:
                default:
                    break;
            }
            return 1;
        case 0x30:
            switch (((s16 *)&arg2)[0]) {
                case 0x12D1:
                    return mem[0x3B];
                case 0x12D4:
                    return func_800D211C(mem[0x39] + 0x91) - 0x3E80;
            }
            return 1;
        case 0x3D:
            func_808001B8_chcollballcontrol(arg0, arg2);
            return 1;
        case 0x49:
            switch (mem[0x39]) {
                case 0:
                case 1:
                case 2:
                    if (func_800D395C() == 0 && func_800DA9E4(mem[0x39] + 0x41F, 1) == 0) {
                        _capod_entrypoint_13(arg0->unk0, 0, 1, 0x2020);
                        arg0->unk79_4 = 1;
                    } else {
                        func_800A54F8(0);
                    }
                    return 1;
                case 4:
                    _subaddiemulti_entrypoint_4(0);
                    return 1;
            }
            return 1;
        default:
            return 0;
    }
    return 0;
}
#endif

void func_808006FC_chcollballcontrol(Actor *arg0)
{
    u8 *mem;
    f32 dt;

    mem = actor_getAdditionalMem(arg0, 0);
    dt = time_getDelta();
    *(f32 *)mem = *(f32 *)mem - dt;
    *(f32 *)(mem + 4) = *(f32 *)(mem + 4) - dt;
    switch (arg0->unk70_10) {
        case 1:
            _sukickball_entrypoint_17(arg0);
            if (flag_getValue(0x6AD) == 0 && arg0->unk79_4 != 1 && arg0->unk64_20 == 0) {
                if (arg0->unk79_4 == 2) {
                    _capod_entrypoint_14();
                }
                if (mem[0x39] == 0 || mem[0x39] == 1 || mem[0x39] == 2) {
                    func_800A54F8(0);
                }
                func_80800000_chcollballcontrol(arg0, 0x127A, 0);
                *(u8 *)((u8 *)arg0 + 0x72) = (*(u8 *)((u8 *)arg0 + 0x72) & 0xFF03) | 0xC;
            }
            break;
        case 3:
            _sukickball_entrypoint_17(arg0);
            break;
        case 6:
            _sukickball_entrypoint_19(arg0, 1, mem[0x3A]);
            break;
        case 4:
            _sukickball_entrypoint_19(arg0, 0, mem[0x3A]);
            func_808011E8_chcollballcontrol(arg0);
            if (func_800CEB54(0, 6.0f) != 0) {
                func_800FDC28(0x10);
            } else if (func_800CEAD0(0) != 0) {
                func_808008FC_chcollballcontrol(arg0);
            }
            break;
        case 7:
            func_808011E8_chcollballcontrol(arg0);
            break;
        case 8:
            _sukickball_entrypoint_19(arg0, 1, mem[0x3A]);
            if (0.0f < arg0->unk58) {
                arg0->unk58 = arg0->unk58 - time_getDelta();
            } else {
                _gcgoto_entrypoint_1(0x12D, 5);
            }
            break;
        case 2:
        case 5:
        default:
            break;
    }
}

s32 _sumultiscore_entrypoint_2(void *, s32 *, s32 *, s32, s32);
void func_800AA200();

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/collballcontrol/func_808008FC_chcollballcontrol.s")
#else
// NONMATCHING: stack slot numbers, li a0,1 hoisting, delay-slot filling only
void func_808008FC_chcollballcontrol(Actor *arg0)
{
    u8 *mem;
    s32 sp4C[4];
    s32 sp38[5];
    s32 ret;
    s32 i;
    s32 code;

    mem = actor_getAdditionalMem(arg0, 0);
    arg0->unk70_10 = 6;
    func_80801500_chcollballcontrol(arg0, 1);
    func_800FDC28(0);
    ret = _sumultiscore_entrypoint_2(mem + 0x20, sp4C, sp38, 1, mem[0x3A]);
    if (mem[0x39] < 4) {
        if (arg0->unk64_19 != 0) {
            switch (sp4C[0]) {
            case 1:
                if (sp38[0] == 0) {
                    func_800FC6B0(0x16);
                    func_80800000_chcollballcontrol(arg0, 0x12CC, 0x200);
                    break;
                }
            case 2:
            case 3:
            case 4:
                func_80800000_chcollballcontrol(arg0, 0x12CD, 0x200);
                func_800FC6B0(0x17);
                break;
            }
        } else {
            switch (sp4C[0]) {
            case 1:
                if (sp38[0] == 0) {
                    func_800D2054(1, mem[0x39] + 0x91, *(s32 *)(mem + 0x20) + 0x3E80);
                    flag_setValueTrue(0xA17);
                    func_800FC6B0(0x16);
                    func_80101FDC(arg0, 8);
                    arg0->unk58 = 2.5f;
                    break;
                }
            case 2:
            case 3:
                func_80800000_chcollballcontrol(arg0, 0x127F, 0x200);
                func_800FC6B0(0x17);
                break;
            case 4:
                func_80800000_chcollballcontrol(arg0, 0x1280, 0x200);
                func_800FC6B0(0x17);
                break;
            }
        }
    } else {
        func_800AA200();
        for (i = 0; i < mem[0x3A]; i++) {
            if (sp4C[i] == 1) {
                mem[0x30 + i] = 1;
            } else {
                mem[0x30 + i] = 0;
            }
        }
        if (ret != 0) {
            mem[0x3B] = ret;
            code = 0x12D1;
        } else {
            code = 0x12D2;
        }
        func_800FC6B0(0x10);
        func_80800000_chcollballcontrol(arg0, code, 0);
    }
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/collballcontrol/func_80800B5C_chcollballcontrol.s")
#else
// NONMATCHING: only the two float-constant relocations (R_80804B88/R_80804B8C vs .rodata) and two temp registers
void func_80800B5C_chcollballcontrol(Actor *arg0)
{
    f32 v;

    ((CollBallSpin *)arg0)->unk24 = func_8080009C_chcollballcontrol(arg0);
    v = rand_fBounded(0.9f, 1.1f);
    ((CollBallSpin *)arg0)->unk34 = v * 45.0f;
    if (rand_f() < 0.5f) {
        ((CollBallSpin *)arg0)->unk34 = -((CollBallSpin *)arg0)->unk34;
    }
    func_8080324C_chcollballcontrol(arg0, 9);
    *(u8 *)((u8 *)arg0 + 0x65) |= 0x10;
}
#endif

void func_80800BF0_chcollballcontrol(Actor *arg0, f32 *arg1)
{
    u8 *mem;
    Actor *a;
    f32 pos[3];
    s32 i;

    mem = actor_getAdditionalMem(arg0, 0);
    for (i = 0; i < mem[0x3A]; i++) {
        if (_sukickball_entrypoint_6(arg0, i) != 0) {
            character_getCoords(i, pos);
            if (func_800F0064(pos, 200.0f, arg1) != 0) {
                func_800F7B9C(i, 0x38);
            }
        } else {
            a = func_80106790((Unk80132ED0 *)_sukickball_entrypoint_8(arg0, i));
            if (func_800F0064(a->position, 200.0f, arg1) != 0) {
                func_80800B5C_chcollballcontrol(a);
            }
        }
    }
}

void func_80800CF8_chcollballcontrol(s32 arg0, s32 arg1)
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
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/collballcontrol/func_80800D60_chcollballcontrol.s")
#else
// NONMATCHING: temporary register numbers only ($t7/$t8/$t9/$t0 vs $t8/$t9/$t0/$t1)
void func_80800D60_chcollballcontrol(Actor *arg0, s32 arg1, s32 arg2)
{
    if (arg1 != 0 || func_800D395C()) {
        *(u8 *)((u8 *)arg0 + 0x65) |= 8;
        _chintrotext_entrypoint_1(0x18B5, arg2 + 0xE, 0, 0);
    } else {
        *(u8 *)((u8 *)arg0 + 0x65) &= 0xFFF7;
        _chintrotext_entrypoint_2(1);
    }
}
#endif

extern s32 D_80804D7C_chcollballcontrol[];
s32 collectable_isSpawned(s32);
void _sukickball_entrypoint_18(Actor *);

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/collballcontrol/func_80800DD8_chcollballcontrol.s")
#else
// NONMATCHING: register allocation (loop counters in v1 spilled vs s-regs), frame size; collectable_isSpawned called with 1 arg (header proto renamed at file top)
void func_80800DD8_chcollballcontrol(Actor *arg0)
{
    u8 *mem;
    u8 k;
    u8 *m;
    s32 j;
    s32 i;
    Actor *obj;

    mem = actor_getAdditionalMem(arg0, 0);
    mem[0x3C] = 0;
    if (activePlayer_includedInTransformMask(0x80) == 0) {
        actor_mark_delete(arg0);
        return;
    }
    flag_setValue(0x65A, 1);
    k = _sukickball_entrypoint_3();
    mem[0x39] = k;
    mem[0x3A] = D_80804D7C_chcollballcontrol[k];
    switch (k) {
    case 0:
        func_80800D60_chcollballcontrol(arg0, flag_getValue(0x368), mem[0x39]);
        break;
    case 1:
        func_80800D60_chcollballcontrol(arg0, flag_getValue(0x369), mem[0x39]);
        break;
    case 2:
        func_80800D60_chcollballcontrol(arg0, collectable_isSpawned(0x44), mem[0x39]);
        break;
    case 4:
        for (i = 0; i < 8; i++) {
            if (func_800F6438(i) != 0) {
                func_800F4CEC(i, 0);
            }
        }
        mem[0x3A] = _gcstatusDll_entrypoint_11();
        break;
    }
    for (i = 0, j = 0; i < mem[0x3A]; i++, j += 4) {
        m = actor_getAdditionalMem(arg0, 0);
        m[0x34 + i] = 0;
        *(s32 *)(m + 0x10 + j) = 0;
    }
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
            obj = func_801084B0(0x19F, &arg0);
            *(Unk80132ED0 **)(mem + 0x10 + i * 4) = obj->unk0;
            obj->unk3C = arg0->unk0;
            break;
        case 2:
            break;
        }
        func_80801108_chcollballcontrol(arg0, i);
    }
    _sukickball_entrypoint_18(arg0);
    mem[0x3C] = 1;
}
#endif

void func_80801038_chcollballcontrol(Actor *arg0)
{
    u8 *p;
    s32 i;

    p = actor_getAdditionalMem(arg0, 0);
    if (p[0x3C] != 0) {
        flag_setValue(0x65A, 0);
        if (p[0x39] == 4) {
            for (i = 0; i != 8; i++) {
                if (func_800F6438(i)) {
                    func_800F4CC0(i);
                }
            }
        }
    }
}

void func_808010B8_chcollballcontrol(Actor *arg0, s32 arg1)
{
    arg0->unk6C_0 = arg1;
    if (arg1 == 2) {
        arg0->unk64_24 = 1;
    } else {
        arg0->unk64_24 = 0;
    }
}

s32 func_808010F8_chcollballcontrol(Actor *arg0)
{
    return arg0->unk6C_0;
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/collballcontrol/func_80801108_chcollballcontrol.s")
#else
// NONMATCHING: frame 64 vs 56 (8 bytes), stack slots +8, two $t registers swapped, addu operand order
void func_80801108_chcollballcontrol(Actor *arg0, s32 arg1)
{
    u8 *mem;
    Actor *a;
    s32 idx;
    f32 f;
    f32 vec[3];

    mem = actor_getAdditionalMem(arg0, 0);
    switch (mem[arg1 + 0xA]) {
        case 1:
            idx = *(s32 *)(mem + arg1 * 4 + 0x10);
            a = func_80106790(idx);
            _sukickball_entrypoint_16(arg1, (f32 *)((u8 *)a + 4));
            f = _sukickball_entrypoint_15(arg1);
            *(f32 *)((u8 *)a + 0x48) = f;
            *(f32 *)((u8 *)a + 0x54) = f;
            func_808010B8_chcollballcontrol(a, arg1);
            break;
        case 2:
            func_800F82D4(arg1, 2);
            vec[0] = 0.0f;
            vec[1] = _sukickball_entrypoint_15(arg1);
            vec[2] = 0.0f;
            func_800F832C(arg1, vec);
            _sukickball_entrypoint_16(arg1, vec);
            func_800F8294(arg1, vec);
            break;
    }
}
#endif

typedef struct {
    s32 v[6];
} CollBallThresh;
extern CollBallThresh D_80804D90_chcollballcontrol;
void func_80801350_chcollballcontrol(Actor *arg0, s32 *arg1);
void func_80801650_chcollballcontrol(Actor *arg0);

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/collballcontrol/func_808011E8_chcollballcontrol.s")
#else
// NONMATCHING: struct copy of D_80804D90 scheduled differently (lw/sw order), temp register numbers; same operations
void func_808011E8_chcollballcontrol(Actor *arg0)
{
    u8 *mem;
    CollBallThresh th;
    s32 sel;

    mem = actor_getAdditionalMem(arg0, 0);
    th = D_80804D90_chcollballcontrol;
    sel = -1;
    func_80801350_chcollballcontrol(arg0, th.v);
    if (th.v[1] < func_80800114_chcollballcontrol(mem[0x39], 1)) {
        sel = 1;
    } else if (th.v[2] < func_80800114_chcollballcontrol(mem[0x39], 2)) {
        sel = 2;
    } else if (th.v[3] < func_80800114_chcollballcontrol(mem[0x39], 3)) {
        sel = 3;
    } else if (th.v[4] < func_80800114_chcollballcontrol(mem[0x39], 4)) {
        sel = 4;
    } else if (th.v[5] < func_80800114_chcollballcontrol(mem[0x39], 5)) {
        sel = 5;
    }
    if (sel >= 0) {
        func_80108B04(arg0, sel);
    } else if (th.v[0] < func_80800114_chcollballcontrol(mem[0x39], 0)) {
        func_80801650_chcollballcontrol(arg0);
    }
}
#endif

typedef struct {
    Unk80132ED0 *unk0;
    s32 unk4;
    u32 unk8;
} CollBallEnt;
extern s32 *func_800BE444(f32 *);
extern CollBallEnt *func_800E9E88(s32);
extern CollBallEnt *func_800E9EB4(s32);

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/collballcontrol/func_80801350_chcollballcontrol.s")
#else
// NONMATCHING: temp register numbers and the array-clear store scheduling (original keeps a v1=2 base); same operations
void func_80801350_chcollballcontrol(Actor *arg0, s32 *arg1)
{
    s32 *list;
    CollBallEnt *e;
    CollBallEnt *end;
    Actor *a;

    arg1[1] = 0;
    arg1[0] = 0;
    arg1[3] = 0;
    arg1[4] = 0;
    arg1[5] = 0;
    arg1[2] = 0;
    list = func_800BE444(arg0->position);
    while (*list != 0) {
        e = func_800E9E88(*list);
        end = func_800E9EB4(*list);
        for (; e < end; e++) {
            if (e->unk8 & 1) {
                switch (e->unk0->unk24_22) {
                case 0x44:
                    a = func_80106790(e->unk0);
                    if (a->unk64_19) {
                        arg1[5]++;
                    } else {
                        arg1[1]++;
                    }
                    break;
                case 0x43:
                    a = func_80106790(e->unk0);
                    if (a->unk64_19) {
                        arg1[4]++;
                    } else {
                        arg1[2]++;
                    }
                    break;
                case 0x42:
                    arg1[3]++;
                    break;
                }
            }
        }
        list++;
    }
    arg1[0] = arg1[5] + arg1[1] + arg1[2] + arg1[3] + arg1[4];
}
#endif

void func_80801500_chcollballcontrol(Actor *arg0, s32 arg1)
{
    u8 *p;
    s32 i;

    p = actor_getAdditionalMem(arg0, 0);
    for (i = 0; i < p[0x3A]; i++) {
        func_808015D4_chcollballcontrol(arg0, i, arg1);
    }
}

void func_80801578_chcollballcontrol(Unk80132ED0 *arg0, s32 arg1)
{
    Actor *a;

    a = func_80106790(arg0);
    switch (arg1) {
        case 0:
            func_8080324C_chcollballcontrol(a, 2);
            break;
        case 1:
            func_8080324C_chcollballcontrol(a, 0xB);
            break;
    }
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/collballcontrol/func_808015D4_chcollballcontrol.s")
#else
// NONMATCHING: operand order of the two addu (addu t6,a3,v0 / addu t8,t7,a2 vs original v0,a3 / a2,t7); same logic
void func_808015D4_chcollballcontrol(Actor *arg0, s32 arg1, s32 arg2)
{
    u8 *p;
    s32 t;

    p = actor_getAdditionalMem(arg0, 0);
    t = p[arg1 + 0xA];
    if (t == 0) {
        return;
    }
    if (t != 1) {
        if (t == 2) {
            func_80800CF8_chcollballcontrol(arg1, arg2);
        }
    } else {
        func_80801578_chcollballcontrol(*(Unk80132ED0 **)(p + arg1 * 4 + 0x10), arg2);
    }
}
#endif

extern f32 D_80804CC8_chcollballcontrol[][2];

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/collballcontrol/func_80801650_chcollballcontrol.s")
#else
// NONMATCHING: instruction scheduling / delay-slot fill of the sel constants (li a1,3/4); same operations
void func_80801650_chcollballcontrol(Actor *arg0)
{
    u8 *mem;
    f32 r;
    s32 sel;

    mem = actor_getAdditionalMem(arg0, 0);
    r = rand_f();
    if (map_getCurrent() == 0x12D && arg0->unk70_10 == 1) {
        return;
    }
    if (r < D_80804CC8_chcollballcontrol[mem[0x39]][0] && mem[0x39] != 1) {
        if (rand_percentChance(0.5f) != 0 || mem[0x39] == 0) {
            sel = 1;
        } else {
            sel = 5;
        }
    } else {
        sel = 3;
        if (r < D_80804CC8_chcollballcontrol[mem[0x39]][1]) {
            if (rand_percentChance(0.5f) != 0) {
                sel = 2;
            } else {
                sel = 4;
            }
        }
    }
    func_80108B04(arg0, sel);
}
#endif

extern ActorData D_80804DA8_chcollballcontrol;
ActorData* chcollballcontrol_entrypoint_0()
{
    return &D_80804DA8_chcollballcontrol;
}
extern s32 D_80804DF0_chcollballcontrol[];
void func_800B4470(f32 *, f32 *, s32 *, s32, f32, f32, s32, s32, s32);
void func_808021D4_chcollballcontrol(Actor *arg0);
void func_80802264_chcollballcontrol(Actor *arg0, s32 arg1);
void func_80101FDC(Actor *, u32);

void func_80801764_chcollballcontrol(Actor *arg0, s32 arg1)
{
    u8 *mem;
    s32 state;

    mem = actor_getAdditionalMem(arg0, 0);
    state = arg0->unk70_10;
    if (state == 2) {
        if (arg1 != state && arg0->unk3C != NULL) {
            if (_sukickball_entrypoint_6(func_80106790(arg0->unk3C), mem[0x20]) != 0) {
                func_800F4F98(mem[0x20], (s32)arg0->unk0);
            }
            _sukickball_entrypoint_11(func_80106790(arg0->unk3C), mem[0x20]);
            state = arg0->unk70_10;
        }
    }
    if (state == 3) {
        if (arg1 == 2) {
            if (arg0->unk0->unk24_22 == 0x42) {
                *(f32 *)(mem + 0x14) = 20.0f;
                *(f32 *)(mem + 0x18) = 2.0f;
                _subaddiefade_entrypoint_3(arg0);
                func_808021D4_chcollballcontrol(arg0);
                arg1 = 4;
            }
        }
    }
    func_80101FDC(arg0, arg1);
    if (arg0->unk70_10 == 6) {
        func_808021D4_chcollballcontrol(arg0);
        _subaddiefade_entrypoint_3(arg0);
        func_800B4470(arg0->position, NULL, D_80804DF0_chcollballcontrol, 1, 0.75f, 0.0f, 0x7D, 0xFA, 0);
        switch (arg0->unk0->unk24_22) {
        case 0x44:
            func_80802264_chcollballcontrol(arg0, 1);
            break;
        case 0x43:
            func_80802264_chcollballcontrol(arg0, 2);
            break;
        }
    }
}

typedef struct {
    f32 zero;
    f32 pad[8];
    f32 unk24;
} CollBall_80801920;

void func_80801920_chcollballcontrol(Actor *arg0)
{
    u8 *p;

    p = actor_getAdditionalMem(arg0, 0);
    p[0x20] = 0x7F;
    *(f32 *)(p + 4) = 0.0f;
    ((CollBall_80801920 *)p)->zero = 0;
    ((CollBall_80801920 *)arg0)->unk24 = 0.0f;
}

void func_80801964_chcollballcontrol(Actor *arg0)
{
    u8 *mem;

    mem = actor_getAdditionalMem(arg0, 0);
    *(u8 *)((u8 *)arg0 + 0x75) &= 0xFFFD;
    actor_enableCollision(arg0);
    arg0->scale = 1.5f;
    arg0->rotation[0] = rand_fBounded(0.0f, 45.0f);
    arg0->rotation[2] = rand_fBounded(0.0f, 45.0f);
    func_80801920_chcollballcontrol(arg0);
    if (arg0->unk64_19) {
        *(f32 *)(mem + 0x14) = 20.0f;
        *(f32 *)(mem + 0x18) = 8.0f;
    }
    *(u8 *)((u8 *)arg0 + 0x9B) = 0;
    *(f32 *)((u8 *)arg0 + 0x8) = -75.0f;
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/collballcontrol/func_80801A20_chcollballcontrol.s")
#else
// NONMATCHING: register numbers, commutative operand order of float mul/add, jtbl/rodata labels
void func_80802764_chcollballcontrol(Actor *);
void func_80802CE0_chcollballcontrol(Actor *);
void func_808020F4_chcollballcontrol(Actor *);
void func_808021D4_chcollballcontrol(Actor *);
f32 func_800EFBFC(f32 *, f32 *);
s32 _sukickball_entrypoint_7(Actor *, s32);
extern s32 D_80804DF4_chcollballcontrol[];

void func_80801A20_chcollballcontrol(Actor *arg0)
{
    u8 *mem;
    Actor *a;
    f32 vecB[3];
    f32 vecA[3];
    f32 vecC[3];
    Actor *b;
    Actor *b2;
    f32 c;
    f32 s;

    mem = actor_getAdditionalMem(arg0, 0);
    a = func_80106790(arg0->unk3C);
    switch (arg0->unk70_10) {
        case 5:
            if (arg0->position[1] < 25.0f) {
                arg0->position[1] = arg0->position[1] + 5.0f;
            }
            if ((f32)(u32)arg0->alpha < 240.0f) {
                arg0->alpha = (f32)(u32)arg0->alpha + 15.0f;
            } else if (25.0f <= arg0->position[1]) {
                arg0->alpha = 0xFF;
                *(u8 *)((u8 *)arg0 + 0x72) = (*(u8 *)((u8 *)arg0 + 0x72) & 0xFF03) | 4;
            }
            break;
        case 1:
            func_80802CE0_chcollballcontrol(arg0);
            func_80802764_chcollballcontrol(arg0);
            func_808020B0_chcollballcontrol(arg0);
            break;
        case 2:
            ml_vec3f_copy(vecA, arg0->position);
            func_80802764_chcollballcontrol(arg0);
            if (_sukickball_entrypoint_6(a, mem[0x20]) != 0) {
                character_getCoords(mem[0x20], vecB);
                arg0->unk54 = func_800F5F24(mem[0x20]);
                arg0->position[1] = 0.0f;
                func_800EFCD8(arg0->position, arg0->unk54, 60.0f);
                ml_vec3f_add(arg0->position, vecB);
                func_800F5D70(mem[0x20], vecC);
                *(f32 *)((u8 *)arg0 + 0x50) = vecC[2] * vecC[2] + vecC[0] * vecC[0];
                ml_vec3f_copy((f32 *)((u8 *)arg0 + 0x18), vecB);
            } else {
                b = func_80106790((Unk80132ED0 *)_sukickball_entrypoint_8(a, mem[0x20]));
                arg0->position[1] = 0.0f;
                func_800EFCD8(arg0->position, b->rotation[1], 60.0f);
                ml_vec3f_add(arg0->position, b->position);
                arg0->unk54 = b->rotation[1];
                *(f32 *)((u8 *)arg0 + 0x50) = *(f32 *)((u8 *)b + 0x24) * *(f32 *)((u8 *)b + 0x24);
                ml_vec3f_copy((f32 *)((u8 *)arg0 + 0x18), b->position);
            }
            if (25.0f < func_800EFBFC(vecA, arg0->position)) {
                if (rand_f() < 0.1f) {
                    func_800B4470(vecA, NULL, D_80804DF4_chcollballcontrol, 1, 0.75f, 0.0f, 0x4B, 0x96, 0);
                }
            }
            timer_reachedZero((f32 *)mem);
            func_80802CE0_chcollballcontrol(arg0);
            if (_sukickball_entrypoint_7(a, mem[0x20]) != 0) {
                b2 = func_80106790((Unk80132ED0 *)_sukickball_entrypoint_8(a, mem[0x20]));
                if (b2->unk64_20 == 1) {
                    func_808030D0_chcollballcontrol(arg0);
                    b2->unk58 = 0.0f;
                    b2->unk64_20 = 0;
                }
            }
            func_808020B0_chcollballcontrol(arg0);
            break;
        case 3:
            func_80802764_chcollballcontrol(arg0);
            ml_translateAngleDist(arg0->position, arg0->rotation[1], time_getDelta() * *(f32 *)((u8 *)arg0 + 0x24));
            *(f32 *)((u8 *)arg0 + 0x24) = *(f32 *)((u8 *)arg0 + 0x24) - 6.0f;
            if (arg0->unk0->unk24_22 == 0x42) {
                if (*(f32 *)((u8 *)arg0 + 0x24) < 600.0f) {
                    *(f32 *)(mem + 0x14) = *(f32 *)(mem + 0x14) + *(f32 *)(mem + 0x18);
                    *(f32 *)(mem + 0x18) = *(f32 *)(mem + 0x18) + 0.5f;
                }
            }
            if (*(f32 *)((u8 *)arg0 + 0x24) <= 0.0f) {
                func_80801764_chcollballcontrol(arg0, 1);
                func_808021D4_chcollballcontrol(arg0);
            }
            func_80802CE0_chcollballcontrol(arg0);
            if (rand_f() < 0.15f) {
                if (120.0f < *(f32 *)((u8 *)arg0 + 0x24)) {
                    func_800B4470(arg0->position, NULL, D_80804DF4_chcollballcontrol, 1, 0.75f, 0.0f, 0x32, 0x64, 0);
                }
            }
            func_808020B0_chcollballcontrol(arg0);
            break;
        case 4:
            func_80802764_chcollballcontrol(arg0);
            func_808020F4_chcollballcontrol(arg0);
            break;
        case 6:
            *(f32 *)((u8 *)arg0 + 0x24) = *(f32 *)((u8 *)arg0 + 0x24) - 15.0f;
            func_808020F4_chcollballcontrol(arg0);
            break;
    }
    if (30.0f < *(f32 *)((u8 *)arg0 + 0x24)) {
        c = ml_cosf(arg0->rotation[1]);
        s = ml_sinf();
        arg0->rotation[0] = arg0->rotation[0] + (c * *(f32 *)((u8 *)arg0 + 0x24) * 2.0f) / 30.0f;
        arg0->rotation[2] = arg0->rotation[2] - (s * *(f32 *)((u8 *)arg0 + 0x24) * 2.0f) / 30.0f;
    }
    if (arg0->unk0->unk24_22 == 0x42) {
        if (arg0->unk70_10 != 4 && arg0->unk70_10 != 6) {
            if (arg0->unk7C_12 && rand_f() < 0.1f) {
                func_808022F0_chcollballcontrol((Actor *)(mem + 8));
            }
        }
    }
    if (arg0->unk64_19) {
        *(f32 *)(mem + 0x14) = *(f32 *)(mem + 0x14) + *(f32 *)(mem + 0x18);
    }
    if (0.0f < *(f32 *)(mem + 0x1C)) {
        *(f32 *)(mem + 0x1C) = *(f32 *)(mem + 0x1C) - time_getDelta();
    }
}
#endif

void func_808020B0_chcollballcontrol(Actor *arg0)
{
    s32 temp_v0;

    temp_v0 = func_8080237C_chcollballcontrol(arg0);
    arg0->position[1] = 30.0f;
    if (temp_v0 != -1) {
        func_808023FC_chcollballcontrol(arg0, temp_v0);
    }
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/collballcontrol/func_808020F4_chcollballcontrol.s")
#else
// NONMATCHING: float literals hit .rodata (earlier float funcs still pragmas) and a few $t regs
void func_808020F4_chcollballcontrol(Actor *arg0)
{
    u32 v;

    arg0->position[1] -= 5.0f;
    v = *(u8 *)((u8 *)arg0 + 0x9B);
    *(u8 *)((u8 *)arg0 + 0x9B) = v * 0.7f;
    arg0->scale *= 0.95f;
}
#endif

void func_808021D4_chcollballcontrol(Actor *arg0)
{
    Actor *a;

    a = func_80106790(arg0->unk3C);
    if (arg0->unk0->unk24_22 == 0x42) {
        func_80802324_chcollballcontrol((Actor *)((u8 *)arg0 + 4));
        func_80802A50_chcollballcontrol(arg0);
        _subaddieaudioquick_entrypoint_2(arg0, (f32 *)((u8 *)arg0 + 4), D_80804C64_chcollballcontrol);
        _subaddiefade_entrypoint_3(arg0);
        func_80801764_chcollballcontrol(arg0, 4);
        func_80800BF0_chcollballcontrol(a, (f32 *)((u8 *)arg0 + 4));
    }
}

extern s32 D_80804E08_chcollballcontrol[];
extern s32 D_80804C74_chcollballcontrol[];

void func_80802264_chcollballcontrol(Actor *arg0, s32 arg1)
{
    s32 h;
    s32 flag;

    h = func_800BABB8(0, arg0->position, NULL, 1.0f, D_80804E08_chcollballcontrol);
    if (arg1 == 1) {
        flag = 0x679;
    } else {
        flag = 0x67A;
    }
    func_800BA670((unkStruct800BA198 *)h, flag);
    func_800BA22C(h, 0xA);
    _subaddieaudioquick_entrypoint_2(arg0, arg0->position, D_80804C74_chcollballcontrol);
}

s32 func_808022F0_chcollballcontrol(Actor *arg0)
{
    return func_800BBCB8((f32 *)arg0, NULL, 1.0f, 2, (s32 *)D_80804E4C_chcollballcontrol);
}

void func_80802324_chcollballcontrol(Actor *arg0)
{
    func_800BBCB8((f32 *)arg0, NULL, 1.0f, 0xA, (s32 *)D_80804E94_chcollballcontrol);
    func_800BBCB8((f32 *)arg0, NULL, 1.0f, 5, (s32 *)D_80804EE4_chcollballcontrol);
}

s32 func_8080237C_chcollballcontrol(Actor *arg0)
{
    f32 x;

    x = arg0->position[0];
    if (x < -675.0f) {
        return 2;
    }
    if (675.0f < x) {
        return 0;
    }
    x = arg0->position[2];
    if (x < -675.0f) {
        return 3;
    }
    if (675.0f < x) {
        return 1;
    }
    return -1;
}

void func_80802AF8_chcollballcontrol(Actor *arg0, s32 arg1);

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/collballcontrol/func_808023FC_chcollballcontrol.s")
#else
// NONMATCHING: 720.0f/801.0f constants loaded once (reg reuse) instead of twice, scratch regs and load order only
void func_808023FC_chcollballcontrol(Actor *arg0, s32 arg1)
{
    switch (arg1) {
    case 0:
        if (-183.0f < arg0->position[2] && arg0->position[2] < 720.0f) {
            if (arg0->unk70_10 != 4 && 720.0f < arg0->position[0]) {
                func_80802AF8_chcollballcontrol(arg0, 0);
            }
            if (801.0f < arg0->position[0]) {
                ((CollBallSpin *)arg0)->unk24 = 0.0f;
                arg0->position[0] = 846.0f;
            }
        } else {
            arg0->position[0] = 720.0f;
            ((CollBallSpin *)arg0)->unk24 = 0.0f;
            func_80801764_chcollballcontrol(arg0, 6);
        }
        break;
    case 1:
        if (arg0->position[0] < 183.0f && -183.0f < arg0->position[0]) {
            if (arg0->unk70_10 != 4 && 720.0f < arg0->position[2]) {
                func_80802AF8_chcollballcontrol(arg0, 1);
            }
            if (801.0f < arg0->position[2]) {
                ((CollBallSpin *)arg0)->unk24 = 0.0f;
                arg0->position[2] = 846.0f;
            }
        } else {
            arg0->position[2] = 720.0f;
            ((CollBallSpin *)arg0)->unk24 = 0.0f;
            func_80801764_chcollballcontrol(arg0, 6);
        }
        break;
    case 2:
        if (arg0->position[2] < 183.0f && -720.0f < arg0->position[2]) {
            if (arg0->unk70_10 != 4 && arg0->position[0] < -720.0f) {
                func_80802AF8_chcollballcontrol(arg0, 2);
            }
            if (arg0->position[0] < -801.0f) {
                ((CollBallSpin *)arg0)->unk24 = 0.0f;
                arg0->position[0] = -846.0f;
            }
        } else {
            arg0->position[0] = -720.0f;
            ((CollBallSpin *)arg0)->unk24 = 0.0f;
            func_80801764_chcollballcontrol(arg0, 6);
        }
        break;
    case 3:
        if (-183.0f < arg0->position[0] && arg0->position[0] < 183.0f) {
            if (arg0->unk70_10 != 4 && arg0->position[2] < -720.0f) {
                func_80802AF8_chcollballcontrol(arg0, 3);
            }
            if (arg0->position[2] < -801.0f) {
                ((CollBallSpin *)arg0)->unk24 = 0.0f;
                arg0->position[2] = -846.0f;
            }
        } else {
            arg0->position[2] = -720.0f;
            ((CollBallSpin *)arg0)->unk24 = 0.0f;
            func_80801764_chcollballcontrol(arg0, 6);
        }
        break;
    }
}
#endif

extern s32 *func_800BE3F8(f32 *);
void func_808028D0_chcollballcontrol(Actor *arg0, Actor *arg1);

void func_80802764_chcollballcontrol(Actor *arg0)
{
    s32 *list;
    CollBallEnt *e;
    CollBallEnt *end;
    Unk80132ED0 *o;

    list = func_800BE3F8(arg0->position);
    while (*list != 0) {
        e = func_800E9E88(*list);
        end = func_800E9EB4(*list);
        for (; e < end; e++) {
            if (e->unk8 & 1) {
                o = e->unk0;
                if (o != arg0->unk0) {
                    if (o->unk24_22 == 0x44 || o->unk24_22 == 0x42 || o->unk24_22 == 0x43) {
                        func_808028D0_chcollballcontrol(arg0, func_80106790(o));
                    }
                    if (o->unk24_22 == 0) {
                        func_80802964_chcollballcontrol(arg0, o->unk18_5);
                    }
                    if (o->unk24_22 == 0x40) {
                        func_808029D8_chcollballcontrol(arg0, func_80106790(o));
                    }
                }
            }
        }
        list++;
    }
}

void func_808028D0_chcollballcontrol(Actor *arg0, Actor *arg1)
{
    u8 *p;

    p = actor_getAdditionalMem(arg0, 0);
    if (_sukickball_entrypoint_13((f32 *)((u8 *)arg0 + 4), (f32 *)((u8 *)arg1 + 4), 60.0f)) {
        if (*(f32 *)(p + 0x1C) <= 0.0f) {
            _subaddieaudioquick_entrypoint_2(arg0, (f32 *)((u8 *)arg0 + 4), D_80804C84_chcollballcontrol);
            *(f32 *)(p + 0x1C) = 0.75f;
        }
    }
}

void func_80802964_chcollballcontrol(Actor *arg0, s32 arg1)
{
    Actor *a;
    f32 vec[3];

    a = func_80106790(arg0->unk3C);
    if (((u32)*(u16 *)((u8 *)arg0 + 0x72) >> 10) == 2) {
        return;
    }
    if (_sukickball_entrypoint_12(a, arg1)) {
        character_getCoords(arg1, vec);
        _sukickball_entrypoint_13(vec, arg0->position, 62.999996f);
    }
}

void func_808029D8_chcollballcontrol(Actor *arg0, Actor *arg1)
{
    Actor *a;

    a = func_80106790(arg0->unk3C);
    if (((u32)*(u16 *)((u8 *)arg0 + 0x72) >> 10) == 2) {
        return;
    }
    if (_sukickball_entrypoint_12(a, func_808010F8_chcollballcontrol(arg1))) {
        _sukickball_entrypoint_13(arg1->position, arg0->position, 62.999996f);
    }
}

void func_80802A50_chcollballcontrol(Actor *arg0)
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

extern s32 D_80804F2C_chcollballcontrol[];
void _sukickball_entrypoint_9(Actor *, s32, s32);

void func_80802AF8_chcollballcontrol(Actor *arg0, s32 arg1)
{
    Actor *a;

    a = func_80106790(arg0->unk3C);
    func_80802A50_chcollballcontrol(arg0);
    switch (arg0->unk0->unk24_22) {
    case 0x44:
        if (arg0->unk64_19) {
            _sukickball_entrypoint_9(a, D_80804F2C_chcollballcontrol[arg1], 5);
        } else {
            _sukickball_entrypoint_9(a, D_80804F2C_chcollballcontrol[arg1], 1);
        }
        break;
    case 0x42:
        _sukickball_entrypoint_9(a, D_80804F2C_chcollballcontrol[arg1], 3);
        break;
    case 0x43:
        if (arg0->unk64_19) {
            _sukickball_entrypoint_9(a, D_80804F2C_chcollballcontrol[arg1], 4);
        } else {
            _sukickball_entrypoint_9(a, D_80804F2C_chcollballcontrol[arg1], 2);
        }
        break;
    }
    arg0->unk70_10 = 4;
    _subaddiefade_entrypoint_3(arg0);
}

void chcollballcontrol_entrypoint_1(Unk80132ED0 *arg0, s32 arg1, u32 arg2, s32 arg3)
{
    Actor *a;
    void *mem;

    a = func_80106790(arg0);
    mem = actor_getAdditionalMem(a, 0);
    if (arg1 != 1) {
        if (arg1 == 3) {
            func_80801764_chcollballcontrol(a, 1);
        }
    } else {
        *(f32 *)((u8 *)mem + 4) = time_getDelta() * (f32)arg2;
        func_808030D0_chcollballcontrol(a);
    }
}

typedef struct {
    f32 v[4];
} CollBallVec4;
typedef struct {
    f32 v[3];
} CollBallVecB;
extern CollBallVec4 D_80804F3C_chcollballcontrol;
extern CollBallVecB D_80804F4C_chcollballcontrol;
extern void _chcollballcontrol_entrypoint_1();
void func_800F4950();
s32 _sukickball_entrypoint_7(Actor *, s32);
void _sukickball_entrypoint_10(Actor *, s32, s32);
f32 ml_vec3f_distance_sq(f32[3], f32[3]);

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/collballcontrol/func_80802CE0_chcollballcontrol.s")
#else
// NONMATCHING: stack slot offsets and saved-reg assignment (const 2 in s7 vs a2), .rodata vs R_ label only
void func_80802CE0_chcollballcontrol(Actor *arg0)
{
    u8 *mem;
    u8 *m2;
    Actor *s4;
    f32 *s2;
    f32 f22;
    f32 f0;
    s32 i;
    s32 best;
    CollBallVec4 dist;
    CollBallVecB vec;

    mem = actor_getAdditionalMem(arg0, 0);
    dist = D_80804F3C_chcollballcontrol;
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
                vec = D_80804F4C_chcollballcontrol;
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
        func_800F4950(mem[0x20], arg0->unk0, _chcollballcontrol_entrypoint_1);
    } else {
        *(u8 *)((u8 *)func_80106790((Unk80132ED0 *)_sukickball_entrypoint_8(s4, mem[0x20])) + 0x65) &= 0xEF;
    }
    switch (arg0->unk0->unk24_22) {
    case 0x42:
        _sukickball_entrypoint_10(s4, mem[0x20], 3);
        break;
    case 0x43:
        _sukickball_entrypoint_10(s4, mem[0x20], 2);
        break;
    case 0x44:
        _sukickball_entrypoint_10(s4, mem[0x20], 1);
        break;
    }
    func_80801764_chcollballcontrol(arg0, 2);
    ((CollBallSpin *)arg0)->unk24 = 0.0f;
}
#endif

extern f32 D_80804C98_chcollballcontrol[];

void func_808030D0_chcollballcontrol(Actor *arg0)
{
    u8 *mem;
    Actor *a;
    Actor *b;

    mem = actor_getAdditionalMem(arg0, 0);
    a = func_80106790(arg0->unk3C);
    if (_sukickball_entrypoint_6(a, mem[0x20]) != 0) {
        arg0->rotation[1] = func_800F5F24(mem[0x20]);
        *(f32 *)((u8 *)arg0 + 0x24) = ml_map_f(*(f32 *)(mem + 4), 0.0f, 1.0f, 450.0f, 900.0f);
        func_800F4F98(mem[0x20], (s32)arg0->unk0);
        _sukickball_entrypoint_11(a, mem[0x20]);
    } else {
        b = func_80106790((Unk80132ED0 *)_sukickball_entrypoint_8(a, mem[0x20]));
        arg0->rotation[1] = b->rotation[1];
        *(f32 *)((u8 *)arg0 + 0x24) = ml_map_f(b->unk58, 8.0f, 16.0f, 450.0f, 900.0f);
        b->unk58 = 0.0f;
        _sukickball_entrypoint_11(a, mem[0x20]);
    }
    arg0->unk70_10 = 3;
    mem[0x20] = 0x7F;
    *(f32 *)mem = 0.0f;
    _subaddieaudioquick_entrypoint_2(arg0, arg0->position, D_80804C98_chcollballcontrol);
}

void func_80803208_chcollballcontrol(s32 arg0)
{
    func_80801764_chcollballcontrol(arg0,0);
}

extern ActorData D_80804F58_chcollballcontrol;
ActorData* chcollballcontrol_entrypoint_2()
{
    return &D_80804F58_chcollballcontrol;
}
extern ActorData D_80804FA0_chcollballcontrol;
ActorData* chcollballcontrol_entrypoint_3()
{
    return &D_80804FA0_chcollballcontrol;
}
extern ActorData D_80804FE8_chcollballcontrol;
ActorData* chcollballcontrol_entrypoint_4()
{
    return &D_80804FE8_chcollballcontrol;
}
void func_8080324C_chcollballcontrol(Actor *arg0, s32 arg1)
{
    func_80102424(arg0, arg1);
    switch (((u32)*(u16 *)((u8 *)arg0 + 0x72)) >> 10) {
        case 2:
            if (arg0->unk64_29) {
                *(u8 *)((u8 *)arg0 + 0x72) = (*(u8 *)((u8 *)arg0 + 0x72) & 0xFF03) | 0x28;
                arg0->unk58 = 0.0f;
            }
            break;
        case 8:
            arg0->unk50 = 0.0f;
            break;
    }
}

typedef struct {
    f32 v[3];
} CollBallVec;
extern CollBallVec D_80805098_chcollballcontrol;
extern f32 func_80102D78();

void func_808032CC_chcollballcontrol(Actor *arg0, s32 arg1)
{
    CollBallVec vec;
    f32 ang;
    f32 base;

    vec = D_80805098_chcollballcontrol;
    if (arg1 == 0) {
        ang = arg0->rotation[1] + rand_fBounded(110.0f, 250.0f);
    } else {
        base = func_80102D78(arg0);
        ang = rand_fBounded(110.0f, 250.0f) + base;
    }
    func_800EFCD8(vec.v, ang, 500.0f);
    ml_vec3f_sum((f32 *)((u8 *)arg0 + 0x18), arg0->position, vec.v);
    *(f32 *)((u8 *)arg0 + 0x24) = func_8080009C_chcollballcontrol(arg0);
    if (720.0f < *(f32 *)((u8 *)arg0 + 0x18)) {
        *(f32 *)((u8 *)arg0 + 0x18) = 720.0f;
    }
    if (720.0f < *(f32 *)((u8 *)arg0 + 0x20)) {
        *(f32 *)((u8 *)arg0 + 0x20) = 720.0f;
    }
    if (*(f32 *)((u8 *)arg0 + 0x18) < -720.0f) {
        *(f32 *)((u8 *)arg0 + 0x18) = -720.0f;
    }
    if (*(f32 *)((u8 *)arg0 + 0x20) < -720.0f) {
        *(f32 *)((u8 *)arg0 + 0x20) = -720.0f;
    }
    *(f32 *)((u8 *)arg0 + 0x34) = rand_fBounded(0.25f, 1.0f);
    func_8080324C_chcollballcontrol(arg0, 7);
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/collballcontrol/func_80803420_chcollballcontrol.s")
#else
// NONMATCHING: bnel vs plain bne (delay slot move v0,zero) and the trailing b/move
s32 func_80803420_chcollballcontrol(Actor *arg0, s32 arg1, s32 arg2)
{
    void *mem = actor_getAdditionalMem(arg0, 0);

    if (arg1 == 1) {
        func_800BD268(*(unkfunc_800BCE84 **)mem, (*(u32 *)((u8 *)arg0 + 0x64) << 3) >> 30);
        return 1;
    }
    return 0;
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/collballcontrol/func_80803484_chcollballcontrol.s")
#else
// NONMATCHING: register numbers, temp stack slots, scheduling, a3 zero via mfc1, jtbl/rodata labels
extern void func_80803F70_chcollballcontrol(Actor *);
extern f32 _subaddiejoy_entrypoint_3(Actor *);
extern void _sukickball_entrypoint_2(Actor *, f32, f32);
extern s32 _sukickball_entrypoint_5(Actor *, f32 *);
extern void _sukickball_entrypoint_14(Actor *);
extern s32 func_80102CF4(Actor *, f32);
extern void func_80102B2C(Actor *, f32);
extern Actor *func_8080451C_chcollballcontrol(Actor *);
extern void func_8080486C_chcollballcontrol(Actor *);
extern void func_8080405C_chcollballcontrol(Actor *);
extern CollBallVec D_808050A4_chcollballcontrol;
extern s32 D_808050B0_chcollballcontrol[];

void func_80803484_chcollballcontrol(Actor *arg0)
{
    u8 *mem;
    Actor *a;
    f32 dt;
    CollBallVec vec;
    s32 cnt;

    mem = actor_getAdditionalMem(arg0, 0);
    dt = time_getDelta();
    a = func_80106790(arg0->unk3C);
    func_800BD2D0(*(unkfunc_800BCE84 **)mem);
    *(f32 *)(mem + 4) = *(f32 *)(mem + 4) - dt;
    switch (arg0->unk70_10) {
        case 10:
            *(f32 *)((u8 *)arg0 + 0x2C) = 0.0f;
            *(f32 *)((u8 *)arg0 + 0x24) = _subaddiejoy_entrypoint_3(arg0);
            if (_sukickball_entrypoint_12(a, arg0->unk6C_0) != 0) {
                *(f32 *)((u8 *)arg0 + 0x24) = ml_map_f(*(f32 *)((u8 *)arg0 + 0x24), 0.0f, 1.0f, 0.0f, func_80800070_chcollballcontrol(arg0));
            } else {
                *(f32 *)((u8 *)arg0 + 0x24) = ml_map_f(*(f32 *)((u8 *)arg0 + 0x24), 0.0f, 1.0f, 0.0f, func_80800040_chcollballcontrol(arg0));
            }
            if (_sukickball_entrypoint_12(a, arg0->unk6C_0) != 0) {
                if (func_800BCFC4(*(unkfunc_800BCE84 **)mem, 1) != 0) {
                    cnt = func_800BCD78(*(unkfunc_800BCE84 **)mem, 1, 1);
                    arg0->unk58 = ml_map_f(time_getDelta() * (f32)cnt, 0.0f, 1.0f, 450.0f, 900.0f);
                    arg0->unk64_20 = 1;
                }
            }
            func_8080486C_chcollballcontrol(arg0);
            _sukickball_entrypoint_2(arg0, func_8080009C_chcollballcontrol(arg0), func_80800040_chcollballcontrol(arg0));
            if (func_800BD030(*(unkfunc_800BCE84 **)mem, 9) != 0) {
                func_8080324C_chcollballcontrol(arg0, 8);
            }
            break;
        case 8:
            if (*(f32 *)((u8 *)arg0 + 0x50) == 0.0f) {
                if (func_80101E14(arg0, 0.30770002f) != 0) {
                    anctrl_setPlaybackType(func_80104248(arg0), 3);
                    *(f32 *)((u8 *)arg0 + 0x50) = 1.0f;
                    *(f32 *)((u8 *)arg0 + 0x24) = 1050.0f;
                    func_800B4470(arg0->position, NULL, D_808050B0_chcollballcontrol, 1, 0.75f, 0.0f, 0x7D, 0xFA, 0);
                }
            } else if (*(f32 *)((u8 *)arg0 + 0x50) != 0.0f) {
                *(f32 *)((u8 *)arg0 + 0x50) = *(f32 *)((u8 *)arg0 + 0x50) + dt;
                if (*(f32 *)((u8 *)arg0 + 0x50) > 2.5f || *(f32 *)((u8 *)arg0 + 0x24) < 150.0f) {
                    func_8080324C_chcollballcontrol(arg0, 2);
                    *(f32 *)((u8 *)arg0 + 0x24) = func_8080009C_chcollballcontrol(arg0);
                } else {
                    *(f32 *)((u8 *)arg0 + 0x24) = *(f32 *)((u8 *)arg0 + 0x24) * 0.9f;
                }
            }
            *(f32 *)((u8 *)arg0 + 0x2C) = 0.0f;
            ml_vec3f_getVecFromYaw((f32 *)((u8 *)arg0 + 0x28), arg0->rotation[1], *(f32 *)((u8 *)arg0 + 0x24) * dt);
            ml_vec3f_add(arg0->position, (f32 *)((u8 *)arg0 + 0x28));
            if (arg0->unk64_29) {
                _subaddiejoy_entrypoint_3(arg0);
                if (func_80102CF4(arg0, 8.0f) == 0) {
                    func_80102B2C(arg0, 8.0f);
                }
            }
            func_8080405C_chcollballcontrol(arg0);
            break;
        case 12:
            if (*(f32 *)((u8 *)arg0 + 0x24) < 150.0f) {
                func_8080324C_chcollballcontrol(arg0, 2);
                *(f32 *)((u8 *)arg0 + 0x24) = func_8080009C_chcollballcontrol(arg0);
            } else {
                *(f32 *)((u8 *)arg0 + 0x24) = *(f32 *)((u8 *)arg0 + 0x24) * 0.9f;
            }
            *(f32 *)((u8 *)arg0 + 0x2C) = 0.0f;
            ml_vec3f_getVecFromYaw((f32 *)((u8 *)arg0 + 0x28), arg0->unk54, *(f32 *)((u8 *)arg0 + 0x24) * dt);
            ml_vec3f_add(arg0->position, (f32 *)((u8 *)arg0 + 0x28));
            break;
        case 2:
            if (arg0->unk64_29) {
                func_8080324C_chcollballcontrol(arg0, 0xA);
                arg0->unk58 = 0.0f;
            }
            if (func_8080451C_chcollballcontrol(arg0) == 0) {
                func_8080324C_chcollballcontrol(arg0, 1);
            }
            if (_sukickball_entrypoint_12(a, arg0->unk6C_0) != 0) {
                if (rand_f() < 0.95f) {
                    func_8080324C_chcollballcontrol(arg0, 5);
                } else {
                    *(f32 *)((u8 *)arg0 + 0x34) = rand_fBounded(0.0f, 2.5f);
                    func_8080324C_chcollballcontrol(arg0, 4);
                }
            }
            func_8080486C_chcollballcontrol(arg0);
            _sukickball_entrypoint_2(arg0, func_8080009C_chcollballcontrol(arg0), func_80800040_chcollballcontrol(arg0));
            break;
        case 1:
            _sukickball_entrypoint_16(arg0->unk6C_0, (f32 *)((u8 *)arg0 + 0x18));
            func_8080486C_chcollballcontrol(arg0);
            _sukickball_entrypoint_2(arg0, func_8080009C_chcollballcontrol(arg0), func_80800040_chcollballcontrol(arg0));
            if (func_8080451C_chcollballcontrol(arg0) != 0) {
                func_8080324C_chcollballcontrol(arg0, 2);
            }
            if (position_isWithinRangeOf(arg0->position, 50.0f, (f32 *)((u8 *)arg0 + 0x18)) != 0) {
                func_8080324C_chcollballcontrol(arg0, 3);
            }
            break;
        case 3:
            if (func_8080451C_chcollballcontrol(arg0) != 0) {
                func_8080324C_chcollballcontrol(arg0, 2);
            }
            _sukickball_entrypoint_14(arg0);
            _sukickball_entrypoint_2(arg0, func_8080009C_chcollballcontrol(arg0), func_80800040_chcollballcontrol(arg0));
            break;
        case 4:
            vec = D_808050A4_chcollballcontrol;
            if (0.0f < *(f32 *)((u8 *)arg0 + 0x34)) {
                *(f32 *)((u8 *)arg0 + 0x34) = *(f32 *)((u8 *)arg0 + 0x34) - dt;
            } else {
                func_8080324C_chcollballcontrol(arg0, 5);
            }
            if (_sukickball_entrypoint_12(a, arg0->unk6C_0) == 0) {
                func_8080324C_chcollballcontrol(arg0, 1);
            }
            _sukickball_entrypoint_16(arg0->unk6C_0, (f32 *)((u8 *)arg0 + 0x18));
            func_800EFCD8(vec.v, _sukickball_entrypoint_15(arg0->unk6C_0), 250.0f);
            ml_vec3f_add((f32 *)((u8 *)arg0 + 0x18), vec.v);
            if (func_800F0064(arg0->position, 100.0f, (f32 *)((u8 *)arg0 + 0x18)) != 0 || _sukickball_entrypoint_12(a, arg0->unk6C_0) == 3) {
                func_8080324C_chcollballcontrol(arg0, 5);
            }
            func_8080486C_chcollballcontrol(arg0);
            _sukickball_entrypoint_2(arg0, func_8080009C_chcollballcontrol(arg0), func_80800040_chcollballcontrol(arg0));
            break;
        case 5:
            func_80803E18_chcollballcontrol(arg0);
            func_80803F70_chcollballcontrol(arg0);
            func_8080324C_chcollballcontrol(arg0, 6);
            break;
        case 6:
            if (_sukickball_entrypoint_12(a, arg0->unk6C_0) != 0) {
                func_80803F70_chcollballcontrol(arg0);
            } else {
                func_8080324C_chcollballcontrol(arg0, 2);
            }
            break;
        case 7:
            if (0.0f < *(f32 *)((u8 *)arg0 + 0x34)) {
                *(f32 *)((u8 *)arg0 + 0x34) = *(f32 *)((u8 *)arg0 + 0x34) - dt;
            } else {
                func_8080324C_chcollballcontrol(arg0, 2);
            }
            func_8080486C_chcollballcontrol(arg0);
            _sukickball_entrypoint_2(arg0, func_8080009C_chcollballcontrol(arg0), func_80800040_chcollballcontrol(arg0));
            break;
        case 9:
            arg0->unk64_20 = 0;
            arg0->unk58 = 0.0f;
            arg0->rotation[1] = arg0->rotation[1] + *(f32 *)((u8 *)arg0 + 0x34);
            if (1.0f < *(f32 *)((u8 *)arg0 + 0x34)) {
                *(f32 *)((u8 *)arg0 + 0x34) = *(f32 *)((u8 *)arg0 + 0x34) * 0.95f;
            } else if (*(f32 *)((u8 *)arg0 + 0x34) < -1.0f) {
                *(f32 *)((u8 *)arg0 + 0x34) = *(f32 *)((u8 *)arg0 + 0x34) * 0.95f;
            } else {
                func_8080324C_chcollballcontrol(arg0, 2);
                *(f32 *)((u8 *)arg0 + 0x34) = 0.0f;
            }
            break;
        case 11:
        default:
            break;
    }
    if (_sukickball_entrypoint_5(arg0, (f32 *)(mem + 8)) != 0) {
        if (arg0->unk70_10 == 8) {
            func_8080324C_chcollballcontrol(arg0, 2);
        } else if (!arg0->unk64_29) {
            func_808032CC_chcollballcontrol(arg0, 0);
        }
    } else {
        ml_vec3f_copy((f32 *)(mem + 8), arg0->position);
    }
}
#endif

s32 func_80803D54_chcollballcontrol(s32 arg0, s32 arg1)
{
    s32 ret;

    ret = arg0;
    switch (arg1) {
        case 0:
            if (rand_percentChance(0.1999969482f)) {
                return 0;
            }
            break;
        case 1:
            if (rand_percentChance(0.2249908447f)) {
                return 0;
            }
            break;
        case 2:
            if (rand_percentChance(0.3299865723f)) {
                return 0;
            }
            break;
    }
    while (ret == arg0) {
        ret = rand_iBounded(1, 4);
    }
    return ret;
}

void func_80803E18_chcollballcontrol(Actor *arg0)
{
    void *mem;
    Actor *a;
    s32 r;

    mem = actor_getAdditionalMem(arg0, 0);
    a = func_80106790(arg0->unk3C);
    r = _sukickball_entrypoint_12(a, arg0->unk6C_0);
    switch (r) {
        case 0:
            break;
        case 2:
            _sukickball_entrypoint_4(arg0->unk6C_0, (f32 *)((u8 *)arg0 + 0x18));
            break;
        case 3:
            func_80803EF4_chcollballcontrol(arg0, func_80803D54_chcollballcontrol(arg0->unk6C_0, ((u8 *)mem)[0x14]));
            break;
        case 1:
            _sukickball_entrypoint_4(func_80803D54_chcollballcontrol(arg0->unk6C_0, ((u8 *)mem)[0x14]), (f32 *)((u8 *)arg0 + 0x18));
            break;
    }
}

void func_80803EF4_chcollballcontrol(Actor *arg0, s32 arg1)
{
    Actor *a;
    Actor *b;

    a = func_80106790(arg0->unk3C);
    if (_sukickball_entrypoint_6(a, arg1)) {
        character_getCoords(arg1, (f32 *)((u8 *)arg0 + 0x18));
    } else {
        b = func_80106790(_sukickball_entrypoint_8(a, arg1));
        ml_vec3f_copy((f32 *)((u8 *)arg0 + 0x18), b->position);
    }
}

f32 func_80102D78(Actor *arg0, f32 *arg1);
s32 func_80102CF4(Actor *arg0, f32 arg1);
void func_80102B2C(Actor *arg0, f32 arg1);

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/collballcontrol/func_80803F70_chcollballcontrol.s")
#else
// NONMATCHING: register numbers only (lbu/ori/sb use t8/t9/t9 vs original t9/t0)
void func_80803F70_chcollballcontrol(Actor *arg0)
{
    Actor *a;

    a = func_80106790(arg0->unk3C);
    if (_sukickball_entrypoint_12(a, arg0->unk6C_0) == 2) {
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
        func_8080324C_chcollballcontrol(arg0, 2);
    }
}
#endif

extern CollBallVec D_808050B4_chcollballcontrol;
s32 func_800F52B8(s32, Unk80132ED0 *);

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/collballcontrol/func_8080405C_chcollballcontrol.s")
#else
// NONMATCHING: stack slot offsets/frame size (0xE0 vs 0xD8) and scratch regs only
void func_8080405C_chcollballcontrol(Actor *arg0)
{
    Actor *s4;
    Actor *s6;
    u8 *mem;
    s32 i;
    f32 *s3;
    f32 f22;
    f32 f20;
    f32 f24;
    f32 spBC[3];
    f32 spA8[3];
    CollBallVec sp9C;
    f32 sp90[3];
    f32 sp80[3];

    s4 = NULL;
    s6 = func_80106790((Unk80132ED0 *)arg0->unk3C);
    mem = actor_getAdditionalMem(s6, 0);
    for (i = 0; i < mem[0x3A]; i++) {
        if (i != arg0->unk6C_0) {
            s3 = arg0->position;
            if (_sukickball_entrypoint_7(s6, i) != 0) {
                s4 = func_80106790((Unk80132ED0 *)_sukickball_entrypoint_8(s6, i));
                spBC[0] = s4->position[0];
                spBC[1] = s4->position[1];
                spBC[2] = s4->position[2];
            } else {
                character_getCoords(i, spBC);
            }
            if (position_isWithinRangeOf(s3, 90.0f, spBC) != 0) {
                f22 = ml_vec3f_magnitude((f32 *)((u8 *)arg0 + 0x28));
                if (_sukickball_entrypoint_6(s6, i) != 0) {
                    func_800F5D70(i, spA8);
                    f20 = ml_vec3f_magnitude(spA8);
                    f24 = time_getDelta() * f20;
                } else {
                    f20 = ml_vec3f_magnitude((f32 *)((u8 *)s4 + 0x28));
                    f24 = time_getDelta() * f20;
                }
                if (f24 <= f22) {
                    if (_sukickball_entrypoint_6(s6, i) != 0) {
                        _sukickball_entrypoint_13(s3, spBC, 60.0f);
                        func_800F8294(i, spBC);
                        if (arg0->unk70_10 == 8) {
                            sp9C = D_808050B4_chcollballcontrol;
                            character_getCoords(i, sp90);
                            ml_vec3f_getVecFromYaw(sp9C.v, func_80102D78(arg0, sp90), 150.0f);
                            ml_vec3f_add(sp9C.v, sp90);
                            func_800F7700(i, 3, s3);
                        }
                    } else {
                        _sukickball_entrypoint_13(s3, s4->position, 60.0f);
                        if (arg0->unk70_10 == 8) {
                            *(u8 *)((u8 *)s4 + 0x65) |= 0x10;
                            s4->unk58 = 1.5f;
                            func_8080324C_chcollballcontrol(s4, 0xC);
                            ((CollBallSpin *)s4)->unk24 = ((CollBallSpin *)arg0)->unk24 * 0.75f;
                            s4->unk54 = func_80102D78(arg0, s4->position);
                            ((CollBallSpin *)arg0)->unk24 = ((CollBallSpin *)arg0)->unk24 * 0.5f;
                        }
                    }
                } else {
                    _sukickball_entrypoint_13(spBC, s3, 60.0f);
                    if (rand_f() < 0.5f) {
                        if (_sukickball_entrypoint_12(s6, arg0->unk6C_0) == 0) {
                            func_808032CC_chcollballcontrol(arg0, (s32)spBC);
                        }
                    }
                    if (_sukickball_entrypoint_6(s6, i) != 0) {
                        if (func_800F52B8(i, arg0->unk0) == 2) {
                            character_getCoords(i, sp80);
                            arg0->unk54 = func_800F1DF4(sp80, s3);
                            func_8080324C_chcollballcontrol(arg0, 0xC);
                            ((CollBallSpin *)arg0)->unk24 = f24 * 0.75f / time_getDelta();
                        }
                    }
                    *(u8 *)((u8 *)arg0 + 0x65) |= 0x10;
                    arg0->unk58 = 1.5f;
                }
            }
        }
    }
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/collballcontrol/func_80804420_chcollballcontrol.s")
#else
// NONMATCHING: additional-memory pointer spilled to 36(sp) instead of kept in $s1 (frame 40 vs 32), temp renumbering
void func_80804420_chcollballcontrol(Actor *arg0)
{
    u8 *mem;
    unkfunc_800BCE84 *ctrl;
    s32 v;

    mem = actor_getAdditionalMem(arg0, 0);
    arg0->unk64_31 = 1;
    arg0->scale = 0.5f;
    actor_enableCollision(arg0);
    v = _sukickball_entrypoint_3();
    mem[0x14] = v;
    if ((v & 0xFF) == 4) {
        if (arg0->unk6C_0 < _gcstatusDll_entrypoint_11()) {
            ((CollBallFlags *)arg0)->unk64_29 = 1;
            ((CollBallFlags *)arg0)->unk64_28_27 = arg0->unk6C_0;
        }
    }
    ctrl = func_800BD0DC(2);
    *(unkfunc_800BCE84 **)mem = ctrl;
    func_800BD268(ctrl, arg0->unk6C_0);
    func_800BD28C(*(unkfunc_800BCE84 **)mem, 2);
}
#endif

void func_808044F4_chcollballcontrol(Actor *arg0)
{
    func_800BD09C(*(unkfunc_800BCE84 **)actor_getAdditionalMem(arg0, 0));
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/collballcontrol/func_8080451C_chcollballcontrol.s")
#else
// NONMATCHING: stack slot numbers/frame size, float scratch regs and float-temp spill placement, .rodata vs R_ labels; reads uninitialised sp3C like the original
Actor *func_8080451C_chcollballcontrol(Actor *arg0)
{
    Actor *s0;
    Actor *v3;
    f32 *pos;
    s32 sp3C;
    s32 sp40;
    f32 f2;
    f32 f12;
    f32 f0;

    pos = arg0->position;
    s0 = _subaddiefind_entrypoint_0(pos, 0x1A1, -1, &sp40);
    if (s0 == NULL) {
        s0 = _subaddiefind_entrypoint_0(pos, 0x1A2, -1, &sp40);
        if (s0 == NULL) {
            s0 = _subaddiefind_entrypoint_0(pos, 0x1A3, -1, &sp40);
            if (s0 == NULL) {
                return NULL;
            }
        }
    } else {
        if ((s0->unk70_10 == 2 && func_800F0064(pos, 100.0f, s0->position) == 0) || s0->unk70_10 == 6 ||
            s0->unk70_10 == 4 || s0->unk70_10 == 3) {
            switch (s0->unk70_10) {
            case 2:
                v3 = _subaddiefind_entrypoint_0(pos, 0x1A1, 2, &sp40);
                break;
            case 3:
                v3 = _subaddiefind_entrypoint_0(pos, 0x1A1, 3, &sp40);
                break;
            case 6:
                v3 = _subaddiefind_entrypoint_0(pos, 0x1A1, 6, &sp40);
                break;
            case 4:
                v3 = _subaddiefind_entrypoint_0(pos, 0x1A1, 4, &sp40);
                break;
            default:
                v3 = (Actor *)sp3C;
                break;
            }
            if (v3 != NULL && (v3->unk70_10 == 1 || v3->unk70_10 == 3)) {
                s0 = v3;
            }
        }
    }
    if (s0->unk70_10 == 2) {
        f2 = 0.0f;
        f12 = ml_normalizeAngle_f(s0->unk54 - func_80102D78(arg0, (f32 *)((u8 *)s0 + 0x18)));
        if (f12 < 90.0f) {
            f2 = s0->unk50 * 0.0066666668f;
            f12 = s0->unk54 + 65.0f;
        } else if (270.0f < f12) {
            f2 = s0->unk50 * 0.0066666668f;
            f12 = s0->unk54 - 65.0f;
        } else {
            f0 = s0->unk50;
            if (10.0f < f0) {
                f2 = f0 * 0.0028571428f;
            }
        }
        if (f2 < 25.0f) {
            f2 = 25.0f;
        }
        if (f2 < 30.0f) {
            arg0->unk54 = func_80102D78(arg0, (f32 *)((u8 *)s0 + 0x18));
            if (func_80102CF4(arg0, 45.0f) == 0 && func_80102CF4(arg0, 90.0f) != 0) {
                if (rand_f() < 0.8f) {
                    func_8080324C_chcollballcontrol(arg0, 8);
                }
            }
        }
        func_800EFCD8((f32 *)((u8 *)arg0 + 0x18), f12, f2);
        ml_vec3f_add((f32 *)((u8 *)arg0 + 0x18), s0->position);
        return s0;
    }
    ml_vec3f_copy((f32 *)((u8 *)arg0 + 0x18), s0->position);
    return s0;
}
#endif

extern CollBallVec D_808050C0_chcollballcontrol;
void func_8080405C_chcollballcontrol(Actor *arg0);

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/collballcontrol/func_8080486C_chcollballcontrol.s")
#else
// NONMATCHING: stack frame 64 vs 56 (locals' slots 8 bytes apart); same operations
void func_8080486C_chcollballcontrol(Actor *arg0)
{
    CollBallVec vec;
    Actor *a;
    f32 *p;

    vec = D_808050C0_chcollballcontrol;
    a = func_80106790(arg0->unk3C);
    if (arg0->unk70_10 != 0xA) {
        arg0->unk54 = func_80102D78(arg0, (f32 *)((u8 *)arg0 + 0x18));
        if (func_80102CF4(arg0, 240.0f) == 0) {
            func_80804AA8_chcollballcontrol(arg0);
        } else {
            func_80804A48_chcollballcontrol(arg0);
        }
        if (func_80102CF4(arg0, 16.0f) == 0) {
            func_80102B2C(arg0, 16.0f);
        } else if (func_80102CF4(arg0, 4.0f) == 0) {
            func_80102B2C(arg0, 4.0f);
        }
    } else {
        if (func_80102CF4(arg0, 32.0f) == 0) {
            func_80102B2C(arg0, 32.0f);
        } else if (func_80102CF4(arg0, 16.0f) == 0) {
            func_80102B2C(arg0, 16.0f);
        } else if (func_80102CF4(arg0, 4.0f) == 0) {
            func_80102B2C(arg0, 4.0f);
        }
    }
    if (_sukickball_entrypoint_12(a, arg0->unk6C_0) != 0) {
        if (func_80800070_chcollballcontrol(arg0) < *(f32 *)((u8 *)arg0 + 0x24)) {
            *(f32 *)((u8 *)arg0 + 0x24) = func_80800070_chcollballcontrol(arg0);
        }
    }
    p = (f32 *)((u8 *)arg0 + 0x28);
    func_800EFCD8(p, arg0->rotation[1], *(f32 *)((u8 *)arg0 + 0x24) * time_getDelta());
    ml_vec3f_add(arg0->position, p);
    func_8080405C_chcollballcontrol(arg0);
    arg0->rotation[1] = ml_normalizeAngle_f(arg0->rotation[1]);
}
#endif

void func_80804A48_chcollballcontrol(Actor *arg0)
{
    if (((CollBall_80801920 *)arg0)->unk24 < func_80800040_chcollballcontrol(arg0)) {
        ((CollBall_80801920 *)arg0)->unk24 += func_808000C8_chcollballcontrol(arg0);
    } else {
        ((CollBall_80801920 *)arg0)->unk24 = func_80800040_chcollballcontrol(arg0);
    }
}

void func_80804AA8_chcollballcontrol(Actor *arg0)
{
    if (func_8080009C_chcollballcontrol(arg0) < ((CollBall_80801920 *)arg0)->unk24) {
        ((CollBall_80801920 *)arg0)->unk24 -= func_808000F4_chcollballcontrol();
    }
}

extern ActorData D_808050CC_chcollballcontrol;
ActorData* chcollballcontrol_entrypoint_5()
{
    return &D_808050CC_chcollballcontrol;
}
