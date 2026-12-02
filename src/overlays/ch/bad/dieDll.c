#include "common.h"

typedef struct {
    /* 0x00 */ void *unk0;
    /* 0x04 */ u8 unk4;
    /* 0x05 */ u8 unk5;
} chbaddieDll_Struct;

void func_800FF564(void);
void func_800CB9D8(void);
void heap_free(void *);
void func_800CB9B4(void);
void func_800BDD00(void);
void func_800FF390(void);
s32 func_8001E204(void);
void func_800BDCB8(void);
void _suautobaddies_entrypoint_0(void);

void chbaddieDll_entrypoint_0(chbaddieDll_Struct *arg0)
{
    arg0->unk4 = 0;
    arg0->unk5 = 1;
}

void chbaddieDll_entrypoint_1(chbaddieDll_Struct *arg0)
{
    arg0->unk4 = 0;
    func_800CB9B4();
    func_800BDD00();
    func_800FF390();
    if (!func_8001E204()) {
        func_800BDCB8();
        _suautobaddies_entrypoint_0();
    }
}

void chbaddieDll_entrypoint_2(chbaddieDll_Struct *arg0)
{
    func_800FF564();
    func_800CB9D8();
    heap_free(arg0->unk0);
    arg0->unk0 = NULL;
    arg0->unk4 = 0;
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/bad/dieDll/chbaddieDll_entrypoint_3.s")
