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

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/nc/ba/waypoint/ncbawaypoint_entrypoint_3.s")
