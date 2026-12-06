#include "common.h"

extern s32 D_80800030_fxgenlist;
extern s32 D_8080005C_fxgenlist;
extern s32 D_808000A0_fxgenlist;
extern s32 D_808000D0_fxgenlist;

s32 *fxgenlist_entrypoint_0(void) {
    return &D_80800030_fxgenlist;
}

s32 *fxgenlist_entrypoint_1(void) {
    return &D_8080005C_fxgenlist;
}

s32 *fxgenlist_entrypoint_2(void) {
    return &D_808000A0_fxgenlist;
}

s32 *fxgenlist_entrypoint_3(void) {
    return &D_808000D0_fxgenlist;
}
