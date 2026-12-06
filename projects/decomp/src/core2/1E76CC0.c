#include "core2/1E76CC0.h"
#include "core2/1E9A960.h"
#include "core2/1E75920.h"
#include "core2/1E78170.h"
#include "core2/1EB5980.h"
#include "core2/1ECE0B0.h"
#include "ba/data.h"
#include "core2/1E77A20.h"

extern s16 D_80119200[];
extern s16 D_80119208[];
extern f32 D_80125390;
extern f32 D_80125394;
extern f32 D_80125398;
extern f32 D_8012539C;
extern s16 D_80119210[];

void func_8009DAAC(s32 *, f32 *);
extern f32 D_80125380;
extern f32 D_80125384;
extern f32 D_80125388;
extern f32 D_8012538C;

struct ba_unknown_104_s {
    u8 unk0;
    u8 unk1;
    u8 unk2;
    u8 unk3;
    u8 unk4;
    u8 pad5[0x3];
    u32 unk8;
    s32 unkC;
    s32 unk10;
    f32 unk14;
    s32 unk18;
    u8 unk1C;
};

void func_8009DCCC(PlayerState *, u8, s32, f32, s32);
void func_800C431C(u8, s32);
void func_800C3394(u8, void *, s32);

s32 func_8009D3D0() 
{
    return 0x20;
}

s32 func_8009D3D8(PlayerState *arg0)
{
    return func_8009E674(arg0,0x2);
}

void func_8009D3F8(s32 arg0, s32 arg1) {
    PlayerState *ps;

    ps = character_getPlayerState(arg1);
    func_8009DB04(ps, 0x411, ps->unk104->unk14, 0x55F0);
    func_800C2FDC(ps->unk104->unk1);
    ps->unk104->unk1 = 0;
}

s32 func_8009D454(PlayerState *self, u8 arg1, s32 *arg2) {
    f32 sp1C[3];

    player_getCoords(self, sp1C);
    if (arg1 == 0) {
        arg1 = func_800C4350(arg1, sp1C, D_80119210);
    }
    return func_800C4350(arg1, sp1C, (s16 *)arg2);
}

void func_8009D4A8(PlayerState *self, void *arg1) {
    f32 sp1C[3];

    player_getCoords(self, sp1C);
    func_800C4AF0(sp1C, arg1);
}

void func_8009D4D8(PlayerState *self) {
    self->unk104->unk18 = 0;
    self->unk104->unk1C = 1;
    self->unk104->unk8 = 0;
    self->unk104->unkC = 0;
    self->unk104->unk10 = 0;
    self->unk104->unk0 = func_800C2E04();
    func_800C330C(self->unk104->unk0, 3);
    func_800C3418(self->unk104->unk0, 0);
    func_800C431C(self->unk104->unk0, 0);
    self->unk104->unk14 = 1.0f;
    self->unk104->unk1 = 0;
    self->unk104->unk2 = func_800C2E04();
    func_800C3418(self->unk104->unk2, 0);
    func_800C431C(self->unk104->unk2, 0);
    self->unk104->unk3 = func_800C2E04();
    func_800C3418(self->unk104->unk3, 0);
    func_800C431C(self->unk104->unk3, 0);
    self->unk104->unk4 = 0;
}

void func_8009D5E0(PlayerState *self) {
    if (self->unk104->unk1) {
        func_800C2FDC(self->unk104->unk1);
    }
    func_800C2FDC(self->unk104->unk0);
    func_800C2FDC(self->unk104->unk3);
    func_800C2FDC(self->unk104->unk2);
    if (self->unk104->unk4) {
        func_800C2FDC(self->unk104->unk4);
    }
}

void func_8009D658(PlayerState *self) {
    f32 sp2C[3];

    if (self->unk104->unk1 == 0) {
        self->unk104->unk1 = func_800C2E04();
        func_800C301C(self->unk104->unk1, 0x410);
        func_800C3394(self->unk104->unk1, func_8009D3F8, self->unk184);
        func_800C3058(self->unk104->unk1, 0x6D60);
        func_800C330C(self->unk104->unk1, 2);
        func_800C3418(self->unk104->unk1, 0);
        func_800C431C(self->unk104->unk1, 0);
    }
    player_getCoords(self, sp2C);
    self->unk104->unk14 += rand_f() * D_80125380 - D_80125384;
    self->unk104->unk14 = ml_max_f(self->unk104->unk14, D_80125388);
    self->unk104->unk14 = ml_min_f(self->unk104->unk14, 1.5f);
    func_800C35E8(self->unk104->unk1, (s32)sp2C);
    func_800C31DC(self->unk104->unk1, self->unk104->unk14);
    func_800C3BDC(self->unk104->unk1);
}

