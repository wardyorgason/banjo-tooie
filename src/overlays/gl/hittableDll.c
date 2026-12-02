#include "common.h"
#include "core2/1ECE0B0.h"

typedef struct {
    u16 a : 4;
    u16 b : 2;
    u16 c : 3;
    u16 d : 2;
    u16 e : 3;
    u16 f : 2;
} HittableBits;

typedef struct {
    u16 unk0;
    HittableBits unk2;
    HittableBits unk4[32];
} HittableEntry;

extern HittableEntry D_80800530_glhittableDll[];

s16 *func_800D8F40(void);
void func_800EB2DC(Unk80132ED0 *, Unk80132ED0 *, s32);
s32 func_800F52B8(s32);
s32 glhittableDll_entrypoint_4(Unk80132ED0 *, Unk80132ED0 *);

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/gl/hittableDll/glhittableDll_entrypoint_0.s")

s32 glhittableDll_entrypoint_1(Unk80132ED0 *arg0, Unk80132ED0 *arg1)
{
    s32 r;

    r = glhittableDll_entrypoint_4(arg0, arg1);
    if (r == -1) {
        return 0;
    }
    if (r == -2) {
        return 1;
    }
    func_800EB2DC(arg1, arg0, r);
    func_800EB2DC(arg0, arg1, r);
    return 1;
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/gl/hittableDll/glhittableDll_entrypoint_2.s")

s32 glhittableDll_entrypoint_3(Unk80132ED0 *arg0, Unk80132ED0 *arg1, s32 arg2)
{
    if (arg2 == -1) {
        return 0;
    }
    if (arg2 == -2) {
        return 1;
    }
    func_800EB2DC(arg1, arg0, arg2);
    func_800EB2DC(arg0, arg1, arg2);
    return 1;
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/gl/hittableDll/glhittableDll_entrypoint_4.s")

s32 glhittableDll_entrypoint_5(s32 arg0)
{
    HittableEntry *e = &D_80800530_glhittableDll[(u16)(arg0 >> 16)];

    return e->unk4[(u16)arg0].a | e->unk2.a;
}

s32 glhittableDll_entrypoint_6(s32 arg0)
{
    HittableEntry *e = &D_80800530_glhittableDll[(u16)(arg0 >> 16)];

    return e->unk4[(u16)arg0].b | e->unk2.b;
}

s32 glhittableDll_entrypoint_7(s32 arg0)
{
    HittableEntry *e = &D_80800530_glhittableDll[(u16)(arg0 >> 16)];

    return e->unk4[(u16)arg0].c | e->unk2.c;
}

s32 glhittableDll_entrypoint_8(s32 arg0)
{
    HittableEntry *e = &D_80800530_glhittableDll[(u16)(arg0 >> 16)];

    return e->unk4[(u16)arg0].d | e->unk2.d;
}

s32 glhittableDll_entrypoint_9(s32 arg0)
{
    HittableEntry *e = &D_80800530_glhittableDll[(u16)(arg0 >> 16)];

    return e->unk4[(u16)arg0].e | e->unk2.e;
}

s32 glhittableDll_entrypoint_10(s32 arg0)
{
    HittableEntry *e = &D_80800530_glhittableDll[(u16)(arg0 >> 16)];

    return e->unk4[(u16)arg0].f | e->unk2.f;
}

s32 func_80800444_glhittableDll(Unk80132ED0 *arg0)
{
    s32 t;

    if (arg0 != NULL) {
        if (arg0->unk24_22 == 0) {
            t = arg0->unk18_5;
            if (func_800F52B8(t) == 6) {
                return -1;
            }
            if (character_includedInTransformMask(t, 0x42000)) {
                return -1;
            }
        }
        return arg0->unk24_22;
    }
    return -1;
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/gl/hittableDll/func_808004D8_glhittableDll.s")
