#include "core2/1EE9AB0.h"

typedef struct {
    u8 pad0[0x34];
    f32 *unk34;
    u8 pad38[0x5C - 0x38];
    s32 *unk5C;
    u8 pad60[0x64 - 0x60];
    s32 unk64;
    s32 unk68;
    s32 unk6C;
    u8 unk70;
    u8 unk71;
    u8 unk72;
    u8 pad73;
    f32 unk74[3];
    f32 unk80[3];
    f32 unk8C[3];
} CamState;

void func_800F5B38(s32, f32 *);
void func_801125D8(PlayerState *, f32);
void func_80116050(PlayerState *, f32);
void func_800A509C(PlayerState *);
s32 func_80110840(CamState *self);
void func_801107F0(CamState *self, f32 *arg1);
void func_80113410(CamState *);
void func_8011337C(CamState *);
void func_80115DEC(CamState *, f32, f32);
void func_80112D90(CamState *, f32, f32, s32, s32);
void _ncba1p_entrypoint_5(PlayerState *, s32);
void _ncba1p_entrypoint_1(CamState *);
void _ncba1p_entrypoint_13(PlayerState *, f32 *, f32 *);
void _ncbatarget_entrypoint_4(CamState *, s32);
void _ncbatarget_entrypoint_5(CamState *);
void func_80110970(CamState *, f32);
void func_8011539C(PlayerState *);
void func_80115D08(PlayerState *, f32, f32, f32, f32);
s32 func_80110E00();
void func_80110280(CamState *);
s32 func_801138A0(CamState *);
void func_801138F4(CamState *);
void func_80110A68(CamState *self, f32 *arg1, f32 *arg2);
void func_80110790(CamState *self, f32 *arg1);
s32 func_80092BC4(PlayerState *);
f32 func_80092BD0(PlayerState *);
void func_80111680(f32 *, f32 *, f32 *, f32 *, f32, f32, f32 *);
void func_80111DB0(CamState *, f32 *, f32 *, f32 *);
void func_80111E88(f32, f32 *, f32 *, f32, f32);
void func_80111590(CamState *self, f32 arg1, f32 arg2, f32 arg3, f32 arg4);
void func_801113B8(CamState *self);
void func_80111B8C(CamState *, f32, f32);
void func_801120CC(CamState *, f32, f32, f32);
void func_80112398(CamState *);
s32 func_801115C8(f32 *arg0, f32 arg1, f32 *arg2, f32 *arg3, f32 *arg4);
f32 func_800F212C(f32, f32);
void func_8011607C(CamState *, s32);
void func_8011347C(CamState *);
void func_801123D4(CamState *);
void func_80115A9C(CamState *);
void func_80112A84(CamState *);
void func_801154A4(CamState *);
void func_80112648(CamState *);
void func_80114DD8(CamState *);
void func_80113D30(CamState *);
void _ncba1p_entrypoint_3(CamState *, f32 *, f32 *);
void func_80116024(CamState *, f32 *);
void _ncbawaypoint_entrypoint_1(CamState *);
void func_80114D98(CamState *);
f32 func_80115E88(CamState *);
s32 func_801111D0(CamState *, f32);
s32 func_80111198(CamState *self, f32 arg1);
s32 func_80111154(CamState *self, f32 arg1);
f32 func_801112B0(CamState *self);
void func_80111F70(CamState *self, f32 *arg1, f32 *arg2, s32 arg3, s32 arg4);
s32 func_8011329C(CamState *);
void func_80111C04(CamState *self);
void func_8011106C(CamState *self, f32 *arg1);
f32 func_800FF060(f32, f32 *, f32, f32, f32, f32);
s32 func_80112E84(CamState *);
s32 func_8011349C(f32 *, f32 *);
f32 sqrtf(f32);
s32 func_800F6640(s32);
s32 func_800F6690(s32);
void _ncbaspline_entrypoint_1(CamState *);
void func_80115FB0(CamState *);
void func_801125B8(CamState *);
void func_80110720(CamState *self, s32 arg1);
void func_80110C88(PlayerState *self);
s32 func_8010FFD0(s32);
void func_80113640(CamState *, f32 *, f32 *);
void func_8010FE14(s32, f32 *, f32 *);
s32 func_8010FF80(s32);
void func_800CA3A4(s32, f32);
s32 func_80110898(CamState *self);
void func_80111A98(CamState *self);
void func_80111ABC(CamState *self, f32 *arg1);
void func_80111A38(CamState *self, f32 *arg1, f32 *arg2);
void func_800A4EFC(PlayerState *, f32);
void _ncbastring_entrypoint_4(PlayerState *);
s32 func_801106A0(CamState *self);
void func_80110770(CamState *self, f32 *arg1);
void func_80111348(CamState *self);

