#include "common.h"

typedef struct {
    /* 0x00 */ f32 unk0;
    /* 0x04 */ f32 unk4;
    /* 0x08 */ f32 unk8;
    /* 0x0C */ u8 padC[0x10];
    /* 0x1C */ f32 unk1C;
    /* 0x20 */ u8 pad20[0x4];
    /* 0x24 */ s32 unk24;
    /* 0x28 */ f32 unk28;
    /* 0x2C */ f32 unk2C;
    /* 0x30 */ u8 unk30;
    /* 0x31 */ u8 pad31[0x1F];
    /* 0x50 */ s32 unk50;
    /* 0x54 */ u8 pad54[0x10];
    /* 0x64 */ u32 unk64;
    /* 0x68 */ u8 pad68[0x8];
    /* 0x70 */ union {
        u32 unk70;
        struct {
            u16 unk70lo;
            u16 unk72;
        };
    };
    /* 0x74 */ u16 unk74;
    /* 0x76 */ u16 unk76;
} ChBanjoCtrl;

void func_8080025C_chbanjoctrl(ChBanjoCtrl* arg0);
s32 func_808007D8_chbanjoctrl(ChBanjoCtrl* arg0);
void func_80800824_chbanjoctrl(ChBanjoCtrl* arg0, s32 arg1);
void func_8080091C_chbanjoctrl(ChBanjoCtrl* arg0, s32 arg1);
void func_8080102C_chbanjoctrl(ChBanjoCtrl* arg0);
void func_808011F4_chbanjoctrl(ChBanjoCtrl* arg0);
void ml_vec3f_assign_value(f32[3], f32, f32, f32);
void func_800904C8(s32);
u32 character_getActiveIndex(void);

extern ActorData D_80801270_chbanjoctrl;
ActorData* chbanjoctrl_entrypoint_0()
{
    return &D_80801270_chbanjoctrl;
}
s32 map_getCurrent(void);
void func_80101FDC(Actor*, u32);
void func_80800098_chbanjoctrl(ChBanjoCtrl* arg0);

void func_8080000C_chbanjoctrl(ChBanjoCtrl* arg0)
{
    s32 temp = ((Actor*)arg0)->rotation[1];

    if (temp == 3) {
        ((Actor*)arg0)->position[0] = 0.0f;
        ((Actor*)arg0)->position[2] = 0.0f;
        if (map_getCurrent() == 0x12B) {
            ((Actor*)arg0)->unk64_20 = 0;
        } else {
            ((Actor*)arg0)->unk64_20 = 1;
        }
    }
    func_80101FDC((Actor*)arg0, temp);
    func_80800098_chbanjoctrl(arg0);
}

s32 _subaddieDll_entrypoint_1(Actor*);
s32 func_800F69E8();
s32 func_800F6968();
s32 _chbanjoctrl_entrypoint_1();
s32 _chbanjoctrl_entrypoint_2();
void func_80800684_chbanjoctrl(ChBanjoCtrl* arg0, f32 arg1, s32 arg2, s32 arg3);

void func_80800098_chbanjoctrl(ChBanjoCtrl* arg0)
{
    ((Actor*)arg0)->unk70_25 = 0;
    switch (((Actor*)arg0)->unk70_10) {
        case 2:
            _subaddieDll_entrypoint_1((Actor*)arg0);
            break;
        case 4:
            func_80800684_chbanjoctrl(arg0, 3.0f, (s32)func_800F69E8, (s32)_chbanjoctrl_entrypoint_1);
            break;
        case 5:
            func_80800684_chbanjoctrl(arg0, 3.0f, (s32)func_800F6968, (s32)_chbanjoctrl_entrypoint_2);
            break;
    }
}

void func_8080012C_chbanjoctrl(ChBanjoCtrl* arg0)
{
    if (((u32)arg0->unk72 >> 10) == 0xB) {
        func_808011F4_chbanjoctrl(arg0);
    }
}

