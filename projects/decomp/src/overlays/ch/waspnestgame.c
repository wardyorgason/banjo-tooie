#include "common.h"

typedef struct {
    /* 0x00 */ s32 pad0[3];
    union {
        /* 0x0C */ s32 unk24;
        /* 0x0C */ f32 unk24f;
    };
    /* 0x10 */ f32 vel[3];
    union {
        /* 0x1C */ s32 unk34;
        /* 0x1C */ f32 unk34f;
    };
} WaspLocal;

#define WASP_LOCAL(a) ((WaspLocal *)&(a)->actorData)

Actor *func_80106790(Unk80132ED0 *);
void func_8010DCB4(s32);
void ml_vec3f_apply_scale(f32 vec[3], f32 scale);
void func_800F1A88(f32 *, f32 *);
void func_8010D600(f32 *);
f32 func_80102D78(Actor *, f32 *);
void func_80102BF8(Actor *, f32, f32, f32);
void *actor_getAdditionalMem(Actor *, u32);
void ml_vec3f_copy(f32 dst[3], f32 src[3]);
Actor *func_80800AF8_chwaspnestgame(Actor *, f32 *, f32 *, s32);
void func_808012C8_chwaspnestgame(s32 arg0);
s32 _susubgame_entrypoint_2(Actor *, void *);
void _susubgame_entrypoint_4(Actor *, void *);
void _susubgame_entrypoint_11(s32);
extern u32 func_800FDC28(u32);
Actor *func_80108528(s32, f32[3], s32, Actor **);
void func_80103140(Actor *, u32, u16);
extern u16 D_80801F70_chwaspnestgame[];
void activePlayer_getCoords(f32 *);
f32 func_80090010(void);
void ml_vec3f_getVecFromYaw(f32[3], f32, f32);
void ml_vec3f_add(f32[3], f32[3]);
void ml_vec3f_set_length(f32[3], f32);
f32 rand_fBounded(f32, f32);
void ml_vec3f_scaled_sum(f32[3], f32[3], f32[3], f32);
void ml_vec3f_assign_value(f32[3], f32, f32, f32);
void ml_vec3f_subtract(f32[3], f32[3]);
s32 func_800F0734(f32 *, f32 *, f32 *, f32, f32, f32 *, f32 *);
f32 ml_vec3f_distance_sq(f32[3], f32[3]);
s32 flag_getValue(GameFlag);
s32 actor_disableCollision(Actor *);
f32 time_getDelta(void);
void func_80801364_chwaspnestgame(Actor *, s32);
void func_808014BC_chwaspnestgame(Actor *, f32 *);
void ml_vec3f_clear(f32[3]);
void ml_vec3f_normalizeMagnitude(f32[3]);
void ml_vec3f_copy(f32[3], f32[3]);
void func_800C4AF0(f32 *, void *);
void func_80102424(Actor *, s32);
void func_8010DC50(s32);
void func_8010DCB4(s32);
void _subaddiefade_entrypoint_3(Actor *);
void func_80800018_chwaspnestgame(Actor *, s32);
void _susubgame_entrypoint_5(Actor *, void *, s32, s32, s32);
s32 collectable_isSpawned(s32, s32);
s32 _subaddiedialog_entrypoint_11(Unk80132ED0 *, u32, u32, f32 *, u32);
extern f32 D_80802024_chwaspnestgame[];
extern f32 D_80802038_chwaspnestgame[];
f32 func_800138D0(f32);
f32 func_80013970(f32);
s32 _subaddiemarker_entrypoint_0(void *, s32, f32 *, s32);
s32 _subaddiemarker_entrypoint_1(Actor *, s32, s32, f32 *, s32);
void _susubgame_entrypoint_0(Actor *, void *, s32);
void func_800E3980(f32 *);
f32 ml_vec3f_distance(f32 a[3], f32 b[3]);
void func_80801260_chwaspnestgame(Unk80132ED0 *, s32);
s32 _subaddiemulti_entrypoint_5(Unk80132ED0 *);
void _chscorepoints_entrypoint_2(s32, s32, f32 *, s32);
void func_8010DD20(Actor *, s32, s32);
s32 func_801015D0(Actor *);
extern f32 D_8080207C_chwaspnestgame[];
extern s32 D_80802044_chwaspnestgame[];
extern s32 D_80802068_chwaspnestgame[];
void ml_getdiff_vec3f(f32 *, f32 *, f32 *);
f32 ml_vec3f_magnitude(f32 *);
s32 func_800BEF00(f32[3], f32[3], f32[3], s32);
s32 func_800F1988(f32 *, f32 *, f32 *);
s32 func_800BABB8(s32, f32[3], f32[3], f32, s32 *);
void func_800BA77C(s32, s16, s16, s16);
void func_800BA22C(s32, s32);
s32 func_800D395C(void);
s32 event_sendToActorsOfType(s32, s32, s32);
void func_80090708(s32);
void _gcfrontend_entrypoint_9(s32);
void flag_setValueFalse(GameFlag);
void flag_setValueTrue(GameFlag);
void func_800CE8D8(s32, f32, s32);
void func_800CE88C(s32, s32);
void func_800D2770(s32, s32);
s32 func_800D2054(s32, s32, s32);
void func_800FC6B0(u32);
void func_80101FDC(Actor *, u32);

