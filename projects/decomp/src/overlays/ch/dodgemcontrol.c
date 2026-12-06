#include "common.h"

typedef struct {
    s32 v[12];
    u8 b[0x92];
    u8 unkC2;
} DodgemCtl;

typedef struct {
    s32 v[4];
} DodgemS32x4;

typedef struct {
    f32 v[12];
} DodgemF32x12;

typedef struct {
    f32 v[4];
} DodgemF32x4;

extern void *actor_getAdditionalMem(Actor *, u32);
extern void func_80801A3C_chdodgemcontrol(Actor *, s32, s32);
extern void func_80801A8C_chdodgemcontrol(Actor *, s32);
extern void func_80800FC4_chdodgemcontrol(Actor *, s32, s32);
extern void func_808000B8_chdodgemcontrol(s32);
extern void func_808026D0_chdodgemcontrol(Actor *);
extern void func_80101CDC(Actor *, f32);
extern Actor *func_8080000C_chdodgemcontrol(Actor *, s32);
extern void func_8080160C_chdodgemcontrol(Actor *);
extern void func_80800CA0_chdodgemcontrol(Actor *);
extern s32 func_800CEB54(s32, f32);
extern s32 func_800CEAD0(s32);
extern void _chscorepoints_entrypoint_2(s32, s32, f32 *, s32);
extern void func_80108B04(Actor *, s32);
extern f32 ml_vec3f_distance_sq(f32 *, f32 *);
extern s32 func_800D211C(s32);
extern f32 func_800F1DF4(f32 *, f32 *);
extern s32 rand_iBounded(s32, s32);
extern void ml_vec3f_clear(f32 *);
extern void func_80103140(Actor *, u32, u16);
extern void func_800904F4(s32, Unk80132ED0 *);
extern void func_8080422C_chdodgemcontrol(Actor *, s32);
extern s32 _subaddiedialog_entrypoint_11(Unk80132ED0 *, u32, u32, f32 *, u32);
extern f32 func_80102D78(Actor *, f32 *);
extern void func_8080372C_chdodgemcontrol(Actor *, f32, f32);
extern void ml_vec3f_getVecFromYaw(f32 *, f32, f32);
extern f32 func_8080460C_chdodgemcontrol(Actor *);
extern f32 func_8080458C_chdodgemcontrol(Actor *);
extern u16 D_80804ED4_chdodgemcontrol[];
extern void func_801032B0(Actor *, s32, s32);
extern s32 func_800C8A98(void);
extern void func_800C8E54(s32, f32, f32);
extern void func_800C8FB0(s32, u32, u32, u32);
extern void func_800C8CB8(s32, f32 *);
extern void _subaddiefade_entrypoint_2(Actor *);
extern void func_800D2770(s32, s32);
extern void func_800D24E8(s32, s32, s32);
extern void func_800D28A0(s32);
extern s32 func_800D2054(s32, s32, s32);
extern s32 _sumultiscore_entrypoint_2(void *, s32 *, s32 *, s32, s32);
extern void func_800FC6B0(u32);
extern void func_808019C4_chdodgemcontrol(Actor *, s32);
extern s32 map_getCurrent(void);
extern s32 collectable_isSpawned(s32, s32);
extern s32 func_800F6438(u32);
extern void func_800F4CEC(s32, u32);
extern s32 _gcstatusDll_entrypoint_11(void);
extern void func_808012C8_chdodgemcontrol(Actor *, s32);
extern void func_808017F0_chdodgemcontrol(Actor *);
extern void func_80801344_chdodgemcontrol(Actor *);
extern s32 D_80804D00_chdodgemcontrol[];
extern s32 func_800F0064(f32 *, f32, f32 *);
extern f32 ml_vec3f_magnitude(f32 *);
extern void ml_vec3f_set_length(f32 *, f32);
extern void ml_getdiff_vec3f(f32 *, f32 *, f32 *);
extern void ml_vec3f_sum(f32 *, f32 *, f32 *);
typedef struct {
    f32 v[3];
} DodgemF32x3;
extern DodgemF32x3 D_80804E0C_chdodgemcontrol;
extern DodgemF32x3 D_80804FA0_chdodgemcontrol;
extern void *func_80104248(Actor *);
extern void anctrl_setIndex(void *, s32);
extern void ml_vec3f_copy(f32[3], f32[3]);
extern void ml_vec3f_assign_value(f32[3], f32, f32, f32);
extern void ml_vec3f_add(f32[3], f32[3]);
extern void func_800EF934(f32[3], f32[3], f32);
extern void func_800906B0(f32[3]);
extern void func_800906DC(f32[3]);
extern f32 rand_f(void);
extern f32 rand_fBounded(f32, f32);
extern void func_80101FDC(Actor *, u32);
extern void anctrl_setPlaybackType(void *, s32);
extern s32 func_800D395C();
extern void _chintrotext_entrypoint_1(s32, s32, s32, s32);
extern void _chintrotext_entrypoint_2(s32);
extern void func_80018820(s32, f32, f32);
extern s32 func_800B53A4(s32);
extern void func_80103DFC(Actor *, f32 *);
extern s32 func_800BABB8(s32, f32 *, f32 *, f32, s32 *);
extern void func_800BA3FC(s32, s32);
extern void func_800BA22C(s32, s32);
extern void _subaddieaudioquick_entrypoint_2(Actor *, f32 *, s32 *);
extern s32 func_801015D0(Actor *);
extern void func_800DF744(s32, s32);
extern void func_800D2748(s32, s32);
extern Actor *func_80106790(Unk80132ED0 *);
extern f32 func_800F1DCC(f32, f32);
extern Actor *func_801084B0(s32, Actor **);
extern s32 func_8080040C_chdodgemcontrol(Actor *, f32 *, s32);
extern void func_8010D930(s32, s32, f32 *, s32 *);
extern s32 flag_getValue(s32);
extern void _capod_entrypoint_14(void);
extern void func_800A54F8(s32);
extern void func_800BF744(s32, s32);
extern void func_8080061C_chdodgemcontrol(Actor *, s32, s32);

extern ActorData D_80804DB4_chdodgemcontrol;
extern s32 D_80804E78_chdodgemcontrol[];
extern s32 D_80804EA4_chdodgemcontrol[];
extern s32 D_80804F64_chdodgemcontrol[];
extern DodgemS32x4 D_80804DFC_chdodgemcontrol;
extern DodgemF32x12 D_80804E28_chdodgemcontrol;
extern DodgemF32x4 D_80804E18_chdodgemcontrol;
extern s32 D_80804D20_chdodgemcontrol[];
extern s32 D_80804D34_chdodgemcontrol[];

ActorData* chdodgemcontrol_entrypoint_0()
{
    return &D_80804DB4_chdodgemcontrol;
}
Actor *func_8080000C_chdodgemcontrol(Actor *arg0, s32 arg1)
{
    return func_80106790(((Unk80132ED0 **)actor_getAdditionalMem(arg0, 0))[arg1]);
}

void func_80800044_chdodgemcontrol(Actor *arg0)
{
    f32 sp24[3];
    f32 sp18[3];

    ml_vec3f_assign_value(sp24, 0.0f, 20.0f, 5.0f);
    func_800EF934(sp24, sp24, arg0->rotation[1]);
    ml_vec3f_add(sp24, arg0->position);
    ml_vec3f_copy(sp18, arg0->rotation);
    func_800906B0(sp24);
    func_800906DC(sp18);
}

