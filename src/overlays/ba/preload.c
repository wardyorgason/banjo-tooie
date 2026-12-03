#include "common.h"
#include "ba/preload.h"

extern s16 D_808002A0_bapreload[];
extern u8 D_8012762C;

void func_80800000_bapreload(s32 arg0, s32 arg1, s16* arg2, s16* arg3);

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ba/preload/func_80800000_bapreload.s")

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
