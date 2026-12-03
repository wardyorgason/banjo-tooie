/* core2/1EE7080.h without its func_8010D930 prototype (it says void; the function returns 1) */
#define __CORE2_1EE7080_H__
#include "common.h"
#include "core1/1E29B60.h"
#include "core2/1E9A960.h"
#include "core2/1EA0690.h"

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

Unk1EE7080* func_8010DA70(s32);

s32 func_8010D930(s32 arg0, s32 arg1, f32* arg2, s32* arg3)
{
    Unk1EE7080* p;

    p = func_8010DA70(arg0);
    if (p->unk0 == 0) {
        p->unk0 = func_800C2E04();
    } else {
        func_800C2E40(p->unk0);
    }
    if (arg2 != NULL) {
        func_800C3584(p->unk0, 200.0f, 3000.0f);
    }
    func_800C330C(p->unk0, 3);
    if (arg1 >= 0) {
        if (arg1 != 0) {
            func_800C3418(p->unk0, 1);
            func_800C32C4(p->unk0, 0x40);
        } else {
            func_800C3418(p->unk0, 2);
        }
    } else {
        func_800C3418(p->unk0, 0);
    }
    func_800C4350(p->unk0, arg2, (s16*)arg3);
    func_800C3B8C(p->unk0, 0);
    func_800C3BDC(p->unk0);
    p->unk4 = func_8001211C();
    return 1;
}

void func_8010DA30(Unk1EE7080* arg0)
{
    if (arg0->unk0 != 0) {
        func_800C2FDC(arg0->unk0);
        arg0->unk0 = 0;
    }
    arg0->unk4 = -1;
}

Unk1EE7080* func_8010DA70(s32 arg0)
{
    Unk1EE7080* cur;
    s32 i;

    cur = &D_80136F90[arg0][0];
    for (i = 1; i < D_80124730[arg0]; i++) {
        if (D_80136F90[arg0][i].unk4 < cur->unk4) {
            cur = &D_80136F90[arg0][i];
        }
    }
    return cur;
}
