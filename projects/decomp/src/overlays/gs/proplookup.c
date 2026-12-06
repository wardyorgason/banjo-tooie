#include "common.h"

extern s16 D_80800040_gsproplookup[];
extern s16 D_808000F4_gsproplookup[];

s32 gsproplookup_entrypoint_0(u16 *arg0) {
    return D_80800040_gsproplookup[(u32)*arg0 >> 4];
}

s32 gsproplookup_entrypoint_1(u16 *arg0) {
    return D_808000F4_gsproplookup[(u32)*arg0 >> 4];
}