typedef struct {
    void (*unk0)();
    void (*unk4)();
    void (*unk8)();
    s16 unkC;
    s16 unkE;
} Struct801247A0;

extern Struct801247A0 D_801247A0[];
extern s16 D_80137372;
extern s16 D_80137340[25];
extern s32 (*D_80124950[])(void);

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EE9AB0/func_801101C0.s")
#else
// NONMATCHING: original materialises &D_80137372 twice (s2 and s4); mine reuses s2 (move s4,s2), and the two addu operands are swapped
void func_801101C0(void) {
    s16 *p;
    s16 *end;
    s32 (**tab)(void);
    s32 v;
    s32 t;

    p = D_80137340;
    D_80137372 = 0x98;
    end = &D_80137372;
    tab = D_80124950;
    do {
        *p = (*tab)();
        v = *p;
        t = v % 4;
        D_80137372 = D_80137372 + v + (t ? 4 - t : 0);
        p++;
        tab++;
    } while (p != end);
}
#endif


#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EE9AB0/func_80110280.s")
#else
// NONMATCHING: original loop is unrolled 4x with a peeled first iteration (counter 1..25); mine is a rolled 24-iteration loop over the same elements
void func_80110280(CamState *self) {
    u32 *out;
    s16 *sizes;
    s32 off;
    s32 i;
    s32 t;

    out = (u32 *)self;
    sizes = D_80137340;
    out[0] = (u32)self + 0x98;
    off = 0x98;
    for (i = 0; i < 24; i++) {
        t = sizes[i] % 4;
        off += sizes[i] + (t ? 4 - t : 0);
        out[i + 1] = (u32)self + off;
    }
}
#endif

CamState *func_80110424(s32 arg0, s32 arg1) {
    s32 size;
    CamState *self;

    size = D_80137372;
    self = heap_alloc(size);
    bzero(self, size);
    func_80110280(self);
    self->unk64 = arg0;
    self->unk68 = arg1;
    func_80110720(self, 1);
    func_8010FFB0(self->unk64, (s32)self->unk74, (s32)self->unk80);
    _ncba1p_entrypoint_1(self);
    func_80112398(self);
    _ncbaspline_entrypoint_1(self);
    func_8011337C(self);
    func_80111348(self);
    func_80115FB0(self);
    func_801125B8(self);
    func_80110C88((PlayerState *)self);
    self->unk6C = 0;
    self->unk72 = 0;
    self->unk71 = 0;
    ml_vec3f_clear(self->unk8C);
    return self;
}

void func_801104F4(CamState *self) {
    func_801106A8((PlayerState *)self, 0);
    func_80113410(self);
    heap_free(self);
}

void func_80110528(CamState *self) {
    f32 sp2C[3];
    f32 sp20[3];

    if (func_801138A0(self)) {
        func_801138F4(self);
    }
    func_80112524((PlayerState *)self, sp2C);
    func_80110A68(self, sp20, sp2C);
    func_80110790(self, sp20);
}

