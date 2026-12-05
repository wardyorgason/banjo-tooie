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

u8 func_800C2E04(void);
void func_800C301C(u8, s32);
void func_800C3058(u8, s32);
void func_800C31DC(u8, f32);
void func_800C330C(u8, s32);
void func_800C3418(u8, s32);
void func_800C34CC(u8, s32);
s32 func_800C42E0(s32);
void func_800C3A40(u8, f32, f32, f32);
void func_800C3BDC(u8);
void func_800FC6B0(u32);
s32 func_800FCCD4(s32);
s32 rand2_iBounded(s32, s32);
f32 rand2_fBounded(f32, f32);

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/gc/zoomboxdata/gczoomboxdata_entrypoint_0.s")
#else
// NONMATCHING: frame 64 vs 96, extra s1 save, stack slots/spills and register choice, .rodata instead of the R_808003Bx labels, f-0.0f folded
void gczoomboxdata_entrypoint_0(s32 arg0)
{
    GcZoomBoxData *p = &D_80800AA8_gczoomboxdata[arg0];
    GcZoomBoxPoint *pts;
    GcZoomBoxPoint *pt;
    s32 idx;
    s32 a2;
    f32 f;
    f32 lo;
    f32 hi;
    u8 id;

    if (p->unk4 == NULL)
    {
        return;
    }
    if (p->unk8 == 0)
    {
        return;
    }
    pts = p->unk4;
    if (pts[0].unk4 == -1.0f)
    {
        if (func_800FCCD4(pts[0].unk0) != 0)
        {
            return;
        }
        func_800FC6B0(pts[0].unk0);
        return;
    }
    do
    {
        idx = rand2_iBounded(0, p->unk8);
        pt = &pts[idx];
    } while (pt->unk2 == 0);
    a2 = pt->unk2;
    f = pt->unk4;
    lo = f - 0.2f;
    lo = (lo < 0.1f) ? 0.1f : lo;
    if (2.0f <= lo)
    {
        lo = 1.99f;
    }
    hi = f - 0.0f;
    hi = (hi < 2.0f) ? hi : 2.0f;
    hi = (0.1f < hi) ? hi : 0.1f;
    id = func_800C2E04();
    if (id == 0)
    {
        return;
    }
    func_800C301C(id, pt->unk0);
    func_800C3058(id, rand2_iBounded((a2 - 0x1770) < 0 ? 0 : a2 - 0x1770,
                                     a2 < 0 ? 0 : a2));
    func_800C31DC(id, rand2_fBounded(lo, hi));
    func_800C330C(id, 1);
    func_800C3418(id, 0);
    func_800C34CC(id, 0);
    if (func_800C42E0(pts[idx].unk0) != 0)
    {
        func_800C3A40(id, 0.1f, 0.5f, 0.1f);
    }
    func_800C3BDC(id);
}
#endif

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

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/gc/zoomboxdata/gczoomboxdata_entrypoint_5.s")
#else
// NONMATCHING: local spill slot 26(sp) vs 30(sp), branches tested the other way round (bnez/beq vs beqz/bne), arg0 copied to a1
u16 gczoomboxdata_entrypoint_5(s32 arg0)
{
    GcZoomBoxData *p;
    u16 v;

    if (arg0 == 0x44)
    {
        return 0;
    }
    p = &D_80800AA8_gczoomboxdata[arg0];
    v = p->unk0;
    if (v == 0)
    {
        return 0;
    }
    if (func_800D58FC(v) != 4)
    {
        return v;
    }
    return 0;
}
#endif

s32 gczoomboxdata_entrypoint_6(s32 arg0)
{
    s32 v = gczoomboxdata_entrypoint_5(arg0);

    if (v == 0 || v == 0xBAE)
    {
        return 0;
    }
    return 1;
}
