#include "common.h"
#include "core2/1ED4E30.h"

void func_800FC884(void);
void func_800FE89C(void);

typedef struct {
    s16 unk0;
    s16 unk2;
    s16 unk4;
} TStruct80800734;

extern TStruct80800734 D_80800734_cothemedll[];
extern TStruct80800734 D_80800732_cothemedll[];
s32 func_80800000_cothemedll();
u8 func_800FE890(void);
void func_80016DA0(s32, s32);

extern TStruct80800734 D_80800730_cothemedll[];
extern TStruct80800734 D_80800D34_cothemedll[];

s32 func_80800000_cothemedll(arg0)
    s32 arg0;
{
    s32 i;
    s32 id;

    id = arg0;
    for (i = 0; D_80800D34_cothemedll[i].unk0 != 0; i++) {
        if (id == D_80800D34_cothemedll[i].unk0 && flag_getValue(D_80800D34_cothemedll[i].unk4)) {
            id = D_80800D34_cothemedll[i].unk2;
        }
    }
    for (i = 0; D_80800730_cothemedll[i].unk0 != 0; i++) {
        if (id == D_80800730_cothemedll[i].unk0) {
            return i;
        }
    }
    return 0;
}

void cothemedll_entrypoint_0(void* arg0)
{
    s32 idx;
    s32 val;

    if (func_800FE890() != 0)
    {
        return;
    }
    idx = func_80800000_cothemedll(arg0);
    val = D_80800732_cothemedll[idx].unk0 >> 2;
    if (val != -1)
    {
        func_80016DA0(val, 1);
    }
}

s32 cothemedll_entrypoint_1(void)
{
    return D_80800734_cothemedll[func_80800000_cothemedll()].unk0;
}

void func_800FEDC4(s32, s32, f32, f32);
void func_80016DF8(s32);

void cothemedll_entrypoint_2(void *arg0, s32 arg1)
{
    s32 val;
    s32 i;

    if (func_800FE890() != 0) {
        goto skip;
    }
    val = D_80800732_cothemedll[func_80800000_cothemedll(arg1)].unk0 >> 2;
    if (val != -1) {
        if (func_800FCCD4(val) != 0) {
            func_800FC74C(val);
        }
        func_80016DF8(val);
    }
skip:
    if (func_800DA9E4(0x674, 0) == 0) {
        func_800FDC28(0);
    }
    if (func_800DA9E4(0x675, 0) == 0) {
        for (i = 0; i < 2; i++) {
            func_800FEDC4(i, 0, 1.0f, 0.0f);
        }
    }
    *(u8 *)((u8 *)arg0 + 0x41) = 1;
}

typedef struct {
    u8 pad0[0x4];
    f32 unk4;
    s16 unk8;
    s16 unkA;
    s16 unkC;
    u8 padE[2];
    u8 unk10;
    u8 unk11;
    u8 unk12;
    u8 unk13;
    u8 unk14;
    u8 unk15;
    u8 unk16;
    u8 pad17[0x1C - 0x17];
    s32 unk1C;
    s16 unk20;
    s16 unk22;
    s16 unk24;
    u8 pad26[2];
    s32 unk28;
    s32 unk2C;
    u8 pad30[0x41 - 0x30];
    u8 unk41;
} ThemeDllState3;

typedef struct {
    s16 unk0;
    s16 unk2;
} ThemeDllMapEntry;

extern ThemeDllMapEntry D_80800CB4_cothemedll[];
s32 func_80017764(s32);