void func_80110588(PlayerState *arg0) {
    f32 sp34[3];
    f32 sp28[3];
    CamState *self;

    self = (CamState *)arg0;
    if (self->unk70) {
        func_8011607C(self, 0);
        if (!self->unk72) {
            func_8011347C(self);
            func_801123D4(self);
            func_80115A9C(self);
            func_80112A84(self);
            func_801154A4(self);
            func_80112648(self);
            func_80114DD8(self);
            func_80113D30(self);
            if (D_801247A0[self->unk6C].unk4 != NULL) {
                D_801247A0[self->unk6C].unk4(self);
            }
        }
        ml_vec3f_clear(self->unk8C);
        ml_vec3f_copy(sp34, self->unk74);
        ml_vec3f_copy(sp28, self->unk80);
        if (self->unk71) {
            _ncba1p_entrypoint_3(self, sp34, sp28);
        }
        func_80116024(self, sp28);
        func_8010FE14(self->unk64, sp34, sp28);
        if (*self->unk5C) {
            _ncbawaypoint_entrypoint_1(self);
        }
    }
}

s32 func_801106A0(CamState *self) {
    return self->unk6C;
}

void func_801106A8(PlayerState *self, s32 arg1) {
    if (arg1 != ((CamState *)self)->unk6C) {
        if (D_801247A0[((CamState *)self)->unk6C].unk8 != NULL) {
            D_801247A0[((CamState *)self)->unk6C].unk8(self);
        }
        if (D_801247A0[arg1].unk0 != NULL) {
            D_801247A0[arg1].unk0(self);
        }
        ((CamState *)self)->unk6C = arg1;
    }
}

void func_80110720(CamState *self, s32 arg1) {
    self->unk70 = arg1;
}

void func_80110728(CamState *self, s32 arg1) {
    self->unk71 = arg1;
}

void func_80110730(CamState *self, s32 arg1) {
    self->unk72 = arg1;
    func_80113410(self);
    if (arg1 == 0) {
        func_8011337C(self);
    }
}

void func_80110770(CamState *self, f32 *arg1) {
    ml_vec3f_copy(self->unk74, arg1);
}

void func_80110790(CamState *self, f32 *arg1) {
    ml_vec3f_copy(self->unk80, arg1);
}

void func_801107B0(CamState *self, f32 *arg1) {
    character_getCoords(self->unk68, arg1);
}

void func_801107D0(CamState *self, f32 *arg1) {
    func_800F5B38(self->unk68, arg1);
}

void func_801107F0(CamState *self, f32 *arg1) {
    ml_vec3f_copy(arg1, self->unk74);
}

void func_80110818(s32 arg0, Vec3f *arg1) {
    ml_vec3f_copy((f32 *)arg1, ((CamState *)arg0)->unk80);
}

s32 func_80110840(CamState *self) {
    return self->unk68;
}

void func_80110848(CamState *self, f32 *arg1, f32 *arg2) {
    ml_vec3f_copy(arg1, self->unk74);
    ml_vec3f_copy(arg2, self->unk80);
}

u8 func_80110888(CamState *self) {
    return self->unk71;
}

u8 func_80110890(CamState *self) {
    return self->unk72;
}

s32 func_80110898(CamState *self) {
    return self->unk64;
}

void func_801108A0(PlayerState *self) {
    s32 sp3C;
    f32 sp30[3];
    f32 sp24[3];

    func_8010FFB0(((CamState *)self)->unk64, (s32)sp30, (s32)sp24);
    func_80110770((CamState *)self, sp30);
    func_80110790((CamState *)self, sp24);
    func_80111348((CamState *)self);
    sp3C = func_801106A0((CamState *)self);
    func_801106A8(self, 0);
    func_801106A8(self, sp3C);
    _ncba1p_entrypoint_1((CamState *)self);
    func_80112398((CamState *)self);
}

void func_80110928(CamState *self) {
    f32 sp1C[3];

    func_800F5B38(self->unk68, sp1C);
    func_80110970(self, ml_normalizeAngle_f(sp1C[1] + 180.0f));
}

void func_80110970(CamState *self, f32 arg1) {
    f32 sp34[3];
    f32 sp28[3];

    if (self->unk6C == 8 || self->unk6C == 0x11 || self->unk6C == 0x13 || self->unk6C == 2) {
        character_getCoords(self->unk68, sp34);
        sp34[1] += 100.0f;
        ml_vec3f_assign_value(sp28, 0.0f, arg1, 0.0f);
        func_8010FE14(self->unk64, sp34, sp28);
        func_800CA3A4(func_8010FF80(self->unk64), 300.0f);
        func_801108A0((PlayerState *)self);
    }
}

