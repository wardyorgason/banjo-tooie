#include "common.h"
#include "core2/1E7EE40.h"

typedef struct {
    s32 unk0[7];
    u8 pad1C[2];
    s16 unk1E[9];
    s32 unk30;
    s32 unk34;
    s32 unk38;
    u8 unk3C[1][2];
} Struct_1E7EE40;

typedef struct {
    u8 pad0[0x1A];
    u16 unk1A_15 : 11;
    u16 unk1A_4 : 5;
} Struct_1E7EE40_Arg;

extern Struct_1E7EE40 *D_80119540;
extern u32 D_8011951C[];

void *func_8001B798(s16);
void func_8001B754(s16);
s32 func_800A93E4(s32);
void *func_80110014(s32);
void *defrag(void *mem);
s32 func_800A5790(s32 arg0, u32 arg1);

void func_800A5550(void *arg0, Struct_1E7EE40_Arg *arg1) {
    _ncbaspline_entrypoint_5(func_80110014(func_800A93E4(arg1->unk1A_15)), arg0, arg1);
}

void func_800A5598(void *arg0, Struct_1E7EE40_Arg *arg1) {
    _ncbaspline_entrypoint_6(func_80110014(func_800A93E4(arg1->unk1A_15)), arg0, arg1);
}

void func_800A55E0(void) {
    _cadbmgrDll_entrypoint_0(&D_80119540, 0x7D);
}

void func_800A5608(s32 arg0) {
    _cadbmgrDll_entrypoint_0(&D_80119540, arg0);
}

void func_800A5630()
{
    _cadbmgrDll_entrypoint_1(&D_80119540);
}

void func_800A5654(void) {
    if (D_80119540 != NULL) {
        D_80119540 = defrag(D_80119540);
        D_80119540->unk30 = -1;
        D_80119540->unk34 = 0;
    }
}

void func_800A56A4(void) {
    s32 i;
    s32 j;

    if (D_80119540 != NULL) {
        for (i = 1; i < 9; i++) {
            if (D_80119540->unk1E[i] != 0) {
                func_8001B754(D_80119540->unk1E[i]);
                D_80119540->unk1E[i] = 0;
                D_80119540->unk0[i - 1] = 0;
            }
        }
        for (j = 0; j <= D_80119540->unk38; j++) {
            D_80119540->unk3C[j][0] = 0;
            D_80119540->unk3C[j][1] = 0xFF;
        }
        D_80119540->unk30 = -1;
        D_80119540->unk34 = 0;
    }
}

s32 func_800A5790(s32 arg0, u32 arg1) {
    u8 *ret;

    ret = func_8001B798(D_80119540->unk1E[arg0]);
    ret += arg1 * D_8011951C[arg0];
    return (s32)ret;
}

u32 func_800A57EC(s32 arg0) {
    return D_8011951C[arg0];
}

s32 func_800A5800(s32 arg0) {
    D_80119540->unk30 = arg0;
    D_80119540->unk34 = func_800A5790(D_80119540->unk3C[arg0][0], D_80119540->unk3C[arg0][1]);
    return D_80119540->unk34;
}

s32 func_800A5854(s32 arg0) {
    return D_80119540->unk3C[arg0][0];
}

s32 func_800A586C(void) {
    return D_80119540->unk34;
}

s32 func_800A587C(void) {
    return D_80119540->unk3C[D_80119540->unk30][0];
}

s32 func_800A5898(void) {
    return D_80119540->unk30;
}

void func_800A58A8(s32 arg0, s32 arg1) {
    if (arg1 != D_80119540->unk3C[arg0][0] && arg1 != 0) {
        _cadbmgrDll_entrypoint_2(D_80119540, arg1, arg0);
    }
}

s32 func_800A58F0(void) {
    return D_80119540->unk38 + 1;
}

s32 func_800A5904(s32 arg0) {
    return func_800A5854(arg0) != 0;
}
