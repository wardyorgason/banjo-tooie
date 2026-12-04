#include "common.h"

typedef struct {
    s16 id;
    s16 val;
} GlSplineTable;

typedef struct {
    u8 pad0[4];
    u32 unk4;
    u32 unk8;
    u32 unkC;
} GlSplineUnk;

typedef struct {
    u8 pad0[0x184];
    s16 unk184;
    s16 unk186;
    s32 unk188;
    u8 pad18C[0xC];
    s32 unk198;
    s32 unk19C;
    s32 unk1A0;
    s32 unk1A4;
} GlSplineFindUnk;

extern u8 D_8012762C;
extern GlSplineTable D_80800FC8_glsplineDll[];
s32 _gspropctrl_entrypoint_6(void *);
s16 *func_8001B798(s16);
void func_8001B754(s16);
void *heap_alloc(s32);
void heap_free(void *);
void *asset_load(s32);

s32 func_80800000_glsplineDll(s32 *arg0, s32 *arg1, s32 *arg2, s32 *arg3,
                              s32 *arg4, s32 *arg5, s32 *arg6, GlSplineUnk *arg7) {
    u32 v;

    v = arg7->unk4;
    if (!(v & 1)) {
        if (((v << 25) >> 26) == 0xB) {
            *arg0 = (u32)(arg7->unk8 << 22) >> 31;
            *arg1 = ((u8 *)arg7)[0xA] & 1;
            *arg2 = (u32)(arg7->unkC << 18) >> 22;
            *arg3 = (u32)(arg7->unk8 << 18) >> 31;
            *arg4 = arg7->unkC >> 23;
            *arg5 = (u32)(arg7->unkC << 9) >> 23;
            *arg6 = _gspropctrl_entrypoint_6(arg7);
            return 1;
        }
    }
    return 0;
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/gl/spline/Dll/glsplineDll_entrypoint_0.s")

s32 func_80800C70_glsplineDll(void) {
    s32 i;

    i = 0;
    while (D_8012762C != D_80800FC8_glsplineDll[i].id && D_80800FC8_glsplineDll[i].id != -1) {
        i++;
    }
    return D_80800FC8_glsplineDll[i].val;
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/gl/spline/Dll/glsplineDll_entrypoint_1.s")
#else
// NONMATCHING: one spill slot only: the saved p0 sits at sp+0x2C instead of sp+0x28
void glsplineDll_entrypoint_1(GlSplineFindUnk *arg0) {
    s16 *p0;
    s16 *p1;
    s32 i;

    p0 = func_8001B798(arg0->unk184);
    p1 = func_8001B798(arg0->unk186);
    for (i = 0; i < arg0->unk188; i++) {
        func_8001B754(*(s16 *)((u8 *)func_8001B798(p0[i]) + 0x10));
        func_8001B754(p0[i]);
        func_8001B754(p1[i]);
    }
    func_8001B754(arg0->unk184);
    func_8001B754(arg0->unk186);
    arg0->unk184 = 0;
    arg0->unk186 = 0;
    heap_free((void *)arg0->unk1A4);
    arg0->unk188 = 0;
    arg0->unk1A4 = 0;
    arg0->unk198 = 0;
    heap_free((void *)arg0->unk19C);
    arg0->unk19C = 0;
    arg0->unk1A0 = 0;
}
#endif

s32 func_80800C70_glsplineDll(void);

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/gl/spline/Dll/glsplineDll_entrypoint_2.s")
#else
// NONMATCHING: register allocation, frame size (original reuses ra as a temp) and a few temporaries only
void glsplineDll_entrypoint_2(GlSplineFindUnk *arg0) {
    s32 id;
    s32 *p;
    s32 *data;
    s32 state;
    s32 off;
    s32 n;

    id = func_80800C70_glsplineDll();
    if (id != 0) {
        arg0->unk198 = id;
        data = asset_load(id);
        arg0->unk1A0 = 0;
        state = 0;
        p = data;
        do {
            if (state == 2) {
                state = (p[0] == 3) ? 3 : 0;
            }
            if (state == 1) {
                state = (p[0] == 2) ? 2 : 0;
            }
            if (state == 0) {
                state = (p[0] == 0) ? 1 : 0;
            }
            if (p[0] == 0x10005 || p[0] == 0x10006) {
                arg0->unk1A0++;
            }
            p++;
        } while (state != 3);
        arg0->unk19C = (s32)heap_alloc(arg0->unk1A0 * 4);
        p = data;
        state = 4;
        n = 0;
        off = 0;
        do {
            if (state == 2) {
                if (p[0] == 3) {
                    state = 3;
                } else {
                    state = (p[0] == 0x10005 || p[0] == 0x10006) ? 4 : 0;
                }
            }
            if (state == 1) {
                state = (p[0] == 2) ? 2 : 0;
            }
            if (state == 0) {
                state = (p[0] == 0) ? 1 : 0;
            }
            if (state == 4) {
                state = 0;
                ((s32 *)arg0->unk19C)[n] = off;
                n++;
            }
            p++;
            off += 4;
        } while (state != 3);
        while (*p != 4) {
            ((u8 *)arg0)[(*p >> 16) & 0x7F] = *p;
            ((u8 *)arg0)[0x80 + ((*p >> 16) & 0x7F)] = *p;
            p++;
        }
    }
}
#endif