void func_80110A24(PlayerState *self, f32 *arg1, f32 *arg2) {
    f32 sp1C[3];

    func_80112524(self, sp1C);
    func_800A516C(arg1, sp1C, arg2);
    arg1[2] = 0.0f;
}

void func_80110A68(CamState *self, f32 *arg1, f32 *arg2) {
    func_800A516C(arg1, arg2, self->unk74);
}

s32 func_80110A9C(CamState *self, f32 *arg1, f32 *arg2) {
    f32 sp34[3];
    f32 sp28[3];
    f32 sp24;

    if (!character_existsAtIndex(self->unk68) || !func_800F6438(self->unk68) || !func_800F6640(self->unk68) || !func_800F6690(self->unk68)) {
        return 0;
    }
    sp24 = func_80112550((PlayerState *)self, sp34);
    ml_getdiff_vec3f(sp28, arg1, sp34);
    *arg2 = sqrtf(sp28[0] * sp28[0] + sp28[1] * sp28[1] + sp28[2] * sp28[2]) - sp24;
    return 1;
}

void func_80110B68(CamState *self, s32 arg1) {
    if (arg1) {
        if (character_existsAtIndex(self->unk68)) {
            func_800F7B9C(self->unk68, 0x6C);
            func_80093700(character_getPlayerState(self->unk68), 1);
        }
    } else {
        if (character_existsAtIndex(self->unk68)) {
            func_800F7B9C(self->unk68, 0x6B);
            func_80093700(character_getPlayerState(self->unk68), 0);
        }
    }
}

void func_80110BF0(PlayerState *self) {
    _ncba1p_entrypoint_5(self, 1);
    _ncba1p_entrypoint_6(self, ((CamState *)self)->unk74);
    _ncba1p_entrypoint_7(self, ((CamState *)self)->unk80);
}

void func_80110C2C(PlayerState *self) {
    s32 tmp;

    tmp = _ncba1p_entrypoint_10(self);
    if (tmp != 0 && tmp != 3) {
        if (((CamState *)self)->unk72) {
            _ncba1p_entrypoint_13(self, ((CamState *)self)->unk74, ((CamState *)self)->unk80);
        }
        _ncba1p_entrypoint_5(self, 3);
    }
}

void func_80110C88(PlayerState *self) {
    func_80110CC0(self, 550.0f, 620.0f, 150.0f, 10.0f);
}

void func_80110CC0(PlayerState *self, f32 arg1, f32 arg2, f32 arg3, f32 arg4) {
    func_8011539C(self);
    func_80115D08(self, arg1, arg2, arg3, arg4);
}

void func_80110D08()
{
    func_80115864();
}

void func_80110D28(PlayerState *self, s32 arg1) {
    func_80116050(self, (f32)arg1);
}

void func_80110D58(PlayerState *self, f32 arg1) {
    func_801125D8(self, arg1);
}

void func_80110D80()
{
    func_8011396C();
}

void func_80110DA0()
{
    func_80115460();
}

void func_80110DC0()
{
    func_8011546C();
}

void func_80110DE0()
{
    func_80115478();
}

s32 func_80110E00(self, arg1)
    CamState *self;
    s32 arg1;
{
    func_80114D98(self);
    switch (arg1) {
        case 2:
            switch (D_801247A0[self->unk6C].unkE) {
                case 1:
                    func_80111198(self, func_800F5AE0(self->unk68));
                    break;
                case 2:
                    func_80111198(self, func_80115E88(self));
                    break;
            }
            return func_80111154(self, func_801112B0(self) + 180.0f);
        case 0:
            return func_801111D0(self, -45.0f);
        case 1:
            return func_801111D0(self, 45.0f);
    }
    return 0;
}

s32 func_80110EFC(CamState *self) {
    if (D_801247A0[self->unk6C].unkC) {
        return func_80110E00(self);
    }
    return 0;
}

