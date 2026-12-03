#include "common.h"

typedef struct {
    s16 minX;
    s16 minY;
    s16 minZ;
    s16 maxX;
    s16 maxY;
    s16 maxZ;
    u8 flag;
    u8 pad;
} DbZoneEntry;

typedef struct {
    u8 count;
    DbZoneEntry entries[1];
} DbZone;

s32 func_8080010C_dbzone(DbZoneEntry *arg0, s16 *arg1);

s32 dbzone_entrypoint_0(DbZone *arg0, u8 *arg1, s32 arg2) {
    DbZoneEntry *e = arg0->entries;

    for (; arg2 != 0; arg2--) {
        if (e[*arg1].flag != 0) {
            return 1;
        }
        arg1++;
    }
    return 0;
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/db/zone/func_8080010C_dbzone.s")
#else
// NONMATCHING: result register is v1 not v0, plus a trailing `move v0,v1`.
s32 func_8080010C_dbzone(DbZoneEntry *arg0, s16 *arg1) {
    return arg1[0] >= arg0->minX && arg1[0] <= arg0->maxX &&
           arg1[1] >= arg0->minY && arg1[1] <= arg0->maxY &&
           arg1[2] >= arg0->minZ && arg1[2] <= arg0->maxZ;
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/db/zone/dbzone_entrypoint_1.s")
#else
// NONMATCHING: frame 0x48 not 0x50; pt at sp+0x40 not sp+0x38; some register names.
void dbzone_entrypoint_1(DbZone *arg0, f32 *arg1, f32 arg2, f32 *arg3) {
    s16 pt[3];
    f32 scale;
    s16 *p;
    f32 *a;
    f32 *b;
    DbZoneEntry *entry;

    scale = 1.0f / arg2;
    for (p = pt, a = arg1, b = arg3; p != pt + 3; p++, a++, b++) {
        *p = (*a - *b) * scale;
    }
    for (entry = arg0->entries; entry < arg0->entries + arg0->count; entry++) {
        entry->flag = func_8080010C_dbzone(entry, pt);
    }
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/db/zone/dbzone_entrypoint_2.s")
#else
// NONMATCHING: frame 8 bytes small (sp+0x20 vs sp+0x28) and pt at sp+0x18 not sp+0x1C.
s32 dbzone_entrypoint_2(DbZone *arg0, f32 *arg1, s32 arg2) {
    s16 pt[3];

    ml_vec3f_to_vec3s(pt, arg1);
    return func_8080010C_dbzone(&arg0->entries[arg2], pt);
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/db/zone/dbzone_entrypoint_3.s")
#else
// NONMATCHING: frame 0x38 not 0x40, pt at sp+0x30 not sp+0x2C, register names.
s32 dbzone_entrypoint_3(DbZone *arg0, f32 *arg1) {
    s16 pt[3];
    DbZoneEntry *base;
    DbZoneEntry *entry;
    DbZoneEntry *end;

    base = arg0->entries;
    end = base + arg0->count;
    ml_vec3f_to_vec3s(pt, arg1);
    for (entry = base; entry < end; entry++) {
        if (func_8080010C_dbzone(entry, pt)) {
            return entry - base;
        }
    }
    return -1;
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/db/zone/dbzone_entrypoint_4.s")
#else
// NONMATCHING: pt sits at sp+0x50 instead of sp+0x44; everything else identical.
s32 dbzone_entrypoint_4(DbZone *arg0, f32 *arg1, u8 *arg2) {
    s16 pt[3];
    DbZoneEntry *base;
    DbZoneEntry *entry;
    DbZoneEntry *end;
    s32 i;

    base = arg0->entries;
    end = &base[arg0->count];
    i = 0;
    ml_vec3f_to_vec3s(pt, arg1);
    for (entry = base; entry < end; entry++) {
        if (func_8080010C_dbzone(entry, pt)) {
            arg2[i++] = entry - base;
        }
    }
    return i;
}
#endif
