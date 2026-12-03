#include "common.h"

typedef struct {
    s16 unk0;
    s16 unk2;
    u8 unk4;
    u8 unk5;
    u8 pad6[2];
    s16 unk8;
    u8 padA[0xA];
} Struct_80136D88;

Struct_80136D88 *func_80104148(s32);
void *func_80104200(s16);
void *func_80104268(s16 *);
void func_801042D8(s16 *);
void func_8010DAE0(void *, s32);
void func_8008ADE4(void *);
void func_800ADFE0(s16);
s16 func_800AE020(void);
void func_80100E18(s16);

#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EE73D0/func_8010DAE0.s")

void func_8010DC50(s32 arg0)
{
    Struct_80136D88 *p;

    p = func_80104148(arg0);
    if (p->unk4 == 0) {
        func_8010DAE0(func_80104268(&p->unk2), arg0);
        p->unk0 = func_800AE020();
    }
    p->unk4++;
}

void func_8010DCB4(s32 arg0)
{
    Struct_80136D88 *p;

    p = func_80104148(arg0);
    if (p->unk4 > 0) {
        p->unk4--;
        if (p->unk4 == 0) {
            func_801042D8(&p->unk2);
            func_800ADFE0(p->unk0);
            p->unk0 = 0;
            if (p->unk8 != 0) {
                func_80100E18(p->unk8);
                p->unk8 = 0;
            }
        }
    }
}

#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EE73D0/func_8010DD20.s")

void func_8010DEFC(void)
{
    s32 i;

    for (i = 0; i < 0xB; i++) {
        func_80104148(i)->unk5 = 0;
    }
}

void func_8010DF3C(void)
{
    s32 i;
    Struct_80136D88 *p;

    for (i = 0; i < 0xB; i++) {
        p = func_80104148(i);
        if (p->unk2 != 0) {
            func_8008ADE4(func_80104200(p->unk2));
        }
    }
}

void func_8010DF98(void)
{
    s32 i;
    Struct_80136D88 *p;

    for (i = 0; i < 0xB; i++) {
        p = func_80104148(i);
        if ((p->unk4 != 0) || (p->unk2 != 0) || (p->unk8 != 0)) {
            p->unk4 = 0;
            p->unk2 = 0;
            p->unk8 = 0;
        }
        if (p->unk0 != 0) {
            func_800ADFE0(p->unk0);
            p->unk0 = 0;
        }
    }
}