void func_80110F44(PlayerState *self) {
    f32 sp44[3];
    f32 sp38[3];
    f32 sp2C[3];

    func_80112524(self, sp44);
    func_801107F0((CamState *)self, sp38);
    ml_getdiff_vec3f(sp2C, sp38, sp44);
    func_800A4EFC(character_getPlayerState(func_80110840((CamState *)self)), ml_vec2f_magnitude(sp2C));
    if (((CamState *)self)->unk6C == 0x11) {
        _ncbastring_entrypoint_4(self);
    }
}

CamState *func_80110FCC(CamState *self, s32 arg1) {
    CamState *prev;

    prev = self;
    self = defrag(self);
    if (prev != self) {
        func_80110280(self);
    }
    self->unk64 = arg1;
    return self;
}

void func_80111018(CamState *self, CamState *src) {
    func_80113410(self);
    rare_memcpy((u8 *)self + 0x98, (u8 *)src + 0x98, D_80137372 - 0x98);
    func_8011337C(self);
    _ncba1p_entrypoint_1(self);
}

void func_8011106C(CamState *self, f32 *arg1) {
    ml_vec3f_copy(arg1, self->unk8C);
}

void func_80111094(CamState *self, f32 *arg1) {
    ml_vec3f_sum(arg1, self->unk74, self->unk8C);
}

