#include "core2/1ECD170.h"

typedef struct {
    s32 unk0;
    s32 (*unk4)(void);
} Struct_1ECD170_D_801235D0;

extern Struct_1ECD170_D_801235D0 D_801235D0[];

void func_8009CD70(PlayerState *, f32 *);
void func_8010F9C0(s32, s32);
void func_800A4030(PlayerState *);
void func_800A380C(PlayerState *);
void func_8009BFBC(PlayerState *);
void func_800F44DC(PlayerState *, s32);
void func_80092E5C(PlayerState *, f32 *);
void func_80092DC0(PlayerState *, f32 *);
void func_80092D9C(PlayerState *, f32 *);

void player_destroy(PlayerState* self)
{
    func_80098E64(self);
    heap_free(self);
}
#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core2/1ECD170/func_800F38A8.s")
#else
// NONMATCHING: the "== N" compares are lowered as li at,N + bne instead of xori + sltiu; the bit test
// that the original keeps in v0 (sltu t6,zero,v0) is folded straight into beqz here
s32 func_800F38A8(PlayerState *arg0, s32 arg1) {
    if ((arg1 & 4) != 0) {
        if (func_800F40EC(arg0) == 2) {
            return 1;
        }
    }
    if ((arg1 & 2) != 0) {
        if (func_800F40EC(arg0) == 1) {
            return 1;
        }
    }
    if ((arg1 & 1) != 0) {
        return func_800F3ED0(arg0) == 0xA;
    }
    return 0;
}
#endif

s32 func_800F3930(PlayerState* arg0, s32 arg1, s32 arg2)
{
    s32 sp24;

    sp24 = func_800F38A8(arg0, arg2);
    if (func_800F9184() != 0)
    {
        return 0;
    }
    if (func_800F6774(arg0->unk184) == 0)
    {
        return 0;
    }
    if (func_800F6CC8(arg0->unk184) != 0)
    {
        return 0;
    }
    if (func_8008EF3C(arg0, 0) == 0x13)
    {
        return 0;
    }
    if ((player_isStable(arg0) == 0) && (sp24 == 0))
    {
        return 0;
    }
    if (character_includedInTransformMask(arg0->unk184, ALLOW_CLOCKWORK | ALLOW_GOLDENGOLIATH) != 0)
    {
        return 0;
    }
    if (character_includedInTransformMask(arg0->unk184, arg1) == 0)
    {
        return 0;
    }
    if (baflag_isTrue(arg0, 0x3F) != 0) {
        return 0;
    }
    if (func_8009CA70(arg0, bs_getCurrentState(arg0), 0x20) != 0)
    {
        return 0;
    }
    if (func_800A9C98() != 0)
    {
        return 0;
    }
    return 1;
}

s32 func_800F3A78(PlayerState *self, s32 arg1, s32 arg2) {
    s32 sp24;

    if (!func_800F3930(self, arg1, arg2)) {
        return 0;
    }
    if (func_8009E674(self, 0x8000)) {
        return 0;
    }
    sp24 = func_800F38A8(self, arg2);
    if (bastick_distance(self) != 0.0f && !sp24) {
        return 0;
    }
    if (!func_800F5FA8(self->unk184)) {
        return 0;
    }
    if (func_800A9C98()) {
        return 0;
    }
    return 1;
}

f32 func_800F3B3C(PlayerState *self, f32 *arg1, s32 arg2) {
    s32 *sp1C;

    func_8009E154(self, arg2, arg1);
    func_8008E9B8(self, (s32 *)&sp1C);
    return sp1C[arg2];
}

f32 func_800F3B90(PlayerState *self, f32 *arg1) {
    return func_800F3B3C(self, arg1, 0);
}