void func_808003F8_chbanjoctrl(ChBanjoCtrl* arg0);
void func_80800728_chbanjoctrl(ChBanjoCtrl* arg0);
void func_80800ADC_chbanjoctrl(ChBanjoCtrl* arg0);
void func_80800B18_chbanjoctrl(ChBanjoCtrl* arg0);
void func_80800D04_chbanjoctrl(ChBanjoCtrl* arg0);
void func_80800D50_chbanjoctrl(ChBanjoCtrl* arg0);
void func_80800DF8_chbanjoctrl(ChBanjoCtrl* arg0);
void func_808010FC_chbanjoctrl(ChBanjoCtrl* arg0);
void func_80801088_chbanjoctrl(ChBanjoCtrl* arg0);
s32 func_80090128();
void activePlayer_getCoords(f32*);

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/banjoctrl/func_80800160_chbanjoctrl.s")
#else
// NONMATCHING: jump table label vs .rodata only
void func_80800160_chbanjoctrl(ChBanjoCtrl* arg0) {
    if (func_80090128() == 0) {
        return;
    }
    activePlayer_getCoords(&arg0->unk0 + 6);
    switch ((u32)arg0->unk72 >> 10) {
    case 2:
        func_8080025C_chbanjoctrl(arg0);
        break;
    case 3:
        func_808003F8_chbanjoctrl(arg0);
        break;
    case 4:
    case 5:
        func_80800728_chbanjoctrl(arg0);
        break;
    case 6:
        func_80800ADC_chbanjoctrl(arg0);
        break;
    case 7:
        func_80800B18_chbanjoctrl(arg0);
        break;
    case 8:
        func_80800D04_chbanjoctrl(arg0);
        break;
    case 9:
        func_80800D50_chbanjoctrl(arg0);
        break;
    case 10:
        func_80800DF8_chbanjoctrl(arg0);
        break;
    case 11:
        func_808010FC_chbanjoctrl(arg0);
        break;
    case 12:
        func_80801088_chbanjoctrl(arg0);
        break;
    case 1:
    default:
        break;
    }
}
#endif

void func_8080025C_chbanjoctrl(ChBanjoCtrl* arg0)
{
    if (func_808007D8_chbanjoctrl(arg0) != 0) {
        if (arg0->unk1C < arg0->unk8) {
            func_800904C8(0x91);
        }
    }
}

f32 func_800F2094(f32, f32);

s32 func_808002A4_chbanjoctrl(f32 arg0)
{
    s32 i;

    for (i = 0; i < 360; i += 90) {
        if (func_800F2094(i, arg0) < 6.0f) {
            return 0;
        }
    }
    for (i = 45; i < 360; i += 90) {
        if (func_800F2094(i, arg0) < 7.0f) {
            return 0;
        }
    }
    return 1;
}

f32 func_80800360_chbanjoctrl(f32 arg0)
{
    s32 done = 0;
    f32 step = 1.0f;
    f32 v;

    while (!done) {
        v = arg0 + step;
        if (func_808002A4_chbanjoctrl(v)) {
            return v;
        }
        v = arg0 - step;
        if (func_808002A4_chbanjoctrl(v)) {
            return v;
        }
        step += 2.0f;
    }
    return arg0;
}

extern u8 D_808012B8_chbanjoctrl[];
s32 func_8010CB0C(void*, s32, s32, s32);
s32 character_isStable(s32);
s32 func_800F6478(s32);
f32 func_8010CD28(ChBanjoCtrl*);
void func_800EFCD8(f32*, f32, f32);
s32 func_800F7D90(s32, s32, f32*, s32);
void func_80800544_chbanjoctrl(ChBanjoCtrl* arg0);
void _chhotwaterpoolbits_entrypoint_5(ChBanjoCtrl* arg0, f32 arg1);

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/banjoctrl/func_808003F8_chbanjoctrl.s")
#else
// NONMATCHING: frame 0x40 vs 0x38 (stack slots 8 higher), code otherwise identical
void func_808003F8_chbanjoctrl(ChBanjoCtrl* arg0)
{
    s32 idx;
    f32 sp28[3];

    if (arg0->unk1C <= arg0->unk8 && func_8010CB0C(D_808012B8_chbanjoctrl, 0xC1C, -0x8C, -0xFA)) {
        idx = character_getActiveIndex();
        if (character_isStable(idx) && func_800F6478(idx)) {
            func_800EFCD8(sp28, func_80800360_chbanjoctrl(func_8010CD28(arg0)), 3100.0f);
            sp28[1] = 0.0f;
            if (func_800F7D90(character_getActiveIndex(), 0x52, sp28, 1) == 2) {
                if (((Actor*)arg0)->unk64_20) {
                    func_80800544_chbanjoctrl(arg0);
                } else {
                    _chhotwaterpoolbits_entrypoint_5(arg0, 1.0f);
                }
            }
        }
    }
}
#endif

