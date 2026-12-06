#include "common.h"
#include "ba/preload.h"

extern s16 D_808002A0_bapreload[];
extern u8 D_8012762C;

void func_80800000_bapreload(s32 arg0, s32 arg1, s16* arg2, s16* arg3);

typedef struct {
    s16 unk0;
    s16 unk2;
} BaPreloadPair;

extern BaPreloadPair D_808002F0_bapreload[];
extern BaPreloadPair D_80800300_bapreload[];
extern BaPreloadPair D_80800310_bapreload[];
extern BaPreloadPair D_80800320_bapreload[];

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ba/preload/func_80800000_bapreload.s")
#else
// NONMATCHING: registers/spill slots differ, jump table label vs .rodata
void func_80800000_bapreload(s32 arg0, s32 arg1, s16* arg2, s16* arg3) {
    s32 idx;
    BaPreloadPair* tbl;

    switch (arg1) {
    case 6:
        tbl = D_80800310_bapreload;
        break;
    case 12:
        tbl = D_80800320_bapreload;
        break;
    case 11:
        tbl = D_80800300_bapreload;
        break;
    case 1:
        tbl = D_808002F0_bapreload;
        break;
    case 17:
        *arg2 = 0x60E;
        *arg3 = 0;
        return;
    case 2:
    case 3:
    case 4:
    case 5:
    case 7:
    case 8:
    case 9:
    case 10:
    case 13:
    case 14:
    case 15:
    case 16:
    default:
        *arg2 = 0x607;
        *arg3 = 0;
        return;
    }
    if (func_800EA068(0x20) != 0) {
        idx = func_800A940C(*(s32*)((u8*)arg0 + 0x184));
    } else {
        idx = *(s32*)((u8*)arg0 + 0x184);
    }
    *arg2 = tbl[idx].unk0;
    *arg3 = tbl[idx].unk2;
}
#endif

void bapreload_entrypoint_0(PlayerState* arg0, enum transform_e arg1, s16* arg2, s16* arg3) {
    if (func_800D3948() != 0) {
        func_80800000_bapreload((s32)arg0, arg1, arg2, arg3);
        return;
    }
    if (arg1 == TRANSFORM_B_KAZOOIE) {
        if (bs_getDragonKazooieState() != 0) {
            *arg2 = 0x83A;
        } else {
            *arg2 = 0x61C;
        }
        *arg3 = 0;
        return;
    }
    *arg2 = *(s16*)((u8*)D_808002A0_bapreload + arg1 * 4);
    *arg3 = 0;
    if (*arg2 == 0) {
        if (D_8012762C == TRANSFORM_D_MUMBO) {
            *arg2 = 0;
        } else {
            *arg2 = 0x607;
        }
    }
}

typedef struct {
    s16 unk0;
    s16 unk2;
} BaPreloadEntry;

extern BaPreloadEntry D_808002A2_bapreload[];

s32 bapreload_entrypoint_1(s32 arg0, s32* arg1) {
    s32 v1;

    v1 = D_808002A2_bapreload[arg0].unk0;
    *arg1 = 0;
    switch (arg0) {
    case TRANSFORM_B_KAZOOIE:
        if (bs_getDragonKazooieState() != 0) {
            v1 = 0x62E;
        }
        break;
    case TRANSFORM_1_BK:
    case TRANSFORM_A_BANJO:
        if (bs_getDragonKazooieState() != 0) {
            *arg1 = 1;
        }
        break;
    }
    return v1;
}
