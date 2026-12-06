#define _fxdialog_entrypoint_4 _fxdialog_entrypoint_4_hdr
#include "sc/infobar.h"
#undef _fxdialog_entrypoint_4

void _fxdialog_entrypoint_4(GraphicsBuffers *, s32, s32, f32, f32, s32, s32);

typedef struct {
    /* 0x00 */ u8 unk0;
    /* 0x01 */ u8 unk1;
    /* 0x02 */ u8 unk2;
    /* 0x03 */ u8 unk3;
    /* 0x04 */ s16 unk4;
    /* 0x06 */ s16 unk6;
    /* 0x08 */ s16 unk8;
    /* 0x0A */ u8 unkA;
    /* 0x0C */ f32 unkC;
    /* 0x10 */ f32 unk10;
    /* 0x14 */ f32 unk14;
    /* 0x18 */ f32 unk18;
    /* 0x1C */ s32 unk1C;
    /* 0x20 */ s32 unk20;
    /* 0x24 */ s32 unk24;
    /* 0x28 */ s32 unk28;
    /* 0x2C */ s16 unk2C;
    /* 0x2E */ s16 unk2E;
    /* 0x30 */ s16 unk30;
    /* 0x32 */ u8 unk32;
} InfoBar; /* size 0x34 */

typedef struct {
    f32 unk0;
    u8 pad4[8];
} InfoBarUnkD5C;

typedef struct {
    s16 unk0;
    s32 pad4_15 : 17;
    s32 unk4_0 : 15;
    void *unk8;
} InfoBarUnk8B0;

extern InfoBarUnkD5C D_80800D5C_scinfobar[];
extern InfoBarUnk8B0 D_808008B0_scinfobar[];

void func_80800144_scinfobar(InfoBar *this, s32 arg1);
void scinfobar_entrypoint_3(InfoBar *this, s32 arg1);
void scinfobar_entrypoint_8(InfoBar *this, s32 arg1);
void scinfobar_entrypoint_9(InfoBar *this, s32 arg1);
void scinfobar_entrypoint_10(InfoBar *this, s32 arg1);
void func_808000B0_scinfobar(InfoBar *this);
void func_80800000_scinfobar(InfoBar *this, s32 arg1);

void func_80800000_scinfobar(InfoBar *this, s32 arg1)
{
    f32 sp1C;

    if (D_808008B0_scinfobar[arg1].unk4_0) {
        sp1C = D_808008B0_scinfobar[arg1].unk4_0 / 256.0f;
        this->unk32 = func_800E8B74(D_808008B0_scinfobar[arg1].unk0);
        if (D_808008B0_scinfobar[arg1].unk8) {
            func_800E8D5C(this->unk32, D_808008B0_scinfobar[arg1].unk8, 0);
        }
        func_800E8D28(this->unk32, sp1C);
    } else {
        this->unk32 = 0;
    }
}

void func_808000B0_scinfobar(InfoBar *this)
{
    this->unk2C = this->unk2E = this->unk30 = 0;
}

void func_808000C4_scinfobar(InfoBar *this)
{
    this->unk4 = this->unk6;
    this->unk6 = -1;
    this->unk2 = 0;
    if (this->unk32) {
        func_800E8C08(this->unk32);
    }
    func_80800000_scinfobar(this, this->unk4);
    scinfobar_entrypoint_8(this, this->unk2C);
    scinfobar_entrypoint_9(this, this->unk2E);
    scinfobar_entrypoint_3(this, this->unk30);
    func_808000B0_scinfobar(this);
}

typedef struct {
    s32 (*fn)(void);
    f32 unk4;
    u8 pad8[4];
} InfoBarUnkD58;

extern InfoBarUnkD58 D_80800D58_scinfobar[];