typedef struct {
    /* 0x00 */ u8 pad0[0x30];
    /* 0x30 */ f32 unk30[1][3];
} WaspMem;

extern ActorData D_80801F80_chwaspnestgame;
ActorData* chwaspnestgame_entrypoint_0()
{
    return &D_80801F80_chwaspnestgame;
}
extern ActorData D_80801FC8_chwaspnestgame;
ActorData* chwaspnestgame_entrypoint_1()
{
    return &D_80801FC8_chwaspnestgame;
}
#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/waspnestgame/func_80800018_chwaspnestgame.s")
#else
// NONMATCHING: frame 0x38 vs 0x40, every spill slot 8 bytes lower, register allocation (t6..t9 vs t0..t9), branch-likely shape (beqzl/bnezl) and the dialog mode kept in a stack slot instead of $a2; same calls in the same order
void func_80800018_chwaspnestgame(Actor *arg0, s32 arg1) {
    u8 *mem;
    s32 v;
    s32 state;
    s32 mode;
    s32 a;
    s32 b;

    mem = actor_getAdditionalMem(arg0, 0);
    switch (arg1) {
    case 2:
        flag_setValueFalse(0);
        _susubgame_entrypoint_4(arg0, mem + 0x24);
        flag_setValueTrue(0x6E6);
        _gcfrontend_entrypoint_9(0x73);
        func_800FDC28(0xC);
        func_80090708(0);
        WASP_LOCAL(arg0)->unk34 = 0;
        WASP_LOCAL(arg0)->unk24 = 0;
        func_800CE8D8(0, 60.0f, 0x3C);
        func_800CE88C(0, 1);
        func_800D2770(0xF5, 0);
        break;
    case 3:
        v = func_800D2054(0, 0x87, WASP_LOCAL(arg0)->unk24);
        func_80090708(2);
        _susubgame_entrypoint_5(arg0, mem + 0x24, 5, 1, 0);
        event_sendToActorsOfType(0x1E4, 0x45, 0);
        mode = 0x17;
        if (func_800D395C() != 0) {
            if (v == 1) {
                state = 0x144E;
                mode = 0x16;
            } else if (v == 0) {
                state = 0x144F;
            } else {
                state = 0x1450;
            }
        } else if (!collectable_isSpawned(0x18, 4) && WASP_LOCAL(arg0)->unk24 < 0x28) {
            state = 0x140A;
            mode = 0x16;
        } else if (!collectable_isSpawned(0x4B, 1) && WASP_LOCAL(arg0)->unk24 < 0x32) {
            state = 0x140C;
            mode = 0x16;
        } else if ((a = (collectable_isSpawned(0x4B, 1) == 0), b = (collectable_isSpawned(0x18, 4) == 0), a + b)) {
            if (WASP_LOCAL(arg0)->unk24 == 0) {
                state = 0x1410;
            } else if (WASP_LOCAL(arg0)->unk24 == 1) {
                state = 0x144C;
            } else {
                state = 0x140E;
            }
        } else if (v == 1) {
            state = 0x140D;
            mode = 0x16;
        } else if (WASP_LOCAL(arg0)->unk24 == 0) {
            state = 0x1410;
        } else {
            state = 0x140F;
        }
        func_800FDC28(0);
        func_800FC6B0(mode);
        _subaddiedialog_entrypoint_11(arg0->unk0, state, 6, NULL, 0x99);
        break;
    case 5:
        func_80090708(0);
        _susubgame_entrypoint_4(arg0, mem + 0x24);
        arg0->unk58 = 0.5f;
        break;
    }
    func_80101FDC(arg0, arg1);
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/waspnestgame/func_808002EC_chwaspnestgame.s")
#else
// NONMATCHING: frame 104 bytes vs the original 120; everything else identical.
void func_808002EC_chwaspnestgame(Actor *arg0) {
    u8 *mem;
    f32 pos[3];
    s32 i;

    mem = actor_getAdditionalMem(arg0, 0);
    _subaddiemarker_entrypoint_0(arg0, 0x201, pos, 1);
    ml_vec3f_copy((f32 *)arg0->actorData, pos);
    for (i = 0; i < 2; i++) {
        ml_vec3f_clear((f32 *)(mem + i * 0xC));
        ((f32 *)mem)[i + 6] = -1.0f;
    }
    for (i = 0; i < 3; i++) {
        _subaddiemarker_entrypoint_1(arg0, 0x1C0, i + 0x33, pos, 1);
        ml_vec3f_copy((f32 *)(mem + 0x3C + i * 0xC), pos);
    }
    _susubgame_entrypoint_0(arg0, mem + 0x24, 0);
    _susubgame_entrypoint_11(0);
}
#endif

void func_80800400_chwaspnestgame(Actor *arg0) {
    u8 *mem;
    s32 i;

    mem = actor_getAdditionalMem(arg0, 0);
    for (i = 0; i < 2; i++) {
        mem[i + 0x20] = 0;
    }
    _susubgame_entrypoint_11(0);
    if (_susubgame_entrypoint_2(arg0, mem + 0x24)) {
        _susubgame_entrypoint_4(arg0, mem + 0x24);
    }
    func_800FDC28(0xC);
}

extern s16 D_80802010_chwaspnestgame[];
void func_800C3224(u8, f32, f32, f32);
u8 func_800C4350(u8, f32 *, s16 *);
s32 func_800D24E8(s32, s32, s32);
s32 func_800CEAD0(s32);
s32 collectable_isCollected(s32, s32);
s32 timer_reachedZero_dupe(f32 *);
void func_80090708(s32);
f32 rand_f(void);
s32 rand_percentChance(f32);
void func_80108B04(Actor *, u32);
void func_80101FDC(Actor *, u32);

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/waspnestgame/func_8080047C_chwaspnestgame.s")
#else
// NONMATCHING: constant 2 kept in a saved register in the original (extra s-reg, frame 72 vs 64); float literals vs R_ labels
void func_8080047C_chwaspnestgame(Actor *arg0) {
    u8 *mem;
    s32 i;
    s32 s0;
    f32 r;

    mem = actor_getAdditionalMem(arg0, 0);
    for (i = 0; i < 2; i++) {
        if (((f32 *)mem)[i + 6] > 0.0f) {
            if (mem[i + 0x20] == 0) {
                mem[i + 0x20] = func_800C4350(0, (f32 *)(mem + i * 0xC), D_80802010_chwaspnestgame);
            }
            if (arg0->unk70_10 == 2) {
                func_800C3224(mem[i + 0x20], 1.0f, 1.1f, 0.05f);
            } else {
                func_800C3224(mem[i + 0x20], 0.8f, 0.9f, 0.05f);
            }
            func_800C4350(mem[i + 0x20], (f32 *)(mem + i * 0xC), 0);
            ((f32 *)mem)[i + 6] = -1.0f;
        }
    }
    switch (arg0->unk70_10) {
    case 1:
        return;
    case 2:
        func_800D24E8(0xF5, WASP_LOCAL(arg0)->unk24, 0);
        if (WASP_LOCAL(arg0)->unk34 < 10 && rand_percentChance(0.099990845f)) {
            s0 = 1;
            r = rand_f();
            if (r < 0.1666666f) {
                s0 = 3;
            } else if (r < 0.5f) {
                s0 = 2;
            }
            func_80108B04(arg0, s0);
        }
        if (func_800CEAD0(0)) {
            func_80800018_chwaspnestgame(arg0, 3);
        }
        return;
    case 5:
        if (collectable_isSpawned(0x4B, 1) && !collectable_isCollected(0x4B, 1)) {
            return;
        }
        if (collectable_isSpawned(0x18, 4) && !collectable_isCollected(0x18, 4)) {
            return;
        }
        if (timer_reachedZero_dupe(&arg0->unk58)) {
            mem = actor_getAdditionalMem(arg0, 0);
            func_80090708(2);
            _susubgame_entrypoint_5(arg0, mem + 0x24, 5, 1, 0);
            _subaddiedialog_entrypoint_11((Unk80132ED0 *)arg0->unk0, 0xCEB, 0x46, 0, 0x99);
            func_80101FDC(arg0, 3);
        }
        return;
    }
}
#endif

extern s16 D_80801F76_chwaspnestgame[];
s32 func_800D395C();
void func_80800C7C_chwaspnestgame(Actor *, s32);
void func_80800D7C_chwaspnestgame(Actor *, s32);
s32 func_80800DE4_chwaspnestgame(Actor *, s32);
s32 func_80800EB8_chwaspnestgame(Actor *, s32, s32);
extern s32 func_800D211C(s32);
void func_80800F98_chwaspnestgame(Actor *, s32, s32);
void func_80800B80_chwaspnestgame(Actor *);
void _susubgame_entrypoint_6(Actor *, void *, s32, s32, s32);
s32 event_sendToActorsOfType(s32, s32, s32);
s32 flag_getValue(GameFlag);
void flag_setValueTrue(GameFlag);

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/waspnestgame/func_80800724_chwaspnestgame.s")
#else
// NONMATCHING: temp spill slot 44(sp) vs 40(sp) in the 0x95 case
s32 func_80800724_chwaspnestgame(Actor *arg0, s32 arg1, s32 arg2) {
    u8 *mem;
    s32 x;
    s32 t;
    s32 u;

    mem = actor_getAdditionalMem(arg0, 0);
    switch (arg1) {
    case 0x95:
        if ((collectable_isSpawned(0x4B, 1) && !collectable_isCollected(0x4B, 1)) ||
            (collectable_isSpawned(0x18, 4) && !collectable_isCollected(0x18, 4))) {
            arg0->unk58 = 0.5f;
            func_80101FDC(arg0, 5);
            return 1;
        }
        func_80090708(2);
        if (func_800D395C()) {
            _susubgame_entrypoint_5(arg0, mem + 0x24, 5, 1, 0);
            _subaddiedialog_entrypoint_11((Unk80132ED0 *)arg0->unk0, 0x144D, 6, 0, 0x99);
        } else if (flag_getValue(0x6E6)) {
            _susubgame_entrypoint_5(arg0, mem + 0x24, 5, 1, 0);
            t = !collectable_isSpawned(0x4B, 1);
            u = !collectable_isSpawned(0x18, 4);
            _subaddiedialog_entrypoint_11((Unk80132ED0 *)arg0->unk0, -u - t + 0x144B, 6, 0, 0x99);
        } else {
            _susubgame_entrypoint_6(arg0, mem + 0x24, 8, 0x20, 0);
            t = !collectable_isSpawned(0x4B, 1);
            u = !collectable_isSpawned(0x18, 4);
            _subaddiedialog_entrypoint_11((Unk80132ED0 *)arg0->unk0, -u - t + 0x1407, 6, 0, 0x99);
            flag_setValueTrue(0);
            func_80108B04(arg0, 0);
        }
        func_80800018_chwaspnestgame(arg0, 1);
        break;
    case 0x3D:
        if (arg2 > 0) {
            func_80800C7C_chwaspnestgame(arg0, arg2);
        } else if (arg2 < 0) {
            func_80800D7C_chwaspnestgame(arg0, -arg2);
        } else {
            func_80800B80_chwaspnestgame(arg0);
        }
        break;
    case 0x2E:
        func_80800F98_chwaspnestgame(arg0, ((s16 *)&arg2)[0], ((s16 *)&arg2)[1]);
        break;
    case 0x30:
        return func_80800EB8_chwaspnestgame(arg0, ((s16 *)&arg2)[0], ((s16 *)&arg2)[1]);
    case 0x2F:
        x = ((s16 *)&arg2)[1];
        event_sendToActorsOfType(0x1E4, 0x45, 0);
        _susubgame_entrypoint_6(arg0, mem + 0x24, D_80801F76_chwaspnestgame[x], 0x20, 0);
        func_80108B04(arg0, -x);
        break;
    case 0xB:
        return func_80800DE4_chwaspnestgame(arg0, arg2);
    case 0x57:
        return _susubgame_entrypoint_3(arg0, (s32)(mem + 0x24), arg2 & 0xFFFF, ((u32)arg2 & 0xFFFF0000) >> 16);
    case 0x96:
        if (!func_800D395C()) {
            return 0;
        }
        event_sendToActorsOfType(0x1E4, 0x45, 0);
        _subaddiedialog_entrypoint_11((Unk80132ED0 *)arg0->unk0, 0xCEB, 0x46, 0, 0x99);
        func_80101FDC(arg0, 3);
        break;
    default:
        return 0;
    }
    return 1;
}
#endif

Actor *func_80800AF8_chwaspnestgame(Actor *arg0, f32 *arg1, f32 *arg2, s32 arg3) {
    Actor *spawn;

    spawn = func_80108528(0x1E4, arg1, 0, &arg0);
    spawn->unk3C = arg0->unk0;
    ml_vec3f_copy((f32 *)spawn->actorData, arg2);
    spawn->unk6C_0 = arg3;
    func_80103140(spawn, D_80801F70_chwaspnestgame[arg3], 0);
    return spawn;
}

void func_80800B80_chwaspnestgame(Actor *arg0) {
    f32 pos[3];
    f32 dir[3];
    Actor *spawn;

    activePlayer_getCoords(pos);
    ml_vec3f_getVecFromYaw(dir, func_80090010(), 300.0f);
    dir[1] = 100.0f;
    ml_vec3f_add(pos, dir);
    spawn = func_80800AF8_chwaspnestgame(arg0, arg0->position, arg0->position, 0);
    arg0->unk3C = spawn->unk0;
    spawn->unk74_20 = 0;
}

void func_80800C00_chwaspnestgame(f32 *arg0, f32 arg1) {
    arg0[0] = rand_fBounded(-100.0f, 100.0f);
    arg0[1] = rand_fBounded(-100.0f, 100.0f);
    arg0[2] = rand_fBounded(-100.0f, 100.0f);
    ml_vec3f_set_length(arg0, arg1);
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/waspnestgame/func_80800C7C_chwaspnestgame.s")
#else
// NONMATCHING: all local arrays sit 4 bytes higher on the stack; float constants are .rodata literals instead of R_80801E6C/R_80801E70 (earlier float functions in this file are still pragmas).
void func_80800C7C_chwaspnestgame(Actor *arg0, s32 arg1) {
    f32 sum2[3];
    f32 sum1[3];
    f32 p1[3];
    f32 p2[3];
    f32 a[3];
    f32 b[3];
    f32 out[3];

    func_80800C00_chwaspnestgame(a, 500.0f);
    a[1] += 1950.0f;
    func_80800C00_chwaspnestgame(b, 100.0f);
    ml_vec3f_scaled_sum(sum1, a, b, 100.0f);
    ml_vec3f_scaled_sum(sum2, a, b, -100.0f);
    ml_vec3f_assign_value(out, 0.0f, -600.0f, 0.0f);
    if (func_800F0734(sum2, sum1, out, 4000.0f, 5100.0f, p1, p2)) {
        ml_vec3f_subtract(p1, b);
        ml_vec3f_add(p2, b);
        func_80800AF8_chwaspnestgame(arg0, p1, p2, arg1);
        arg0->actorData[7]++;
    }
}
#endif

void func_80800D7C_chwaspnestgame(Actor *arg0, s32 arg1) {
    WaspMem *mem;
    f32 a[3];
    f32 b[3];

    mem = actor_getAdditionalMem(arg0, 0);
    ml_vec3f_copy(a, mem->unk30[arg1]);
    ml_vec3f_copy(b, a);
    func_80800AF8_chwaspnestgame(arg0, a, b, arg1);
}

s32 func_80800DE4_chwaspnestgame(Actor *arg0, s32 arg1) {
    u8 *mem;

    mem = actor_getAdditionalMem(arg0, 0);
    switch (arg1) {
    case 0:
        if (!collectable_isSpawned(0x4B, 1) && WASP_LOCAL(arg0)->unk24 >= 0x32) {
            _susubgame_entrypoint_5(arg0, mem + 0x24, 5, 1, 0);
            _subaddiedialog_entrypoint_11(arg0->unk0, 0x140B, 4, 0, 0x99);
        } else {
            func_80800018_chwaspnestgame(arg0, 5);
        }
        return 4;
    case 4:
        func_80800018_chwaspnestgame(arg0, 5);
        return 4;
    }
    return 3;
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/waspnestgame/func_80800EB8_chwaspnestgame.s")
#else
// NONMATCHING: constant 0x28 loaded in a different place (li v1 hoisted in the original); jump table in .rodata
s32 func_80800EB8_chwaspnestgame(Actor *arg0, s32 arg1, s32 arg2) {
    s32 ret;

    switch (arg1) {
    case 0x1405:
    case 0x1449:
        ret = 0x28;
        if (arg2 != 0) {
            return 0x32;
        }
        return ret;
    case 0x1406:
    case 0x144A:
        return 0x32;
    case 0x1409:
        return 0x3C;
    case 0x140E:
    case 0x144C:
        return WASP_LOCAL(arg0)->unk24;
    case 0x140F:
    case 0x1450:
        if (arg2 == 0) {
            return WASP_LOCAL(arg0)->unk24;
        }
        break;
    }
    return func_800D211C(0x87);
}
#endif

void collectable_spawnItem(u32, s32, f32 *, u32, Unk80132ED0 *);
void _gcfrontend_entrypoint_10(void);
void _gcfrontend_entrypoint_11(void);
u32 _gcgoto_entrypoint_1(u32, u32);

void func_80800F98_chwaspnestgame(Actor *arg0, s32 arg1, s32 arg2) {
    void *mem;
    s32 state;
    s32 mode;
    s32 a2;
    s32 a3;

    mem = actor_getAdditionalMem(arg0, 0);
    mode = 4;
    state = 0;
    switch (arg1) {
    case 0x1405:
    case 0x1406:
    case 0x1407:
        _susubgame_entrypoint_5(arg0, (u8 *)mem + 0x24, 5, 1, 0);
        state = 0x1408;
        mode = 0x46;
        break;
    case 0x1408:
        if (arg2 == 1) {
            state = 0x1409;
            _susubgame_entrypoint_6(arg0, (u8 *)mem + 0x24, 0xC, 0x20, 0);
        } else {
            state = 0xCEC;
            event_sendToActorsOfType(0x1E4, 0x45, 0);
        }
        break;
    case 0x1409:
        event_sendToActorsOfType(0x1E4, 0x45, 0);
        _susubgame_entrypoint_5(arg0, (u8 *)mem + 0x24, 5, 1, 0);
    case 0x1449:
    case 0x144A:
    case 0x144B:
    case 0x144D:
        state = 0xCEC;
        break;
    case 0xCEC:
        func_80800018_chwaspnestgame(arg0, 2);
        break;
    case 0xCEB:
        if (func_800D395C() != 0) {
            if (arg2 == 1) {
                _gcfrontend_entrypoint_11();
            } else {
                _gcfrontend_entrypoint_10();
            }
        } else {
            if (arg2 == 1) {
                a2 = 0x139;
                a3 = 1;
            } else {
                a2 = 0x136;
                a3 = 0x13;
            }
            func_80090708(0);
            func_80800018_chwaspnestgame(arg0, 4);
            _gcgoto_entrypoint_1(a2, a3);
        }
        break;
    case 0x140A:
        collectable_spawnItem(0x18, 4, (f32 *)((u8 *)arg0 + 0x18), 1, NULL);
        _susubgame_entrypoint_6(arg0, (u8 *)mem + 0x24, 0, 0x20, 0);
        break;
    case 0x140B:
    case 0x140C:
        collectable_spawnItem(0x4B, 1, NULL, 1, NULL);
        _susubgame_entrypoint_6(arg0, (u8 *)mem + 0x24, 4, 0x20, 0);
        break;
    case 0x140D:
    case 0x140E:
    case 0x140F:
    case 0x1410:
    case 0x144C:
    case 0x144E:
    case 0x144F:
    case 0x1450:
        state = 0xCEB;
        mode = 0x46;
        break;
    default:
        break;
    }
    if (state != 0) {
        _subaddiedialog_entrypoint_11(arg0->unk0, state, mode, NULL, 0x99);
    }
}

void func_80801260_chwaspnestgame(Unk80132ED0 *arg0, s32 arg1) {
    Actor *actor = func_80106790(arg0);

    WASP_LOCAL(actor)->unk24 += arg1;
    WASP_LOCAL(actor)->unk34--;
}

void func_8080129C_chwaspnestgame(Unk80132ED0 *arg0) {
    Actor *actor = func_80106790(arg0);

    WASP_LOCAL(actor)->unk34--;
}

void func_808012C8_chwaspnestgame(s32 arg0) 
{
}
void func_808012D0_chwaspnestgame(Actor *arg0) {
    f32 vec[3];

    func_8010D600(vec);
    arg0->unk54 = func_80102D78(arg0, vec);
    func_80102BF8(arg0, 0.1f, 4.0f, 180.0f);
    func_808012C8_chwaspnestgame((s32)arg0);
}

void func_80801324_chwaspnestgame(f32 *arg0, f32 arg1, f32 arg2) {
    if (arg1 != 0.0f) {
        ml_vec3f_apply_scale(arg0, arg2 / arg1);
    }
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/waspnestgame/func_80801364_chwaspnestgame.s")
#else
// NONMATCHING: switch jump table lands in .rodata instead of late_rodata jtbl_80801EF0; case 1 vel stores scheduled in a different order with different f registers; case 4 uses $f8 instead of $f0 for the 0.0f.
void func_80801364_chwaspnestgame(Actor *arg0, s32 arg1) {
    f32 pos[3];

    if (arg0->unk70_10 == 2 && arg1 != 5) {
        func_8010DCB4(10);
    }
    switch (arg1) {
    case 2:
        func_8010DC50(10);
        break;
    case 1:
        activePlayer_getCoords(pos);
        WASP_LOCAL(arg0)->vel[1] = 0.0f;
        WASP_LOCAL(arg0)->vel[0] = pos[2] - arg0->position[2];
        WASP_LOCAL(arg0)->vel[2] = pos[0] - arg0->position[0];
        ml_vec3f_normalizeMagnitude(WASP_LOCAL(arg0)->vel);
        WASP_LOCAL(arg0)->unk24f = 0.0f;
        WASP_LOCAL(arg0)->unk34f = 0.0f;
        WASP_LOCAL(arg0)->vel[1] = 1.0f;
        ml_vec3f_copy((f32 *)arg0->actorData, arg0->position);
        break;
    case 5:
        actor_disableCollision(arg0);
        break;
    case 3:
        func_800C4AF0(arg0->position, D_80802024_chwaspnestgame);
        actor_disableCollision(arg0);
        break;
    case 4:
        func_800C4AF0(arg0->position, D_80802038_chwaspnestgame);
        arg0->rotation[0] = 0.0f;
        break;
    case 6:
        ml_vec3f_clear(WASP_LOCAL(arg0)->vel);
        break;
    case 7:
        _subaddiefade_entrypoint_3(arg0);
        break;
    }
    func_80102424(arg0, arg1);
}
#endif

void func_808014BC_chwaspnestgame(Actor *arg0, f32 *arg1) {
    f32 dt = time_getDelta();

    arg0->position[0] += WASP_LOCAL(arg0)->vel[0] * dt + arg1[0] * dt * dt;
    arg0->position[1] += WASP_LOCAL(arg0)->vel[1] * dt + arg1[1] * dt * dt;
    arg0->position[2] += WASP_LOCAL(arg0)->vel[2] * dt + arg1[2] * dt * dt;
    WASP_LOCAL(arg0)->vel[0] += arg1[0] * dt;
    WASP_LOCAL(arg0)->vel[1] += arg1[1] * dt;
    WASP_LOCAL(arg0)->vel[2] += arg1[2] * dt;
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/waspnestgame/func_80801590_chwaspnestgame.s")
#else
// NONMATCHING: frame 128 vs 120 (locals 4-12 bytes higher); bltzl vs bgez; xori vs sltiu for the same flag toggle.
s32 func_80801590_chwaspnestgame(Actor *arg0, f32 arg1, f32 arg2) {
    f32 mag;
    f32 diff[3];
    f32 v[3];
    f32 pos[3];
    f32 ang[3];
    f32 rot[3];
    f32 velmag;
    s32 handle;

    ml_getdiff_vec3f(diff, (f32 *)arg0->actorData, arg0->position);
    mag = ml_vec3f_magnitude(diff);
    if (mag < arg1 + arg1) {
        func_80801324_chwaspnestgame(diff, mag, 8.0f * arg2);
    } else {
        func_80801324_chwaspnestgame(diff, mag, arg2 + arg2);
    }
    ml_vec3f_copy(pos, arg0->position);
    func_808014BC_chwaspnestgame(arg0, diff);
    velmag = ml_vec3f_magnitude((f32 *)&arg0->actorData[4]);
    if (arg2 < velmag) {
        func_80801324_chwaspnestgame((f32 *)&arg0->actorData[4], velmag, arg2);
    }
    ml_vec3f_copy(v, arg0->position);
    if (arg0->unk74_30 == 0) {
        ml_vec3f_copy(v, pos);
        ml_vec3f_copy(pos, arg0->position);
    } else {
        ml_vec3f_copy(v, arg0->position);
    }
    if (func_800BEF00(pos, v, ang, 0x20020)) {
        arg0->unk74_30 = !arg0->unk74_30;
        func_800F1988(ang, &rot[0], &rot[1]);
        rot[2] = 0.0f;
        handle = func_800BABB8(0, v, NULL, 1.0f, &D_80802044_chwaspnestgame);
        func_800BA77C(handle, (s16)rot[0], (s16)rot[1], (s16)rot[2]);
        func_800BA22C(handle, 1);
        func_800C4AF0(arg0->position, &D_80802068_chwaspnestgame);
    }
    if (mag < 0.5f * arg1) {
        return 1;
    }
    return 0;
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/waspnestgame/func_808017DC_chwaspnestgame.s")
#else
// NONMATCHING: scheduling of the arg2 test / delay slots and branch-likely tail
s32 func_808017DC_chwaspnestgame(Actor *arg0, f32 arg1, s32 arg2) {
    f32 v[3];
    f32 p[3];
    f32 out[3];
    f32 *pp;
    s32 ret;

    ml_vec3f_assign_value(v, 0.0f, -arg1, 0.0f);
    pp = arg0->position;
    ml_vec3f_copy(p, pp);
    func_808014BC_chwaspnestgame(arg0, v);
    ret = 0;
    if (arg2 != 0) {
        if (func_800BEF00(p, pp, out, 0x20020)) {
            ret = 1;
        } else {
            ret = 0;
        }
    } else {
        ret = 0;
    }
    return ret;
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/waspnestgame/func_80801880_chwaspnestgame.s")
#else
// NONMATCHING: frame 48 vs 32 bytes (extra f32 spills), mul.s operand order, one swc1 scheduled before the jal.
void func_80801880_chwaspnestgame(Actor *arg0, f32 arg1, f32 arg2, f32 arg3) {
    f32 dt;
    f32 s;
    f32 f0;
    f32 f1;

    dt = time_getDelta();
    WASP_LOCAL(arg0)->unk34f += arg2 * dt;
    WASP_LOCAL(arg0)->unk24f += arg3 * dt;
    f0 = WASP_LOCAL(arg0)->unk34f;
    s = func_800138D0(f0);
    arg0->position[0] = *(f32 *)((u8 *)arg0 + 0x18) + s * (WASP_LOCAL(arg0)->vel[0] * arg1);
    s = func_800138D0(f0);
    arg0->position[2] = *(f32 *)((u8 *)arg0 + 0x20) + s * (WASP_LOCAL(arg0)->vel[2] * arg1);
    f1 = WASP_LOCAL(arg0)->unk24f;
    s = func_80013970(f1);
    arg0->position[1] = *(f32 *)((u8 *)arg0 + 0x1C) + s * (WASP_LOCAL(arg0)->vel[1] * arg1);
}
#endif

void func_80801954_chwaspnestgame(Actor *arg0) {
    if (ml_vec3f_distance_sq((f32 *)arg0->actorData, arg0->position) > 1.0f) {
        func_80801364_chwaspnestgame(arg0, 2);
    } else {
        func_80801364_chwaspnestgame(arg0, 1);
    }
    if (flag_getValue(0)) {
        actor_disableCollision(arg0);
    }
}

void func_808019D4_chwaspnestgame(Actor *arg0) {
    if (arg0->unk70_10 == 2 || arg0->unk70_10 == 5) {
        func_8010DCB4(10);
    }
}

void func_80801880_chwaspnestgame(Actor *, f32, f32, f32);
s32 func_80801590_chwaspnestgame(Actor *, f32, f32);
s32 func_808017DC_chwaspnestgame(Actor *, f32, s32);
void func_80801D28_chwaspnestgame(Actor *);
void func_80801CE4_chwaspnestgame(Actor *);
void func_800FFA88(Unk80132ED0 *);
s32 func_80101DDC(Actor *);

void func_80801A10_chwaspnestgame(Actor *arg0) {
    switch (arg0->unk70_10) {
    case 1:
        func_80801D28_chwaspnestgame(arg0);
        func_808012D0_chwaspnestgame(arg0);
        func_80801880_chwaspnestgame(arg0, 50.0f, 240.0f, 190.0f);
        break;
    case 2:
        func_80801D28_chwaspnestgame(arg0);
        func_80801CE4_chwaspnestgame(arg0);
        if (func_80801590_chwaspnestgame(arg0, 100.0f, 500.0f)) {
            if (flag_getValue(0) == 0) {
                func_8080129C_chwaspnestgame(arg0->unk3C);
                func_800FFA88(arg0->unk0);
            } else {
                func_80801364_chwaspnestgame(arg0, 1);
            }
        }
        break;
    case 5:
        func_80801D28_chwaspnestgame(arg0);
        func_80801CE4_chwaspnestgame(arg0);
        if (func_80801590_chwaspnestgame(arg0, 200.0f, 2000.0f)) {
            func_800FFA88(arg0->unk0);
        }
        break;
    case 3:
        func_808012C8_chwaspnestgame((s32)arg0);
        if (func_808017DC_chwaspnestgame(arg0, 1000.0f, 1)) {
            func_80801364_chwaspnestgame(arg0, 4);
        }
        break;
    case 4:
        if (func_80101DDC(arg0)) {
            func_80801364_chwaspnestgame(arg0, 7);
        }
        break;
    case 6:
        func_80801D28_chwaspnestgame(arg0);
        if (func_808017DC_chwaspnestgame(arg0, 500.0f, 1)) {
            func_80801364_chwaspnestgame(arg0, 7);
        }
        break;
    }
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/waspnestgame/func_80801B9C_chwaspnestgame.s")
#else
// NONMATCHING: arg2 stays in $a2 instead of being spilled to 48(sp); different temp register numbers; dead `b; move v0,zero` tail in the original.
s32 func_80801B9C_chwaspnestgame(Actor *arg0, s32 arg1, Unk80132ED0 *arg2) {
    s32 amt;
    s32 state;

    switch (arg1) {
    case 0x3E:
        func_800C4AF0(arg0->position, D_8080207C_chwaspnestgame);
        return 1;
    case 0x40:
        amt = arg0->unk6C_0;
        _chscorepoints_entrypoint_2(amt, _subaddiemulti_entrypoint_5(arg2),
                                    arg0->position, 1);
        func_80801260_chwaspnestgame(arg0->unk3C, amt);
        func_80801364_chwaspnestgame(arg0, 3);
        return 1;
    case 0x45:
        state = arg0->unk70_10;
        if (state == 2) {
            func_80801364_chwaspnestgame(arg0, 5);
            return 1;
        } else if (state == 1) {
            func_80801364_chwaspnestgame(arg0, 6);
            return 1;
        }
        break;
    case 0x1F:
        state = arg0->unk70_10;
        if (state == 2 || state == 5) {
            func_8010DD20(arg0, 0xA, arg2);
        } else {
            func_801015D0(arg0);
        }
        return 1;
    default:
        return 0;
    }
    return 1;
}
#endif

void func_80801CE4_chwaspnestgame(Actor *arg0) {
    f32 rot[2];

    func_800F1A88((f32 *)&arg0->actorData[4], rot);
    arg0->rotation[0] = -rot[0];
    arg0->rotation[1] = rot[1];
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/waspnestgame/func_80801D28_chwaspnestgame.s")
#else
// NONMATCHING: f32 pos[] 4 bytes higher on the stack; copy-back loop uses a byte counter vs the original's count-against-i.
void func_80801D28_chwaspnestgame(Actor *arg0) {
    Actor *actor;
    u8 *mem;
    f32 pos[3];
    f32 dist;
    s32 i;
    s32 j;

    actor = func_80106790(arg0->unk3C);
    mem = actor_getAdditionalMem(actor, 0);
    func_800E3980(pos);
    dist = ml_vec3f_distance(arg0->position, pos);
    for (i = 0; i < 2; i++) {
        if (!(((f32 *)mem)[i + 6] < 0.0f) && !(dist < ((f32 *)mem)[i + 6])) {
            continue;
        }
        break;
    }
    if (i < 2) {
        if (i <= 0) {
            for (j = 1; j > 0; j--) {
                ml_vec3f_copy((f32 *)(mem + j * 0xC), (f32 *)(mem + (j - 1) * 0xC));
                ((f32 *)mem)[j + 6] = ((f32 *)mem)[j + 5];
            }
        }
        ml_vec3f_copy((f32 *)(mem + i * 0xC), arg0->position);
        ((f32 *)mem)[i + 6] = dist;
    }
}
#endif