void cothemedll_entrypoint_3(ThemeDllState3 *arg0)
{
    s32 map;
    s32 idx;
    s32 i;

    map = map_getCurrent();
    idx = func_80800000_cothemedll(map);
    arg0->unk41 = 0;
    arg0->unk28 = -1;
    arg0->unk2C = -1;
    arg0->unk10 = 0xFF;
    arg0->unk11 = 0xFF;
    if (func_800FE890() == 2) {
        return;
    }
    arg0->unk1C = 0;
    arg0->unk22 = 0;
    arg0->unk20 = 0;
    arg0->unk12 = 0;
    arg0->unk13 = 0;
    arg0->unk14 = 1;
    arg0->unk15 = 1;
    arg0->unk4 = 1.0f;
    if (arg0->unk16 == 0) {
        return;
    }
    arg0->unkC = *(u16 *)&D_80800730_cothemedll[idx].unk2 & 3;
    arg0->unk8 = D_80800730_cothemedll[idx].unk2 >> 2;
    if (arg0->unk8 != -1) {
        arg0->unkA = func_80017764(arg0->unk8);
    } else {
        arg0->unkA = 0x4E20;
    }
    arg0->unk24 = 0;
    for (i = 0; D_80800CB4_cothemedll[i].unk0 != -1; i++) {
        if (map == D_80800CB4_cothemedll[i].unk0) {
            arg0->unk20 = D_80800CB4_cothemedll[i].unk2;
        }
    }
}

void func_800FE870(void);

void func_80800388_cothemedll(s32 arg0)
{
    switch (map_getCurrent())
    {
    case 0xB8:
    case 0xBB:
    case 0xC6:
    case 0xC8:
    case 0xC9:
        switch (arg0)
        {
        case 0xB8:
        case 0xBB:
        case 0xC6:
        case 0xC8:
        case 0xC9:
            func_800FE870();
            break;
        }
        break;
    case 0x127:
    case 0x12D:
    case 0x12E:
    case 0x12F:
    case 0x130:
        switch (arg0)
        {
        case 0x127:
        case 0x12D:
        case 0x12E:
        case 0x12F:
        case 0x130:
            func_800FE870();
            break;
        }
        break;
    }
}

typedef struct {
    u8 pad0[0x8];
    s16 unk8;
    u8 padA[0xE - 0xA];
    u8 unkE;
    u8 padF[0x12 - 0xF];
    u8 unk12;
    u8 pad13[0x41 - 0x13];
    u8 unk41;
} ThemeDllState;

void func_80800388_cothemedll(s32);
void func_800FC2C4(s32, s32);
void func_800FE3EC(void);

void cothemedll_entrypoint_4(ThemeDllState *arg0, s32 arg1)
{
    s32 idx;
    s32 val;

    arg0->unk12 = 1;
    if (!flag_getValue(0x674)) {
        func_800FDC28(0);
    }
    func_80800388_cothemedll(arg1);
    if (!func_800FE890()) {
        idx = func_80800000_cothemedll(arg1);
        val = D_80800732_cothemedll[idx].unk0 >> 2;
        if (val != arg0->unk8 || arg0->unk41) {
            func_800FC2C4(0, 0x7D0);
            func_800FE3EC();
        } else {
            arg0->unkE = 1;
        }
    }
    arg0->unk41 = 1;
}

void func_80800524_cothemedll(void* arg0, s32 arg1)
{
    if (arg1 != 0)
    {
        func_800FC884();
    }
    if (((s16*)arg0)[4] == -1)
    {
        return;
    }
    if (func_800FCCD4(((s16*)arg0)[4]) != 0)
    {
        return;
    }
    func_800FE89C();
}

void func_80800524_cothemedll(void*, s32);

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/co/themedll/cothemedll_entrypoint_5.s")
#else
// NONMATCHING: register choice (a3 vs t6 for arg2) and switch branch order only
void cothemedll_entrypoint_5(void *arg0, s32 arg1, s32 arg2)
{
    s32 mode;

    mode = arg2;
    if (arg1 == 1) {
        func_800FC348(-1, 0xFA0, 4);
        func_800FECB8(2);
    }
    if (mode == 1) {
        func_800FC348(0, 0xFA0, 4);
        func_800FEC60(2);
    } else if (mode == 0 || mode == 2) {
        if (*(u8 *)((u8 *)arg0 + 0xE) != 0) {
            *(u8 *)((u8 *)arg0 + 0xE) = 0;
        } else if (*(s16 *)((u8 *)arg0 + 0xC) & 1) {
            func_80800524_cothemedll(arg0, 0);
        } else {
            func_80800524_cothemedll(arg0, 1);
        }
    }
}
#endif
