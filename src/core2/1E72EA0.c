#include "core2/1E72EA0.h"

void ml_vec3f_copy(f32 dst[3], f32 src[3]);
s32 player_getCurrentHealth(PlayerState *);
void player_affectCurrentHealth(PlayerState *, s32);
Actor *func_80106790(Unk80132ED0 *);
void func_8009EAE8(s32);
extern s32 _badata_entrypoint_33(PlayerState *self);
extern s32 _badata_entrypoint_20(PlayerState *self);
extern s32 _badata_entrypoint_26(PlayerState *self);
f32 yaw_get(PlayerState *self);
void player_getCoords(PlayerState *, f32[3]);
void func_800A34AC(PlayerState *, f32[3]);
void ml_vec3f_getVecFromYaw(f32[3], f32, f32);
void ml_vec3f_clear(f32[3]);
s32 func_8009E7C8(PlayerState *, s32);
s32 player_getTransformation(PlayerState *);
s16 func_8009E6EC(PlayerState *);
int baflag_isFalse(PlayerState *self, s32 id);
int bastatetimer_isDone(PlayerState *self, s32 arg1);
s32 func_8008E9AC(PlayerState *);
void func_8008F6B8(PlayerState *, s32);
void _bahold_entrypoint_4(PlayerState *);
void bs_setState(PlayerState *, s32);
void func_8009E830(PlayerState *, s32);
void func_800A34CC(PlayerState *self, s32 arg1);
void func_800EC398(Unk80132ED0 *arg0, f32 *arg1);
void activePlayer_getCoords(f32 *);
f32 func_80090010(void);
void func_800EFCD8(f32[3], f32, f32);

s32 func_800995B0(void) {
    return sizeof(BaUnknownC0);
}

void func_800995B8(PlayerState *self, s32 arg1)
{
    f32 sp34[3];
    f32 sp28[3];

    func_800A34CC(self, 1);
    switch (arg1) {
    case 0:
        func_800EC398(self->unkC0->unk14, sp34);
        func_800A34AC(self, sp34);
        break;
    case 1:
        func_800A34AC(self, self->unkC0->unk8);
        break;
    case 2:
        activePlayer_getCoords(sp34);
        func_800EFCD8(sp28, func_80090010(), 100.0f);
        sp28[1] = 0.0f;
        sp34[0] += sp28[0];
        sp34[1] += sp28[1];
        sp34[2] += sp28[2];
        func_800A34AC(self, sp34);
        func_800A34CC(self, self->unkC0->unk1C);
        break;
    case 3:
        func_800A34AC(self, self->unkC0->unk8);
        break;
    }
}

s32 func_800996E0(PlayerState *self)
{
    s32 hp = player_getCurrentHealth(self);

    if (hp < 2) {
        player_affectCurrentHealth(self, -hp);
        return 0;
    }
    player_affectCurrentHealth(self, 1 - hp);
    return 1;
}

void func_80099730(PlayerState *self, s32 arg1)
{
    func_8009AD20(self, 0xD);
    func_800995B8(self, 2);
    if (arg1) {
        func_800996E0(self);
    } else {
        player_affectCurrentHealth(self, -1);
    }
    if (player_getCurrentHealth(self)) {
        _badata_entrypoint_26(self);
    } else {
        _badata_entrypoint_20(self);
    }
}

void func_800997BC(PlayerState *self)
{
    f32 sp2C[3];
    f32 sp20[3];

    player_getCoords(self, sp20);
    ml_vec3f_getVecFromYaw(sp2C, yaw_get(self), 100.0f);
    sp20[0] += sp2C[0];
    sp20[1] += sp2C[1];
    sp20[2] += sp2C[2];
    func_800A34AC(self, sp20);
    player_affectCurrentHealth(self, -1);
}