void _chhotwaterpoolbits_entrypoint_5(ChBanjoCtrl* arg0, f32 arg1);
s32 func_800F7B9C(s32 arg0, u32 arg1);

s32 chbanjoctrl_entrypoint_1(ChBanjoCtrl* arg0)
{
    if (func_800F7B9C(character_getActiveIndex(), 0x51) == 2) {
        _chhotwaterpoolbits_entrypoint_5(arg0, 1.0f);
        return 1;
    }
    return 0;
}

s32 character_getTransform(s32);
void func_800C4AF0(f32*, void*);
void func_800F7620(s32, f32, f32, f32);
extern u8 D_808012C4_chbanjoctrl[];
extern u8 D_808012D4_chbanjoctrl[];
extern u8 D_808012E4_chbanjoctrl[];

void func_80800544_chbanjoctrl(ChBanjoCtrl* arg0)
{
    switch (character_getTransform(character_getActiveIndex())) {
        case 0xB:
            func_800C4AF0(((Actor*)arg0)->position, D_808012C4_chbanjoctrl);
            break;
        case 0xD:
            func_800C4AF0(((Actor*)arg0)->position, D_808012D4_chbanjoctrl);
            break;
        default:
            func_800C4AF0(((Actor*)arg0)->position, D_808012E4_chbanjoctrl);
            break;
    }
    func_800F7620(character_getActiveIndex(), 1.0f, 0.5f, 0.4f);
}

void func_80800544_chbanjoctrl(ChBanjoCtrl* arg0);
s32 func_800F798C(s32 arg0, s32 arg1, s32 arg2);

s32 chbanjoctrl_entrypoint_2(ChBanjoCtrl* arg0)
{
    if (func_800F798C(character_getActiveIndex(), 0xD, 3) != 0) {
        func_80800544_chbanjoctrl(arg0);
        return 1;
    }
    return 0;
}

void func_80800638_chbanjoctrl(ChBanjoCtrl* arg0, s32 arg1)
{
    if (arg1 == 2) {
        if (((s32 (*)(ChBanjoCtrl*))arg0->unk24)(arg0) != 0) {
            arg0->unk28 = arg0->unk2C;
        }
    }
    arg0->unk30 = arg1;
}

void func_80800684_chbanjoctrl(ChBanjoCtrl* arg0, f32 arg1, s32 arg2, s32 arg3)
{
    arg0->unk24 = arg3;
    arg0->unk50 = arg2;
    arg0->unk30 = 1;
    arg0->unk2C = arg1;
    arg0->unk28 = 0.0f;
}

s32 func_800F6DA0(s32 arg0);
s32 func_800F6E40(s32 arg0);
s32 character_includedInTransformMask(s32 characterIndex, u32 mask);

int func_808006A8_chbanjoctrl(ChBanjoCtrl* arg0)
{
    s32 idx = character_getActiveIndex();

    return !func_800F6DA0(idx) && !func_800F6E40(idx) && !character_includedInTransformMask(idx, 0x8000) &&
           ((s32 (*)(s32))arg0->unk50)(idx);
}

s32 timer_reachedZero(f32*);

