#include "common.h"

typedef struct {
    s16 unk0;
    s16 unk2;
    f32 unk4;
} GcZoomBoxPoint;

typedef struct {
    u16 unk0;
    s8 unk2;
    s8 unk3;
    GcZoomBoxPoint *unk4;
    u8 unk8;
    u8 pad9[3];
} GcZoomBoxData;

typedef struct {
    u8 unk0;
    u8 pad1[11];
} GcZoomBoxData8;

extern GcZoomBoxData D_80800AA8_gczoomboxdata[];
extern GcZoomBoxData8 D_80800AB0_gczoomboxdata[];

s32 func_800D58FC(s32);
u16 gczoomboxdata_entrypoint_5(s32);

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/gc/zoomboxdata/gczoomboxdata_entrypoint_0.s")

u16 gczoomboxdata_entrypoint_1(s32 arg0)
{
    return D_80800AA8_gczoomboxdata[arg0].unk0;
}

void gczoomboxdata_entrypoint_2(s32 arg0, s8 *arg1, s8 *arg2)
{
    GcZoomBoxData *p = &D_80800AA8_gczoomboxdata[arg0];

    *arg1 = p->unk2;
    *arg2 = p->unk3;
}

u8 gczoomboxdata_entrypoint_3(s32 arg0)
{
    return D_80800AB0_gczoomboxdata[arg0].unk0;
}

void gczoomboxdata_entrypoint_4(s32 arg0, s32 arg1, s16 *arg2, s16 *arg3, f32 *arg4)
{
    GcZoomBoxData *p = &D_80800AA8_gczoomboxdata[arg0];

    *arg2 = p->unk4[arg1].unk0;
    *arg3 = p->unk4[arg1].unk2;
    *arg4 = p->unk4[arg1].unk4;
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/gc/zoomboxdata/gczoomboxdata_entrypoint_5.s")

s32 gczoomboxdata_entrypoint_6(s32 arg0)
{
    s32 v = gczoomboxdata_entrypoint_5(arg0);

    if (v == 0 || v == 0xBAE)
    {
        return 0;
    }
    return 1;
}
