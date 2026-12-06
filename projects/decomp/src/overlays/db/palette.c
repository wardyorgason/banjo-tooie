#include "common.h"

void dbpalette_entrypoint_0(u32 *arg0, s32 arg1, s32 *arg2) {
    arg2[0] = arg0[arg1] & 0xFF;
    arg2[1] = (arg0[arg1] >> 8) & 0xFF;
    arg2[2] = (arg0[arg1] >> 16) & 0xFF;
    arg2[3] = (arg0[arg1] >> 24) & 0xFF;
}

void dbpalette_entrypoint_1(u32 *arg0, s32 arg1, s32 *arg2) {
    arg0[arg1] = 0;
    arg0[arg1] |= arg2[0];
    arg0[arg1] |= arg2[1] << 8;
    arg0[arg1] |= arg2[2] << 16;
    arg0[arg1] |= arg2[3] << 24;
}
