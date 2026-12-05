#include "common.h"

typedef struct {
    s16 unk0;
    s16 unk2;
    u8 unk4[8];
    u8 unkC;
    u8 unkD;
    u8 padE[2];
} FrontendEntry;

typedef struct {
    u8 unk0;
    u8 unk1;
    s16 unk2;
    FrontendEntry *unk4;
    s16 *unk8;
} FrontendGroup;

typedef struct {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
} FrontendMapping;

typedef struct {
    u16 type;
    s16 val;
} FrontendCmd;

typedef struct {
    s32 count;
    FrontendCmd *cmds;
} FrontendList;

extern u8 D_808008FC_gcfrontend[];
extern FrontendEntry D_80800C9C_gcfrontend[];
extern FrontendGroup D_80800D80_gcfrontend[];
extern FrontendGroup D_80800D8C_gcfrontend[];
extern FrontendGroup D_80800D98_gcfrontend[];
extern FrontendGroup D_80800DA4_gcfrontend[];
extern FrontendMapping D_80800DB0_gcfrontend[16];

s32 func_800D3D04(void);
s32 func_800D3D1C(void);
void func_800D3CF8(s32);
void func_800D3D10(s32);
void func_800D37D4(void);
void func_800D3970(void);
void func_800D39A8(void);
void func_800D39DC(s32);
void func_800D3A20(s32);
void func_800D3B24(void);
void func_800AA074(void);
void func_800AA00C(void);
void func_800EA334(s32);
void func_800A791C(s32, s32, s32);
s32 flag_getValue(s32);
void flag_setValueTrue(s32);

void gcfrontend_entrypoint_7(s32 arg0, s32 arg1);
s32 gcfrontend_entrypoint_4(s32 arg0);
s32 gcfrontend_entrypoint_5(s32 arg0);
void gcfrontend_entrypoint_9(s32 arg0);
s32 func_80800450_gcfrontend(s32 arg0);
void func_80800520_gcfrontend(FrontendList *arg0);
void func_800D3A54(s32, s32);
void func_800D3A88(void);
void func_800D3AF0(s32);
void func_800D3A14(s32);
int rand_percentChance(f32);
void func_8080068C_gcfrontend(s32 *arg0, s32 *arg1);
void func_80800738_gcfrontend(FrontendEntry *arg0, u8 *arg1, s32 arg2, s32 arg3);

void gcfrontend_entrypoint_0(void)
{
    s32 i;
    s32 first;
    s32 count;

    func_800D3970();
    first = gcfrontend_entrypoint_5(3);
    count = gcfrontend_entrypoint_4(3);
    for (i = 0; i < count; i++) {
        gcfrontend_entrypoint_9(first + i);
    }
}