void func_80099840(PlayerState *self, s32 arg1)
{
    s32 hp = player_getCurrentHealth(self);
    s32 cond = (arg1 == 0) && (hp != 0);

    if (cond) {
        _badata_entrypoint_26(self);
    } else {
        _badata_entrypoint_20(self);
    }
}

void func_8009989C(PlayerState *self, s32 arg1)
{
    s32 i;

    for (i = 0; i < 5; i++) {
        if (arg1 == self->unkC0->unk28[i].unk24) {
            return;
        }
    }
    for (i = 0; i < 5; i++) {
        if (self->unkC0->unk28[i].unk24 == 0) {
            self->unkC0->unk28[i].unk24 = arg1;
            self->unkC0->unk28[i].unk18 = self->unkC0->unk18;
            self->unkC0->unk28[i].unk0 = self->unkC0->unk0;
            self->unkC0->unk28[i].unk4 = self->unkC0->unk4;
            self->unkC0->unk28[i].unk14 = self->unkC0->unk14;
            ml_vec3f_copy(self->unkC0->unk28[i].unk8, self->unkC0->unk8);
            return;
        }
    }
}

void func_80099970(PlayerState *self)
{
    s32 i;
    s32 tmp;

    for (i = 0; i < 5; i++) {
        if (self->unkC0->unk28[i].unk24) {
            func_8009ACF4(self, self->unkC0->unk28[i].unk0);
            func_8009AD04(self, self->unkC0->unk28[i].unk4);
            func_8009AD14(self, self->unkC0->unk28[i].unk14);
            func_8009AD20(self, self->unkC0->unk28[i].unk18);
            func_8009AD44(self, self->unkC0->unk28[i].unk8);
            tmp = self->unkC0->unk28[i].unk24;
            self->unkC0->unk28[i].unk24 = 0;
            func_8009E7C8(self, tmp);
            return;
        }
    }
}

f32 func_80099A34(PlayerState *self) {
    return self->unkC0->unk0;
}

f32 func_80099A40(PlayerState *self) {
    return self->unkC0->unk4;
}

Unk80132ED0* func_80099A4C(PlayerState *self) {
    return self->unkC0->unk14;
}

s32 func_80099A58(PlayerState *self) {
    return self->unkC0->unk18;
}

s32 func_80099A64(PlayerState *self) {
    return self->unkC0->unk1C;
}

s32 func_80099A70(PlayerState *self) {
    return self->unkC0->unk20;
}