void func_80800728_chbanjoctrl(ChBanjoCtrl* arg0)
{
    switch (arg0->unk30) {
        case 1:
            if (func_808006A8_chbanjoctrl(arg0)) {
                func_80800638_chbanjoctrl(arg0, 2);
            }
            break;
        case 2:
            timer_reachedZero(&arg0->unk28);
            if (arg0->unk28 == 0.0f) {
                if (func_808006A8_chbanjoctrl(arg0)) {
                    func_80800638_chbanjoctrl(arg0, 2);
                } else {
                    func_80800638_chbanjoctrl(arg0, 1);
                }
            }
            break;
    }
}

s32 func_800CC338(f32*, s32, s32);

s32 func_808007D8_chbanjoctrl(ChBanjoCtrl* arg0)
{
    s32 temp = arg0->unk70 >> 25;

    if (temp == 0) {
        return 1;
    }
    return func_800CC338((f32*)((u8*)arg0 + 0x18), temp - 1, 0) != -1;
}

void func_800F5D70(s32, f32*);
int func_800F6720();

void func_80800824_chbanjoctrl(ChBanjoCtrl* arg0, s32 arg1)
{
    f32 sp24[3];

    func_800F5D70(arg1, sp24);
    if (sp24[1] <= 0.0f && arg0->unk1C <= arg0->unk8 + 200.0f) {
        if (arg0->unk1C <= arg0->unk8) {
            func_8080025C_chbanjoctrl(arg0);
        } else if (func_800F6720(arg1)) {
            func_800F7B9C(character_getActiveIndex(), 0x18);
        }
    }
}

void func_808008D8_chbanjoctrl(ChBanjoCtrl* arg0, f32 arg1, f32 arg2)
{
    ml_vec3f_assign_value((f32*)arg0, arg0->unk0 + arg1, arg0->unk4, arg0->unk8 + arg2);
}

typedef struct {
    u8 pad0[0x18];
    f32 pos[3];
} ChBanjoCtrlPos;

int ml_vec3f_is_not_zero(f32[3]);
void ml_vec3f_set_length(f32 vec[3], f32 target_length);
void ml_getdiff_vec3f(f32*, f32*, f32*);
void ml_vec3f_clear(f32 vec[3]);
s32 func_800F7700(u32, s32, f32*);
void func_800F586C(s32, f32*, f32*);
void func_800F8418(s32, f32*);

void func_8080091C_chbanjoctrl(ChBanjoCtrl* arg0, s32 arg1)
{
    f32 vec[3];
    f32 lo[3];
    f32 hi[3];
    s32 flag;
    f32 diff[3];

    flag = 0;
    ml_vec3f_clear(vec);
    func_800F586C(character_getActiveIndex(), lo, hi);
    lo[0] += 1200.0f;
    hi[0] -= 1200.0f;
    hi[1] -= 1200.0f;
    lo[2] += 1200.0f;
    hi[2] -= 1200.0f;
    if (hi[1] < ((ChBanjoCtrlPos*)arg0)->pos[1]) {
        ((ChBanjoCtrlPos*)arg0)->pos[1] = hi[1];
        flag = 1;
    }
    if (((ChBanjoCtrlPos*)arg0)->pos[0] < lo[0]) {
        ((ChBanjoCtrlPos*)arg0)->pos[0] = lo[0];
        func_808008D8_chbanjoctrl((ChBanjoCtrl*)vec, 1.0f, 0.0f);
    } else if (hi[0] < ((ChBanjoCtrlPos*)arg0)->pos[0]) {
        ((ChBanjoCtrlPos*)arg0)->pos[0] = hi[0];
        func_808008D8_chbanjoctrl((ChBanjoCtrl*)vec, -1.0f, 0.0f);
    }
    if (((ChBanjoCtrlPos*)arg0)->pos[2] < lo[2]) {
        ((ChBanjoCtrlPos*)arg0)->pos[2] = lo[2];
        func_808008D8_chbanjoctrl((ChBanjoCtrl*)vec, 0.0f, 1.0f);
    } else if (hi[2] < ((ChBanjoCtrlPos*)arg0)->pos[2]) {
        ((ChBanjoCtrlPos*)arg0)->pos[2] = hi[2];
        func_808008D8_chbanjoctrl((ChBanjoCtrl*)vec, 0.0f, -1.0f);
    }
    if (ml_vec3f_is_not_zero(vec)) {
        flag = 1;
        if (func_800F6720(arg1)) {
            ml_vec3f_set_length(vec, 100.0f);
            ml_getdiff_vec3f(diff, ((ChBanjoCtrlPos*)arg0)->pos, vec);
            func_800F7700(arg1, 0xA, diff);
        }
    }
    if (flag) {
        func_800F8418(arg1, ((ChBanjoCtrlPos*)arg0)->pos);
    }
}

