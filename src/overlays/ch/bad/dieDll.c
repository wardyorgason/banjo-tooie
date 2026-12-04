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

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/bad/dieDll/chbaddieDll_entrypoint_3.s")
#else
// NONMATCHING: unk4*32 shift scheduled in shared loop tail instead of per-case delay slots
typedef struct {
    /* 0x00 */ void *fn;
    /* 0x04 */ s32 a[6];
    /* 0x1C */ u32 argc;
} chbaddieDll_Cmd;

void chbaddieDll_entrypoint_3(chbaddieDll_Struct *arg0)
{
    s32 i;
    chbaddieDll_Cmd *cmd;

    i = 0;
    if (arg0->unk4 > 0) {
        do {
            cmd = (chbaddieDll_Cmd *)((u8 *)arg0->unk0 + i);
            switch (cmd->argc) {
            case 0:
                ((void (*)(void))cmd->fn)();
                break;
            case 1:
                ((void (*)(s32))cmd->fn)(cmd->a[0]);
                break;
            case 2:
                ((void (*)(s32, s32))cmd->fn)(cmd->a[0], cmd->a[1]);
                break;
            case 3:
                ((void (*)(s32, s32, s32))cmd->fn)(cmd->a[0], cmd->a[1], cmd->a[2]);
                break;
            case 4:
                ((void (*)(s32, s32, s32, s32))cmd->fn)(cmd->a[0], cmd->a[1], cmd->a[2], cmd->a[3]);
                break;
            case 5:
                ((void (*)(s32, s32, s32, s32, s32))cmd->fn)(cmd->a[0], cmd->a[1], cmd->a[2], cmd->a[3], cmd->a[4]);
                break;
            case 6:
                ((void (*)(s32, s32, s32, s32, s32, s32))cmd->fn)(cmd->a[0], cmd->a[1], cmd->a[2], cmd->a[3], cmd->a[4], cmd->a[5]);
                break;
            }
            i += 32;
        } while (i < arg0->unk4 * 32);
    }
    arg0->unk4 = 0;
}
#endif