#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core2/1E72EA0/func_80099A7C.s")
#else
// NONMATCHING: sw ra scheduled earlier than the original (scheduling only)
void func_80099A7C(PlayerState *self, f32 arg1[3]) {
    ml_vec3f_copy(arg1, self->unkC0->unk8);
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core2/1E72EA0/func_80099AA8.s")
#else
// NONMATCHING: jump table labels (.rodata vs jtbl_) and branch relocs to .L labels only
void func_80099AA8(PlayerState *self) {
    s32 v;

    v = func_8009E6EC(self);
    switch (v) {
    case 0xF:
    case 0x13:
    case 0x26:
    case 0x2A:
    case 0x30:
        func_8009989C(self, v);
        goto common;
    case 0x27:
    case 0x31:
    case 0x32:
    case 0x33:
    case 0x4D:
    case 0x62:
    case 0x63:
    case 0x6B:
    case 0x6C:
    case 0x7C:
    case 0x7D:
    case 0x81:
    case 0x89:
    case 0x91:
    case 0x98:
    case 0x9A:
        func_80099B94(self);
        return;
    case 0x10:
    case 0x11:
    case 0x12:
    case 0x14:
    case 0x15:
    case 0x16:
    case 0x17:
    case 0x18:
    case 0x19:
    case 0x1A:
    case 0x1B:
    case 0x1C:
    case 0x1D:
    case 0x1E:
    case 0x1F:
    case 0x20:
    case 0x21:
    case 0x22:
    case 0x23:
    case 0x24:
    case 0x25:
    case 0x28:
    case 0x29:
    case 0x2B:
    case 0x2C:
    case 0x2D:
    case 0x2E:
    case 0x2F:
    case 0x4E:
    case 0x4F:
    case 0x50:
    case 0x51:
    case 0x52:
    case 0x53:
    case 0x54:
    case 0x55:
    case 0x56:
    case 0x57:
    case 0x58:
    case 0x59:
    case 0x5A:
    case 0x5B:
    case 0x5C:
    case 0x5D:
    case 0x5E:
    case 0x5F:
    case 0x60:
    case 0x61:
    case 0x64:
    case 0x65:
    case 0x66:
    case 0x67:
    case 0x68:
    case 0x69:
    case 0x6A:
    case 0x6D:
    case 0x6E:
    case 0x6F:
    case 0x70:
    case 0x71:
    case 0x72:
    case 0x73:
    case 0x74:
    case 0x75:
    case 0x76:
    case 0x77:
    case 0x78:
    case 0x79:
    case 0x7A:
    case 0x7B:
    case 0x7E:
    case 0x7F:
    case 0x80:
    case 0x82:
    case 0x83:
    case 0x84:
    case 0x85:
    case 0x86:
    case 0x87:
    case 0x88:
    case 0x8A:
    case 0x8B:
    case 0x8C:
    case 0x8D:
    case 0x8E:
    case 0x8F:
    case 0x90:
    case 0x92:
    case 0x93:
    case 0x94:
    case 0x95:
    case 0x96:
    case 0x97:
    case 0x99:
    default:
    common:
        func_8009E830(self, 1);
        bs_setState(self, 0);
        break;
    }
}
#endif

void func_80099B54(PlayerState *self)
{
    func_8009EAE8(func_80106790(func_80099A4C(self))->unk6C_9);
    _badata_entrypoint_33(self);
}

#pragma GLOBAL_ASM("asm/nonmatchings/core2/1E72EA0/func_80099B94.s")

void func_8009AB78(PlayerState *self)
{
    s32 transform;
    s32 sp28;
    s32 sp24;

    transform = player_getTransformation(self);
    sp28 = 1;
    sp24 = 0;
    switch (func_8009E6EC(self)) {
    case 0x12:
        if (baflag_isFalse(self, 0xF) && bastatetimer_isDone(self, 0)) {
            if (transform == 1 || transform == 10) {
                sp28 = 2;
                func_8008F6B8(self, func_8008E9AC(self));
            }
        }
        break;
    case 8:
        sp24 = 0x3C;
        sp28 = 2;
        break;
    default:
        _bahold_entrypoint_4(self);
        func_80099B94(self);
        return;
    }
    bs_setState(self, sp24);
    func_8009E830(self, sp28);
}

void func_8009AC6C(PlayerState *self)
{
    s32 i;

    self->unkC0->unk18 = 0;
    self->unkC0->unk14 = NULL;
    ml_vec3f_clear(self->unkC0->unk8);
    for (i = 0; i < 5; i++) {
        self->unkC0->unk28[i].unk24 = 0;
    }
}

void func_8009ACF4(PlayerState* arg0, f32 arg1) {
    arg0->unkC0->unk0 = arg1;
}
void func_8009AD04(PlayerState* arg0, f32 arg1) {
    arg0->unkC0->unk4 = arg1;
}

void func_8009AD14(PlayerState* arg0, Unk80132ED0* arg1) {
    arg0->unkC0->unk14 = arg1;
}

void func_8009AD20(PlayerState* arg0, s32 arg1) {
    arg0->unkC0->unk18 = arg1;
}

void func_8009AD2C(PlayerState* arg0, s32 arg1) {
    arg0->unkC0->unk1C = arg1;
}

void func_8009AD38(PlayerState* arg0, s32 arg1) {
    arg0->unkC0->unk20 = arg1;
}

s32 func_8009AD44(PlayerState *self, f32 src[3])
{
    ml_vec3f_copy(self->unkC0->unk8, src);
}
