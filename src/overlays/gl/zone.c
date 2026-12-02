#include "common.h"

s32 _dbzone_entrypoint_2(void *arg0, void *arg1, s32 arg2);
s32 _dbzone_entrypoint_3(void *arg0, void *arg1);
void glzone_entrypoint_2(u8 *arg0);

u8 *glzone_entrypoint_0(u8 *arg0) {
    u8 *zone;

    zone = heap_alloc(*arg0 + 1);
    zone[0] = arg0[0];
    glzone_entrypoint_2(zone);
    return zone;
}

void glzone_entrypoint_1(void* arg0) 
{
    heap_free(arg0);
}
void glzone_entrypoint_2(u8 *arg0) {
    u8 *end;

    end = arg0 + *arg0 + 1;
    for (arg0++; arg0 < end; arg0++) {
        *arg0 = 0;
    }
}

void glzone_entrypoint_3(u8 *arg0, s32 arg1) {
    arg0[arg1] = 1;
}

u8 glzone_entrypoint_4(u8 *arg0, s32 arg1) {
    return arg0[arg1];
}

s32 glzone_entrypoint_5(void *arg0, void *arg1, s32 arg2) {
    if (arg2 != 0 && _dbzone_entrypoint_2(arg0, arg1, arg2 - 1)) {
        return arg2;
    }
    return _dbzone_entrypoint_3(arg0, arg1) + 1;
}

s32 glzone_entrypoint_6(u8 *arg0, u8 *arg1, s32 arg2) {
    s32 i;

    for (i = 0; i < arg2; i++) {
        if (arg0[arg1[i] + 1]) {
            return 1;
        }
    }
    return 0;
}
