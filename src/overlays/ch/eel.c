#include "common.h"

/* ---- prototypes needed by this unit ---- */
void* actor_getAdditionalMem(Actor*, u32);
void ml_vec3f_copy(f32*, f32*);
void ml_vec3f_add(f32*, f32*);
f32 ml_vec3f_distance_sq(f32*, f32*);
void func_800EEC30(f32*, f32, f32, f32);
f32 func_800F1DCC(f32, f32);
int position_isWithinRangeOf(f32*, f32, f32[3]);
s32 func_800CC338(f32*, s32, s32);
void* func_800CC63C(s32, s32);
void func_800C8B84(s32);
void func_800C8CB8(s32, f32*);
s32 func_800C8A98(void);
void func_800C8E54(s32, f32, f32);
void func_800C8FB0(s32, u32, u32, u32);
void func_80102B6C(Actor*, f32);
void func_80102B2C(Actor*, f32);
s32 func_8010B990(Actor*, s32);
void func_800DF744(s32, s32);
void func_800DF5D8(u32, u32, u32, s32);
void func_80101010(f32*);
s32 func_801015D0(Actor*);
s32 activePlayer_getTransformation(void);
void func_800904C8(s32);
void func_80090460(s32, s32);
void _subaddieaudioquick_entrypoint_2(Actor*, f32[3], s32*);
s32 _subaddieaudioloop_entrypoint_4(Actor*, f32*, u32, u32*);
s32 _subaddiejoy_entrypoint_6(Actor*, s32);
f32 rand_f(void);
f32 rand_fBounded(f32, f32);
f32 time_getDelta(void);
s32 actor_disableCollision(Actor*);
s32 actor_enableCollision(Actor*);
u32 actor_getCollision(Actor*);
s32 func_800B53A4(s32);
void func_800DBEFC(s32, s32, f32*);
s32 func_800BABB8(s32, f32*, f32*, f32, s32*);
void func_800BA3FC(s32, s32);
void func_800BA1D0(s32, f32*, f32*, s32);
void func_80800000_cheel(Actor*);
void func_80801200_cheel(Actor*, s32);
void func_80102424(Actor*, s32);

extern s32 D_808015DC_cheel[];
extern s32 D_808015F4_cheel[];
extern s32 D_80801608_cheel[];
extern s32 D_80801638_cheel[];

typedef struct {
    f32 unk0;
    f32 unk4[6][9];
} ChEelGrid;