void func_8009D7A4(PlayerState *self, f32 arg1, f32 arg2) {
    func_8009DF18(self, D_80119208[self->unk104->unk18], rand_fBounded(arg1, arg2), 0x61A8);
    self->unk104->unk18++;
    if (self->unk104->unk18 >= 3) {
        self->unk104->unk18 = 0;
    }
}

void func_8009D820(PlayerState *self, f32 arg1) {
    s32 id;

    if (rand_f() < 0.5f) {
        id = 0x585;
    } else {
        id = 0x586;
    }
    func_8009DE38(self, id, arg1);
}

void func_8009D874(PlayerState *self) {
    func_8009DE38(self, 0x442E, 1.117f);
}

void func_8009D89C(PlayerState *self, f32 arg1) {
    f32 sp24[3];

    player_getCoords(self, sp24);
    func_800C35E8(self->unk104->unk0, (s32)sp24);
    func_800C301C(self->unk104->unk0, D_80119200[self->unk104->unk8]);
    func_800C31DC(self->unk104->unk0, arg1);
    func_800C3BDC(self->unk104->unk0);
    self->unk104->unk8++;
    if (self->unk104->unk8 >= 4) {
        self->unk104->unk8 = 0;
    }
}

void func_8009D940(PlayerState *self, s32 arg1, f32 arg2, s32 arg3) {
    f32 sp24[3];

    func_8009DAAC(&arg1, &arg2);
    player_getCoords(self, sp24);
    func_800C35E8(self->unk104->unk0, (s32)sp24);
    func_800C301C(self->unk104->unk0, arg1);
    func_800C31DC(self->unk104->unk0, arg2);
    func_800C3058(self->unk104->unk0, arg3);
    func_800C3BDC(self->unk104->unk0);
}

void func_8009D9D4(PlayerState *self) {
    f32 sp2C;
    s32 sp28;
    s32 sp24;

    if (!_badata_entrypoint_17(self, self->unk104->unkC, &sp28, &sp2C, &sp24)) {
        self->unk104->unkC = 0;
    } else {
        self->unk104->unkC++;
    }
    func_8009D940(self, sp28, sp2C, sp24);
}

void func_8009DA40(PlayerState *self) {
    f32 sp2C;
    s32 sp28;
    s32 sp24;

    if (!_badata_entrypoint_19(self, self->unk104->unkC, &sp28, &sp2C, &sp24)) {
        self->unk104->unkC = 0;
    } else {
        self->unk104->unkC++;
    }
    func_8009D940(self, sp28, sp2C, sp24);
}

void func_8009DAAC(s32 *arg0, f32 *arg1) {
    s32 hi;

    hi = *arg0 & 0xFFFFF000;
    *arg0 &= 0xFFF;
    if (hi == 0x4000) {
        if (bs_getDragonKazooieState()) {
            *arg1 -= D_8012538C;
        }
    }
}

void func_8009DB04(PlayerState *self, s32 arg1, f32 arg2, s32 arg3) {
    f32 sp24[3];

    func_8009DAAC(&arg1, &arg2);
    player_getCoords(self, sp24);
    if (func_8009D3D8(self)) {
        func_800C4208(arg1, arg2, arg3, sp24, 250.0f, D_80125390);
    } else {
        func_800C4244((Unk80132ED0 *)arg1, arg2, arg3, sp24, 250.0f, D_80125394);
    }
}

void func_8009DBB0(PlayerState *self, s32 arg1, f32 arg2, f32 arg3, s32 arg4) {
    func_8009DB04(self, arg1, rand_fBounded(arg2, arg3), arg4);
}

