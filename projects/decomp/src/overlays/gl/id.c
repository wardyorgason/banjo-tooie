#include "common.h"

typedef struct {
    /* 0x00 */ s16 unk0;
    /* 0x02 */ s16 unk2;
    /* 0x04 */ s32 unk4;
} GlIdEntry;

typedef struct {
    /* 0x00 */ s32 unk0;
    /* 0x04 */ s32 unk4;
    /* 0x08 */ u8 pad8[0xC];
    /* 0x14 */ s32 unk14;
    /* 0x18 */ s32 unk18;
    /* 0x1C */ GlIdEntry unk1C[1];
} GlId;

extern u8 *func_800B2190(s32);

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/gl/id/glid_entrypoint_0.s")
#else
// NONMATCHING: inner-loop temp register numbering is rotated by one (t3/t7 vs t4/t8); all else identical
void glid_entrypoint_0(GlId *arg0, s32 arg1, void (*arg2)(s32, u8 *, u8 *, s32, s32), s32 arg3) {
    GlIdEntry *e;
    s16 *p;
    s16 *end;
    s32 i;
    u8 *vtx;
    u8 *ptr;

    vtx = func_800B2190(arg0->unk14);
    e = arg0->unk1C;
    for (i = 0; i < arg0->unk4; i++) {
        if (arg1 == e->unk0) {
            p = (s16 *)(e + 1);
            end = p + e->unk2 * 2;
            ptr = (u8 *)end;
            while (p < end) {
                arg2(e->unk0, ptr, vtx + p[0] * 16, p[1], arg3);
                ptr += p[1] * 16;
                p += 2;
            }
            break;
        }
        e = (GlIdEntry *)((u8 *)e + e->unk4);
    }
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/gl/id/glid_entrypoint_1.s")
#else
// NONMATCHING: temp register numbering rotated by one and addu operand order swapped; all else identical
void glid_entrypoint_1(GlId *arg0, s32 arg1, void (*arg2)(u8 *, u8 *, u8 *, s32, s32), s32 arg3) {
    GlIdEntry *e;
    s16 *p;
    s16 *end;
    s32 i;
    u8 *vtx1;
    u8 *vtx2;
    u8 *ptr;
    s32 off;

    vtx1 = func_800B2190(arg0->unk14);
    vtx2 = func_800B2190(arg0->unk18);
    e = arg0->unk1C;
    for (i = 0; i < arg0->unk4; i++) {
        if (arg1 == e->unk0) {
            p = (s16 *)(e + 1);
            end = p + e->unk2 * 2;
            ptr = (u8 *)end;
            while (p < end) {
                off = p[0] * 16;
                arg2(ptr, vtx1 + off, vtx2 + off, p[1], arg3);
                ptr += p[1] * 16;
                p += 2;
            }
            break;
        }
        e = (GlIdEntry *)((u8 *)e + e->unk4);
    }
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/gl/id/glid_entrypoint_2.s")
#else
// NONMATCHING: loop temp register numbering rotated by one (t3/t7 vs t4/t8); all else identical
void glid_entrypoint_2(GlId *arg0, s32 arg1, void (*arg2)(s32, s32, u8 *, s32), s32 arg3) {
    GlIdEntry *e;
    s16 *p;
    s16 *end;
    s32 i;
    u8 *vtx;
    u8 *a;
    u8 *b;
    u8 *pa;

    vtx = func_800B2190(arg0->unk14);
    e = arg0->unk1C;
    for (i = 0; i < arg0->unk4; i++) {
        if (arg1 == e->unk0) {
            p = (s16 *)(e + 1);
            end = p + e->unk2 * 2;
            pa = (u8 *)end;
            while (p < end) {
                a = vtx + p[0] * 16;
                b = a + p[1] * 16;
                while (a < b) {
                    arg2(e->unk0, pa, a, arg3);
                    a += 16;
                    pa += 16;
                }
                p += 2;
            }
            break;
        }
        e = (GlIdEntry *)((u8 *)e + e->unk4);
    }
}
#endif

extern void *asset_load(s32);
extern void *func_800B27A0(void *);
extern s32 *_dbvtxnormal_entrypoint_0(void *, s32);

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/gl/id/glid_entrypoint_3.s")
#else
// NONMATCHING: frame 0x10 too big and temp register numbering rotated; all else identical
void glid_entrypoint_3(GlId *arg0, s32 arg1, void (*arg2)(u8 *, u8 *, s32, s32 *), s32 arg3) {
    GlIdEntry *e;
    s16 *p;
    s16 *end;
    s32 i;
    u8 *vtx;
    u8 *normals;
    u8 *a;
    u8 *b;
    u8 *dst;
    s32 *n;

    vtx = func_800B2190(arg0->unk14);
    normals = func_800B27A0(asset_load(arg0->unk0));
    e = arg0->unk1C;
    for (i = 0; i < arg0->unk4; i++) {
        if (arg1 == e->unk0) {
            p = (s16 *)(e + 1);
            end = p + e->unk2 * 2;
            dst = (u8 *)end;
            while (p < end) {
                a = vtx + p[0] * 16;
                b = a + p[1] * 16;
                n = _dbvtxnormal_entrypoint_0(normals, p[0]);
                while (a < b) {
                    arg2(dst, a, arg3, n);
                    a += 16;
                    dst += 16;
                    n++;
                }
                p += 2;
            }
            break;
        }
        e = (GlIdEntry *)((u8 *)e + e->unk4);
    }
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/gl/id/glid_entrypoint_4.s")
#else
// NONMATCHING: frame 8 bytes too small and temp register numbering rotated by one; all else identical
void glid_entrypoint_4(GlId *arg0, void (*arg1)(s32, u8 *, u8 *, s32), s32 arg2) {
    GlIdEntry *e;
    s16 *p;
    s16 *end;
    s32 i;
    u8 *vtx;
    u8 *a;
    u8 *b;
    u8 *dst;

    vtx = func_800B2190(arg0->unk14);
    e = arg0->unk1C;
    i = 0;
    while (i < arg0->unk4) {
        p = (s16 *)(e + 1);
        end = p + e->unk2 * 2;
        dst = (u8 *)end;
        while (p < end) {
            a = vtx + p[0] * 16;
            b = a + p[1] * 16;
            while (a < b) {
                arg1(e->unk0, dst, a, arg2);
                a += 16;
                dst += 16;
            }
            p += 2;
        }
        i++;
        e = (GlIdEntry *)((u8 *)e + e->unk4);
    }
}
#endif

void glid_entrypoint_5(void *arg0, s32 arg1) {
    *(s32 *)((u8 *)arg0 + 0x14) = arg1;
}

void glid_entrypoint_6(void *arg0, s32 arg1) {
    *(s32 *)((u8 *)arg0 + 0x18) = arg1;
}
