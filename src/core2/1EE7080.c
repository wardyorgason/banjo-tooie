#include "core2/1EE7080.h"

typedef struct {
    /* 0x00 */ u8 unk0;
    /* 0x04 */ s32 unk4;
} Unk1EE7080;

extern u8 D_80124730[13];
extern Unk1EE7080 D_80136F90[13][2];

void func_8010DA30(Unk1EE7080*);

void func_8010D790(void)
{
    s32 i;
    s32 j;

    for (i = 0; i < 13; i++) {
        for (j = 0; j < D_80124730[i]; j++) {
            D_80136F90[i][j].unk0 = 0;
            D_80136F90[i][j].unk4 = -1;
        }
    }
}

void func_8010D7EC(void)
{
    s32 i;
    s32 j;

    for (i = 0; i < 13; i++) {
        for (j = 0; j < D_80124730[i]; j++) {
            if (D_80136F90[i][j].unk0 != 0) {
                if (func_800C3D78(D_80136F90[i][j].unk0) == 0) {
                    func_8010DA30(&D_80136F90[i][j]);
                }
            }
        }
    }
}

void func_8010D89C(void)
{
    s32 i;
    s32 j;

    for (i = 0; i < 13; i++) {
        for (j = 0; j < D_80124730[i]; j++) {
            func_8010DA30(&D_80136F90[i][j]);
        }
    }
}

#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EE7080/func_8010D930.s")

void func_8010DA30(Unk1EE7080* arg0)
{
    if (arg0->unk0 != 0) {
        func_800C2FDC(arg0->unk0);
        arg0->unk0 = 0;
    }
    arg0->unk4 = -1;
}

#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EE7080/func_8010DA70.s")