void func_8009DBF0(PlayerState *self, s32 arg1, f32 arg2) {
    f32 sp24[3];

    func_8009DAAC(&arg1, &arg2);
    player_getCoords(self, sp24);
    if (func_8009D3D8(self)) {
        func_800C4208(arg1, arg2, 0x55F0, sp24, 250.0f, D_80125398);
    } else {
        func_800C4244((Unk80132ED0 *)arg1, arg2, 0x55F0, sp24, 250.0f, D_8012539C);
    }
}

void func_8009DC98(PlayerState *self, s32 arg1, f32 arg2, f32 arg3) {
    func_8009DBB0(self, arg1, arg2, arg3, 0x55F0);
}

void func_8009DCCC(PlayerState *self, u8 arg1, s32 arg2, f32 arg3, s32 arg4) {
    f32 sp24[3];

    func_8009DAAC(&arg2, &arg3);
    player_getCoords(self, sp24);
    func_800C2E40(arg1);
    func_800C431C(arg1, 0);
    if (func_8009D3D8(self)) {
        func_800C3418(arg1, 1);
    } else {
        func_800C3418(arg1, 0);
    }
    if (self->unk104->unk1C) {
        func_800C35E8(arg1, (s32)sp24);
    } else {
        func_800C368C(arg1, 0);
    }
    func_800C33DC(arg1, 0);
    func_800C330C(arg1, 3);
    func_800C301C(arg1, arg2);
    func_800C31DC(arg1, arg3);
    func_800C3058(arg1, arg4);
    func_800C3BDC(arg1);
}

u8 func_8009DDD0(PlayerState *self) {
    return self->unk104->unk2;
}

void func_8009DDDC(PlayerState *self) {
    f32 sp1C[3];

    player_getCoords(self, sp1C);
    func_800C35E8(self->unk104->unk3, (s32)sp1C);
}

s32 func_8009DE14(PlayerState *self) {
    return func_800C3D78(self->unk104->unk2);
}

void func_8009DE38(PlayerState *self, s32 arg1, f32 arg2) {
    func_8009DCCC(self, self->unk104->unk2, arg1, arg2, 0x55F0);
}

void func_8009DE74(PlayerState *self, s32 arg1, f32 arg2, f32 arg3) {
    func_8009DCCC(self, self->unk104->unk2, arg1, rand_fBounded(arg2, arg3), 0x55F0);
}

void func_8009DEC0(PlayerState *self, s32 arg1, f32 arg2, f32 arg3, s32 arg4, s32 arg5) {
    func_8009DCCC(self, self->unk104->unk2, arg1, rand_fBounded(arg2, arg3), rand_iBounded(arg4, arg5));
}

void func_8009DF18(PlayerState *self, s32 arg1, f32 arg2, s32 arg3) {
    func_8009DCCC(self, self->unk104->unk2, arg1, arg2, arg3);
}

void func_8009DF58(PlayerState *self, s32 arg1, f32 arg2) {
    func_8009DCCC(self, self->unk104->unk3, arg1, arg2, 0x55F0);
}

void func_8009DF94(PlayerState *self, s32 arg1, f32 arg2, s32 arg3) {
    func_8009DCCC(self, self->unk104->unk3, arg1, arg2, arg3);
}

void func_8009DFD4(PlayerState *self, s32 arg1, f32 arg2, f32 arg3, s32 arg4, s32 arg5) {
    func_8009DCCC(self, self->unk104->unk3, arg1, rand_fBounded(arg2, arg3), rand_iBounded(arg4, arg5));
}

void func_8009E02C(PlayerState *self) {
    func_8009DF18(self, 0x417, 0.8f, 0x7FFF);
}

void func_8009E058(PlayerState *self) {
    func_8009DF18(self, 0x417, 0.8f, 0x4650);
}

void func_8009E084(PlayerState *self) {
    func_8009DF18(self, 0x417, 1.0f, 0x36B0);
}

void func_8009E0AC(PlayerState *self, s32 arg1) {
    self->unk104->unk1C = arg1;
}

void func_8009E0B8(PlayerState *self) {
    func_800C3CE8(self->unk104->unk0);
}

void func_8009E0DC(PlayerState *self) {
    func_800C3CE8(self->unk104->unk2);
}

void func_8009E100(PlayerState *self) {
    func_800C3CE8(self->unk104->unk3);
}
