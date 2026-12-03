#include "common.h"

s32 ncbawaypoint_entrypoint_0() 
{
    return 0x84;
}

void ncbawaypoint_entrypoint_1(s32 *arg0)
{
    *(s32 *)arg0[0x17] = 0;
}

typedef struct {
    f32 unk0[3];
    f32 unkC[3];
    f32 unk18;
    f32 unk1C;
} WaypointEntry;

typedef struct {
    s32 unk0;
    WaypointEntry entries[4];
} WaypointData;

typedef struct {
    u8 pad0[0x5C];
    WaypointData *data;
} WaypointOwner;

void ml_vec3f_copy(f32 *, f32 *);

s32 ncbawaypoint_entrypoint_2(WaypointOwner *arg0, f32 *arg1, f32 *arg2, f32 arg3)
{
    WaypointEntry *entry;

    if (arg0->data->unk0 >= 4) {
        return 0;
    }
    entry = &arg0->data->entries[arg0->data->unk0];
    ml_vec3f_copy(entry->unk0, arg1);
    ml_vec3f_copy(entry->unkC, arg2);
    entry->unk18 = arg3;
    arg0->data->unk0++;
    return 1;
}

void aligned4_memcpy(void* dst, void* src, int length);
f32 ml_vec3f_dot_product(f32 a[3], f32 b[3]);
f32 ml_vec3f_distance(f32 a[3], f32 b[3]);

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/nc/ba/waypoint/ncbawaypoint_entrypoint_3.s")
#else
// NONMATCHING: arg2 home store at entry instead of re-stored before each loop (original keeps it in a3 between loops)
f32 ncbawaypoint_entrypoint_3(WaypointOwner *arg0, f32 *arg1, f32 *arg2)
{
    WaypointEntry *end;
    WaypointEntry *entry;
    WaypointEntry *p;
    WaypointEntry tmp;
    f32 sum;
    f32 a;
    f32 b;

    sum = 0.0f;
    if (arg0->data->unk0 != 0) {
        end = &arg0->data->entries[arg0->data->unk0];
        for (entry = &arg0->data->entries[0]; entry < end; entry++) {
            entry->unk1C = ml_vec3f_distance(entry->unk0, arg1);
        }
        for (entry = &arg0->data->entries[1]; entry < end; entry++) {
            p = entry - 1;
            aligned4_memcpy(&tmp, entry, 0x20);
            while (p >= &arg0->data->entries[0] && tmp.unk1C < p->unk1C) {
                aligned4_memcpy(p + 1, p, 0x20);
                p--;
            }
            aligned4_memcpy(p + 1, &tmp, 0x20);
        }
        for (entry = &arg0->data->entries[0]; entry < end; entry++) {
            a = ml_vec3f_dot_product(*(f32 **)&arg2, entry->unkC) - entry->unk18;
            b = ml_vec3f_dot_product(arg1, entry->unkC) - entry->unk18;
            if (!((b <= 0.0f && a <= 0.0f) || (b >= 0.0f && a >= 0.0f))) {
                sum += ml_vec3f_distance(arg1, entry->unk0);
                ml_vec3f_copy(arg1, entry->unk0);
            }
        }
    }
    return sum;
}
#endif