void func_80800ADC_chbanjoctrl(ChBanjoCtrl* arg0)
{
    s32 idx = character_getActiveIndex();

    func_80800824_chbanjoctrl(arg0, idx);
    func_8080091C_chbanjoctrl(arg0, idx);
}

f32 mlAbsF(f32);
void func_800F7E3C(s32, s32);
void func_800F7814(s32, f32*);

#define BC_P(a) (((Actor*)(a))->position)
#define BC_Q(a) (((ChBanjoCtrlPos*)(a))->pos)

void func_80800B18_chbanjoctrl(ChBanjoCtrl* arg0)
{
    f32 r;
    s32 idx;
    f32 vec[3];
    s32 pad;
    f32 dx;
    f32 dz;

    r = ((Actor*)arg0)->unk74_7;
    idx = character_getActiveIndex();
    if (character_getTransform(idx) == 1) {
        return;
    }
    if (BC_Q(arg0)[0] < BC_P(arg0)[0] - r || BC_P(arg0)[0] + r <= BC_Q(arg0)[0] ||
        BC_Q(arg0)[1] < BC_P(arg0)[1] - r || BC_P(arg0)[1] + r - 100.0f <= BC_Q(arg0)[1] ||
        BC_Q(arg0)[2] < BC_P(arg0)[2] - r || BC_P(arg0)[2] + r <= BC_Q(arg0)[2]) {
        return;
    }
    func_800F7E3C(idx, 0);
    ml_vec3f_assign_value(vec, BC_Q(arg0)[0], BC_P(arg0)[1] + r, BC_Q(arg0)[2]);
    dx = BC_P(arg0)[0] + r - vec[0];
    if (r < dx) {
        dx -= r + r;
    }
    dz = BC_P(arg0)[2] + r - vec[2];
    if (r < dz) {
        dz -= r + r;
    }
    if (mlAbsF(dx) < mlAbsF(dz)) {
        vec[0] += dx;
    } else {
        vec[2] += dz;
    }
    func_800F7814(idx, vec);
}

void func_800F8418(s32, f32*);

void func_80800D04_chbanjoctrl(ChBanjoCtrl* arg0)
{
    if (arg0->unk8 < arg0->unk1C) {
        arg0->unk1C = arg0->unk8;
        func_800F8418(character_getActiveIndex(), (f32*)((u8*)arg0 + 0x18));
    }
}

s32 timer_reachedZero_dupe(f32*);
s32 func_800F56AC(s32);
s32 character_isStable(s32);

void func_80800D50_chbanjoctrl(ChBanjoCtrl* arg0)
{
    if (timer_reachedZero_dupe(&((Actor*)arg0)->unk58) &&
        func_800F56AC(character_getActiveIndex()) == 0x19 &&
        !func_800F6DA0(character_getActiveIndex()) &&
        character_isStable(character_getActiveIndex()) &&
        func_800F7B9C(character_getActiveIndex(), 0x51) == 2) {
        ((Actor*)arg0)->unk58 = 3.0f;
    }
}

