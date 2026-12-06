#include "ba/snowll.h"
#include "ba/flag.h"


/* called with no arguments in this overlay */
s32 player_getCurrentHealth();
void func_800FC74C(u32);
void func_800FC660(s32);
void func_800959C8(PlayerState*, f32, f32);
void func_8009590C(PlayerState*, f32);
f32 ml_max_f(f32, f32);

typedef struct ba_snowball_state_s {
    u8 pad0[0xC];
    f32 unkC;
    f32 unk10;
    u8 unk14;
    u8 pad15[0x18];
    u8 unk2D;
} BaSnowballState;

void func_800A4D6C(PlayerState*, f32, f32);

/* snowball-specific state, reached through PlayerState offset 0x110 (padding in playerstate.h) */
typedef struct ba_snowball_s {
    u8 pad0[0x8];
    f32 unk8;
    f32 unkC;
    u8 pad10[0xC];
    f32 unk1C;
    u8 pad20[0xC];
    u8 unk2C;
} BaSnowball;

typedef struct ba_snowball_player_s {
    u8 pad0[0x110];
    BaSnowball* unk110;
} BaSnowballPlayer;

extern f32 D_80801020_basnowball[];

s32 basnowball_entrypoint_0() 
{
    return 0x30;
}

void func_80800008_basnowball(PlayerState* arg0, s32 arg1)
{
    BaSnowballState* s = (BaSnowballState*)((BaSnowballPlayer*)arg0)->unk110;

    if (s->unk2D == 2) {
        baflag_clear(arg0, 0x3C);
        func_800FC74C(0x1C);
        s = (BaSnowballState*)((BaSnowballPlayer*)arg0)->unk110;
    }
    s->unk2D = arg1;
    if (arg1 == 2) {
        baflag_set(arg0, 0x3C);
        func_800FC660(0x1C);
    }
}

f32 func_80800084_basnowball(s32 arg0)
{
    return D_80801020_basnowball[arg0];
}

typedef struct ba_snowball_pair_s {
    f32 unk0;
    f32 unk4;
} BaSnowballPair;

extern BaSnowballPair D_80801038_basnowball[];

void func_80800098_basnowball(PlayerState* arg0, s32 arg1, f32* arg2, f32* arg3)
{
    BaSnowballPair* p = &D_80801038_basnowball[arg1];

    *arg2 = p->unk0;
    *arg3 = p->unk4;
}


void func_808000C0_basnowball(PlayerState* arg0)
{
    f32 sp24;
    f32 sp20;

    func_80800098_basnowball(arg0, player_getCurrentHealth(), &sp24, &sp20);
    func_800959C8(arg0, sp24, sp20);
    func_8009590C(arg0, sp24);
}