void func_801110C4(CamState *self, f32 *arg1) {
    ml_getdiff_vec3f(self->unk8C, arg1, self->unk74);
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EE9AB0/func_801110EC.s")
#else
// NONMATCHING: unused arg1 is dead-stored to its home slot sp+28; result kept in $v1 then moved to $v0 instead of set in $v0 directly
s32 func_801110EC(CamState *arg0, s32 arg1, s32 arg2) {
    s32 ret;

    if (arg0->unk6C == 0x14) {
        _ncbatarget_entrypoint_5(arg0);
        _ncbatarget_entrypoint_4(arg0, arg2);
        ret = 1;
    } else {
        ret = 0;
    }
    return ret;
}
#endif

s32 func_8011113C(void) {
    return 0;
}

s32 func_80111144(void) {
    return 0;
}

s32 func_8011114C(void) {
    return 0;
}

s32 func_80111154(CamState *self, f32 arg1) {
    func_80112D90(self, ml_normalizeAngle_f(arg1), 75.0f, 2, 2);
    return 1;
}

s32 func_80111198(CamState *self, f32 arg1) {
    func_80115DEC(self, ml_normalizeAngle_f(arg1), 75.0f);
    return 1;
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EE9AB0/func_801111D0.s")
#else
// NONMATCHING: 0.2f loads as .rodata (+0x10) where the original names D_80126540; everything else identical (frame 0x58, jal list, branch shape)
s32 func_801111D0(CamState *self, f32 arg1) {
    f32 sp4C[3];
    f32 sp40[3];
    f32 sp34[3];
    f32 sp30;
    f32 ang;
    f32 sp20[3];

    func_801107F0(self, sp4C);
    func_80112550((PlayerState *)self, sp34);
    ml_getdiff_vec3f(sp40, sp4C, sp34);
    func_800F1EA4(sp40, &sp30);
    ang = ml_normalizeAngle_f(sp30 + arg1);
    if (func_80112E84(self) == 1) {
        goto found;
    }
    func_800EF934(sp20, sp40, arg1 * 0.2f);
    ml_vec3f_add(sp20, sp34);
    if (!func_8011349C(sp4C, sp20)) {
        return 0;
    }
found:
    func_80112D90(self, ang, 45.0f, 1, 2);
    return 1;
}
#endif


f32 func_801112B0(CamState *self) {
    PlayerState *ps;
    f32 ret;

    ps = character_getPlayerState(self->unk68);
    if (func_80092BC4(ps)) {
        ret = func_80092BD0(ps) - 180.0f;
    } else {
        ret = func_800F5F24(self->unk68);
    }
    return ret;
}

void func_80111310(CamState *self) {
    func_800A509C(character_getPlayerState(func_80110840(self)));
}

s32 func_80111340() 
{
    return 0x8C;
}

void func_80111348(CamState *self) {
    func_801113B8(self);
    func_80111590(self, 10.0f, 10.0f, 120.0f, 120.0f);
    func_80111B8C(self, 1.4f, 14.0f);
    func_801120CC(self, 2000.0f, 4000.0f, -4000.0f);
}

void func_801113B8(CamState *self) {
    ml_vec3f_clear(self->unk34 + 4);
    ml_vec3f_clear(self->unk34 + 9);
    ml_vec3f_clear(self->unk34 + 14);
    ml_vec3f_clear(self->unk34 + 17);
}

void func_80111410(CamState *self, f32 *arg1, f32 *arg2, f32 arg3) {
    f32 sp34[3];
    f32 sp30;
    f32 mag;
    f32 sp20[3];
    f32 inv;
    f32 dt;

    sp34[0] = ml_absNormalizeAngle_f(arg1[0] - arg2[0]);
    sp34[1] = ml_absNormalizeAngle_f(arg1[1] - arg2[1]);
    sp34[2] = ml_absNormalizeAngle_f(arg1[2] - arg2[2]);
    mag = sqrtf(sp34[0] * sp34[0] + sp34[1] * sp34[1] + sp34[2] * sp34[2]);
    if (mag != 0.0f) {
        dt = time_getDelta();
        inv = 1.0f / mag;
        sp20[0] = (self->unk34[2] * dt) * (sp34[0] * inv);
        sp20[1] = (self->unk34[3] * dt) * (sp34[1] * inv);
        sp20[2] = (arg3 * dt) * (sp34[2] * inv);
        sp20[0] = func_800F212C(sp20[0], sp34[0]);
        sp20[1] = func_800F212C(sp20[1], sp34[1]);
        sp20[2] = func_800F212C(sp20[2], sp34[2]);
        arg2[0] += sp20[0];
        arg2[1] += sp20[1];
        arg2[2] += sp20[2];
    }
}

void func_80111590(CamState *self, f32 arg1, f32 arg2, f32 arg3, f32 arg4) {
    self->unk34[0] = arg1;
    self->unk34[1] = arg2;
    self->unk34[2] = arg3;
    self->unk34[3] = arg4;
}

s32 func_801115C8(f32 *arg0, f32 arg1, f32 *arg2, f32 *arg3, f32 *arg4) {
    f32 d1;
    f32 d2;

    d1 = ml_vec3f_dot_product(arg0, arg2);
    d2 = ml_vec3f_dot_product(arg0, arg3);
    if ((((d1 < arg1) && (arg1 < d2)) || ((arg1 < d1) && (d2 < arg1))) && (d2 != d1)) {
        *arg4 = (arg1 - d1) / (d2 - d1);
        return 1;
    } else {
        return 0;
    }
}

void func_80111680(f32 *arg0, f32 *arg1, f32 *arg2, f32 *arg3, f32 arg4, f32 arg5, f32 *arg6) {
    f32 spFC[3];
    f32 spF0[3];
    f32 spE4[3];
    f32 spD8[3];
    f32 spCC[3];
    f32 spC0[3];
    f32 spB4[3];
    s32 i;
    s32 n;
    f32 total;
    f32 magsum;
    f32 dt;
    f32 sp94[3];
    f32 sp90;
    f32 sp8C;
    f32 sp80[3];
    f32 sp74[3];
    s32 sp70;
    s32 sp6C;
    f32 sp68;

    dt = 0.0033333334f;
    magsum = 0.0f;
    total = magsum;
    sp70 = 0;
    sp6C = 0;
    if (ml_vec3f_distance(arg0, arg1) < 0.01f) {
        ml_vec3f_copy(arg1, arg0);
        ml_vec3f_clear(arg3);
    }
    if (ml_vec3f_distance(arg0, arg6) < 0.01f) {
        ml_getdiff_vec3f(sp80, arg2, arg0);
        if (ml_vec3f_is_zero(sp80)) {
            ml_vec3f_assign_value(sp80, 1.0f, 0.0f, 0.0f);
        }
        ml_vec3f_assign_value(sp74, 0.0f, 1.0f, 0.0f);
        ml_vec3f_cross_product(sp94, sp80, sp74);
        ml_vec3f_normalizeMagnitude(sp94);
        sp90 = ml_vec3f_dot_product(sp94, arg0);
        ml_vec3f_normalizeMagnitude(sp80);
        sp8C = ml_vec3f_dot_product(sp80, arg0);
        sp70 = sp6C = 1;
    }
    n = func_800D8FEC() * 5;
    for (i = 0; i < n; i++) {
        ml_getdiff_vec3f(spFC, arg0, arg1);
        ml_vec3f_apply_scale(spFC, arg4);
        ml_getdiff_vec3f(spF0, spFC, arg3);
        ml_vec3f_apply_scale(spF0, arg5);
        ml_vec3f_copy(spE4, arg3);
        ml_vec3f_copy(spD8, spE4);
        ml_vec3f_translate_scale(spD8, spF0, dt);
        ml_vec3f_copy(spCC, arg1);
        ml_vec3f_sum(spB4, spE4, spD8);
        ml_vec3f_apply_scale(spB4, 0.5f * dt);
        if (sp70 || sp6C) {
            ml_vec3f_sum(spC0, spCC, spB4);
            if (sp70 && func_801115C8(sp94, sp90, arg1, spC0, &sp68)) {
                ml_vec3f_apply_scale(spB4, sp68);
                sp70 = 0;
                ml_vec3f_translate_scale(spD8, sp94, -ml_vec3f_dot_product(spD8, sp94));
            } else if (sp6C && func_801115C8(sp80, sp8C, arg1, spC0, &sp68)) {
                ml_vec3f_apply_scale(spB4, sp68);
                sp6C = 0;
                ml_vec3f_translate_scale(spD8, sp80, -ml_vec3f_dot_product(spD8, sp94));
            }
        }
        ml_vec3f_sum(spC0, spCC, spB4);
        total += ml_vec3f_distance(arg3, spD8) / n;
        ml_vec3f_copy(arg1, spC0);
        ml_vec3f_copy(arg3, spD8);
        magsum += ml_vec3f_magnitude(spB4);
    }
    ml_vec3f_copy(arg6, arg0);
}

void func_80111A38(CamState *self, f32 *arg1, f32 *arg2) {
    f32 sp2C[3];

    func_80112550((PlayerState *)self, sp2C);
    func_80111680(arg1, arg2, sp2C, self->unk34 + 9, self->unk34[12], self->unk34[13], self->unk34 + 14);
}

void func_80111A98(CamState *self) {
    func_801107F0(self, self->unk34 + 0x17);
}

void func_80111ABC(CamState *self, f32 *arg1) {
    ml_vec3f_copy(self->unk34 + 0x1A, arg1);
}

void func_80111AE0(CamState *self, f32 *arg1) {
    f32 sp24[3];
    s32 sp20;

    sp20 = func_80110898(self);
    func_801107F0(self, sp24);
    if (func_8010FFD0(sp20)) {
        ml_vec3f_clear(self->unk34 + 9);
        func_80113640(self, sp24, arg1);
        func_80110770(self, arg1);
    } else {
        func_80111A98(self);
        func_80111ABC(self, arg1);
        func_80111A38(self, arg1, sp24);
        func_80110770(self, sp24);
    }
}

void func_80111B8C(CamState *self, f32 arg1, f32 arg2) {
    PlayerState *ps;
    f32 mod;

    ps = character_getPlayerStateBounded(func_80110840(self));
    if (ps) {
        mod = player_getSpeedModifier(ps);
    } else {
        mod = 1.0f;
    }
    self->unk34[12] = arg1 * mod;
    self->unk34[13] = arg2 * mod;
}

void func_80111C04(CamState *self) {
    f32 sp34[3];
    f32 sp28[3];
    f32 dot;

    func_801107F0(self, self->unk34 + 20);
    ml_getdiff_vec3f(sp28, self->unk34 + 26, self->unk34 + 23);
    ml_getdiff_vec3f(sp34, self->unk34 + 20, self->unk34 + 23);
    ml_vec3f_normalizeMagnitude(sp28);
    ml_vec3f_normalizeMagnitude(sp34);
    dot = ml_vec3f_dot_product(sp28, sp34);
    if (dot < 0.0f || self->unk34[29] < 0.0f) {
        func_80110770(self, self->unk34 + 23);
    }
    self->unk34[29] = dot;
}

s32 func_80111CC8(CamState *self, f32 *arg1) {
    f32 sp34[3];
    f32 sp28[3];
    s32 sp24;

    sp24 = func_80110898(self);
    func_801107F0(self, sp34);
    if (func_8010FFD0(sp24)) {
        ml_vec3f_clear(self->unk34 + 9);
        func_80113640(self, sp34, arg1);
        func_80110770(self, arg1);
        return 0;
    }
    func_80111A98(self);
    func_80111ABC(self, arg1);
    func_80111A38(self, arg1, sp34);
    func_8011106C(self, sp28);
    ml_vec3f_add(sp34, sp28);
    func_80110770(self, sp34);
    if (func_8011329C(self)) {
        func_80111C04(self);
        return 1;
    } else {
        return 0;
    }
}

void func_80111DB0(CamState *self, f32 *arg1, f32 *arg2, f32 *arg3) {
    f32 sp34[3];
    f32 mag;
    f32 t;

    ml_getdiff_vec3f(sp34, arg1, arg2);
    mag = ml_vec3f_magnitude(sp34);
    if (0.01f < mag) {
        t = func_800FF060(mag, arg3, self->unk34[32], self->unk34[33], self->unk34[31], time_getDelta());
        if (mag < t) {
            *arg3 = 0.0f;
            t = mag;
        }
        ml_vec3f_translate_scale(arg2, sp34, t / mag);
    } else {
        *arg3 = 0.0f;
    }
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EE9AB0/func_80111E88.s")
#else
// NONMATCHING: original keeps the result in callee-saved $f20 (sdc1 0x10, frame 0x20); mine uses temp $f16 (frame 0x18) - same instructions, same order, same stores
void func_80111E88(f32 arg0, f32 *arg1, f32 *arg2, f32 arg3, f32 arg4) {
    f32 dt;
    f32 v;

    dt = time_getDelta();
    if (arg0 == *arg1) {
        *arg2 = 0.0f;
        return;
    }
    *arg2 = *arg2 + (((arg0 - *arg1) * arg3) - *arg2) * arg4 * dt;
    v = *arg1 + *arg2 * dt;
    if (arg0 < *arg1) {
        if (v < arg0) {
            *arg2 = 0.0f;
            v = arg0;
        }
    } else {
        if (arg0 < v) {
            *arg2 = 0.0f;
            v = arg0;
        }
    }
    *arg1 = v;
}
#endif


void func_80111F70(CamState *self, f32 *arg1, f32 *arg2, s32 arg3, s32 arg4) {
    f32 sp24;

    sp24 = arg2[1];
    func_80111DB0(self, arg1, arg2, (f32 *)arg3);
    arg2[1] = sp24;
    func_80111E88(arg1[1], &arg2[1], (f32 *)arg4, self->unk34[12], self->unk34[13]);
}

s32 func_80111FD4(CamState *self, f32 *arg1) {
    f32 sp3C[3];
    f32 sp30[3];
    s32 sp2C;

    sp2C = func_80110898(self);
    func_801107F0(self, sp3C);
    if (func_8010FFD0(sp2C)) {
        self->unk34[30] = 0.0f;
        func_80113640(self, sp3C, arg1);
        func_80110770(self, arg1);
        return 0;
    }
    func_80111A98(self);
    func_80111ABC(self, arg1);
    func_80111F70(self, arg1, sp3C, (s32)(self->unk34 + 30), (s32)(self->unk34 + 34));
    func_8011106C(self, sp30);
    ml_vec3f_add(sp3C, sp30);
    func_80110770(self, sp3C);
    if (func_8011329C(self)) {
        func_80111C04(self);
        return 1;
    } else {
        return 0;
    }
}

void func_801120CC(CamState *self, f32 arg1, f32 arg2, f32 arg3) {
    PlayerState *ps;
    f32 mod;

    ps = character_getPlayerStateBounded(func_80110840(self));
    if (ps) {
        mod = player_getSpeedModifier(ps);
    } else {
        mod = 1.0f;
    }
    self->unk34[31] = arg1 * mod;
    self->unk34[32] = arg2 * mod;
    self->unk34[33] = arg3 * mod;
}