void player_getCoords_Dupe(PlayerState* self, f32* arg1)
{
    player_getCoords(self,arg1);
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core2/1ECD170/func_800F3BD0.s")
#else
// NONMATCHING: jump table lives in asm/data (jtbl_80125F00/jtbl_80125F28), so C cannot own it; IDO builds its own
// table in .rodata. Same case -> body mapping, same jal list in order, same float constants.
void func_800F3BD0(PlayerState *arg0, s32 arg1, f32 *arg2) {
    switch (arg1) {
    case 1:
        func_80092D44(arg0, arg2);
        break;
    case 2:
        func_80092E5C(arg0, arg2);
        break;
    case 3:
        func_80092C00(arg0, arg2);
        break;
    case 4:
        func_80092C24(arg0, arg2);
        break;
    case 6:
        func_80092C48(arg0, arg2);
        break;
    case 7:
        func_80092DC0(arg0, arg2);
        break;
    case 8:
        func_8009C188(arg0, arg2);
        break;
    case 9:
        func_80092D9C(arg0, arg2);
        break;
    case 5:
        player_getCoords(arg0, arg2);
        switch (player_getTransformation(arg0)) {
        case 1:
            if (func_800F40EC(arg0) == 2) {
                arg2[1] += 70.0f;
            } else if (func_800F6720(arg0->unk184) == 0) {
                arg2[1] += 100.0f;
            } else {
                arg2[1] += 70.0f;
            }
            break;
        case 2:
            arg2[1] += 85.0f;
            break;
        case 6:
            arg2[1] += 85.0f;
            break;
        case 7:
            arg2[1] += 130.0f;
            break;
        case 0xB:
            arg2[1] += 55.0f;
            break;
        case 0xC:
            arg2[1] += 45.0f;
            break;
        case 0xE:
            arg2[1] += 575.0f;
            break;
        case 0xF:
            arg2[1] += 90.0f;
            break;
        case 0x10:
            arg2[1] += 130.0f;
            break;
        case 0x11:
            arg2[1] += 40.0f;
            break;
        case 0x12:
            arg2[1] += 130.0f;
            break;
        case 0x13:
            arg2[1] += 400.0f;
            break;
        default:
            arg2[1] += 100.0f;
            break;
        }
        break;
    default:
        player_getCoords_Dupe(arg0, arg2);
        break;
    }
}
#endif

void func_800F3E84(PlayerState *self, f32 *arg1) {
    arg1[0] = func_8009BFCC(self);
    arg1[1] = yaw_get(self);
    arg1[2] = baroll_get(self);
}

s32 func_800F3ED0(PlayerState *self)
{
    s32 state;

    state = bs_getCurrentState(self);
    if (baflag_isTrue(self, 0x1B)) {
        return 0xD;
    }
    if (baflag_isTrue(self, 0x17)) {
        return 4;
    }
    if (func_8009CBDC(self, state) == 9) {
        return 0xA;
    }
    if (func_8009CBDC(self, state) == 0x12) {
        return 0xC;
    }
    if (func_8009CBDC(self, state) == 0x13) {
        return 0xE;
    }
    if (func_8009CBDC(self, state) == 8) {
        return 9;
    }
    if (func_8009CBDC(self, state) == 0xA) {
        return 5;
    }
    if (baflag_isTrue(self, 9)) {
        return 1;
    }
    if (func_8009E674(self, 0x80)) {
        switch (_bashoes_entrypoint_1(self)) {
        case 3:
            return 6;
        case 4:
            return 0x10;
        case 5:
            return 0xF;
        }
    }
    switch (state) {
    case 14: case 52: case 60: case 63: case 65: case 68: case 288:
        return 1;
    case 26: case 27: case 28: case 29: case 30: case 164: case 165:
        return 3;
    case 8: case 21: case 22: case 23: case 69:
        if (bastatetimer_isActive(self, 3)) {
            return 6;
        }
        return 8;
    case 11:
        return 2;
    case 9: case 10: case 12: case 13: case 15: case 16: case 17: case 18:
    case 19: case 20: case 24: case 25: case 31: case 32: case 33: case 34:
    case 35: case 36: case 37: case 38: case 39: case 40: case 41: case 42:
    case 43: case 44: case 45: case 46: case 47: case 48: case 49: case 50:
    case 51: case 53: case 54: case 55: case 56: case 57: case 58: case 59:
    case 61: case 62: case 64: case 66: case 67:
    default:
        if (func_8008EF3C(self, 0)) {
            return 0xB;
        }
        return 0;
    }
}

s32 func_800F40EC(PlayerState *self) {
    s32 state;

    state = bs_getCurrentState(self);
    if (player_getTransformation(self) == 0xC) {
        if (!func_80096544(self)) {
            return 0;
        }
        if (player_getWaterHeight(self) - player_getGroundHeight(self) < 50.0f) {
            return 0;
        }
    }
    if (func_8009CA70(self, state, 1) || func_8009CA70(self, state, 0x40000)) {
        return 1;
    }
    if (state == 5) {
        if (_bsjump_entrypoint_16(self)) {
            return 1;
        }
        return 0;
    }
    if (func_8009CA70(self, state, 2)) {
        return 2;
    }
    return 0;
}

void func_800F4200(PlayerState *self, f32 *arg1) {
    f32 sp24[3];
    f32 sp18[3];

    player_getCoords(self, sp24);
    func_8009C1CC(self, sp18);
    ml_vec3f_sum(arg1, sp24, sp18);
}

s32 func_800F4244(PlayerState *self) {
    return self->unk17C;
}

s32 func_800F424C(PlayerState *self) {
    s32 idx;
    s32 r;
    s32 t;

    if (!self->unk17C) {
        return 0;
    }
    if (func_8009E674(self, 4)) {
        return 0;
    }
    if (func_8009E674(self, 0x2000)) {
        return 0;
    }
    if (func_8008E124(self)) {
        return 0;
    }
    if (!func_8008E974(self)) {
        return 0;
    }
    if (func_800F8004(self->unk184)) {
        return 0;
    }
    if (!func_8008DAA8(self)) {
        idx = character_getActiveIndex();
        if (idx != -1) {
            t = character_getTransform(idx) == 0x11;
            r = func_800F6D24(idx);
            if (t && r) {
                return 0;
            }
        }
    }
    return 1;
}

s32 func_800F4354(s32 arg0) {
    if (D_801235D0[arg0].unk0 >= 0) {
        return D_801235D0[arg0].unk0;
    }
    D_801235D0[arg0].unk0 = D_801235D0[arg0].unk4();
    return D_801235D0[arg0].unk0;
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core2/1ECD170/func_800F43A8.s")
#else
// NONMATCHING: same frame and instructions, different s-register assignment (s0/s1/s3 in place of
// s2/s1/s0) and the second loop walks the pointer (sw 0(s2) + addiu s2,s2,4) where the original indexes
// (sll s0,2 + addu + sw 0(t9)); the `% 4` pad is a branch in the original and a subu/addu here
PlayerState *func_800F43A8(s32 arg0) {
    s32 size;
    PlayerState *p;
    s32 i;
    s32 r;

    size = 0x19C;
    p = heap_alloc(0x19C);
    for (i = 0; (u32)i < 0x56u; i++) {
        r = func_800F4354(i);
        size += r;
        if (r % 4 != 0) {
            size += 4 - r % 4;
        }
        p = heap_realloc(p, size);
    }
    bzero(p, size);
    size = 0x19C;
    for (i = 0; i != 0x56; i++) {
        ((s32 *)p)[i] = (s32)p + size;
        r = func_800F4354(i);
        size += r;
        if (r % 4 != 0) {
            size += 4 - r % 4;
        }
    }
    p->unk180 = 0;
    p->unk184 = arg0;
    func_80098C48(p);
    func_800F44DC(p, 1);
    return p;
}
#endif

void func_800F44DC(PlayerState *self, s32 arg1) {
    self->unk17C = arg1;
    func_8010F9C0(func_800A4C88(self), (arg1) ? 2 : 1);
}

void func_800F4524(PlayerState *self, s32 arg1) {
    self->unk180 = arg1;
}

void func_800F452C(PlayerState *self, f32 *arg1) {
    func_8009C0BC(self, arg1);
    func_80095C94(self);
    func_800A10A0(self);
    func_800A4030(self);
    func_800A4B08(self);
    func_800A380C(self);
}

void func_800F457C(PlayerState* arg0, s32 arg1)
{
	if (arg1 == 0) {
		func_8009CCA4(arg0);
		return;
	}
	func_8009CCFC(arg0,arg1);
}

void func_800F45B0(PlayerState *self, s32 arg1, f32 *arg2) {
    func_8009CCFC(self, arg1);
    func_8009CD70(self, arg2);
}

void func_800F45E0(PlayerState *self, f32 *arg1) {
    func_8009BF5C(self, arg1[0]);
    yaw_setIdeal(self, arg1[1]);
    baroll_setIdeal(self, arg1[2]);
    func_8009BFBC(self);
    yaw_applyIdeal(self);
    baroll_applyIdeal(self);
}

void func_800F4648(PlayerState *self, f32 *arg1) {
    f32 sp24[3];
    f32 sp18[3];

    player_getCoords(self, sp24);
    ml_getdiff_vec3f(sp18, arg1, sp24);
    func_8009C1F8(self, sp18);
}

void func_800F468C(PlayerState* self)
{
    if ((self->unk17C != 0) && (self->unk180 == 0) && (func_800EA09C() == 2))
    {
        func_800991B0(self);
    }
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core2/1ECD170/func_800F46D8.s")
#else
// NONMATCHING: frame 0x18 vs 0x30 (the argument is spilled to 0x18(sp) instead of kept in s0), the
// equality exit is a bne + b instead of a bnel with the load in its delay slot, and the 4x-unrolled
// loop's store/load pairs are scheduled in reverse order
PlayerState *func_800F46D8(PlayerState *arg0) {
    s32 i;
    PlayerState *new;
    s32 delta;

    func_80099544(arg0);
    new = defrag(arg0);
    if (new == arg0) {
        return new;
    }
    delta = (s32)new - (s32)arg0;
    ((s32 *)new)[0] += delta;
    ((s32 *)new)[1] += delta;
    for (i = 2; i != 0x56; i++) {
        ((s32 *)new)[i] += delta;
    }
    return new;
}
#endif