s32 gcfrontend_entrypoint_1(s32 arg0)
{
    s32 i;
    s32 end;

    i = D_80800D80_gcfrontend[arg0].unk2;
    end = D_80800D80_gcfrontend[arg0].unk1 + i;
    for (; i < end; i++) {
        if (flag_getValue(i)) {
            return 1;
        }
    }
    return 0;
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/gc/frontend/gcfrontend_entrypoint_2.s")
#else
// NONMATCHING: result kept in $a0 not $t6/$t7/$t8, branch-likely, tail move after sp restore
s32 gcfrontend_entrypoint_2(void)
{
    s32 ret;

    ret = gcfrontend_entrypoint_1(0) != 0;
    if (!ret) {
        ret = gcfrontend_entrypoint_1(1) != 0;
        if (!ret) {
            ret = gcfrontend_entrypoint_1(2) != 0;
        }
    }
    return ret;
}
#endif

s32 gcfrontend_entrypoint_3(s32 arg0)
{
    s32 i = func_80800450_gcfrontend(arg0);

    return flag_getValue(D_80800D80_gcfrontend[i].unk2 + arg0 - D_80800D80_gcfrontend[i].unk0);
}

s32 gcfrontend_entrypoint_4(s32 arg0)
{
    return D_80800D80_gcfrontend[arg0].unk1;
}

s32 gcfrontend_entrypoint_5(s32 arg0)
{
    return D_80800D80_gcfrontend[arg0].unk0;
}

u8 gcfrontend_entrypoint_6(s32 arg0)
{
    s32 i = func_80800450_gcfrontend(arg0);

    return D_80800D80_gcfrontend[i].unk4[arg0 - D_80800D80_gcfrontend[i].unk0].unkC;
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/gc/frontend/gcfrontend_entrypoint_7.s")
#else
// NONMATCHING: frame 48 vs 56, spill slots, recomputed index*16 vs CSE'd, delay-slot fill
void gcfrontend_entrypoint_7(s32 arg0, s32 arg1)
{
    s32 idx;
    FrontendGroup *grp;
    FrontendEntry *entry;
    u8 *data;
    s32 type;

    idx = func_80800450_gcfrontend(arg0);
    if (idx >= 4) {
        return;
    }
    data = NULL;
    func_800D3CF8(arg0);
    grp = &D_80800D80_gcfrontend[idx];
    type = 2;
    entry = &grp->unk4[arg0 - grp->unk0];
    if (idx != 2) {
        data = (u8 *)entry + 4;
    }
    if (grp == D_80800DA4_gcfrontend) {
        type = 3;
    }
    func_800D3D10(arg1);
    func_80800738_gcfrontend(entry, data, 0, type);
}
#endif

void func_808002DC_gcfrontend(s32 arg0, s32 arg1)
{
    func_80800738_gcfrontend(&D_80800C9C_gcfrontend[arg0 - 0xA0], D_80800C9C_gcfrontend[arg0 - 0xA0].unk4, D_80800C9C_gcfrontend[arg0 - 0xA0].unkD, arg1);
}

void gcfrontend_entrypoint_8(s32 arg0, s32 arg1)
{
    func_808002DC_gcfrontend(arg0, (arg1) ? 1 : 0);
}

void gcfrontend_entrypoint_9(s32 arg0)
{
    s32 i = func_80800450_gcfrontend(arg0);

    flag_setValueTrue(D_80800D80_gcfrontend[i].unk2 + arg0 - D_80800D80_gcfrontend[i].unk0);
}

void gcfrontend_entrypoint_10(void)
{
    func_800D3CF8(0);
    func_808002DC_gcfrontend(0xA0, -1);
}

void gcfrontend_entrypoint_11(void)
{
    gcfrontend_entrypoint_7(func_800D3D04(), 0);
}

void gcfrontend_entrypoint_12(void)
{
    func_800AA074();
    func_800AA00C();
    gcfrontend_entrypoint_10();
}

void gcfrontend_entrypoint_13(void)
{
    func_800D37D4();
    func_808002DC_gcfrontend(0xA6, -1);
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/gc/frontend/func_80800450_gcfrontend.s")
#else
// NONMATCHING: extra addiu base per group, index*16 recomputed where original CSEs, branch-likely
s32 func_80800450_gcfrontend(s32 arg0)
{
    if (arg0 >= D_80800D80_gcfrontend[0].unk0 && arg0 < D_80800D80_gcfrontend[0].unk1 + D_80800D80_gcfrontend[0].unk0) {
        return 0;
    }
    if (arg0 >= D_80800D8C_gcfrontend[0].unk0 && arg0 < D_80800D8C_gcfrontend[0].unk1 + D_80800D8C_gcfrontend[0].unk0) {
        return 1;
    }
    if (arg0 >= D_80800D98_gcfrontend[0].unk0 && arg0 < D_80800D98_gcfrontend[0].unk1 + D_80800D98_gcfrontend[0].unk0) {
        return 2;
    }
    if (arg0 >= D_80800DA4_gcfrontend[0].unk0 && arg0 < D_80800DA4_gcfrontend[0].unk1 + D_80800DA4_gcfrontend[0].unk0) {
        return 3;
    }
    return 4;
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/gc/frontend/func_80800520_gcfrontend.s")
#else
// NONMATCHING: registers, frame size, loop counter, jtbl label
void func_80800520_gcfrontend(FrontendList *list)
{
    s32 i;
    s32 val;

    for (i = 0; i < list->count; i++) {
        val = list->cmds[i].val;
        switch (list->cmds[i].type) {
        case 0:
            func_800D3A54(val, 1);
            break;
        case 1:
            func_800D3A88();
            break;
        case 2:
            func_800D3AF0(val);
            break;
        case 3:
            func_800D3A14(val);
            break;
        case 4:
            func_800D3A20(val);
            break;
        case 5:
            func_80800520_gcfrontend((FrontendList *)&D_808008FC_gcfrontend[val * 8]);
            break;
        case 6:
            func_800D3A54(val, 0);
            break;
        case 7:
            if (rand_percentChance(0.5f)) {
                func_800D3A20(val);
            } else {
                func_800D3A20(val + 1);
            }
            break;
        }
    }
}
#endif

void func_8080068C_gcfrontend(s32 *arg0, s32 *arg1)
{
    s32 id;
    s32 i;

    if (func_800D3D1C() != 0) {
        return;
    }
    id = func_800D3D04();
    for (i = 0; i < 16; i++) {
        if (id == D_80800DB0_gcfrontend[i].unk0) {
            func_800D3A20(D_80800DB0_gcfrontend[i].unk2);
            if (D_80800DB0_gcfrontend[i].unk4) {
                *arg0 = D_80800DB0_gcfrontend[i].unk4;
            }
            if (D_80800DB0_gcfrontend[i].unk6) {
                *arg1 = D_80800DB0_gcfrontend[i].unk6;
            }
        }
    }
}

void func_80800738_gcfrontend(FrontendEntry *arg0, u8 *arg1, s32 arg2, s32 arg3)
{
    s32 sp1C;
    s32 sp18;

    sp1C = arg0->unk2;
    sp18 = arg0->unk0;
    func_800D39A8();
    func_800D39DC(arg3);
    if (arg1 != NULL) {
        func_800D3B24();
        func_80800520_gcfrontend((FrontendList *)arg1);
        func_8080068C_gcfrontend(&sp18, &sp1C);
    }
    if (!arg2) {
        func_800EA334(0);
    }
    func_800A791C(sp18, sp1C, 1);
}

s16 gcfrontend_entrypoint_14(s32 arg0)
{
    s32 i = func_80800450_gcfrontend(arg0);

    return D_80800D80_gcfrontend[i].unk8[arg0 - D_80800D80_gcfrontend[i].unk0];
}
