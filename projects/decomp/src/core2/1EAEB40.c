#include "common.h"

void func_800D52B0(void);

void func_800D5250()
{
    func_800D52B0();
}

extern u8 D_8012B431;
extern s16 D_8012B432;
typedef struct {
    u8 unk0;
    u8 unk1;
    s16 unk2;
} Struct_8012B430;
extern Struct_8012B430 D_8012B430;

void func_800D5270(void) {
    D_8012B431 = 0;
}

void func_800D527C(s32 arg0) {
    D_8012B430.unk0 = arg0 + 1;
    D_8012B430.unk1 = 1;
}

u8 func_800D5298(void) {
    return D_8012B431;
}

u8 func_800D52A4(void) {
    return D_8012B430.unk0;
}

void func_800D52B0(void) {
    D_8012B430.unk1 = 0;
    D_8012B430.unk2 = -1;
    D_8012B430.unk0 = 0;
}

void func_800D52CC(s32 arg0) {
    func_800D52B0();
    D_8012B432 = arg0;
}

s32 func_800D52F4(void) {
    return D_8012B432;
}

void func_800D5300(s32 arg0, s32 arg1) {
}
void func_800D530C(s32 arg0, s32 arg1) {
}
s32 _gspropctrl_entrypoint_2(Prop *);
s32 _gspropctrl_entrypoint_3(Prop *);
s32 _gspropctrl_entrypoint_4(Prop *);
void _gspropctrl_entrypoint_5(Prop *, s32);
s32 _gcsectionskip_entrypoint_1(Prop *, s32, s32, s32, s32);
s32 func_8001211C(void);
extern void (*D_8011B680[])(Prop *, s32);
extern void (*D_8011B7C0[])(Prop *, s32);

void func_800D5318(Prop *arg0, s32 arg1) {
    s32 sp2C;

    switch (_gspropctrl_entrypoint_2(arg0)) {
    case 3:
        sp2C = func_8001211C();
        if (_gspropctrl_entrypoint_3(arg0) + 1 != sp2C) {
            D_8011B680[_gspropctrl_entrypoint_4(arg0)](arg0, arg1);
        }
        _gspropctrl_entrypoint_5(arg0, sp2C);
        break;
    case 5:
        _gcsectionskip_entrypoint_1(arg0, arg0->PropID + 0xA0, *(u32 *)((u8 *)arg0 + 0xC) & 0x7FFFFF, ((u8 *)arg0)[0xB], arg1);
        break;
    case 4:
        D_8011B7C0[_gspropctrl_entrypoint_4(arg0)](arg0, arg1);
        break;
    }
}

s32 func_800D5424(s32 arg0) {
    return arg0 - 0x16;
}

s32 func_800D542C(s32 arg0) {
    return arg0 + 0x9A;
}