void func_808000B8_chdodgemcontrol(s32 arg0)
{
    DodgemS32x4 sp18 = D_80804DFC_chdodgemcontrol;

    func_800904C8(sp18.v[arg0]);
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/dodgemcontrol/func_8080010C_chdodgemcontrol.s")
#else
// NONMATCHING: register allocation (mem/i spilled vs s-regs), constant 1 reg, branch scheduling; .rodata vs R_ label
void func_8080010C_chdodgemcontrol(Actor *arg0)
{
    u8 *mem;
    s32 i;
    s32 j;
    s32 found;
    s32 n;

    mem = (u8 *)actor_getAdditionalMem(arg0, 0);
    switch ((u32)*(u16 *)((u8 *)arg0 + 0x72) >> 10) {
    case 1:
        func_8080160C_chdodgemcontrol(arg0);
        break;
    case 2:
        break;
    case 3:
        func_80801A8C_chdodgemcontrol(arg0, 0);
        if (func_800CEB54(0, 6.0f) == 0) {
            if (func_800CEAD0(0) != 0) {
                func_80800CA0_chdodgemcontrol(arg0);
            }
        }
        found = 0;
        for (i = 0; i < mem[0xC5]; i++) {
            if (mem[0xAC + i] == 0) {
                found = 1;
            } else if (mem[0xAC + i] == 1) {
                n = mem[0xC2];
                for (j = 0; j < n; j++) {
                    if (ml_vec3f_distance_sq(func_8080000C_chdodgemcontrol(arg0, j)->position, (f32 *)(mem + 0x34 + i * 12)) < 22500.0f) {
                        switch ((u32)*(u8 *)((u8 *)arg0 + 0x79) >> 4) {
                        case 0:
                        case 1:
                        case 2:
                            if (j != 0) {
                                mem[0xAC + i] = 3;
                                break;
                            }
                        case 3:
                            _chscorepoints_entrypoint_2(mem[0xB6 + i] + 1, 0, (f32 *)(mem + 0x34 + i * 12), 1);
                            func_80800FC4_chdodgemcontrol(arg0, j, mem[0xB6 + i] + 1);
                            mem[0xAC + i] = 2;
                            break;
                        }
                    }
                }
            }
        }
        if (found != 0) {
            func_80108B04(arg0, -1);
        }
        break;
    case 4:
        func_80801A8C_chdodgemcontrol(arg0, 1);
        break;
    }
}
#endif

s32 func_80800350_chdodgemcontrol(void)
{
    f32 f = rand_f();

    if (f < 0.5f) {
        return 0;
    }
    if (f < 0.8333333135f) {
        return 1;
    }
    return 2;
}

void func_808003B0_chdodgemcontrol(f32 arg0[3])
{
    arg0[0] = rand_fBounded(-645.0f, 645.0f);
    arg0[1] = 0.0f;
    arg0[2] = rand_fBounded(-645.0f, 645.0f);
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/dodgemcontrol/func_8080040C_chdodgemcontrol.s")
#else
// NONMATCHING: float constant comes from .rodata (earlier float functions still pragma'd) and one addu operand order
extern f32 ml_vec3f_distance_sq(f32 *, f32 *);

s32 func_8080040C_chdodgemcontrol(Actor *arg0, f32 *arg1, s32 arg2)
{
    u8 *mem = (u8 *)actor_getAdditionalMem(arg0, 0);
    s32 i;

    for (i = 0; i < mem[0xC5]; i++) {
        if (i != arg2 && mem[0xAC + i] == 1) {
            if (ml_vec3f_distance_sq((f32 *)(mem + 0x34 + i * 12), arg1) < 40000.0f) {
                return 0;
            }
        }
    }
    return 1;
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/dodgemcontrol/func_808004E4_chdodgemcontrol.s")
#else
// NONMATCHING: frame 64 vs 72 (stack slots of mem/sp38/spill 8 bytes off), temp registers, scheduling of a1/move before ml_vec3f_copy
void func_808004E4_chdodgemcontrol(Actor *arg0, s32 arg1)
{
    Actor *spawn;
    u8 *mem;
    f32 sp38[3];

    spawn = func_801084B0(0x37F, &arg0);
    mem = (u8 *)actor_getAdditionalMem(arg0, 0);
    spawn->unk3C = arg0->unk0;
    mem[0xAC + arg1] = 1;
    mem[0xB6 + arg1] = func_80800350_chdodgemcontrol();
    *(u16 *)((u8 *)spawn + 0x6E) = (*(u16 *)((u8 *)spawn + 0x6E) & 0xFE00) | (arg1 & 0x1FF);
    do {
        func_808003B0_chdodgemcontrol(sp38);
    } while (func_8080040C_chdodgemcontrol(arg0, sp38, arg1) == 0);
    ml_vec3f_copy(spawn->position, sp38);
    ml_vec3f_copy((f32 *)(mem + 0x34 + arg1 * 12), spawn->position);
}
#endif

s32 func_808005CC_chdodgemcontrol(s32 arg0)
{
    switch (arg0) {
    case 0:
        return 0x2D;
    case 1:
        return 0x2D;
    case 2:
        return 0x2D;
    case 3:
        return 0x3C;
    }
    return 0;
}

extern void func_800FDC28(s32);

void func_8080061C_chdodgemcontrol(Actor *arg0, s32 arg1, s32 arg2)
{
    arg2 |= 6;
    switch (arg1) {
    case 0x10D9:
    case 0x10DA:
        func_800FC6B0(0x10);
        func_800FDC28(0);
        break;
    case 0x10D4:
    case 0x10D5:
    case 0x10D6:
    case 0x10EC:
    case 0x10EE:
    case 0x10F0:
        func_800FC6B0(0x16);
        func_800FDC28(0);
        break;
    case 0x10D7:
    case 0x10ED:
    case 0x10EF:
    case 0x10F1:
        func_800FC6B0(0x17);
        func_800FDC28(0);
        break;
    case 0x10D8:
    case 0x10DB:
    case 0x10DC:
    case 0x10DD:
    case 0x10DE:
    case 0x10DF:
    case 0x10E0:
    case 0x10E1:
    case 0x10E2:
    case 0x10E3:
    case 0x10E4:
    case 0x10E5:
    case 0x10E6:
    case 0x10E7:
    case 0x10E8:
    case 0x10E9:
    case 0x10EA:
    case 0x10EB:
    default:
        break;
    }
    _subaddiedialog_entrypoint_11(arg0->unk0, arg1, arg2, arg0->position, 0x22);
}

extern void func_800CE8D8(s32, f32, s32);
extern void func_800CE88C(s32, s32);
extern void flag_setValue(s32, s32);
extern u32 _gcgoto_entrypoint_1(u32, u32);
extern void _gcfrontend_entrypoint_10(void);
extern void _gcfrontend_entrypoint_11(void);

void func_808006CC_chdodgemcontrol(Actor *arg0, s32 arg1, s32 arg2)
{
    u8 *mem;

    mem = (u8 *)actor_getAdditionalMem(arg0, 0);
    switch (arg1) {
    case 0x10D9:
    case 0x10DA:
        _gcfrontend_entrypoint_10();
        break;
    case 0x10FC:
        func_8080061C_chdodgemcontrol(arg0, 0x10D3, 0);
        break;
    case 0x10D3:
    case 0x10EB:
        func_800CE8D8(0, func_808005CC_chdodgemcontrol(arg0->unk79_4), func_808005CC_chdodgemcontrol(arg0->unk79_4));
        func_800CE88C(0, 1);
        func_808019C4_chdodgemcontrol(arg0, 0);
        *(u8 *)((u8 *)arg0 + 0x72) = (*(u8 *)((u8 *)arg0 + 0x72) & 0xFF03) | 0xC;
        func_800FDC28(0xC);
        break;
    case 0x10D4:
        flag_setValue(0xA9, 1);
        _gcgoto_entrypoint_1(0xDD, 5);
        break;
    case 0x10D5:
        flag_setValue(0xAA, 1);
        _gcgoto_entrypoint_1(0xDD, 5);
        break;
    case 0x10D6:
        flag_setValue(0xB0, 1);
        _gcgoto_entrypoint_1(0xDD, 5);
        break;
    case 0xCEB:
        if (func_800D395C() != 0) {
            if (arg2 == 1) {
                _gcfrontend_entrypoint_11();
            } else {
                _gcfrontend_entrypoint_10();
            }
        } else if (arg2 == 1) {
            _gcgoto_entrypoint_1(map_getCurrent(), 1);
        } else {
            _gcgoto_entrypoint_1(0xDD, 5);
        }
        break;
    case 0x10D7:
    case 0x10EC:
    case 0x10ED:
    case 0x10EE:
    case 0x10EF:
    case 0x10F0:
    case 0x10F1:
        func_8080061C_chdodgemcontrol(arg0, 0xCEB, 0x40);
        break;
    case 0x10BB:
    case 0x10BC:
    case 0x10BD:
        mem[0xC4] = 1;
    case 0x10BE:
    case 0x10BF:
    case 0x10C0:
    case 0x10C1:
    case 0x10C2:
    case 0x10C3:
    case 0x10C4:
    case 0x10C5:
    case 0x10C6:
    case 0x10C7:
    case 0x10C8:
    case 0x10C9:
    case 0x10CA:
    case 0x10CB:
    case 0x10CC:
    case 0x10CD:
    case 0x10CE:
    case 0x10CF:
    case 0x10D0:
    case 0x10D1:
    case 0x10D2:
    case 0x10D8:
    case 0x10DB:
    case 0x10DC:
    case 0x10DD:
    case 0x10DE:
    case 0x10DF:
    case 0x10E0:
    case 0x10E1:
    case 0x10E2:
    case 0x10E3:
    case 0x10E4:
    case 0x10E5:
    case 0x10E6:
    case 0x10E7:
    case 0x10E8:
    case 0x10E9:
    case 0x10EA:
    case 0x10F2:
    case 0x10F3:
    case 0x10F4:
    case 0x10F5:
    case 0x10F6:
    case 0x10F7:
    case 0x10F8:
    case 0x10F9:
    case 0x10FA:
    case 0x10FB:
    default:
        break;
    }
}

s32 func_808008EC_chdodgemcontrol(Actor *arg0)
{
    switch (arg0->unk79_4) {
    case 0:
        return 0x3C;
    case 1:
        return 0x32;
    case 2:
        return 0x28;
    }
    return 0;
}

extern s32 _capod_entrypoint_17(f32);
extern void _capod_entrypoint_13(Unk80132ED0 *, Unk80132ED0 *, u32, u32);
extern void _subaddiemulti_entrypoint_4(s32);
extern s32 func_800DA9E4(s32, s32);
extern void func_808004E4_chdodgemcontrol(Actor *, s32);
extern Actor *func_80801844_chdodgemcontrol(Actor *);

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/dodgemcontrol/func_80800938_chdodgemcontrol.s")
#else
// NONMATCHING: dead map_getCurrent()==0xDE/0xDF compare dropped, scheduling/branch-likely, .rodata vs jtbl label
s32 func_80800938_chdodgemcontrol(Actor *arg0, s32 arg1, s32 arg2)
{
    u8 *mem;
    s32 i;

    mem = (u8 *)actor_getAdditionalMem(arg0, 0);
    switch (arg1) {
    case 0xB:
        mem[0xC3] = 1;
        return 3;
    case 0xE:
        switch (arg0->unk79_4) {
        case 0:
            if (_capod_entrypoint_17(0.5f) != 0) {
                func_80801A3C_chdodgemcontrol(arg0, 1, 2);
            }
            break;
        case 1:
            if (_capod_entrypoint_17(0.5f) != 0) {
                func_80801A3C_chdodgemcontrol(arg0, 2, 2);
            }
            break;
        case 2:
            if (_capod_entrypoint_17(0.5f) != 0) {
                func_80801A3C_chdodgemcontrol(arg0, 3, 2);
            }
            break;
        }
        return 3;
    case 0x49:
        arg0 = func_80801844_chdodgemcontrol(arg0);
        switch (map_getCurrent()) {
        case 0xDE:
        case 0xDF:
            break;
        }
        switch (arg0->unk79_4) {
        case 0:
        case 1:
        case 2:
            if (func_800DA9E4(arg0->unk79_4 + 0x419, 1) == 0 && func_800D395C() == 0) {
                _capod_entrypoint_13(arg0->unk0, NULL, 1, 0x2020);
                mem[0xC6] = 1;
                break;
            }
            mem[0xC4] = 1;
            mem[0xC3] = 1;
            func_800A54F8(0);
            return 1;
        case 3:
            mem[0xC4] = 1;
            mem[0xC3] = 1;
            _subaddiemulti_entrypoint_4(0);
            return 1;
        default:
            return 1;
        }
        break;
    case 0x2E:
        func_808006CC_chdodgemcontrol(arg0, ((s16 *)&arg2)[0], ((s16 *)&arg2)[1]);
        return 1;
    case 0x30:
        switch (((s16 *)&arg2)[0]) {
        case 0x10FC:
            if (((s16 *)&arg2)[1] == 0) {
                return func_808008EC_chdodgemcontrol(arg0);
            }
            return func_808005CC_chdodgemcontrol(arg0->unk79_4);
        case 0x10D9:
            return mem[0xC1];
        case 0x10D4:
        case 0x10D5:
        case 0x10D6:
        case 0x10EC:
        case 0x10EE:
        case 0x10F0:
            return *(s32 *)(mem + 0x10);
        case 0x10ED:
            return func_800D211C(0x8A);
        case 0x10EF:
            return func_800D211C(0x8B);
        case 0x10F1:
            return func_800D211C(0x8C);
        case 0x10D7:
            return func_808008EC_chdodgemcontrol(arg0);
        case 0x10D8:
        case 0x10DA:
        case 0x10DB:
        case 0x10DC:
        case 0x10DD:
        case 0x10DE:
        case 0x10DF:
        case 0x10E0:
        case 0x10E1:
        case 0x10E2:
        case 0x10E3:
        case 0x10E4:
        case 0x10E5:
        case 0x10E6:
        case 0x10E7:
        case 0x10E8:
        case 0x10E9:
        case 0x10EA:
        case 0x10EB:
        case 0x10F2:
        case 0x10F3:
        case 0x10F4:
        case 0x10F5:
        case 0x10F6:
        case 0x10F7:
        case 0x10F8:
        case 0x10F9:
        case 0x10FA:
        case 0x10FB:
            break;
        }
        break;
    case 0x3D:
        if (arg2 == -1) {
            for (i = 0; i < mem[0xC5]; i++) {
                if (mem[0xAC + i] == 0) {
                    func_808004E4_chdodgemcontrol(arg0, i);
                    return 1;
                }
            }
        }
        return 1;
    default:
        return 0;
    }
    return 1;
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/dodgemcontrol/func_80800CA0_chdodgemcontrol.s")
#else
// NONMATCHING: instruction scheduling, branch-likely delay slots
void func_80800CA0_chdodgemcontrol(Actor *arg0)
{
    DodgemCtl *mem;
    s16 var;
    s32 sp48[4];
    s32 sp38[4];
    s32 r;
    s32 i;

    mem = (DodgemCtl *)actor_getAdditionalMem(arg0, 0);
    *(u8 *)((u8 *)arg0 + 0x72) = (*(u8 *)((u8 *)arg0 + 0x72) & 0xFF03) | 0x10;
    func_808019C4_chdodgemcontrol(arg0, 1);
    if (arg0->unk64_19) {
        switch (arg0->unk79_4) {
        case 0:
            if (func_800D2054(0, 0x8A, mem->v[4]) == 1) {
                var = 0x10EC;
            } else {
                var = 0x10ED;
            }
            func_8080061C_chdodgemcontrol(arg0, var, 0);
            break;
        case 1:
            if (func_800D2054(0, 0x8B, mem->v[4]) == 1) {
                var = 0x10EE;
            } else {
                var = 0x10EF;
            }
            func_8080061C_chdodgemcontrol(arg0, var, 0);
            break;
        case 2:
            if (func_800D2054(0, 0x8C, mem->v[4]) == 1) {
                var = 0x10F0;
            } else {
                var = 0x10F1;
            }
            func_8080061C_chdodgemcontrol(arg0, var, 0);
            break;
        }
    } else {
        switch (arg0->unk79_4) {
        case 0:
            r = func_808008EC_chdodgemcontrol(arg0);
            var = 0x10D7;
            if (mem->v[4] >= r) {
                var = 0x10D4;
                func_800D2054(0, 0x8A, mem->v[4]);
            }
            func_8080061C_chdodgemcontrol(arg0, var, 0);
            break;
        case 1:
            r = func_808008EC_chdodgemcontrol(arg0);
            var = 0x10D7;
            if (mem->v[4] >= r) {
                var = 0x10D5;
                func_800D2054(0, 0x8B, mem->v[4]);
            }
            func_8080061C_chdodgemcontrol(arg0, var, 0);
            break;
        case 2:
            r = func_808008EC_chdodgemcontrol(arg0);
            var = 0x10D7;
            if (mem->v[4] >= r) {
                var = 0x10D6;
                func_800D2054(0, 0x8C, mem->v[4]);
            }
            func_8080061C_chdodgemcontrol(arg0, var, 0);
            break;
        case 3:
            r = _sumultiscore_entrypoint_2(&mem->v[4], sp48, sp38, 0, mem->unkC2);
            for (i = 0; i < mem->unkC2; i++) {
                if (sp48[i] == 1) {
                    mem->v[8 + i] = 1;
                } else {
                    mem->v[8 + i] = 0;
                }
            }
            var = 0x10DA;
            if (r != 0) {
                mem->b[0x91] = r;
                var = 0x10D9;
                func_800FC6B0(0x16);
            } else {
                func_800FC6B0(0x17);
            }
            func_8080061C_chdodgemcontrol(arg0, var, 0);
            break;
        }
    }
}
#endif

void func_80800FC4_chdodgemcontrol(Actor *arg0, s32 arg1, s32 arg2)
{
    s32 *mem = (s32 *)actor_getAdditionalMem(arg0, 0);

    if (((u32)*(u16 *)((u8 *)arg0 + 0x72) >> 10) != 3) {
        return;
    }
    if (arg2 < 0) {
        if (mem[arg1 + 4] < -arg2) {
            return;
        }
    }
    mem[arg1 + 4] += arg2;
    if (arg2 > 0) {
        if (arg1 != 0) {
            return;
        }
        func_8010D930(4, 0, arg0->position, D_80804D34_chdodgemcontrol);
    } else {
        if (arg1 != 0) {
            return;
        }
        func_8010D930(5, 0, arg0->position, D_80804D20_chdodgemcontrol);
    }
}

s32 func_80801084_chdodgemcontrol(f32 *arg0, f32 *arg1, f32 arg2)
{
    DodgemF32x3 sp4C;
    f32 sp40[3];
    f32 sp34[3];
    f32 sp30;
    f32 sp2C;

    if (func_800F0064(arg0, arg2, arg1) != 0) {
        sp4C = D_80804E0C_chdodgemcontrol;
        sp30 = arg1[1];
        sp2C = arg0[1];
        ml_vec3f_copy(sp40, arg0);
        ml_vec3f_copy(sp34, arg1);
        if (arg1[0] == arg0[0] && arg1[2] == arg0[2]) {
            arg1[0] += rand_fBounded(-5.0f, 5.0f);
            arg1[2] += rand_fBounded(-5.0f, 5.0f);
        }
        sp4C.v[0] = arg0[0] - arg1[0];
        sp4C.v[1] = arg0[1] - arg1[1];
        sp4C.v[2] = arg0[2] - arg1[2];
        ml_vec3f_set_length(sp4C.v, ml_vec3f_magnitude(sp4C.v) + 5.0f);
        ml_getdiff_vec3f(arg1, sp40, sp4C.v);
        ml_vec3f_sum(arg0, sp34, sp4C.v);
        arg1[1] = sp30;
        arg0[1] = sp2C;
        return 1;
    }
    return 0;
}

f32 func_80801214_chdodgemcontrol(s32 arg0)
{
    DodgemF32x4 sp0 = D_80804E18_chdodgemcontrol;

    return sp0.v[arg0];
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/dodgemcontrol/func_80801258_chdodgemcontrol.s")
#else
// NONMATCHING: code identical; index temp is $t2 where the original reuses $t1
void func_80801258_chdodgemcontrol(s32 arg0, f32 *arg1)
{
    DodgemF32x12 sp18 = D_80804E28_chdodgemcontrol;

    ml_vec3f_copy(arg1, &sp18.v[arg0 * 3]);
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/dodgemcontrol/func_808012C8_chdodgemcontrol.s")
#else
// NONMATCHING: temporary register numbers only, same instructions and order
void func_808012C8_chdodgemcontrol(Actor *arg0, s32 arg1)
{
    if (arg1 != 0 || func_800D395C() != 0) {
        *(u8 *)((u8 *)arg0 + 0x65) |= 8;
        _chintrotext_entrypoint_1(0x18B1, ((u32)*(u8 *)((u8 *)arg0 + 0x79) >> 4) + 0x12, 0, 0);
    } else {
        *(u8 *)((u8 *)arg0 + 0x65) &= 0xFFF7;
        _chintrotext_entrypoint_2(1);
    }
}
#endif

void func_80801344_chdodgemcontrol(Actor *arg0)
{
    switch ((u32)*(u8 *)((u8 *)arg0 + 0x79) >> 4) {
    case 0:
    case 1:
    case 2:
        func_800D2748(0xC3, 0x5B);
        break;
    case 3:
        func_800D2748(0xC3, 0x23);
        break;
    }
    func_800D2748(0xC4, 0x24);
    func_800D2748(0xC5, 0x25);
    func_800D2748(0xC6, 0x26);
}

void func_808013D0_chdodgemcontrol(Actor *arg0)
{
    u8 *mem;
    s32 i;

    mem = (u8 *)actor_getAdditionalMem(arg0, 0);
    if (func_800D211C(0x8A) == 0) {
        func_800D2054(0, 0x8A, 3);
        func_800D2054(0, 0x8B, 3);
        func_800D2054(0, 0x8C, 3);
    }
    switch (map_getCurrent()) {
    case 0xDE:
        arg0->unk79_4 = 0;
        mem[0xC5] = 3;
        func_808012C8_chdodgemcontrol(arg0, flag_getValue(0xAC));
        mem[0xC2] = D_80804D00_chdodgemcontrol[arg0->unk79_4];
        break;
    case 0xDF:
        arg0->unk79_4 = 1;
        mem[0xC5] = 3;
        func_808012C8_chdodgemcontrol(arg0, flag_getValue(0xAD));
        mem[0xC2] = D_80804D00_chdodgemcontrol[arg0->unk79_4];
        break;
    case 0xE0:
        arg0->unk79_4 = 2;
        mem[0xC5] = 3;
        func_808012C8_chdodgemcontrol(arg0, collectable_isSpawned(0x16, 1));
        mem[0xC2] = D_80804D00_chdodgemcontrol[arg0->unk79_4];
        break;
    case 0x186:
        for (i = 0; i != 8; i++) {
            if (func_800F6438(i) != 0) {
                func_800F4CEC(i, 0);
            }
        }
        arg0->unk79_4 = 3;
        mem[0xC2] = _gcstatusDll_entrypoint_11();
        mem[0xC5] = 3;
        break;
    }
    if (mem[0xC5] >= 0xB) {
        mem[0xC5] = 0xA;
    }
    mem[0xC3] = 0;
    func_808017F0_chdodgemcontrol(arg0);
    func_800BF744(1, 1);
    func_80801344_chdodgemcontrol(arg0);
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/dodgemcontrol/func_808015E8_chdodgemcontrol.s")
#else
// NONMATCHING: the original only reads unk79_4 and branches over empty bodies (no side effects), and IDO folds the empty test away
void func_808015E8_chdodgemcontrol(Actor *arg0)
{
}
#endif

extern s32 flag_getValue(s32);
extern void _capod_entrypoint_14(void);
extern void func_800A54F8(s32);
extern void func_800BF744(s32, s32);
extern void func_8080061C_chdodgemcontrol(Actor *, s32, s32);

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/dodgemcontrol/func_8080160C_chdodgemcontrol.s")
#else
// NONMATCHING: original has a dead "b next" before li a1,0x10FC
void func_8080160C_chdodgemcontrol(Actor *arg0)
{
    u8 *mem = (u8 *)actor_getAdditionalMem(arg0, 0);
    s32 i;
    s32 msg;

    if (flag_getValue(0x6AD) != 0) {
        return;
    }
    for (i = 0; i < mem[0xC2]; i++) {
        if (mem[0x30 + i] == 0) {
            return;
        }
    }
    if (mem[0xC3] == 0) {
        return;
    }
    if (mem[0xC4] == 0) {
        return;
    }
    if (mem[0xC6] != 0) {
        _capod_entrypoint_14();
    }
    switch ((u32)*(u8 *)((u8 *)arg0 + 0x79) >> 4) {
    case 0:
    case 1:
    case 2:
        func_800A54F8(0);
        break;
    case 3:
        break;
    }
    func_800BF744(1, 0);
    if (((u32)*(u8 *)((u8 *)arg0 + 0x79) >> 4) == 3) {
        msg = 0x10EB;
    } else {
        msg = 0x10D3;
        if (arg0->unk64_19 == 0) {
            msg = 0x10FC;
        }
    }
    func_8080061C_chdodgemcontrol(arg0, msg, 0);
    *(u8 *)((u8 *)arg0 + 0x72) = (*(u8 *)((u8 *)arg0 + 0x72) & 0xFF03) | 8;
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/dodgemcontrol/func_80801744_chdodgemcontrol.s")
#else
// NONMATCHING: register numbers only, identical instruction sequence
void func_80801744_chdodgemcontrol(Actor *arg0, Actor *arg1)
{
    switch (arg0->unk79_4) {
    case 0:
    case 1:
    case 2:
        switch (arg1->unk6C_0) {
        case 0:
            *(u8 *)((u8 *)arg1 + 0x64) |= 0x20;
            *(u8 *)((u8 *)arg1 + 0x64) &= 0xE7;
            break;
        case 1:
            *(u8 *)((u8 *)arg1 + 0x64) |= 1;
            break;
        }
        break;
    case 3:
        *(u8 *)((u8 *)arg1 + 0x64) &= 0xFFDF;
        *(u8 *)((u8 *)arg1 + 0x64) = (*(u8 *)((u8 *)arg1 + 0x64) & 0xE7) | ((arg1->unk6C_0 << 3) & 0x18);
        break;
    }
}
#endif

void func_808017F0_chdodgemcontrol(Actor *arg0)
{
    DodgemCtl *p = (DodgemCtl *)actor_getAdditionalMem(arg0, 0);
    s32 i;

    for (i = 0; i < p->unkC2; i++) {
        p->b[i] = 0;
        p->v[i] = 0;
    }
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/dodgemcontrol/func_80801844_chdodgemcontrol.s")
#else
// NONMATCHING: mode-shift setup instruction order and register numbers only
extern void func_80801744_chdodgemcontrol(Actor *, Actor *);
extern void func_80801928_chdodgemcontrol(Actor *, s32);
extern void func_80108944(Actor *, Actor *);

Actor *func_80801844_chdodgemcontrol(Actor *arg0)
{
    s32 mode = (u32)*(u8 *)((u8 *)arg0 + 0x79) >> 4;
    Actor **mem = (Actor **)actor_getAdditionalMem(arg0, 0);
    s32 count = *(u8 *)((u8 *)mem + 0xC2);
    s32 i;
    Actor *spawn;

    for (i = 0; i < count; i++) {
        spawn = func_801084B0(0x305, &arg0);
        spawn->unk3C = arg0->unk0;
        mem[i] = spawn->unk0;
        *(u8 *)((u8 *)spawn + 0x79) = (*(u8 *)((u8 *)spawn + 0x79) & 0xFF0F) | ((mode << 4) & 0xF0);
        func_80801928_chdodgemcontrol(arg0, i);
        func_80108944(spawn, arg0);
        func_80801744_chdodgemcontrol(arg0, spawn);
    }
    return arg0;
}
#endif

typedef struct {
    u8 pad0[0x48];
    f32 unk48;
    u8 pad4C[0x54 - 0x4C];
    f32 unk54;
    u8 pad58[0x6E - 0x58];
    u16 unk6E;
} DodgemObj;

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/dodgemcontrol/func_80801928_chdodgemcontrol.s")
#else
// NONMATCHING: temp spilled at sp+0x20 where the original uses sp+0x24, plus temporary register numbers
void func_80801928_chdodgemcontrol(Actor *arg0, s32 arg1)
{
    DodgemCtl *mem = (DodgemCtl *)actor_getAdditionalMem(arg0, 0);
    DodgemObj *obj;
    f32 f;

    obj = (DodgemObj *)func_80106790((Unk80132ED0 *)mem->v[arg1]);
    func_80801258_chdodgemcontrol(arg1, (f32 *)((u8 *)obj + 4));
    f = func_80801214_chdodgemcontrol(arg1);
    obj->unk48 = f;
    obj->unk54 = f;
    obj->unk6E = (obj->unk6E & 0xFE00) | (arg1 & 0x1FF);
    mem->v[arg1 + 4] = 0;
    mem->b[arg1] = 1;
}
#endif

void func_808019C4_chdodgemcontrol(Actor *arg0, s32 arg1)
{
    DodgemCtl *p = (DodgemCtl *)actor_getAdditionalMem(arg0, 0);
    s32 i;

    for (i = 0; i < p->unkC2; i++) {
        func_80801A3C_chdodgemcontrol(arg0, i, arg1);
    }
}

void func_808042A4_chdodgemcontrol(Actor *, s32);

void func_80801A3C_chdodgemcontrol(Actor *arg0, s32 arg1, s32 arg2)
{
    Actor **mem = (Actor **)actor_getAdditionalMem(arg0, 0);

    if (mem[arg1] != NULL) {
        func_808042A4_chdodgemcontrol(mem[arg1], arg2);
    }
}

void func_80801A8C_chdodgemcontrol(Actor *arg0, s32 arg1)
{
    s32 *mem;
    s32 n;
    s32 i;

    mem = (s32 *)actor_getAdditionalMem(arg0, 0);
    switch (arg0->unk79_4) {
    case 0:
    case 1:
    case 2:
        n = 1;
        break;
    case 3:
        n = ((u8 *)mem)[0xC2];
        break;
    }
    for (i = 0; i < n; i++) {
        if (((u8 *)mem)[0xC0] == 0) {
            func_800D2770(i + 0xC3, 0);
        } else {
            func_800D24E8(i + 0xC3, mem[4 + i], 0);
        }
        if (arg1 != 0) {
            if (mem[8 + i] != 0) {
                func_800D28A0(i + 0xC3);
            }
        }
    }
    ((u8 *)mem)[0xC0] = 1;
}

void func_80801B94_chdodgemcontrol(Actor *arg0, s32 arg1)
{
    s32 sp2C;
    f32 sp20[3];

    sp2C = func_800B53A4(0xC);
    func_80103DFC(arg0, sp20);
    func_800BABB8(sp2C, sp20, sp20, 1.0f, D_80804E78_chdodgemcontrol);
    func_800BA3FC(sp2C, arg1);
    func_800BA22C(sp2C, 0xC);
    _subaddieaudioquick_entrypoint_2(arg0, sp20, D_80804EA4_chdodgemcontrol);
}

void _subaddiefade_entrypoint_5(Actor *);

void func_80801C18_chdodgemcontrol(Actor *arg0, s32 arg1, s32 arg2)
{
    func_80102424(arg0, arg2);
    if (arg0->unk70_10 == 3) {
        _subaddiefade_entrypoint_5(arg0);
    }
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/dodgemcontrol/func_80801C60_chdodgemcontrol.s")
#else
// NONMATCHING: frame 0x48 vs 0x50 (a1 base register for the local array stores), dead li a1,7 / li a1,-7 in the switch prologue
typedef struct {
    s32 v[3];
} DodgemS32x3;

extern DodgemS32x3 D_80804EB4_chdodgemcontrol;
extern DodgemS32x3 D_80804EC0_chdodgemcontrol;
extern s16 D_80804ECC_chdodgemcontrol[];
extern void _subaddiefade_entrypoint_6(Actor *, s32);
extern s32 _subaddiefade_entrypoint_0(Actor *);
extern f32 time_getDelta(void);
extern void func_800C8E84(s32, s32 *);

void func_80801C60_chdodgemcontrol(Actor *arg0)
{
    Actor *other;
    u8 *mem;

    other = func_80106790(arg0->unk3C);
    mem = (u8 *)actor_getAdditionalMem(other, 0);
    switch (arg0->unk70_10) {
    case 1:
        _subaddiefade_entrypoint_6(arg0, 7);
        if (_subaddiefade_entrypoint_0(arg0) == 0xFF) {
            func_80801C18_chdodgemcontrol(arg0, (s32)other, 2);
        }
        break;
    case 2:
        if (0.0f < arg0->unk58) {
            arg0->unk58 = arg0->unk58 - time_getDelta();
        } else {
            func_80801C18_chdodgemcontrol(arg0, (s32)other, 3);
        }
        break;
    case 3:
        _subaddiefade_entrypoint_6(arg0, -7);
        break;
    }
    switch (arg0->unk70_10) {
    case 3: {
        DodgemS32x3 v = D_80804EB4_chdodgemcontrol;

        v.v[mem[0xB6 + arg0->unk6C_0]] = _subaddiefade_entrypoint_0(arg0);
        func_800C8E84(*(s32 *)((u8 *)arg0 + 0x50), v.v);
        if (_subaddiefade_entrypoint_0(arg0) == 0) {
            mem[0xAC + arg0->unk6C_0] = 0;
            actor_mark_delete(arg0);
        }
        break;
    }
    case 1: {
        DodgemS32x3 v = D_80804EC0_chdodgemcontrol;

        v.v[mem[0xB6 + arg0->unk6C_0]] = _subaddiefade_entrypoint_0(arg0);
        func_800C8E84(*(s32 *)((u8 *)arg0 + 0x50), v.v);
        break;
    }
    }
    if ((s32)arg0->unk70_10 < 3) {
        switch (mem[0xAC + arg0->unk6C_0]) {
        case 2:
            func_80801B94_chdodgemcontrol(arg0, D_80804ECC_chdodgemcontrol[mem[0xB6 + arg0->unk6C_0]]);
            mem[0xAC + arg0->unk6C_0] = 0;
            actor_mark_delete(arg0);
            break;
        case 3:
            mem[0xAC + arg0->unk6C_0] = 0;
            actor_mark_delete(arg0);
            break;
        }
    }
}
#endif

typedef struct {
    u8 pad0[0x50];
    s32 unk50;
} DodgemLocal50;

void func_80801F00_chdodgemcontrol(DodgemLocal50 *arg0)
{
    if (arg0->unk50 != 0) {
        func_800C8B84(arg0->unk50);
    }
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/dodgemcontrol/func_80801F2C_chdodgemcontrol.s")
#else
// NONMATCHING: stack slot of mem (0x24 vs 0x20), addu operand order, .rodata vs R_ label
void func_80801F2C_chdodgemcontrol(Actor *arg0)
{
    u8 *mem;

    mem = (u8 *)actor_getAdditionalMem(func_80106790(arg0->unk3C), 0);
    arg0->scale = 0.8f;
    func_801032B0(arg0, D_80804ED4_chdodgemcontrol[mem[0xB6 + arg0->unk6C_0]], *(u16 *)((u8 *)arg0->unk0 + 0x16));
    *(s32 *)&arg0->unk50 = func_800C8A98();
    func_800C8E54(*(s32 *)&arg0->unk50, arg0->scale * 500.0f, arg0->scale * 800.0f);
    func_800C8FB0(*(s32 *)&arg0->unk50, 0, 0, 0);
    func_800C8CB8(*(s32 *)&arg0->unk50, arg0->position);
    _subaddiefade_entrypoint_2(arg0);
    switch (arg0->unk6C_0) {
    case 0:
        arg0->unk58 = 6.0f;
        break;
    case 1:
        arg0->unk58 = 5.0f;
        break;
    case 2:
        arg0->unk58 = 4.0f;
        break;
    }
    mem[0xC4] = 0;
    mem[0xC6] = 0;
}
#endif

extern ActorData D_80804EDC_chdodgemcontrol;
ActorData* chdodgemcontrol_entrypoint_1()
{
    return &D_80804EDC_chdodgemcontrol;
}
#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/dodgemcontrol/func_8080207C_chdodgemcontrol.s")
#else
// NONMATCHING: -O0 original: result built in v0 with a branch per arm (dead b tail), mine in v1 plus a tail move v0,v1
s32 func_8080207C_chdodgemcontrol(Actor *arg0, s32 arg1, s32 arg2)
{
    s32 ret;

    if (arg1 == 0x1F) {
        func_801015D0(arg0);
        func_800DF744(3, D_80804F64_chdodgemcontrol[arg0->unk6C_0]);
        func_800DF744(4, D_80804F64_chdodgemcontrol[arg0->unk6C_0]);
        ret = 1;
    } else {
        ret = 0;
    }
    return ret;
}
#endif

typedef struct {
    s32 pad0[7];
    f32 unk1C;
} DodgemMem;

void func_80802104_chdodgemcontrol(Actor *arg0)
{
    DodgemMem *mem = (DodgemMem *)actor_getAdditionalMem(arg0, 0);

    if (mem->unk1C > 0.0f) {
        return;
    }
    mem->unk1C = 1.5f;
    if (arg0->unk6C_0 != 0 && arg0->unk64_29 == 0) {
        return;
    }
    func_80018820(arg0->unk6C_0, 0.5f, 1.0f);
}

extern f32 time_getDelta(void);
extern f32 func_800138D0(f32);
extern f32 mlAbsF(f32);
extern s32 func_80102CF4(Actor *, f32);
extern void func_80102B2C(Actor *, f32);
extern void ml_vec3f_apply_scale(f32 *, f32);
extern f32 func_800F1DCC(f32, f32);
extern f32 func_808046EC_chdodgemcontrol(Actor *);
extern void func_808039B8_chdodgemcontrol(Actor *);
extern void func_80802104_chdodgemcontrol(Actor *);

typedef struct {
    u8 pad0[0x24];
    f32 unk24;
} DodgemAct2180;

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/dodgemcontrol/func_80802180_chdodgemcontrol.s")
#else
// NONMATCHING: stack frame 0xA0 vs 0x90 (local slots shifted), .rodata vs R_ labels for float constants

void func_80802180_chdodgemcontrol(Actor *arg0)
{
    f32 *mem;
    f32 dt;
    f32 sp80;
    f32 sp84;
    f32 diff;
    f32 sp74[3];
    f32 sp68[3];
    f32 sp5C[3];
    f32 sp50[3];
    f32 sp44[3];
    f32 sp38[3];
    f32 sp2C[3];
    f32 *pos;
    f32 *vel;

    mem = (f32 *)actor_getAdditionalMem(arg0, 0);
    dt = time_getDelta();
    diff = func_800F1DCC(arg0->rotation[1], arg0->unk54);
    ((DodgemAct2180 *)arg0)->unk24 *= 0.95f;
    sp84 = mlAbsF(func_800138D0(diff));
    sp80 = func_808046EC_chdodgemcontrol(arg0) * (1.1f - sp84) * dt;
    mem[3] *= 0.8f;
    ml_vec3f_getVecFromYaw(sp74, arg0->rotation[1], -40.0f);
    pos = arg0->position;
    ml_vec3f_add(pos, sp74);
    if (func_80102CF4(arg0, sp80) == 0) {
        func_80102B2C(arg0, sp80);
    }
    arg0->rotation[1] += mem[3];
    ml_vec3f_getVecFromYaw(sp74, arg0->rotation[1], 40.0f);
    ml_vec3f_add(pos, sp74);
    ml_vec3f_getVecFromYaw(sp5C, arg0->rotation[1], 48.75f);
    ml_vec3f_add(sp5C, pos);
    ml_vec3f_getVecFromYaw(sp68, arg0->rotation[1], ((DodgemAct2180 *)arg0)->unk24);
    ml_vec3f_add(sp68, mem);
    if (sp68[0] < 0.0f) {
        sp68[0] = -sp68[0];
    }
    if (sp68[2] < 0.0f) {
        sp68[2] = -sp68[2];
    }
    if (arg0->position[0] < -629.0f) {
        arg0->position[0] = -629.0f;
        ml_vec3f_getVecFromYaw(mem, 90.0f, sp68[0] * 1.25f);
        ((DodgemAct2180 *)arg0)->unk24 = 0.0f;
        func_80802104_chdodgemcontrol(arg0);
    }
    if (sp5C[0] < -655.0f) {
        sp5C[0] = -655.0f;
        ml_vec3f_getVecFromYaw(sp50, arg0->rotation[1], 48.75f);
        arg0->position[0] = sp5C[0] - sp50[0];
        ml_vec3f_getVecFromYaw(mem, 90.0f, sp68[0] * 1.25f);
        ((DodgemAct2180 *)arg0)->unk24 = 0.0f;
        func_80802104_chdodgemcontrol(arg0);
    }
    if (629.0f < arg0->position[0]) {
        arg0->position[0] = 629.0f;
        ml_vec3f_getVecFromYaw(mem, 270.0f, sp68[0] * 1.25f);
        ((DodgemAct2180 *)arg0)->unk24 = 0.0f;
        func_80802104_chdodgemcontrol(arg0);
    }
    if (655.0f < sp5C[0]) {
        sp5C[0] = 655.0f;
        ml_vec3f_getVecFromYaw(sp44, arg0->rotation[1], 48.75f);
        arg0->position[0] = sp5C[0] - sp44[0];
        ml_vec3f_getVecFromYaw(mem, 270.0f, sp68[0] * 1.25f);
        ((DodgemAct2180 *)arg0)->unk24 = 0.0f;
        func_80802104_chdodgemcontrol(arg0);
    }
    if (629.0f < arg0->position[2]) {
        arg0->position[2] = 629.0f;
        ml_vec3f_getVecFromYaw(mem, 180.0f, sp68[2] * 1.25f);
        ((DodgemAct2180 *)arg0)->unk24 = 0.0f;
        func_80802104_chdodgemcontrol(arg0);
    }
    if (655.0f < sp5C[2]) {
        sp5C[2] = 655.0f;
        ml_vec3f_getVecFromYaw(sp38, arg0->rotation[1], 75.0f);
        arg0->position[2] = sp5C[2] - sp38[2];
        ml_vec3f_getVecFromYaw(mem, 180.0f, sp68[2] * 1.25f);
        ((DodgemAct2180 *)arg0)->unk24 = 0.0f;
        func_80802104_chdodgemcontrol(arg0);
    }
    if (arg0->position[2] < -629.0f) {
        arg0->position[2] = -629.0f;
        ml_vec3f_getVecFromYaw(mem, 0.0f, sp68[2] * 1.25f);
        ((DodgemAct2180 *)arg0)->unk24 = 0.0f;
        func_80802104_chdodgemcontrol(arg0);
    }
    if (sp5C[2] < -655.0f) {
        sp5C[2] = -655.0f;
        ml_vec3f_getVecFromYaw(sp2C, arg0->rotation[1], 48.75f);
        arg0->position[2] = sp5C[2] - sp2C[2];
        ml_vec3f_getVecFromYaw(mem, 0.0f, sp68[2] * 1.25f);
        ((DodgemAct2180 *)arg0)->unk24 = 0.0f;
        func_80802104_chdodgemcontrol(arg0);
    }
    vel = (f32 *)((u8 *)arg0 + 0x28);
    ml_vec3f_getVecFromYaw(vel, arg0->rotation[1], ((DodgemAct2180 *)arg0)->unk24);
    ml_vec3f_add(vel, mem);
    ml_vec3f_apply_scale(vel, dt);
    ml_vec3f_add(pos, vel);
    ml_vec3f_apply_scale(mem, 0.7f);
    if (mem[6] != 0.0f) {
        mem[6] -= dt;
    }
    func_808039B8_chdodgemcontrol(arg0);
}
#endif

void func_808026D0_chdodgemcontrol(Actor *arg0)
{
    anctrl_setPlaybackType(func_80104248(arg0), 1);
    func_8008B188(func_80104248(arg0), 1);
    anctrl_start(func_80104248(arg0));
}

void func_808026D0_chdodgemcontrol(Actor *arg0);
void func_80101CDC(Actor *, f32);

void func_80802720_chdodgemcontrol(Actor *arg0)
{
    anctrl_setIndex(func_80104248(arg0), 0x105);
    func_80101CDC(arg0, 10000000);
    func_808026D0_chdodgemcontrol(arg0);
}

void func_80802764_chdodgemcontrol(Actor *arg0)
{
    anctrl_setIndex(func_80104248(arg0), 0x10B);
    func_80101CDC(arg0, 0.9f);
    func_808026D0_chdodgemcontrol(arg0);
    if (arg0->unk64_20) {
        func_808000B8_chdodgemcontrol(0);
    }
}

void func_808027C4_chdodgemcontrol(Actor *arg0)
{
    anctrl_setIndex(func_80104248(arg0), 0x108);
    func_80101CDC(arg0, 0.9f);
    func_808026D0_chdodgemcontrol(arg0);
    if (arg0->unk64_20) {
        func_808000B8_chdodgemcontrol(1);
    }
}

void func_80802824_chdodgemcontrol(Actor *arg0)
{
    anctrl_setIndex(func_80104248(arg0), 0x109);
    func_80101CDC(arg0, 0.9f);
    func_808026D0_chdodgemcontrol(arg0);
    if (arg0->unk64_20) {
        func_808000B8_chdodgemcontrol(2);
    }
}

void func_80802884_chdodgemcontrol(Actor *arg0)
{
    anctrl_setIndex(func_80104248(arg0), 0x10A);
    func_80101CDC(arg0, 0.9f);
    func_808026D0_chdodgemcontrol(arg0);
    if (arg0->unk64_20) {
        func_808000B8_chdodgemcontrol(3);
    }
}

extern s32 func_801022E4(Actor *);
extern s32 func_8008B28C(void *);

void func_808028E4_chdodgemcontrol(Actor *arg0)
{
    f32 f;

    f = func_800F1DCC(arg0->rotation[1], arg0->unk54);
    if (arg0->unk64_20) {
        if (10.0f < f) {
            func_800904C8(0x75);
        } else if (f < -10.0f) {
            func_800904C8(0x76);
        } else {
            func_800904C8(0x74);
        }
        return;
    }
    if (10.0f < f) {
        switch (func_801022E4(arg0)) {
        case 0x105:
            anctrl_setIndex(func_80104248(arg0), 0x106);
            func_80101CDC(arg0, 0.5f);
            anctrl_setPlaybackType(func_80104248(arg0), 1);
            func_8008B188(func_80104248(arg0), 1);
            anctrl_start(func_80104248(arg0));
            break;
        case 0x107:
            if (func_8008B28C(func_80104248(arg0)) != 0) {
                func_8008B188(func_80104248(arg0), 0);
                func_80101CDC(arg0, 3.0f);
            } else if (anctrl_isStopped(func_80104248(arg0)) != 0) {
                func_80802720_chdodgemcontrol(arg0);
            }
            break;
        case 0x108:
        case 0x109:
        case 0x10A:
        case 0x10B:
            if (anctrl_isStopped(func_80104248(arg0)) != 0) {
                func_80802720_chdodgemcontrol(arg0);
            }
            break;
        case 0x106:
        default:
            break;
        }
    } else if (f < -10.0f) {
        switch (func_801022E4(arg0)) {
        case 0x105:
            anctrl_setIndex(func_80104248(arg0), 0x107);
            func_80101CDC(arg0, 0.5f);
            anctrl_setPlaybackType(func_80104248(arg0), 1);
            func_8008B188(func_80104248(arg0), 1);
            anctrl_start(func_80104248(arg0));
            break;
        case 0x106:
            if (func_8008B28C(func_80104248(arg0)) != 0) {
                func_80101CDC(arg0, 3.0f);
                func_8008B188(func_80104248(arg0), 0);
            } else if (anctrl_isStopped(func_80104248(arg0)) != 0) {
                func_80802720_chdodgemcontrol(arg0);
            }
            break;
        case 0x108:
        case 0x109:
        case 0x10A:
        case 0x10B:
            if (anctrl_isStopped(func_80104248(arg0)) != 0) {
                func_80802720_chdodgemcontrol(arg0);
            }
            break;
        case 0x107:
        default:
            break;
        }
    } else {
        switch (func_801022E4(arg0)) {
        case 0x106:
            if (func_8008B28C(func_80104248(arg0)) != 0) {
                func_80101CDC(arg0, 3.0f);
                func_8008B188(func_80104248(arg0), 0);
            } else if (anctrl_isStopped(func_80104248(arg0)) != 0) {
                func_80802720_chdodgemcontrol(arg0);
            }
            break;
        case 0x107:
            if (func_8008B28C(func_80104248(arg0)) != 0) {
                func_80101CDC(arg0, 3.0f);
                func_8008B188(func_80104248(arg0), 0);
            } else if (anctrl_isStopped(func_80104248(arg0)) != 0) {
                func_80802720_chdodgemcontrol(arg0);
            }
            break;
        case 0x108:
        case 0x109:
        case 0x10A:
        case 0x10B:
            if (anctrl_isStopped(func_80104248(arg0)) != 0) {
                func_80802720_chdodgemcontrol(arg0);
            }
            break;
        case 0x105:
        default:
            break;
        }
    }
}

extern f32 ml_mapRangeUnsafe_f(f32, f32, f32, f32, f32);
extern void _subaddieaudioloop_entrypoint_4(Actor *, f32 *, s32, s32 *);
extern void func_800C31DC(s32, f32);
extern void func_800C3058(s32, s32);
extern void func_800C4B70(s32);
extern s32 _subaddiejoy_entrypoint_2(Actor *, s32, f32 *);
extern s32 func_80101E14(Actor *, f32);
extern s32 func_80101E4C(Actor *, s32 *);
extern void func_80802180_chdodgemcontrol(Actor *);
extern void func_8080349C_chdodgemcontrol(Actor *);
extern void func_808037C8_chdodgemcontrol(Actor *);
extern void func_80803200_chdodgemcontrol(Actor *);
extern void func_8080476C_chdodgemcontrol(Actor *);
extern s32 D_80804D10_chdodgemcontrol[];
extern s32 D_80804DA4_chdodgemcontrol[];
extern s32 D_80804D48_chdodgemcontrol[];
extern s32 D_80804D5C_chdodgemcontrol[];
extern s32 D_80804D74_chdodgemcontrol[];
extern s32 D_80804D8C_chdodgemcontrol[];
extern s32 D_80804F74_chdodgemcontrol[];
extern s32 D_80804F84_chdodgemcontrol[];
extern s32 D_80804F94_chdodgemcontrol[];

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/dodgemcontrol/func_80802D04_chdodgemcontrol.s")
#else
// NONMATCHING: stack frame 0x58 vs 0x50 (local slots 4-8 bytes off), .rodata vs R_/jtbl labels
void func_80802D04_chdodgemcontrol(Actor *arg0)
{
    f32 *mem;
    f32 dt;
    f32 sp44;
    f32 sp40;
    s32 sp28;

    mem = (f32 *)actor_getAdditionalMem(arg0, 0);
    dt = time_getDelta();
    if (0.0f <= mem[7]) {
        mem[7] -= dt;
    }
    if (10.0f < ((DodgemAct2180 *)arg0)->unk24) {
        sp44 = ml_mapRangeUnsafe_f(((DodgemAct2180 *)arg0)->unk24, func_8080460C_chdodgemcontrol(arg0) * 0.1f, func_8080460C_chdodgemcontrol(arg0), 2000.0f, 15000.0f);
        _subaddieaudioloop_entrypoint_4(arg0, arg0->position, 1, D_80804D10_chdodgemcontrol);
        func_800C31DC(arg0->unk5F, ml_mapRangeUnsafe_f(((DodgemAct2180 *)arg0)->unk24, func_8080460C_chdodgemcontrol(arg0) * 0.5f, func_8080460C_chdodgemcontrol(arg0), 0.85f, 1.1f));
        sp28 = (s32)sp44;
        func_800C3058(arg0->unk5F, sp28);
        if (rand_f() < 0.01f) {
            func_800C4B70(sp28);
            func_8010D930(8, 0, arg0->position, D_80804DA4_chdodgemcontrol);
        }
    }
    if (arg0->unk64_20) {
        func_80800044_chdodgemcontrol(arg0);
    }
    switch ((u32)*(u16 *)((u8 *)arg0 + 0x72) >> 10) {
    case 4:
        ((DodgemAct2180 *)arg0)->unk24 *= 0.8f;
        break;
    case 3:
        arg0->unk54 = (f32)_subaddiejoy_entrypoint_2(arg0, (s32)arg0->rotation[1], &sp40);
        if (((DodgemAct2180 *)arg0)->unk24 < func_8080460C_chdodgemcontrol(arg0)) {
            ((DodgemAct2180 *)arg0)->unk24 += sp40 * func_8080458C_chdodgemcontrol(arg0);
        }
        func_80802180_chdodgemcontrol(arg0);
        if (!arg0->unk64_29) {
            *(u8 *)((u8 *)arg0 + 0x72) = (*(u8 *)((u8 *)arg0 + 0x72) & 0xFF03) | 8;
        }
        func_808028E4_chdodgemcontrol(arg0);
        break;
    case 2:
        if (arg0->unk64_29) {
            *(u8 *)((u8 *)arg0 + 0x72) = (*(u8 *)((u8 *)arg0 + 0x72) & 0xFF03) | 0xC;
        }
        if (mem[4] <= 0.0f) {
            func_8080476C_chdodgemcontrol(arg0);
            if (((DodgemAct2180 *)arg0)->unk24 < func_8080460C_chdodgemcontrol(arg0)) {
                ((DodgemAct2180 *)arg0)->unk24 += func_8080458C_chdodgemcontrol(arg0);
            }
            if (0.0f < mem[5]) {
                mem[5] -= dt;
            } else {
                arg0->unk50 -= dt;
            }
        } else {
            mem[4] -= dt;
            if (0.0f < mem[5]) {
                mem[5] -= dt;
                if (((DodgemAct2180 *)arg0)->unk24 < func_8080460C_chdodgemcontrol(arg0) * 0.5f) {
                    ((DodgemAct2180 *)arg0)->unk24 += func_8080458C_chdodgemcontrol(arg0);
                }
            } else {
                func_8080349C_chdodgemcontrol(arg0);
                func_808037C8_chdodgemcontrol(arg0);
                func_80803200_chdodgemcontrol(arg0);
            }
        }
        func_80802180_chdodgemcontrol(arg0);
        func_808028E4_chdodgemcontrol(arg0);
        break;
    case 5:
        if (func_80101E14(arg0, 0.7283f) != 0) {
            _subaddieaudioquick_entrypoint_2(arg0, arg0->position, D_80804D48_chdodgemcontrol);
        }
        if (func_80101E4C(arg0, D_80804F74_chdodgemcontrol) != 0) {
            _subaddieaudioquick_entrypoint_2(arg0, arg0->position, D_80804D5C_chdodgemcontrol);
        }
        if (anctrl_isStopped(func_80104248(arg0)) != 0) {
            func_8080422C_chdodgemcontrol(arg0, 4);
        }
        break;
    case 6:
        if (func_80101E4C(arg0, D_80804F84_chdodgemcontrol) != 0) {
            _subaddieaudioquick_entrypoint_2(arg0, arg0->position, D_80804D74_chdodgemcontrol);
        }
        if (anctrl_isStopped(func_80104248(arg0)) != 0) {
            func_8080422C_chdodgemcontrol(arg0, 4);
        }
        break;
    case 7:
        if (func_80101E4C(arg0, D_80804F94_chdodgemcontrol) != 0) {
            _subaddieaudioquick_entrypoint_2(arg0, arg0->position, D_80804D8C_chdodgemcontrol);
        }
        if (func_80101E14(arg0, 0.39f) != 0) {
            _subaddieaudioquick_entrypoint_2(arg0, arg0->position, D_80804D48_chdodgemcontrol);
        }
        if (anctrl_isStopped(func_80104248(arg0)) != 0) {
            func_8080422C_chdodgemcontrol(arg0, 4);
        }
        break;
    }
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/dodgemcontrol/func_80803200_chdodgemcontrol.s")
#else
// NONMATCHING: 325.0f comes from .rodata instead of the late_rodata label R_80804CB8_chdodgemcontrol, and the vec temp is at sp+0x84 not sp+0x80
typedef struct {
    u8 pad0[0xC2];
    u8 unkC2;
} DodgemCtl3200;

typedef struct {
    u8 pad0[0x24];
    f32 unk24;
} DodgemActor3200;

typedef struct {
    u8 pad0[0x10];
    f32 unk10;
    f32 unk14;
} DodgemMem3200;

extern f32 rand_f(void);

void func_80803200_chdodgemcontrol(Actor *arg0)
{
    DodgemMem3200 *mem;
    Actor *other;
    DodgemCtl3200 *oc;
    Actor *o;
    f32 v[3];
    s32 i;

    mem = (DodgemMem3200 *)actor_getAdditionalMem(arg0, 0);
    other = func_80106790(arg0->unk3C);
    oc = (DodgemCtl3200 *)actor_getAdditionalMem(other, 0);
    for (i = 0; i < oc->unkC2; i++) {
        if (i != arg0->unk6C_0) {
            o = func_8080000C_chdodgemcontrol(other, i);
            ml_vec3f_getVecFromYaw(v, arg0->rotation[1] - 145.0f, 325.0f);
            ml_vec3f_add(v, arg0->position);
            if (func_800F0064(v, 110.0f, o->position) != 0) {
                mem->unk10 = 1.0f;
                if (rand_f() < 0.5f) {
                    arg0->unk54 = arg0->rotation[1] - 65.0f;
                } else {
                    arg0->unk54 = arg0->rotation[1] + 65.0f;
                }
                if (((DodgemActor3200 *)arg0)->unk24 < func_8080460C_chdodgemcontrol(arg0)) {
                    ((DodgemActor3200 *)arg0)->unk24 += func_8080458C_chdodgemcontrol(arg0);
                }
                mem->unk14 = 0.25f;
            }
            ml_vec3f_getVecFromYaw(v, arg0->rotation[1] + 145.0f, 325.0f);
            ml_vec3f_add(v, arg0->position);
            if (func_800F0064(v, 110.0f, o->position) != 0) {
                mem->unk10 = 1.0f;
                if (rand_f() < 0.5f) {
                    arg0->unk54 = arg0->rotation[1] - 65.0f;
                } else {
                    arg0->unk54 = arg0->rotation[1] + 65.0f;
                }
                if (((DodgemActor3200 *)arg0)->unk24 < func_8080460C_chdodgemcontrol(arg0)) {
                    ((DodgemActor3200 *)arg0)->unk24 += func_8080458C_chdodgemcontrol(arg0);
                }
                mem->unk14 = 0.25f;
            }
        }
    }
}
#endif

typedef struct {
    u8 pad0[0x10];
    f32 unk10;
    f32 unk14;
} DodgemMem10;

typedef struct {
    u8 pad0[0x24];
    f32 unk24;
    u8 pad28[0xC];
    f32 unk34;
} DodgemActor34;

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/dodgemcontrol/func_8080349C_chdodgemcontrol.s")
#else
// NONMATCHING: x*2.0f emitted as add.s (same value), float temp regs, vec stack slot 0x84 vs 0x80, .rodata vs R_ label
void func_8080349C_chdodgemcontrol(Actor *arg0)
{
    DodgemMem10 *mem;
    Actor *other;
    u8 *omem;
    Actor *o;
    f32 v[3];
    s32 i;

    mem = (DodgemMem10 *)actor_getAdditionalMem(arg0, 0);
    other = func_80106790(arg0->unk3C);
    omem = (u8 *)actor_getAdditionalMem(other, 0);
    for (i = 0; i < omem[0xC2]; i++) {
        if (i != arg0->unk6C_0) {
            if (0.0f < mem->unk10 || ((DodgemActor34 *)arg0)->unk34 != (f32)i) {
                o = func_8080000C_chdodgemcontrol(other, i);
                ml_vec3f_getVecFromYaw(v, arg0->rotation[1] + 20.0f, 325.0f);
                ml_vec3f_add(v, arg0->position);
                if (func_800F0064(v, 150.0f, o->position) != 0) {
                    mem->unk10 = 1.0f;
                    arg0->unk54 = arg0->rotation[1] - 65.0f;
                    if (func_8080460C_chdodgemcontrol(arg0) * 0.25f < ((DodgemActor34 *)arg0)->unk24) {
                        ((DodgemActor34 *)arg0)->unk24 -= func_8080458C_chdodgemcontrol(arg0) * 2.0f;
                    }
                    mem->unk14 = 0.25f;
                }
                ml_vec3f_getVecFromYaw(v, arg0->rotation[1] - 20.0f, 325.0f);
                ml_vec3f_add(v, arg0->position);
                if (func_800F0064(v, 150.0f, o->position) != 0) {
                    mem->unk10 = 1.0f;
                    arg0->unk54 = arg0->rotation[1] + 65.0f;
                    if (func_8080460C_chdodgemcontrol(arg0) * 0.25f < ((DodgemActor34 *)arg0)->unk24) {
                        ((DodgemActor34 *)arg0)->unk24 -= func_8080458C_chdodgemcontrol(arg0) * 2.0f;
                    }
                    mem->unk14 = 0.25f;
                }
            }
        }
    }
}
#endif

void func_8080372C_chdodgemcontrol(Actor *arg0, f32 arg1, f32 arg2)
{
    f32 f1;
    f32 f2;

    f1 = func_800F1DCC(arg0->rotation[1], arg1);
    f2 = func_800F1DCC(arg0->rotation[1], arg2);
    if (f1 < 0.0f) {
        f1 = -f1;
    }
    if (f2 < 0.0f) {
        f2 = -f2;
    }
    if (f1 < f2) {
        arg0->unk54 = arg1;
    } else {
        arg0->unk54 = arg2;
    }
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/dodgemcontrol/func_808037C8_chdodgemcontrol.s")
#else
// NONMATCHING: frame size 0x60 vs 0x50 and spill slots, one float temp reg (f0 vs f12), .rodata vs R_ label
void func_808037C8_chdodgemcontrol(Actor *arg0)
{
    DodgemMem10 *mem;
    DodgemF32x3 sp3C;
    f32 r;
    f32 lo;
    f32 hi;
    f32 x;
    f32 z;
    f32 yaw;
    f32 a;
    f32 b;

    mem = (DodgemMem10 *)actor_getAdditionalMem(arg0, 0);
    r = rand_fBounded(0.6f, 0.75f);
    lo = 720.0f * r;
    x = arg0->position[0];
    hi = -720.0f * r;
    if (lo < x || x < hi || lo < (z = arg0->position[2]) || z < hi) {
        sp3C = D_80804FA0_chdodgemcontrol;
        yaw = func_80102D78(arg0, sp3C.v);
        a = rand_fBounded(15.0f, 70.0f);
        b = rand_fBounded(15.0f, 70.0f);
        func_8080372C_chdodgemcontrol(arg0, a + yaw, yaw - b);
        if (func_8080460C_chdodgemcontrol(arg0) * 0.5f < ((DodgemActor34 *)arg0)->unk24) {
            ((DodgemActor34 *)arg0)->unk24 -= func_8080458C_chdodgemcontrol(arg0);
        }
        if (((DodgemActor34 *)arg0)->unk24 < func_8080460C_chdodgemcontrol(arg0) * 0.5f) {
            ((DodgemActor34 *)arg0)->unk24 += func_8080458C_chdodgemcontrol(arg0);
        }
        mem->unk14 = 0.25f;
    } else {
        if (((DodgemActor34 *)arg0)->unk24 < func_8080460C_chdodgemcontrol(arg0) * 0.75f) {
            ((DodgemActor34 *)arg0)->unk24 += func_8080458C_chdodgemcontrol(arg0);
        }
    }
}
#endif

extern s32 position_isWithinRangeOf(f32 *, f32, f32 *);

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/dodgemcontrol/func_808039B8_chdodgemcontrol.s")
#else
// NONMATCHING: the original keeps two identity multiplies by 1.0f (folded here), frame 0x108 vs 0x100, constant register scheduling, .rodata vs R_ labels
void func_808039B8_chdodgemcontrol(Actor *arg0)
{
    f32 *mem;
    f32 *omem2;
    u8 *omem;
    Actor *other;
    Actor *o;
    f32 *pos;
    f32 *opos;
    s32 i;
    s32 yawInt;
    f32 yaw;
    f32 ang;
    f32 magSelf;
    f32 spDC[3];
    f32 spD0[3];
    f32 spC4[3];
    f32 spA8[3];
    f32 sp9C[3];
    f32 sp90[3];
    f32 sp84[3];

    mem = (f32 *)actor_getAdditionalMem(arg0, 0);
    other = func_80106790(arg0->unk3C);
    omem = (u8 *)actor_getAdditionalMem(other, 0);
    for (i = 0; i < omem[0xC2]; i++) {
        if (i != arg0->unk6C_0) {
            pos = arg0->position;
            o = func_8080000C_chdodgemcontrol(other, i);
            omem2 = (f32 *)actor_getAdditionalMem(o, 0);
            spDC[0] = o->position[0];
            spDC[1] = o->position[1];
            spDC[2] = o->position[2];
            ml_vec3f_getVecFromYaw(spD0, arg0->rotation[1], 75.0f);
            ml_vec3f_add(spD0, pos);
            ml_vec3f_getVecFromYaw(spC4, o->rotation[1], 48.75f);
            opos = o->position;
            ml_vec3f_add(spC4, opos);
            if (position_isWithinRangeOf(pos, 182.0f, spDC) != 0
                || position_isWithinRangeOf(spD0, 156.0f, spDC) != 0
                || position_isWithinRangeOf(pos, 156.0f, spC4) != 0
                || position_isWithinRangeOf(spD0, 130.0f, spC4) != 0) {
                magSelf = ml_vec3f_magnitude((f32 *)((u8 *)arg0 + 0x28));
                if (i == (s32)((DodgemActor34 *)arg0)->unk34) {
                    arg0->unk50 = 0.0f;
                }
                if (ml_vec3f_magnitude((f32 *)((u8 *)o + 0x28)) <= magSelf) {
                    yawInt = (s32)func_800F1DF4(opos, pos);
                    ang = func_800F1DCC(o->rotation[1], (f32)yawInt);
                    if (mem[6] <= 0.0f) {
                        func_8010D930(1, 0, pos, D_80804D5C_chdodgemcontrol);
                        mem[6] = 1.0f;
                    }
                    if (-45.0f < ang && ang < 45.0f) {
                        func_80802764_chdodgemcontrol(o);
                    }
                    if (ang < -45.0f && -135.0f < ang) {
                        func_80802824_chdodgemcontrol(o);
                    }
                    if (45.0f < ang && ang < 135.0f) {
                        func_80802884_chdodgemcontrol(o);
                    }
                    if (ang < -135.0f || 135.0f < ang) {
                        func_808027C4_chdodgemcontrol(o);
                    }
                    if (((DodgemActor34 *)arg0)->unk24 < 150.0f) {
                        ((DodgemActor34 *)arg0)->unk24 = 150.0f;
                    }
                    yaw = (f32)yawInt;
                    if (arg0->unk6C_0 == 0 && other->unk79_4 != 3) {
                        ((DodgemActor34 *)arg0)->unk24 = ((DodgemActor34 *)arg0)->unk24 * 0.8999939f;
                        ml_vec3f_getVecFromYaw(mem, yaw, ((DodgemActor34 *)arg0)->unk24 * 0.5f);
                    } else {
                        ((DodgemActor34 *)arg0)->unk24 = ((DodgemActor34 *)arg0)->unk24 * 0.699996948f;
                        ml_vec3f_getVecFromYaw(mem, yaw, ((DodgemActor34 *)arg0)->unk24 * 1.0f);
                    }
                    if (i == 0 && other->unk79_4 != 3) {
                        ((DodgemActor34 *)o)->unk24 = ((DodgemActor34 *)o)->unk24 * 0.5f;
                        ml_vec3f_getVecFromYaw(omem2, yaw, -((DodgemActor34 *)arg0)->unk24 * 3.0f);
                    } else {
                        ((DodgemActor34 *)o)->unk24 = ((DodgemActor34 *)o)->unk24 * 0.699996948f;
                        ml_vec3f_getVecFromYaw(omem2, yaw, -((DodgemActor34 *)arg0)->unk24 * 1.0f);
                    }
                    ml_vec3f_getVecFromYaw(sp90, arg0->rotation[1], 48.75f);
                    ml_vec3f_getVecFromYaw(sp84, o->rotation[1], 48.75f);
                    func_80801084_chdodgemcontrol(pos, opos, 170.625f);
                    ml_vec3f_sum(spA8, sp90, pos);
                    func_80801084_chdodgemcontrol(spA8, opos, 170.625f);
                    ml_getdiff_vec3f(pos, spA8, sp90);
                    ml_vec3f_sum(sp9C, sp84, opos);
                    func_80801084_chdodgemcontrol(pos, sp9C, 136.5f);
                    ml_getdiff_vec3f(opos, sp9C, sp84);
                    ml_vec3f_sum(spA8, sp90, pos);
                    ml_vec3f_sum(sp9C, sp84, opos);
                    func_80801084_chdodgemcontrol(spA8, sp9C, 136.5f);
                    ml_getdiff_vec3f(opos, sp9C, sp84);
                    ml_getdiff_vec3f(pos, spA8, sp90);
                    ang = func_800F1DCC(arg0->rotation[1], (f32)(yawInt + 0xB4));
                    if (-45.0f < ang && ang < 45.0f) {
                        func_80802104_chdodgemcontrol(arg0);
                    }
                    if (ang < -45.0f && -135.0f < ang) {
                        func_80802104_chdodgemcontrol(arg0);
                    }
                    if (45.0f < ang && ang < 135.0f) {
                        func_80802104_chdodgemcontrol(arg0);
                    }
                    if (ang < -135.0f || 135.0f < ang) {
                        func_80802104_chdodgemcontrol(arg0);
                    }
                    ang = func_800F1DCC(arg0->rotation[1], yaw);
                    if (-80.0f < ang && ang < 10.0f) {
                        mem[3] = ((DodgemActor34 *)arg0)->unk24 * 0.01f;
                    }
                    if (ang < 80.0f && 10.0f < ang) {
                        mem[3] = ((DodgemActor34 *)arg0)->unk24 * -0.01f;
                    }
                    if (-170.0f < ang && ang < -100.0f) {
                        mem[3] = ((DodgemActor34 *)arg0)->unk24 * -0.01f;
                    }
                    if (ang < 170.0f && 80.0f < ang) {
                        mem[3] = ((DodgemActor34 *)arg0)->unk24 * 0.01f;
                    }
                    ang = func_800F1DCC(o->rotation[1], yaw);
                    if (-80.0f < ang && ang < 10.0f) {
                        omem2[3] = ((DodgemActor34 *)arg0)->unk24 * -0.01f;
                    }
                    if (ang < 80.0f && 10.0f < ang) {
                        omem2[3] = ((DodgemActor34 *)arg0)->unk24 * 0.01f;
                    }
                    if (-170.0f < ang && ang < -100.0f) {
                        omem2[3] = ((DodgemActor34 *)arg0)->unk24 * 0.01f;
                    }
                    if (ang < 170.0f && 80.0f < ang) {
                        omem2[3] = ((DodgemActor34 *)arg0)->unk24 * -0.01f;
                    }
                }
            }
        }
    }
}
#endif

void func_8080422C_chdodgemcontrol(Actor *arg0, s32 arg1)
{
    func_80101FDC(arg0, arg1);
    if ((arg1 == 5) || (arg1 == 6) || (arg1 == 7)) {
        anctrl_setPlaybackType(func_80104248(arg0), 2);
    } else {
        anctrl_setPlaybackType(func_80104248(arg0), 1);
    }
}

void func_808042A4_chdodgemcontrol(Actor *arg0, s32 arg1)
{
    Actor *a;

    a = func_80106790((Unk80132ED0 *)arg0);
    switch (arg1) {
    case 2:
        switch (a->unk6C_0) {
        case 1:
            _subaddiedialog_entrypoint_11(a->unk3C, 0x10BB, 4, a->position, 0x78);
            break;
        case 2:
            _subaddiedialog_entrypoint_11(a->unk3C, 0x10BD, 4, a->position, 0x78);
            break;
        case 3:
            _subaddiedialog_entrypoint_11(a->unk3C, 0x10BC, 4, a->position, 0x78);
            break;
        }
    case 3:
        switch (a->unk6C_0) {
        case 1:
            func_8080422C_chdodgemcontrol(a, 5);
            break;
        case 2:
            func_8080422C_chdodgemcontrol(a, 7);
            break;
        case 3:
            func_8080422C_chdodgemcontrol(a, 6);
            break;
        }
        break;
    case 0:
        func_8080422C_chdodgemcontrol(a, 2);
        break;
    case 1:
        func_8080422C_chdodgemcontrol(a, 4);
        break;
    }
}

void func_8080440C_chdodgemcontrol(Actor *arg0)
{
    DodgemMem10 *mem;

    mem = (DodgemMem10 *)actor_getAdditionalMem(arg0, 0);
    arg0->scale = 0.65f;
    ml_vec3f_clear((f32 *)mem);
    ((f32 *)mem)[3] = 0.0f;
    switch ((u32)*(u8 *)((u8 *)arg0 + 0x79) >> 4) {
    case 0:
    case 1:
    case 2:
        switch (arg0->unk6C_0) {
        case 0:
            func_80103140(arg0, 0x828, *(u16 *)((u8 *)arg0->unk0 + 0x16));
            func_800904F4(0x27, arg0->unk0);
            func_800904C8(0x74);
            arg0->unk64_20 = 1;
            break;
        case 1:
            func_8080422C_chdodgemcontrol(arg0, 5);
            break;
        case 2:
            func_8080422C_chdodgemcontrol(arg0, 7);
            break;
        case 3:
            func_8080422C_chdodgemcontrol(arg0, 6);
            break;
        }
        break;
    case 3:
        if (arg0->unk6C_0 < _gcstatusDll_entrypoint_11()) {
            arg0->unk64_29 = 1;
        }
        break;
    }
}

void func_8080455C_chdodgemcontrol(Actor *arg0)
{
    if (arg0->unk64_20) {
        func_800904C8(0x28);
    }
}

f32 func_8080458C_chdodgemcontrol(Actor *arg0)
{
    switch ((u32)*(u8 *)((u8 *)arg0 + 0x79) >> 4) {
    case 0:
    case 1:
    case 2:
        if (arg0->unk6C_0 == 0) {
            return 60.0f;
        }
        return 50.0f;
    case 3:
        return 60.0f;
    }
    return 0.0f;
}

f32 func_8080460C_chdodgemcontrol(Actor *arg0)
{
    switch ((u32)*(u8 *)((u8 *)arg0 + 0x79) >> 4) {
    case 0:
        if (arg0->unk6C_0 == 0) {
            return 600.0f;
        }
        return 400.0f;
    case 1:
        if (arg0->unk6C_0 == 0) {
            return 600.0f;
        }
        return 500.0f;
    case 2:
        if (arg0->unk6C_0 == 0) {
            return 600.0f;
        }
        return 600.0f;
    case 3:
        return 600.0f;
    }
    return 0.0f;
}

f32 func_808046EC_chdodgemcontrol(Actor *arg0)
{
    switch ((u32)*(u8 *)((u8 *)arg0 + 0x79) >> 4) {
    case 0:
    case 1:
    case 2:
        if (arg0->unk6C_0 == 0) {
            return 800.0f;
        }
        return 600.0f;
    case 3:
        return 600.0f;
    }
    return 0.0f;
}

void func_8080476C_chdodgemcontrol(Actor *arg0)
{
    Actor *other;
    u8 *omem;
    Actor *a;
    Actor *o;
    s32 idx;
    s32 cnt;
    s32 j;
    f32 sp48[3];

    other = func_80106790(arg0->unk3C);
    omem = (u8 *)actor_getAdditionalMem(other, 0);
    if (((u32)*(u8 *)((u8 *)other + 0x79) >> 4) == 3) {
        if (arg0->unk50 <= 0.0f) {
            idx = rand_iBounded(0, omem[0xC5]);
            if (*(omem + idx + 0xAC) == 1) {
                ((DodgemActor34 *)arg0)->unk34 = (f32)idx;
            }
            arg0->unk50 = rand_fBounded(3.0f, 5.0f);
        }
        arg0->unk54 = func_800F1DF4(arg0->position, (f32 *)(omem + 0x34 + (s32)((DodgemActor34 *)arg0)->unk34 * 12));
    } else {
        a = func_8080000C_chdodgemcontrol(other, 0);
        cnt = 0;
        for (j = 1; j < omem[0xC2]; j++) {
            if (j != arg0->unk6C_0) {
                o = func_8080000C_chdodgemcontrol(other, j);
                if (ml_vec3f_distance_sq(o->position, a->position) < 90000.0f) {
                    cnt++;
                }
            }
        }
        if (cnt >= 2) {
            if (arg0->unk50 <= 0.0f) {
                sp48[1] = 0.0f;
                sp48[0] = rand_fBounded(-600.0f, 600.0f);
                sp48[2] = rand_fBounded(-600.0f, 600.0f);
                arg0->unk54 = func_800F1DF4(arg0->position, sp48);
                arg0->unk50 = rand_fBounded(0.5f, 1.5f);
            }
        } else {
            arg0->unk54 = func_800F1DF4(arg0->position, a->position);
        }
    }
}

extern ActorData D_80804FAC_chdodgemcontrol;
ActorData* chdodgemcontrol_entrypoint_2()
{
    return &D_80804FAC_chdodgemcontrol;
}
