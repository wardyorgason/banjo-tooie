#include "common.h"

typedef struct {
    u16 unk0;
    u8 pad2[0x26];
} SuCoasterFlyData;

extern SuCoasterFlyData D_80800290_sucoasterflydata[];
extern u8 D_80800358_sucoasterflydata[];
extern u8 D_808003AC_sucoasterflydata[];
extern u8 D_808003F4_sucoasterflydata[];
extern u8 D_8080043C_sucoasterflydata[];

s32 sucoasterflydata_entrypoint_0(Actor *arg0)
{
    s32 i;

    for (i = 0; i < 5; i++) {
        if (arg0->unk0->unk24_22 == D_80800290_sucoasterflydata[i].unk0) {
            return i;
        }
    }
    return 0;
}

SuCoasterFlyData *sucoasterflydata_entrypoint_1(s32 arg0)
{
    return &D_80800290_sucoasterflydata[arg0];
}

void *sucoasterflydata_entrypoint_2(u32 arg0, s32 *arg1)
{
    switch (arg0) {
    case 0:
        *arg1 = 7;
        return D_80800358_sucoasterflydata;
    case 1:
    case 2:
        *arg1 = 6;
        return D_808003AC_sucoasterflydata;
    case 3:
        *arg1 = 6;
        return D_808003F4_sucoasterflydata;
    case 4:
        *arg1 = 6;
        return D_8080043C_sucoasterflydata;
    }
    *arg1 = 0;
    return NULL;
}

s32 sucoasterflydata_entrypoint_3(u32 arg0)
{
    switch (arg0) {
    case 0:
        return 300;
    case 1:
        return 250;
    case 2:
        return 250;
    case 3:
        return 300;
    case 4:
        return 300;
    }
    return 0;
}

s32 sucoasterflydata_entrypoint_4(u32 arg0)
{
    switch (arg0) {
    case 0:
        return 400;
    case 1:
        return 300;
    case 2:
        return 300;
    case 3:
        return 400;
    case 4:
        return 400;
    }
    return 0;
}

s32 sucoasterflydata_entrypoint_5(u32 arg0)
{
    switch (arg0) {
    case 0:
        return 800;
    case 1:
        return 600;
    case 2:
        return 600;
    case 3:
        return 1200;
    case 4:
        return 1000;
    }
    return 0;
}