void func_80800000_cheel(Actor* arg0)
{
    ChEelGrid* mem;
    s32 i;

    mem = actor_getAdditionalMem(arg0, 0);
    for (i = 0; i < 9; i++) {
        mem->unk4[1][i] = 0.0f;
        mem->unk4[0][i] = 0.0f;
        mem->unk4[4][i] = 0.0f;
        mem->unk4[3][i] = 0.0f;
        mem->unk4[2][i] = 0.0f;
        mem->unk4[5][i] = 0.0f;
    }
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/eel/func_808000B4_cheel.s")
#else
// NONMATCHING: only difference is which temp registers hold the two flag bytes (t7/t0 vs t6/t8)
void func_808000B4_cheel(Actor* arg0)
{
    func_80800000_cheel(arg0);
    *(f32*)((u8*)arg0 + 0x34) = 0.0f;
    func_80801200_cheel(arg0, 1);
    ml_vec3f_copy((f32*)((u8*)arg0 + 0x28), arg0->position);
    *(f32*)((u8*)arg0 + 0x24) = arg0->scale * 1000.0f;
    *(u8*)((u8*)arg0 + 0x73) |= 1;
    *(u8*)((u8*)arg0 + 0x64) |= 2;
}
#endif

typedef struct {
    /* 0x00 */ u8 pad0[0xDC];
    /* 0xDC */ s32 unkDC;
} ChEelMem;

void func_80800128_cheel(Actor* arg0)
{
    ChEelMem* mem;

    mem = actor_getAdditionalMem(arg0, 0);
    if (mem->unkDC != 0) {
        func_800C8B84(mem->unkDC);
        mem->unkDC = 0;
    }
}

void func_80800168_cheel(Actor* arg0)
{
    if (arg0->unk64_29) {
        func_80102B6C(arg0, 8.0f);
        func_80102B2C(arg0, 4.0f);
    } else {
        func_80102B6C(arg0, 5.0f);
        func_80102B2C(arg0, 3.0f);
    }
    if ((func_8010B990(arg0, 0x500006) & 0x24) && (arg0->unk70_10 != 2)) {
        func_80801200_cheel(arg0, 2);
    }
}

typedef struct {
    /* 0x72 */ u16 pad0 : 6;
    /* 0x72 */ u16 unk70_4 : 6;
    /* 0x72 */ u16 pad2 : 4;
} ChEelStateBits;

s32 func_8080020C_cheel(Actor* arg0)
{
    f32 sp24[3];
    s32 ret;

    func_800EEC30(sp24, arg0->rotation[0], arg0->rotation[1], 200.0f);
    ml_vec3f_add(sp24, arg0->position);
    ret = func_800CC338(sp24, arg0->unk70_25 - 1, arg0->unk70_4 - 1);
    if (ret != -1) {
        ((ChEelStateBits*)((u8*)arg0 + 0x72))->unk70_4 = ret + 1;
        return 1;
    }
    return 0;
}

s32 func_808002A0_cheel(Actor* arg0)
{
    f32 ang;
    f32 dist;

    dist = func_800F1DCC(arg0->rotation[1], arg0->unk54);
    ang = dist;
    if (dist < 0.0f) {
        ang = -dist;
    }
    if ((ang < 30.0f) || position_isWithinRangeOf((f32*)((u8*)arg0 + 0x18), 200.0f, arg0->position)) {
        return 1;
    }
    return 0;
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/eel/func_8080031C_cheel.s")
#else
// NONMATCHING: stack slots/frame, register picks, branch-likely/delay-slot scheduling, commutative add operand order, jtbl/R_ labels vs .rodata
void func_80800D60_cheel(Actor*);
void func_80801120_cheel(Actor*);
s32 func_8010262C(Unk80132ED0*, u32);
void func_800E0AF0(s32, f32);
void func_800E0AFC(s32, s32, f32, f32, f32, f32);
s32 func_8010C500(Actor*);
void func_8010CE28(Actor*, f32*);
f32 func_800F1DF4(f32*, f32*);
f32 func_800F1828(f32*, f32*);
f32 _subaddiejoy_entrypoint_9(Actor*, f32*, s32);
s32 func_80107070(Actor*, s32);
int rand_percentChance(f32);
void actor_mark_delete(Actor*);
f32 ml_normalizeAngle_f(f32);
s32 func_80101DDC(Actor*);

void func_8080031C_cheel(Actor* arg0)
{
    f32* m;
    f32 dt;
    s32 obj;
    f32 sp50[2];
    f32 sp48[2];
    f32 sp40[2];
    s32 i;
    f32 sf;
    f32 v;

    m = actor_getAdditionalMem(arg0, 0);
    dt = time_getDelta();
    obj = func_8010262C(arg0->unk0, 10);
    if (obj != 0) {
        if (arg0->unk64_20) {
            if (m[0] < 1.0f) {
                m[0] = m[0] + dt;
                if (1.0f < m[0]) {
                    m[0] = 1.0f;
                }
            }
        } else {
            if (0.0f < m[0]) {
                m[0] = m[0] - dt;
                if (m[0] < 0.0f) {
                    m[0] = 0.0f;
                }
            }
        }
        func_800E0AF0(obj, m[0]);
        for (i = 8; i >= 0; i--) {
            m[i + 2] = m[i + 2] + func_800F1DCC(m[i + 1], m[i + 2]) * 0.25f;
            m[i + 29] = m[i + 29] + func_800F1DCC(m[i + 28], m[i + 29]) * 0.25f;
        }
        m[1] = ml_normalizeAngle_f(m[1]);
        m[1] = m[1] + func_800F1DCC(arg0->rotation[1], m[1]) * 0.25f;
        m[10] = func_800F1DCC(m[1], arg0->rotation[1]);
        m[28] = ml_normalizeAngle_f(m[28]);
        m[28] = m[28] + func_800F1DCC(arg0->rotation[0], m[28]) * 0.25f;
        m[37] = -func_800F1DCC(m[28], arg0->rotation[0]);
        for (i = 1; i < 9; i++) {
            m[i + 10] = func_800F1DCC(m[i + 1], m[i]);
            m[i + 37] = -func_800F1DCC(m[i + 28], m[i + 27]);
        }
        for (i = 0; i != 9; i++) {
            m[i + 19] = m[i + 19] + func_800F1DCC(m[i + 10], m[i + 19]) * 0.25f;
            m[i + 46] = m[i + 46] + func_800F1DCC(m[i + 37], m[i + 46]) * 0.25f;
        }
        func_800E0AFC(obj, 3, -1.0f, 0.0f, 0.0f, 0.0f);
        func_800E0AFC(obj, 0x2A, 1.0f, m[46], m[19], 0.0f);
        func_800E0AFC(obj, 0x2B, 1.0f, m[47], m[20], 0.0f);
        func_800E0AFC(obj, 0x2C, 1.0f, m[48], m[21], 0.0f);
        func_800E0AFC(obj, 0x2D, 1.0f, m[49], m[22], 0.0f);
        func_800E0AFC(obj, 0x2E, 1.0f, m[50], m[23], 0.0f);
        func_800E0AFC(obj, 0x2F, 1.0f, m[51], m[24], 0.0f);
        func_800E0AFC(obj, 0x30, 1.0f, m[52], m[25], 0.0f);
        func_800E0AFC(obj, 0x31, 1.0f, m[53], m[26], 0.0f);
        func_800E0AFC(obj, 0x32, 1.0f, m[54], m[27], 0.0f);
    }
    switch (arg0->unk70_10) {
    case 1:
        func_80800168_cheel(arg0);
        if (!func_8080020C_cheel(arg0)) {
            func_80801200_cheel(arg0, 2);
        } else if (func_8010C500(arg0)) {
            func_80801200_cheel(arg0, 3);
        } else {
            sf = arg0->scale;
            v = *(f32*)((u8*)arg0 + 0x24);
            if (1000.0f * sf < v) {
                *(f32*)((u8*)arg0 + 0x24) = v - 10.0f * sf;
            }
        }
        func_80800D60_cheel(arg0);
        if (arg0->unk64_29) {
            v = _subaddiejoy_entrypoint_9(arg0, &arg0->unk54, 3) * 1000.0f * arg0->scale;
            sf = 250.0f * arg0->scale;
            *(f32*)((u8*)arg0 + 0x24) = v;
            if (v < sf) {
                *(f32*)((u8*)arg0 + 0x24) = sf;
            }
        }
        break;
    case 2:
        func_80801120_cheel(arg0);
        arg0->unk54 = func_800F1DF4(&arg0->position[0], (f32*)((u8*)arg0 + 0x18));
        arg0->unk50 = func_800F1828(&arg0->position[0], (f32*)((u8*)arg0 + 0x18));
        func_80800168_cheel(arg0);
        if (func_808002A0_cheel(arg0)) {
            if (func_8080020C_cheel(arg0)) {
                func_80801200_cheel(arg0, 1);
            }
        } else {
            sf = arg0->scale;
            v = *(f32*)((u8*)arg0 + 0x24);
            if (800.0f * sf < v) {
                *(f32*)((u8*)arg0 + 0x24) = v - 30.0f * sf;
            }
        }
        func_80800D60_cheel(arg0);
        break;
    case 3:
        func_8010CE28(arg0, sp50);
        arg0->unk50 = -sp50[0];
        if (arg0->unk64_29) {
            v = _subaddiejoy_entrypoint_9(arg0, &arg0->unk54, 3) * 1000.0f * arg0->scale;
            sf = 250.0f * arg0->scale;
            *(f32*)((u8*)arg0 + 0x24) = v;
            if (v < sf) {
                *(f32*)((u8*)arg0 + 0x24) = sf;
            }
        } else {
            arg0->unk54 = sp50[1];
            if (rand_percentChance(0.05f)) {
                arg0->unk54 = arg0->unk54 + rand_fBounded(-90.0f, 90.0f);
            }
        }
        func_80800168_cheel(arg0);
        if (!func_8010C500(arg0)) {
            func_80801200_cheel(arg0, 1);
        } else if (!func_8080020C_cheel(arg0)) {
            func_80801200_cheel(arg0, 4);
        } else {
            sf = arg0->scale;
            v = *(f32*)((u8*)arg0 + 0x24);
            if (v < 1600.0f * sf) {
                *(f32*)((u8*)arg0 + 0x24) = v + 10.0f * sf;
            }
        }
        func_80800D60_cheel(arg0);
        break;
    case 4:
        func_80801120_cheel(arg0);
        arg0->unk54 = func_800F1DF4(&arg0->position[0], (f32*)((u8*)arg0 + 0x18));
        arg0->unk50 = func_800F1828(&arg0->position[0], (f32*)((u8*)arg0 + 0x18));
        func_80800168_cheel(arg0);
        if (func_808002A0_cheel(arg0)) {
            if (func_8080020C_cheel(arg0)) {
                func_80801200_cheel(arg0, 1);
            }
        } else {
            sf = arg0->scale;
            v = *(f32*)((u8*)arg0 + 0x24);
            if (800.0f * sf < v) {
                *(f32*)((u8*)arg0 + 0x24) = v - 30.0f * sf;
            }
        }
        func_80800D60_cheel(arg0);
        break;
    case 5:
        func_8010CE28(arg0, sp48);
        arg0->unk50 = sp48[0];
        arg0->unk54 = -sp48[1];
        func_80800168_cheel(arg0);
        if (!func_8010C500(arg0)) {
            func_80801200_cheel(arg0, 1);
        } else if (!func_8080020C_cheel(arg0)) {
            func_80801200_cheel(arg0, 2);
        } else {
            sf = arg0->scale;
            v = *(f32*)((u8*)arg0 + 0x24);
            if (v < 1600.0f * sf) {
                *(f32*)((u8*)arg0 + 0x24) = v + 10.0f * sf;
            }
        }
        func_80800D60_cheel(arg0);
        break;
    case 6:
        func_8010CE28(arg0, sp40);
        arg0->unk50 = sp40[0];
        arg0->unk54 = -sp40[1];
        func_80800168_cheel(arg0);
        if (0.0f < arg0->unk58) {
            arg0->unk58 = arg0->unk58 - time_getDelta();
            if (!func_8080020C_cheel(arg0)) {
                func_80801200_cheel(arg0, 7);
            } else {
                sf = arg0->scale;
                v = *(f32*)((u8*)arg0 + 0x24);
                if (v < 1600.0f * sf) {
                    *(f32*)((u8*)arg0 + 0x24) = v + 10.0f * sf;
                }
            }
        } else {
            func_80801200_cheel(arg0, 1);
        }
        break;
    case 7:
        func_80801120_cheel(arg0);
        arg0->unk54 = func_800F1DF4(&arg0->position[0], (f32*)((u8*)arg0 + 0x18));
        arg0->unk50 = func_800F1828(&arg0->position[0], (f32*)((u8*)arg0 + 0x18));
        func_80800168_cheel(arg0);
        if (0.0f < arg0->unk58) {
            arg0->unk58 = arg0->unk58 - time_getDelta();
        } else {
            func_80801200_cheel(arg0, 1);
        }
        sf = arg0->scale;
        v = *(f32*)((u8*)arg0 + 0x24);
        if (800.0f * sf < v) {
            *(f32*)((u8*)arg0 + 0x24) = v - 30.0f * sf;
        }
        if (func_808002A0_cheel(arg0)) {
            if (func_8080020C_cheel(arg0)) {
                func_80801200_cheel(arg0, 6);
            }
        }
        break;
    case 8:
        if (func_80101DDC(arg0)) {
            func_80801200_cheel(arg0, 2);
        }
        break;
    case 9:
        if (func_80101DDC(arg0)) {
            if (!func_80107070(arg0, 2)) {
                actor_mark_delete(arg0);
            }
        }
        break;
    }
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/eel/func_80800D60_cheel.s")
#else
// NONMATCHING: frame 0x58 vs 0x50, stack-slot placement and temp registers differ; float literals land in .rodata not at R_80801518..20
// sp40 is a vec3: func_800DBEFC writes 12 bytes to it
void func_80800D60_cheel(Actor* arg0)
{
    ChEelMem* mem;
    f32* pos;
    f32 sp40[3];
    s32 sp3C;
    s32 sp38;
    s32 sp2C;

    mem = actor_getAdditionalMem(arg0, 0);
    if (actor_getCollision(arg0) != 0) {
        pos = arg0->position;
        _subaddieaudioloop_entrypoint_4(arg0, pos, 1, (u32*)D_808015DC_cheel);
        if (arg0->unk64_29 == 0) {
            if ((rand_f() < 0.5f) && (arg0->unk70_10 != 3)) {
                actor_disableCollision(arg0);
                *(u8*)((u8*)arg0 + 0x65) &= 0xFFF7;
            }
        } else if (_subaddiejoy_entrypoint_6(arg0, 1) == 0) {
            actor_disableCollision(arg0);
            *(u8*)((u8*)arg0 + 0x65) &= 0xFFF7;
        }
        if (actor_getCollision(arg0) == 0) {
            if (mem->unkDC != 0) {
                func_800C8B84(mem->unkDC);
                mem->unkDC = 0;
            }
        } else {
            if (rand_f() < 0.5f) {
                *(u8*)((u8*)arg0 + 0x65) = (*(u8*)((u8*)arg0 + 0x65) & 0xFFF7) | ((arg0->unk64_19 ^ 1) << 3);
            }
            if (arg0->unk58 > -0.15f) {
                arg0->unk58 -= time_getDelta();
            } else {
                arg0->unk58 = rand_fBounded(0.15f, 0.5f);
                if (arg0->unk7C_12) {
                    sp3C = func_800B53A4(4);
                    sp38 = func_800B53A4(4);
                    func_800DBEFC((s32)arg0->unk0->unk4, 4, sp40);
                    sp2C = (s32)&arg0->actorData[4];
                    func_800DBEFC((s32)arg0->unk0->unk4, 5, (f32*)&arg0->actorData[4]);
                    func_800BABB8(sp3C, pos, NULL, 1.0f, D_80801608_cheel);
                    func_800BA3FC(sp3C, 0x9E7);
                    func_800BA1D0(sp3C, pos, (f32*)&arg0->actorData[4], 4);
                    func_800BABB8(sp38, (f32*)sp2C, NULL, 1.0f, D_80801608_cheel);
                    func_800BA3FC(sp38, 0x9E7);
                    func_800BA1D0(sp38, (f32*)sp2C, sp40, 4);
                }
            }
            if (mem->unkDC != 0) {
                if (arg0->unk64_19) {
                    func_800C8FB0(mem->unkDC, 0x60, 0x60, 0x80);
                } else {
                    func_800C8FB0(mem->unkDC, 0x40, 0x40, 0x60);
                }
                func_800C8CB8(mem->unkDC, (f32*)&arg0->actorData[4]);
            }
        }
    } else {
        if (arg0->unk64_29) {
            if (_subaddiejoy_entrypoint_6(arg0, 1) != 0) {
                actor_enableCollision(arg0);
            }
        } else if ((rand_f() < 0.5f) || ((arg0->unk70_10 == 3) && (rand_f() < 0.2f))) {
            actor_enableCollision(arg0);
        }
        if ((actor_getCollision(arg0) != 0) && (mem->unkDC == 0)) {
            mem->unkDC = func_800C8A98();
            func_800C8E54(mem->unkDC, 200.0f, 500.0f);
            func_800C8CB8(mem->unkDC, (f32*)&arg0->actorData[4]);
        }
    }
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/eel/func_80801120_cheel.s")
#else
// NONMATCHING: bc1tl (store in delay slot) vs bc1fl+extra b; flag temp in v0 vs t8
void func_80801120_cheel(Actor* arg0)
{
    f32* node;
    f32 dist;
    s32 b;

    node = func_800CC63C(arg0->unk70_25 - 1, arg0->unk70_4 - 1);
    if (node[1] + (f32)(s16)*((u16*)((u8*)node + 0xE)) <= arg0->position[1]) {
        *(f32*)((u8*)arg0 + 0x1C) = node[1];
    } else if (arg0->position[1] <= node[1] - (f32)(s16)*((u16*)((u8*)node + 0xE))) {
        *(f32*)((u8*)arg0 + 0x1C) = node[1];
    }
    dist = ml_vec3f_distance_sq(arg0->position, node);
    b = 0;
    if (dist == 0.0f) {
        b = 1;
    }
    if ((f32)b < *(f32*)((u8*)node + 0x10)) {
        *(f32*)((u8*)arg0 + 0x18) = node[0];
        *(f32*)((u8*)arg0 + 0x20) = node[2];
    }
}
#endif

void func_80801200_cheel(Actor* arg0, s32 arg1)
{
    arg0->unk64_20 = 1;
    func_80102424(arg0, arg1);
    switch (arg1)
    {
        case 1:
            arg0->unk54 = arg0->rotation[1] + rand_fBounded(-90.0f, 90.0f);
            arg0->unk50 = arg0->rotation[0] + rand_fBounded(-90.0f, 90.0f);
            break;
        case 2:
            func_80801120_cheel(arg0);
            break;
        case 3:
            if (activePlayer_getTransformation() == 0xC)
            {
                arg0->unk70_10 = 5;
            }
            break;
        case 4:
            func_80801120_cheel(arg0);
            break;
        case 8:
            actor_disableCollision(arg0);
            break;
        case 6:
            actor_disableCollision(arg0);
            arg0->unk64_19 = 0;
            break;
        case 9:
        case 10:
        case 11:
        case 12:
            actor_disableCollision(arg0);
            arg0->unk64_20 = 0;
            break;
        case 5:
        case 7:
        default:
            break;
    }
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/eel/func_80801330_cheel.s")
#else
// NONMATCHING: arg0 kept in s0 (frame 0x20) where the original keeps it in a3 and spills it to its home slot around calls
s32 func_80801330_cheel(Actor* arg0, s32 arg1, s32 arg2)
{
    switch (arg1) {
    case 0x97:
        func_80101010((f32*)D_80801638_cheel);
        break;
    case 0x1F:
        func_800DF744(3, arg0->unk64_19);
        if (arg0->unk64_19) {
            func_800DF5D8(0xFF, 0xFF, 0xFF, 0xFF);
        } else {
            func_800DF5D8(0x60, 0x60, 0x60, 0xFF);
        }
        func_801015D0(arg0);
        break;
    case 0x3F:
        if (((Unk80132ED0*)arg2)->unk24_22 == 0x26E) {
            func_80801200_cheel(arg0, 6);
            *(f32*)((u8*)arg0 + 0x58) = 10.0f;
        } else {
            func_80801200_cheel(arg0, 8);
        }
        break;
    case 0x3E:
        if (((Unk80132ED0*)arg2)->unk24_22 == 0) {
            if (activePlayer_getTransformation() == 0xC) {
                func_800904C8(0x54);
            } else {
                func_80090460(0xF, (s32)arg0->unk0);
            }
        }
        break;
    case 0x40:
        _subaddieaudioquick_entrypoint_2(arg0, arg0->position, D_808015F4_cheel);
        func_80801200_cheel(arg0, 9);
        break;
    case 0x8F:
        if (arg2 == 4) {
            func_80800000_cheel(arg0);
        }
        break;
    default:
        return 0;
    }
    return 1;
}
#endif

extern ActorData D_80801644_cheel;
ActorData* cheel_entrypoint_0()
{
    return &D_80801644_cheel;
}