extern s32 D_80801068_basnowball[];

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ba/snowll/func_80800110_basnowball.s")
#else
// NONMATCHING: register allocation only (lui t8 / sll t7 vs original lui t7 / sll t6)
void func_80800110_basnowball(PlayerState* arg0)
{
    s32 health = player_getCurrentHealth();

    func_800A4D6C(arg0, *(f32*)&D_80801068_basnowball[health * 2], *(f32*)&D_80801068_basnowball[health * 2 + 1]);
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ba/snowll/func_80800150_basnowball.s")
#else
// NONMATCHING: state pointer in $v1 instead of $v0 (register choice only)
void func_80800150_basnowball(PlayerState* arg0, s32 arg1)
{
    BaSnowballState* s = (BaSnowballState*)((BaSnowballPlayer*)arg0)->unk110;

    if (arg1 == s->unk14) {
        return;
    }
    switch (arg1) {
    case 1:
        break;
    case 2:
        ((BaSnowballState*)((BaSnowballPlayer*)arg0)->unk110)->unk10 = ml_max_f(s->unkC, 300.0f);
        break;
    }
    ((BaSnowballState*)((BaSnowballPlayer*)arg0)->unk110)->unk14 = arg1;
}
#endif

typedef struct ba_snowball_full_s {
    f32 unk0;
    f32 unk4;
    f32 unk8;
    f32 unkC;
    f32 unk10;
    u8 unk14;
    u8 pad15[3];
    f32 unk18;
    f32 unk1C;
    f32 unk20;
    f32 unk24;
    u8 unk28;
    u8 pad29[3];
    u8 unk2C;
    u8 unk2D;
} BaSnowballFull;

void _bawobble_entrypoint_1(PlayerState*);
void _bawobble_entrypoint_4(PlayerState*, f32, f32);
void _bawobble_entrypoint_5(PlayerState*, f32, s32);
void _bawobble_entrypoint_6(PlayerState*);
void _bawobble_entrypoint_7(PlayerState*);
void func_8009DB04(PlayerState*, s32, f32, s32);
void func_8009E55C(PlayerState*, s32, f32);
f32 ml_map_f(f32, f32, f32, f32, f32);
void func_808000C0_basnowball(PlayerState*);
void func_80800110_basnowball(PlayerState*);

#define SBF ((BaSnowballFull*)((BaSnowballPlayer*)arg0)->unk110)

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ba/snowll/func_808001B8_basnowball.s")
#else
// NONMATCHING: 1.0f arg to _bawobble_entrypoint_5 loaded by lui a1 instead of mtc1 f12/mfc1 a1 (hoisted fp reg), scheduling of 1.2f/0.8f loads, rodata vs R_ label
void func_808001B8_basnowball(PlayerState* arg0, s32 arg1)
{
    f32 sp2C;
    f32 one;

    one = 1.0f;
    switch (SBF->unk28) {
    case 0:
        SBF->unk24 = func_80800084_basnowball(player_getCurrentHealth(arg0));
        break;
    case 2:
        _bawobble_entrypoint_7(arg0);
        func_8009E55C(arg0, 0, SBF->unk1C * 50.0f);
        SBF->unk0 = 0.0f;
        SBF->unk4 = 7.5f;
        break;
    }
    SBF->unk28 = arg1;
    switch (arg1) {
    case 1:
        SBF->unk1C = SBF->unk24;
        break;
    case 2:
        SBF->unk18 = 1.0f;
        SBF->unk20 = SBF->unk1C;
        SBF->unk24 = func_80800084_basnowball(player_getCurrentHealth(arg0));
        _bawobble_entrypoint_1(arg0);
        _bawobble_entrypoint_4(arg0, 0.2f, 0.2f);
        sp2C = ml_map_f(SBF->unk24, 1.0f, 3.0f, 0.0f, -0.5f) + 1.2f;
        if (SBF->unk20 < SBF->unk24) {
            _bawobble_entrypoint_5(arg0, one, 0x3F99999A);
            func_8009DB04(arg0, 0x65A, sp2C, 0x36B0);
        } else {
            _bawobble_entrypoint_5(arg0, one, 0x3F4CCCCD);
            func_8009DB04(arg0, 0x65B, sp2C, 0x36B0);
        }
        _bawobble_entrypoint_6(arg0);
        func_808000C0_basnowball(arg0);
        func_80800110_basnowball(arg0);
        break;
    }
}
#endif

void func_8009E474(PlayerState*);
void func_80095A40(PlayerState*);
void _bawobble_entrypoint_2(PlayerState*);
void func_80800008_basnowball(PlayerState*, s32);
void func_80093230(PlayerState*, f32);

void basnowball_entrypoint_1(PlayerState* arg0)
{
    func_80800008_basnowball(arg0, 0);
    func_8009E474(arg0);
    baflag_clear(arg0, 0x3C);
    func_80093230(arg0, 1.0f);
    func_80095A40(arg0);
    func_8009590C(arg0, 0.0f);
    _bawobble_entrypoint_2(arg0);
    func_800A4D6C(arg0, 1.0f, 1.0f);
}

void _bawobble_entrypoint_3(PlayerState*);
void func_80093230(PlayerState*, f32);
void func_8009E4AC(PlayerState*);
void func_80800008_basnowball(PlayerState*, s32);
void func_80800150_basnowball(PlayerState*, s32);
void func_808001B8_basnowball(PlayerState*, s32);

void basnowball_entrypoint_2(PlayerState* arg0)
{
    _bawobble_entrypoint_3(arg0);
    SBF->unk0 = 0.0f;
    SBF->unk4 = 7.5f;
    SBF->unk2D = 0;
    SBF->unk2C = 0;
    func_80800008_basnowball(arg0, 1);
    SBF->unkC = 0.0f;
    SBF->unk8 = 0.0f;
    SBF->unk14 = 0;
    func_80800150_basnowball(arg0, 2);
    SBF->unk28 = 0;
    func_808001B8_basnowball(arg0, 1);
    func_80093230(arg0, SBF->unk1C);
    func_8009E4AC(arg0);
    func_8009E55C(arg0, 0, SBF->unk1C * 50.0f);
    func_8009E55C(arg0, 1, 0.0f);
    func_808000C0_basnowball(arg0);
    func_80800110_basnowball(arg0);
}

f32 basnowball_entrypoint_3(PlayerState* arg0)
{
    return ((BaSnowballPlayer*)arg0)->unk110->unk8;
}

f32 basnowball_entrypoint_4(PlayerState* arg0)
{
    return ((BaSnowballPlayer*)arg0)->unk110->unk1C;
}

f32 ml_map_f(f32 value, f32 in_min, f32 in_max, f32 out_min, f32 out_max);

f32 basnowball_entrypoint_5(void)
{
    return ml_map_f((f32)player_getCurrentHealth(), 1.0f, 5.0f, 0.0f, 1.0f);
}

s32 basnowball_entrypoint_6()
{
    return player_getCurrentHealth() >= 5;
}

void basnowball_entrypoint_7(PlayerState* arg0)
{
    ((BaSnowballPlayer*)arg0)->unk110->unk2C = 1;
}

void func_80800150_basnowball(PlayerState*, s32);

void basnowball_entrypoint_8(PlayerState* arg0, s32 arg1)
{
    if (arg1 != 0) {
        func_80800150_basnowball(arg0, 2);
    } else {
        func_80800150_basnowball(arg0, 1);
    }
}

void basnowball_entrypoint_9(PlayerState* arg0, f32 arg1)
{
    ((BaSnowballPlayer*)arg0)->unk110->unkC = arg1;
}

typedef struct ba_snowball_pos_s {
    f32 unk0;
    f32 unk4;
    f32 unk8;
} BaSnowballPos;

extern s32 D_80801098_basnowball[];
extern BaSnowballPos D_808010C0_basnowball[];
extern BaSnowballPos D_808010F0_basnowball[];

void player_getCoords(PlayerState*, f32[3]);
s32 func_800B5BE4(s32);
s32 func_800BABB8(s32, f32*, f32*, f32, s32*);
void func_800BA7C4(s32, f32, f32);
void func_800BA7FC(s32, f32, f32);
void func_800BA8F8(s32, f32, f32);
void func_800BA75C(s32, f32*);
void func_800BA77C(s32, s16, s16, s16);
void func_800BA22C(s32, s32);
void ml_vec3f_copy(f32*, f32*);

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ba/snowll/basnowball_entrypoint_10.s")
#else
// NONMATCHING: frame 120 vs 112 and sp50/sp5C slot offsets, register choice (s1/s2), load scheduling in loop, rodata vs R_ label
void basnowball_entrypoint_10(PlayerState* arg0)
{
    f32 sp5C[3];
    f32 sp50[3];
    f32 scale;
    s32 s0;
    s32 s1;
    BaSnowballPos* p;

    s0 = func_800B5BE4(7);
    scale = SBF->unk1C;
    player_getCoords(arg0, sp5C);
    sp5C[1] = sp5C[1] + 50.0f * scale;
    s1 = func_800BABB8(s0, sp5C, 0, 1.0f, D_80801098_basnowball);
    func_800BA7C4(s1, 0.5f * scale, 0.5f * scale);
    func_800BA7FC(s1, 1.1f * scale, 1.1f * scale);
    func_800BA8F8(s1, 0.175f * scale + 0.6f, 0.175f * scale + 0.6f);
    p = D_808010C0_basnowball;
    do {
        ml_vec3f_copy(sp50, sp5C);
        sp50[0] = sp50[0] + p->unk0 * scale;
        sp50[2] = sp50[2] + p->unk4 * scale;
        func_800BA75C(s1, sp50);
        func_800BA77C(s1, 0, 0, (s16)(s32)p->unk8);
        func_800BA22C(s1, 1);
        p++;
    } while (p != D_808010F0_basnowball);
}
#endif

f32 yaw_get(PlayerState*);
f32 rand_fBounded(f32, f32);
f32 ml_normalizeAngle_f(f32);
void ml_translateAngleDist_3D(f32[3], f32, f32, f32);

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ba/snowll/func_808007CC_basnowball.s")
#else
// NONMATCHING: sp98 (angle dist) kept in  vs spilled to stack in original, stack slots, constant-load order for rand_fBounded args, rodata vs R_ label
void func_808007CC_basnowball(PlayerState* arg0)
{
    f32 sp7C[3];
    f32 sp88[3];
    f32 sp98;
    f32 spA0;
    f32 count;
    f32 a;
    s32 s3;
    s32 i;

    s3 = func_800B5BE4(9);
    player_getCoords(arg0, sp7C);
    sp98 = SBF->unk1C * 58.0f;
    sp7C[1] = sp7C[1] + sp98;
    func_800BA7C4(s3, SBF->unk1C * 0.15f + 0.3f, SBF->unk1C * 0.15f + 0.3f);
    spA0 = yaw_get(arg0) + 90.0f;
    count = (f32)(player_getCurrentHealth(arg0) + 1);
    for (i = 0; (f32)i < count; i++) {
        ml_vec3f_copy(sp88, sp7C);
        a = rand_fBounded(0.0f, 90.0f);
        ml_translateAngleDist_3D(sp88, a, ml_normalizeAngle_f(rand_fBounded(0.0f, 180.0f) + spA0), sp98);
        func_800BABB8(s3, sp88, 0, 1.0f, D_808010F0_basnowball);
    }
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ba/snowll/func_8080099C_basnowball.s")
#else
// NONMATCHING: stack slot offsets of sp3C/sp4C only, rodata vs R_ label
extern s32 D_8080110C_basnowball[];
void func_800BA730(s32, s16, s16, s16, s32);
void func_800BA930(s32, s16, s16, s16, s32, s32, s32);

void func_8080099C_basnowball(PlayerState* arg0)
{
    f32 sp3C[3];
    f32 sp48;
    f32 sp4C;
    f32 a;
    s32 s0;

    s0 = func_800B5BE4(7);
    player_getCoords(arg0, sp3C);
    a = SBF->unk1C * 30.0f + 5.0f;
    sp48 = SBF->unk1C * 100.0f + 200.0f;
    sp4C = SBF->unk1C * 0.5f + 0.6f;
    func_800BA730(s0, a, a + 10.0f, 0x41, 0x3C);
    func_800BA930(s0, -10, sp48, -10, 10, sp48 + 50.0f, 10);
    func_800BA7FC(s0, sp4C, sp4C);
    func_800BA77C(s0, 0, 0, rand_fBounded(0.0f, 359.0f));
    func_800BABB8(s0, sp3C, 0, 1.0f, D_8080110C_basnowball);
}
#endif

void basnowball_entrypoint_11(s32 arg0)
{
    func_800F796C(arg0, 0x3);
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ba/snowll/basnowball_entrypoint_12.s")
#else
// NONMATCHING: stack slot offsets / frame size (112 vs 104), register choice, operand order of a few float compares
f32 time_getDelta(void);
s32 func_800EA068(s32);
s32 func_8009E674(PlayerState*, s32);
s32 player_getMaxHealth(PlayerState*);
void func_8009919C(PlayerState*, s32*, s32);
s32 func_8008DE50(PlayerState*);
s32 player_isStable(PlayerState*);
void func_80096394(PlayerState*, f32*);
f32 ml_vec3f_magnitude(f32*);
void player_affectCurrentHealth(PlayerState*, s32);
s32 func_800958A4(PlayerState*, s32, s32);
f32 ml_min_f(f32, f32);
s32 func_80092AD8(PlayerState*);
void func_800E0AF0(s32, f32);
void func_800E0AFC(s32, s32, f32, s32, f32, f32);
void _bawobble_entrypoint_8(PlayerState*);
s32 timer_reachedZero(f32*);
void _basnowball_entrypoint_11(s32);
void func_8080099C_basnowball(PlayerState*);
void func_808007CC_basnowball(PlayerState*);
void func_80800098_basnowball(PlayerState*, s32, f32*, f32*);
f32 func_80800084_basnowball(s32);

void basnowball_entrypoint_12(PlayerState* arg0)
{
    f32 sp6C;
    s32 sp68;
    f32 sp58[3];
    s32 sp4C;
    s32 sp48;
    s32 hp;
    f32 f2;
    f32 f0;
    s32 flag;

    sp6C = time_getDelta();
    if (func_800EA068(1) && !func_8009E674(arg0, 0x10)) {
        hp = player_getCurrentHealth(arg0);
        if (hp > 0 && SBF->unk28 == 1) {
            SBF->unk4 -= sp6C;
            if (SBF->unk4 < 0.0f) {
                if (hp == 1) {
                    func_8009919C(arg0, (s32*)_basnowball_entrypoint_11, arg0->unk184);
                } else {
                    SBF->unk4 = 7.5f;
                    player_affectCurrentHealth(arg0, -1);
                }
            }
        }
    } else {
        if (func_8008DE50(arg0) && player_isStable(arg0) && SBF->unkC > 100.0f) {
            func_8080099C_basnowball(arg0);
            if (player_getCurrentHealth(arg0) < player_getMaxHealth(arg0) && SBF->unk28 == 1) {
                func_80096394(arg0, sp58);
                SBF->unk0 += ml_vec3f_magnitude(sp58);
                if (1000.0f < SBF->unk0) {
                    SBF->unk0 = 0.0f;
                    player_affectCurrentHealth(arg0, 1);
                    func_800FC660(8);
                }
            }
        }
    }

    switch (SBF->unk28) {
    case 1:
        hp = player_getCurrentHealth(arg0);
        f2 = func_80800084_basnowball(hp);
        if (f2 != SBF->unk1C) {
            func_80800098_basnowball(arg0, hp, (f32*)&sp4C, (f32*)&sp48);
            flag = 0;
            if (f2 < SBF->unk1C) {
                flag = 1;
            } else if (func_800958A4(arg0, sp4C, sp48) == 0) {
                flag = 1;
            }
            if (flag) {
                func_808001B8_basnowball(arg0, 2);
            }
        }
        break;
    case 2:
        SBF->unk1C = ml_map_f(SBF->unk18, 0.0f, 1.0f, SBF->unk24, SBF->unk20);
        func_8009E55C(arg0, 0, SBF->unk1C * 50.0f);
        if (timer_reachedZero(&SBF->unk18)) {
            func_808001B8_basnowball(arg0, 1);
        }
        break;
    }

    switch (SBF->unk14) {
    case 1:
        SBF->unk8 = ml_normalizeAngle_f(SBF->unk8 + (SBF->unkC / SBF->unk1C) * sp6C);
        break;
    case 2:
        f0 = SBF->unk8;
        if (f0 != 0.0f) {
            SBF->unk8 = ml_normalizeAngle_f(ml_max_f(ml_min_f(SBF->unk10 / SBF->unk1C, (360.0f - f0) * 7.0f) * sp6C, 1.5f) + SBF->unk8);
            if (SBF->unk8 < f0) {
                SBF->unk8 = 0.0f;
            }
        }
        break;
    }

    sp68 = func_80092AD8(arg0);
    func_800E0AF0(sp68, 1.0f);
    func_800E0AFC(sp68, 0x43, 1.0f, *(s32*)&SBF->unk8, 0.0f, 0.0f);
    func_80093230(arg0, SBF->unk1C);
    _bawobble_entrypoint_8(arg0);
    if (SBF->unk2D == 2) {
        if (SBF->unk2C == 0) {
            func_80800008_basnowball(arg0, 1);
        } else {
            func_808007CC_basnowball(arg0);
            SBF->unk2C = 0;
        }
    } else if (SBF->unk2C != 0) {
        func_80800008_basnowball(arg0, 2);
        SBF->unk2C = 0;
    }
}
#endif