extern f32 D_808012F4_chbanjoctrl[];
s32 func_8001210C(s32);
s32 func_800F7058(s32);
s32 func_800F6590(s32);
s32 func_800F7018(s32);
s32 func_800F6AA4(s32);
s32 func_800F55D0(s32);
s32 func_800F6438(s32);
s32 func_800C696C(f32*, f32, f32, s32, f32*);
f32 func_800F1DF4(f32[3], f32[3]);
void ml_vec3f_getVecFromYaw(f32[3], f32, f32);

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/banjoctrl/func_80800DF8_chbanjoctrl.s")
#else
// NONMATCHING: stack slot offsets, fadd operand order, yaw reload (lw vs lwc1+mfc1), rodata offsets; same operations
void func_80800DF8_chbanjoctrl(ChBanjoCtrl* arg0)
{
    s32 idx;
    s32 i;
    f32 st[2];
    s32 pad;
    f32 vec[3];
    f32 first;
    f32 angle;

    if (func_8001210C(4) == 0) {
        return;
    }
    idx = character_getActiveIndex();
    if (func_800F7058(idx) == 2 || func_800F6590(idx) || func_800F7018(idx) || func_800F6DA0(idx) ||
        func_800F6E40(idx) || func_800F56AC(idx) != 0x14 || func_800F6AA4(idx) || func_800F55D0(idx) ||
        !func_800F6478(idx) || !func_800F6438(idx)) {
        return;
    }
    if (character_isStable(idx)) {
        first = 0.0f;
        st[1] = 0.0f;
        st[0] = func_800F1DF4(D_808012F4_chbanjoctrl, (f32*)((u8*)arg0 + 0x18));
        for (i = 0; i != 600; i += 100) {
            angle = (f32)i + 3200.0f;
            ml_vec3f_getVecFromYaw(vec, st[0], angle);
            vec[1] = -3000.0f;
            if (func_800C696C(vec, 100.0f, -100.0f, 0, &vec[1])) {
                if (vec[1] > -3020.0f && vec[1] < -2980.0f) {
                    st[1] = angle;
                    if (first == 0.0f) {
                        first = angle;
                    }
                }
            }
        }
        ml_vec3f_getVecFromYaw(vec, st[0], (st[1] + first) * 0.5f);
        vec[1] = -3000.0f;
        func_800F7D90(character_getActiveIndex(), 0x52, vec, 1);
    }
}
#endif

void func_800FECB8(s32);
void func_800FCAE0(s32, s32, s32);
void func_800FCA90(s32);

void func_8080102C_chbanjoctrl(ChBanjoCtrl* arg0)
{
    if (((Actor*)arg0)->unk64_20) {
        func_800FECB8(3);
        func_800FCAE0(0x4A, 0, 0x7D0);
        func_800FCA90(0x4A);
        ((Actor*)arg0)->unk64_20 = 0;
    }
}

int func_800F6720();
void func_800F4F34(s32, f32*, f32, f32);

void func_80801088_chbanjoctrl(ChBanjoCtrl* arg0)
{
    s32 idx = character_getActiveIndex();

    if (func_800F6720(idx) != 0) {
        func_800F4F34(idx, (f32*)((u8*)arg0 + 0x4), 0.0f, (f32)((u32)arg0->unk76 >> 7));
    }
}

void activePlayer_getCoords(f32*);
f32 ml_map_f(f32 value, f32 in_min, f32 in_max, f32 out_min, f32 out_max);
void func_800FC6B0(u32);
s32 func_800FCCD4(s32);
void func_800FEC60(u32);
void func_800FEC1C(f32);

void func_808010FC_chbanjoctrl(ChBanjoCtrl* arg0)
{
    f32 pos[3];
    f32 t;

    activePlayer_getCoords(pos);
    if (arg0->unk8 < pos[1]) {
        if (!((Actor*)arg0)->unk64_20) {
            func_800FEC60(3);
            ((Actor*)arg0)->unk64_20 = 1;
        }
        t = ml_map_f(pos[1] - arg0->unk8, 0.0f, 2000.0f, 1.0f, 0.0f);
        func_800FEC1C(t);
        if (!func_800FCCD4(0x4A)) {
            func_800FC6B0(0x4A);
        }
        func_800FCAE0(0x4A, (1.0f - t) * 20000.0f, 0x7D0);
    } else {
        func_8080102C_chbanjoctrl(arg0);
    }
}

void func_808011F4_chbanjoctrl(ChBanjoCtrl* arg0)
{
    func_8080102C_chbanjoctrl(arg0);
}
