#include "common.h"

typedef struct {
    s16 pad0;
    s16 pad2 : 5;
    s16 unk2_1 : 10;
    s16 unk2_0 : 1;
} GlSplineFuncsBits;

typedef struct {
    u8 pad0[0x44];
    f32 unk44;
    u8 pad48[8];
    f32 unk50;
    u8 pad54[0x23];
    u8 unk77;
} GlSplineFuncsActor;

s32 glsplinefuncs_entrypoint_0(s32, s32 *, f32 *, void *, s32, f32 *, f32 *);
typedef struct {
    f32 unk0;
    u32 unk4;
    u32 unk8;
    u32 unkC;
    u32 unk10;
} GlSplineFuncsEntry;

typedef struct {
    s32 count;
    GlSplineFuncsEntry e[1];
} GlSplineFuncsHdr;

typedef struct {
    u8 pad0[0x186];
    s16 unk186;
    s32 unk188;
} GlSplineFuncsState;

GlSplineFuncsState *func_800D7400(void);
s16 *func_8001B798(s16);
void *func_800D7520(s32);
void func_800C7A68(void *, s32, void *);
void *func_80108474(s32, f32 *, s32);
void *func_80105494(void *);
void func_800D87D4(void *, s32);

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/gl/spline/funcs/glsplinefuncs_entrypoint_0.s")
#else
// NONMATCHING: registers s2/s3 swapped, frame size, .rodata vs R_ label, loop-tail scheduling
s32 glsplinefuncs_entrypoint_0(s32 arg0, s32 *arg1, f32 *arg2, void *arg3, s32 arg4, f32 *arg5, f32 *arg6) {
    s16 *tbl;
    GlSplineFuncsState *st;
    GlSplineFuncsHdr *h;
    GlSplineFuncsEntry *p;
    GlSplineFuncsEntry *end;
    s32 i;

    st = func_800D7400();
    tbl = func_8001B798(st->unk186);
    *arg5 = -9999.0f;
    *arg6 = -9999.0f;
    if (arg4 != -1) {
        h = func_8001B798(tbl[arg4]);
        p = h->e;
        end = &h->e[h->count];
        while ((p->unk10 >> 21) != arg0 && p < end) {
            p++;
        }
        if (p < end) {
            if ((p->unk4 & 1) == 1) {
                if (!(p->unkC & 1) && ((p->unk4 << 25) >> 29) == 7) {
                    *arg5 = (u32)p->unkC >> 23;
                    *arg6 = (u32)*(u16 *)((u8 *)p + 6) >> 7;
                }
            }
            *arg1 = arg4;
            *arg2 = p->unk0;
            func_800C7A68(func_800D7520(arg4), *(s32 *)p, arg3);
            return 1;
        }
    }
    for (i = 0; i < st->unk188; i++) {
        if (i == arg4) {
            continue;
        }
        h = func_8001B798(tbl[i]);
        p = h->e;
        end = &h->e[h->count];
        while ((p->unk10 >> 21) != arg0 && p < end) {
            p++;
        }
        if (p < end) {
            if ((p->unk4 & 1) == 1) {
                if (!(p->unkC & 1) && ((p->unk4 << 25) >> 29) == 7) {
                    *arg5 = (u32)p->unkC >> 23;
                    *arg6 = (u32)*(u16 *)((u8 *)p + 6) >> 7;
                }
            }
            *arg1 = i;
            *arg2 = p->unk0;
            func_800C7A68(func_800D7520(i), *(s32 *)p, arg3);
            return 1;
        }
    }
    return 0;
}

#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/gl/spline/funcs/glsplinefuncs_entrypoint_1.s")
#else
// NONMATCHING: stack frame size/slots, and (arg1>>12)&0x3F is computed after the call instead of before
void glsplinefuncs_entrypoint_1(void *arg0, s32 arg1, s32 arg2) {
    s32 sp50;
    f32 sp48;
    f32 sp3C[3];
    f32 sp38;
    f32 sp34;
    GlSplineFuncsActor *actor;
    GlSplineFuncsBits *p;
    s32 sp4C;

    sp4C = (arg1 >> 12) & 0x3F;
    glsplinefuncs_entrypoint_0(arg1 & 0xFFF, &sp50, &sp48, sp3C, arg2, &sp38, &sp34);
    actor = func_80108474((s32)arg0, sp3C, (s32)sp38);
    p = func_80105494(actor);
    p->unk2_1 = sp50;
    *(f32 *)((u8 *)p + 0xC) = sp48;
    actor->unk50 = sp34;
    actor->unk77 |= 0x10;
    actor->unk44 = sp34;
    if (sp4C != 0) {
        func_800D87D4(actor, sp4C);
    }
}
#endif
