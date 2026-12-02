#include "common.h"

s32 dbid_entrypoint_0(s16 *arg0, s32 arg1) {
    s16 *p;
    s32 i;
    s32 j;
    s32 cnt;

    p = arg0 + 1;
    for (i = 0; i < arg0[0]; i++) {
        if (arg1 == p[0]) {
            cnt = 0;
            for (j = 1; j < p[1]; j++) {
                if (p[j + 2] != p[j + 1] + 1) {
                    cnt++;
                }
            }
            return cnt + 1;
        }
        p += p[1];
        p += 2;
    }
    return 0;
}

s32 dbid_entrypoint_1(s16 *arg0) {
    s16 *p;
    s32 i;
    s32 n;
    s32 sum;

    sum = 0;
    p = arg0 + 1;
    for (i = 0; i < arg0[0]; i++) {
        n = p[1];
        p += n;
        p += 2;
        sum += n;
    }
    return sum;
}

s16 *dbid_entrypoint_2(s16 *arg0, s32 arg1) {
    s16 *p;
    s32 i;

    p = arg0 + 1;
    for (i = 0; i < arg0[0]; i++) {
        if (arg1 == p[0]) {
            return p;
        }
        p += p[1];
        p += 2;
    }
    return NULL;
}

s32 dbid_entrypoint_3(s16 *arg0, s32 arg1, u16 *arg2) {
    s16 *e;
    s32 i;

    e = dbid_entrypoint_2(arg0, arg1);
    if (e != NULL) {
        for (i = 0; i < e[1]; i++) {
            if (e[i + 2] == *arg2) {
                return 1;
            }
        }
    }
    return 0;
}
