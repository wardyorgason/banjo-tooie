#include "common.h"
#include "memory.h"
#include "core2/1EAB8B0.h"
#include "core2/1EAD060.h"
#include "core2/1EB3750.h"

extern s16 D_8012B260[];
extern s16 D_8012B290[];
extern s16 D_8012B266[];
extern s16 D_8012B28E;

s16 *func_800D1FC0(s32 arg0) {
    s16 *ret;

    arg0 -= 0x80;
    if (func_800D395C()) {
        ret = &D_8012B290[arg0];
    } else {
        ret = &D_8012B260[arg0];
    }
    return ret;
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EAB8B0/func_800D2014.s")
#else
// NONMATCHING: the three separate-symbol stores come out as lui+addiu base register instead of one lui $at with %lo(D_8012B260/262/264)($at); loop base/limit registers are swapped (v1/v0) and the four stores are ordered -8,-6,-4,-2 instead of -6,-4,-2,-8
void func_800D2014(void) {
    s16 *p;

    D_8012B260[0] = 0;
    D_8012B260[1] = 0;
    D_8012B260[2] = 0;
    p = D_8012B266;
    do {
        *p++ = 0;
        *p++ = 0;
        *p++ = 0;
        *p++ = 0;
    } while (p != &D_8012B28E);
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EAB8B0/func_800D2054.s")
#else
// NONMATCHING: spill slots differ (p at 0x24 vs 0x20, ret at 0x1C vs 0x24, diff at 0x20 vs 0x1C); the diff>0 test is laid out as blez/nop/b + li v1,1 instead of bgtz with li v1,1 in its delay slot, and the 0/-1 pair uses v1/v0 swapped
s32 func_800D2054(s32 arg0, s32 arg1, s32 arg2) {
    s16 *p;
    s32 diff;
    s32 ret;

    p = func_800D1FC0(arg1);
    if (*p == 0) {
        ret = 1;
    } else {
        switch (arg0) {
        case 0:
            diff = arg2 - *p;
            break;
        case 1:
            diff = *p - arg2;
            break;
        }
        if (diff > 0) {
            ret = 1;
        } else if (diff != 0) {
            ret = -1;
        } else {
            ret = 0;
        }
    }
    if (ret == 1) {
        if (func_800D395C()) {
            flag_setValueTrue(0xD54);
        }
        *p = arg2;
    }
    return ret;
}
#endif

s16 func_800D211C(s32 arg0) {
    return *func_800D1FC0(arg0);
}

s32 func_800D2140()
{
    return 0x2E;
}

void func_800D2148(void *arg0, u32 arg1) {
    s32 n;

    n = arg1 >> 1;
    if (n > 0x17) {
        n = 0x17;
    }
    rare_memcpy(D_8012B260, arg0, n * 2);
}

void func_800D2188(void *arg0) {
    rare_memcpy(arg0, D_8012B260, 0x2E);
}

void func_800D21B0(s32 *arg0, s16 **arg1) {
    *arg0 = 0x2E;
    *arg1 = D_8012B290;
}