void func_80800144_scinfobar(InfoBar *this, s32 arg1)
{
    s32 (*fn)(void);

    if (arg1 == this->unk0) {
        return;
    }
    if (this->unk2 && this->unk2 == this->unk0) {
        func_808000C4_scinfobar(this);
    }
    this->unk0 = arg1;
    switch (arg1) {
    case 0x65:
        fn = D_80800D58_scinfobar[this->unk2 ? this->unk30 : this->unk1C].fn;
        if (fn) {
            scinfobar_entrypoint_10(this, fn());
        }
        break;
    case 0x66:
        this->unk14 = 1.0f;
        break;
    case 0x64:
        this->unk14 = 0.0f;
        break;
    case 0x67:
        break;
    }
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/sc/infobar/scinfobar_entrypoint_0.s")
#else
// NONMATCHING: register allocation and store/load scheduling only (same stores, same call order)
InfoBar *scinfobar_entrypoint_0(s32 arg0, s32 arg1, s32 arg2)
{
    InfoBar *this;

    this = heap_alloc(0x34);
    this->unk0 = 0x64;
    this->unk2 = 0;
    this->unk6 = -1;
    this->unk4 = arg0;
    this->unk3 = 0;
    this->unkA = 0;
    this->unk1 = arg1;
    this->unk14 = 0.0f;
    scinfobar_entrypoint_3(this, arg2);
    scinfobar_entrypoint_10(this, 0xD8);
    this->unk24 = 0;
    this->unk28 = 0;
    this->unk20 = 0;
    func_808000B0_scinfobar(this);
    func_80800000_scinfobar(this, arg0);
    return this;
}
#endif

void scinfobar_entrypoint_1(InfoBar *this)
{
    if (this->unk32) {
        func_800E8C08(this->unk32);
    }
    heap_free(this);
}

void scinfobar_entrypoint_2(InfoBar *this)
{
    f32 delta = time_getDelta();

    switch (this->unk0) {
    case 0x65:
        this->unk14 += delta * this->unk18;
        if (this->unk14 > 1.0f) {
            func_80800144_scinfobar(this, 0x66);
        }
        break;
    case 0x67:
        this->unk14 -= delta * this->unk18;
        if (this->unk14 < 0.0f) {
            func_80800144_scinfobar(this, 0x64);
        }
        break;
    case 0x64:
    case 0x66:
        break;
    }
    this->unkA = 0;
}

void scinfobar_entrypoint_3(InfoBar *this, s32 arg1)
{
    if (this->unk2) {
        this->unk30 = arg1;
    } else {
        this->unk1C = arg1;
        this->unkC = D_80800D5C_scinfobar[arg1].unk0;
    }
}

void scinfobar_entrypoint_4(InfoBar *this, s32 arg1)
{
    this->unk28 = arg1;
}

void scinfobar_entrypoint_5(InfoBar *this, s32 arg1)
{
    this->unkA = arg1;
}

void scinfobar_entrypoint_6(InfoBar *this, s32 arg1)
{
    if (arg1) {
        if (this->unk0 != 0x66) {
            func_80800144_scinfobar(this, 0x65);
        }
    } else {
        if (this->unk0 != 0x64) {
            func_80800144_scinfobar(this, 0x67);
        }
    }
}

s32 scinfobar_entrypoint_7(InfoBar *this, s32 arg1)
{
    if (this->unk2) {
        return 0;
    }
    if (arg1 == this->unk4 || arg1 == this->unk6) {
        return 1;
    }
    this->unk6 = arg1;
    if (this->unk0 == 0x66 || this->unk0 == 0x65) {
        this->unk2 = 0x67;
    } else {
        this->unk2 = 0x65;
    }
    return 1;
}

void scinfobar_entrypoint_8(InfoBar *this, s32 arg1)
{
    if (this->unk2) {
        this->unk2C = arg1;
    } else {
        this->unk20 = arg1;
    }
}

void scinfobar_entrypoint_9(InfoBar *this, s32 arg1)
{
    if (this->unk2) {
        this->unk2E = arg1;
    } else {
        this->unk24 = arg1;
    }
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/sc/infobar/scinfobar_entrypoint_10.s")
#else
// NONMATCHING: register allocation and instruction scheduling only (same loads, stores, constants, arithmetic)
void scinfobar_entrypoint_10(InfoBar *this, s32 arg1)
{
    this->unk8 = arg1;
    this->unk18 = 250.0f / arg1;
    this->unk10 = arg1 / (24.0f * this->unkC);
}
#endif

s32 scinfobar_entrypoint_11(InfoBar *this)
{
    return this->unk14 * this->unk8;
}

s32 scinfobar_entrypoint_12(InfoBar *this)
{
    return this->unk8;
}

f32 scinfobar_entrypoint_13(InfoBar *this)
{
    return this->unk14;
}

s32 scinfobar_entrypoint_14(InfoBar *this)
{
    return this->unk28;
}

s32 scinfobar_entrypoint_15(InfoBar *this)
{
    return this->unk1;
}

s32 scinfobar_entrypoint_16(InfoBar *this)
{
    return this->unk4;
}

s32 scinfobar_entrypoint_17(InfoBar *this)
{
    return this->unkA;
}

f32 scinfobar_entrypoint_18(InfoBar *this)
{
    return this->unkC;
}

s32 scinfobar_entrypoint_19(InfoBar *this)
{
    return this->unk20;
}

s32 scinfobar_entrypoint_20(InfoBar *this)
{
    return this->unk24;
}

s32 scinfobar_entrypoint_21(InfoBar *this)
{
    return this->unk0 == 0x64;
}

s32 scinfobar_entrypoint_22(InfoBar *this)
{
    return this->unk0 == 0x66;
}

s32 scinfobar_entrypoint_23(InfoBar *this)
{
    return this->unk0 == 0x65;
}

typedef struct {
    s16 unk0;
    s8 unk2;
    s8 unk3;
    s16 unk4;
    u16 unk6_15 : 1;
    u16 pad6 : 15;
    void *unk8;
} InfoBarDialog;

void func_80800608_scinfobar(GraphicsBuffers *gfx, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5)
{
    InfoBarDialog *p;
    s32 res;

    if (arg1 < 0 || arg1 >= 100 || arg1 == 0) {
        return;
    }
    p = &((InfoBarDialog *)D_808008B0_scinfobar)[arg1];
    if (p->unk4) {
        _fxdialog_entrypoint_2(p->unk4 / 256.0f);
    }
    if (arg5) {
        res = func_800E8C58(arg5);
    } else {
        res = 0;
    }
    _fxdialog_entrypoint_4(gfx, p->unk0, res, p->unk2, p->unk3, arg4, p->unk6_15);
}

void func_808006EC_scinfobar(GraphicsBuffers *gfx, InfoBar *this, s32 arg2, s32 arg3)
{
    _fxdialog_entrypoint_0();
    _fxdialog_entrypoint_1(arg2, arg3);
    _fxdialog_entrypoint_2(this->unkC);
    _fxdialog_entrypoint_3(gfx, this->unk14 * this->unk8, this->unk1, 0xFF);
}

typedef struct {
    void (*fn)(GraphicsBuffers *, InfoBar *, s32, s32);
    u8 pad4[8];
} InfoBarUnkD54;

extern InfoBarUnkD54 D_80800D54_scinfobar[];

void scinfobar_entrypoint_24(GraphicsBuffers *gfx, InfoBar *this, s32 arg2, s32 arg3)
{
    s32 alpha;
    void (*fn)(GraphicsBuffers *, InfoBar *, s32, s32);

    func_808006EC_scinfobar(gfx, this, arg2, arg3);
    if (this->unk0 != 0x64) {
        fn = D_80800D54_scinfobar[this->unk1C].fn;
        if (fn) {
            fn(gfx, this, arg2, arg3);
        }
    }
    if (this->unk2 && this->unk2 == this->unk0) {
        alpha = this->unk14 * 255.0f;
        if (this->unk2 == 0x65) {
            alpha = 0xFF - alpha;
        }
        func_80800608_scinfobar(gfx, this->unk4, arg2, arg3, alpha, this->unk32);
        func_80800608_scinfobar(gfx, this->unk6, arg2, arg3, 0xFF - alpha, 0);
    } else {
        func_80800608_scinfobar(gfx, this->unk4, arg2, arg3, 0xFF, this->unk32);
    }
}
