#include "common.h"
#include "core2/anctrl.h"
#include "core2/1EB3750.h"

s32 func_800D035C(s16 a0);

void glsplinenode_entrypoint_0(s32 arg0, s32 arg1, s32 arg2) {
    func_800D035C(1);
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/gl/spline/node/glsplinenode_entrypoint_1.s")
#else
// NONMATCHING: arg1 kept in s1 (frame 136 vs 128), return value folded to move v0,zero, scheduling/registers, store order of the 0x48/0x54 and 0x44/0x50 pairs, jtbl/R_ rodata labels
void *func_80105494(Actor *);
AnimCtrl *func_80104248(Actor *);
AnimCtrl *func_801042B8(Actor *);
void func_80101D4C(Actor *);
void func_80101D7C(Actor *);
void func_800D7754(Actor *, s32);
f32 func_800D7708(s32, f32, s32);
f32 func_800C7AE4(void *, f32, f32);
void *func_800D7520(s32);
s32 func_800C04C8(s32, s32, s32, s32, s32);
void _glsplinenode_entrypoint_0(s32, s32, s32);
s32 _seqdat_entrypoint_0(s32, s32);
s32 _glsplinefuncs_entrypoint_0(s32, s32 *, f32 *, void *, s32, f32 *, f32 *);
void ml_vec3f_copy(f32 *, f32 *);
extern s16 D_808009B0_glsplinenode[];

typedef struct {
    /* 0x0 */ f32 unk0;
    /* 0x4 */ u16 pad4;
    /* 0x6 */ u16 f6_7 : 9;
    /* 0x6 */ u16 pad6 : 7;
    /* 0x8 */ u32 pad8;
    /* 0xC */ u32 fC_23 : 9;
    /* 0xC */ u32 fC_12 : 11;
    /* 0xC */ u32 padC : 12;
    /* 0x10 */ u32 key : 11;
    /* 0x10 */ u32 pad10 : 21;
} GlSplEntry;

typedef struct {
    /* 0x0 */ s32 count;
    /* 0x4 */ GlSplEntry entries[1];
} GlSplData;

typedef struct {
    /* 0x00 */ u8 pad0[0x190];
    /* 0x190 */ f32 unk190;
} GlSplArg0;

typedef struct {
    /* 0x00 */ u8 pad0[4];
    /* 0x04 */ f32 pos[3];
    /* 0x10 */ u8 pad10[8];
    /* 0x18 */ f32 unk18;
    /* 0x1C */ f32 unk1C;
    /* 0x20 */ f32 unk20;
    /* 0x24 */ u8 pad24[0x44 - 0x24];
    /* 0x44 */ f32 unk44;
    /* 0x48 */ f32 unk48;
    /* 0x4C */ f32 pad4C;
    /* 0x50 */ f32 unk50;
    /* 0x54 */ f32 unk54;
    /* 0x58 */ u8 pad58[0x79 - 0x58];
    /* 0x79 */ u8 pad79 : 6;
    /* 0x79 */ u8 mode79 : 2;
} GlSplActor;

typedef struct {
    /* 0x00 */ f32 unk0;
    /* 0x04 */ union {
        u16 h4;
        struct { u32 top : 1; u32 pad : 27; u32 sel : 3; u32 low : 1; } a;
        struct { u32 idx : 11; u32 pad : 1; u32 f2 : 2; u32 rest : 18; } b;
        struct { u32 pad : 25; u32 f3 : 3; u32 rest : 4; } c;
        struct { u16 pad : 14; u16 f2 : 2; } d;
        struct { u16 pad4; u8 b6; u8 b7_4 : 4; u8 b7_0 : 4; } e;
        struct { u16 pad4; u16 f9 : 9; u16 pad : 7; } f;
    } u4;
    /* 0x08 */ union {
        struct { u32 f10 : 10; u32 f11 : 11; u32 b10 : 1; u32 b9 : 1; u32 rest : 9; } w;
        struct { u16 pad8; u8 pad : 7; u8 flag : 1; u8 padB; } b;
    } u8;
    /* 0x0C */ union {
        u8 b12;
        struct { u32 top9 : 9; u32 f11 : 11; u32 rest : 12; } a;
        struct { u32 pad : 10; u32 b21 : 1; u32 f8 : 8; u32 p : 1; u32 idx : 11; u32 b0 : 1; } b;
    } uC;
    /* 0x10 */ union {
        struct { u32 pad : 22; u32 f6 : 6; u32 b3 : 1; u32 rest : 3; } w;
        struct { u16 pad; u8 rest : 7; u8 flag : 1; s8 b13; } b;
    } u10;
} GlSplNode;

typedef struct {
    /* 0x00 */ union {
        u8 b0;
        struct { u32 pad : 8; u32 f13 : 13; u32 pad2 : 11; } a;
        struct { u32 pad : 21; s32 s10 : 10; u32 pad2 : 1; } b;
        struct { u16 pad0; s16 pad1 : 5; s16 f10 : 10; s16 pad2 : 1; } c;
    } u0;
    /* 0x04 */ f32 unk4;
    /* 0x08 */ f32 unk8;
    /* 0x0C */ f32 unkC;
    /* 0x10 */ f32 pad10;
    /* 0x14 */ f32 unk14;
    /* 0x18 */ f32 pad18;
    /* 0x1C */ f32 unk1C;
    /* 0x20 */ f32 unk20;
    /* 0x24 */ union {
        struct { u16 f15 : 15; u16 b0 : 1; } h;
        struct { u32 f15 : 15; u32 p1 : 2; u32 b14 : 1; u32 b13 : 1; u32 p2 : 4; u32 f3 : 3; u32 rest : 6; } w;
        struct { u16 pad; s16 s26; } s;
        struct { u16 pad; u8 pad0 : 3; u8 f4 : 4; u8 pad1 : 1; u8 b27; } b;
    } u24;
    /* 0x28 */ union {
        struct { u8 hi3 : 3; u8 b4 : 1; u8 mid2 : 2; u8 lo2 : 2; } b;
        struct { u32 pad : 3; u32 b4 : 1; u32 rest : 28; } w;
        struct { u32 pad : 26; u32 low6 : 6; } l;
    } u28;
    /* 0x2C */ f32 pad2C;
    /* 0x30 */ f32 unk30;
    /* 0x34 */ f32 unk34;
    /* 0x38 */ f32 unk38;
    /* 0x3C */ f32 unk3C;
    /* 0x40 */ union {
        struct { u16 f9a : 9; u16 pad : 7; } h;
        struct { u32 pad : 9; u32 f9b : 9; u32 rest : 14; } w;
        struct { u32 pad : 18; u32 f9c : 9; u32 rest : 5; } x;
        struct { u16 pad0; u16 pad : 2; u16 f9c : 9; u16 rest : 5; } y;
    } u40;
    /* 0x44 */ union {
        struct { u8 b7 : 1; u8 f2 : 2; u8 rest : 5; } b;
        struct { u16 pad : 3; u16 f9 : 9; u16 rest : 4; } h;
    } u44;
} GlSplObj;

s32 glsplinenode_entrypoint_1(GlSplArg0 *arg0, GlSplActor *arg1, GlSplNode *node, GlSplData *data) {
    GlSplObj *obj;
    s32 ret;
    AnimCtrl *anim;
    GlSplEntry *e;
    GlSplEntry *end;
    s32 sp74;
    f32 sp68;
    f32 sp5C[3];
    f32 sp58;
    f32 sp54;
    f32 v;
    u32 x;
    u32 top;
    s32 mode;
    s32 found;

    obj = func_80105494((Actor *)arg1);
    ret = 0;
    if (node->uC.b.b0) {
        switch (node->u4.a.sel) {
        case 0:
            if (node->uC.b12 != 0) {
                obj->u0.b0 = node->uC.b12;
                obj->u0.a.f13 = 0;
                obj->unk8 = 0.0f;
                obj->unk4 = arg0->unk190;
            }
            break;
        case 7:
            top = node->u4.a.top;
            if (node->u10.w.b3 == 1) {
                if (top == 0) {
                    arg1->mode79 = 2;
                } else {
                    if (top == 1) {
                        mode = 1;
                    } else {
                        mode = 0;
                    }
                    arg1->mode79 = mode;
                }
                x = node->u4.h4 & 0x7FFF;
                if (x != 0) {
                    arg1->unk18 = (f32)x * 0.25f;
                } else {
                    arg1->unk18 = 0.0f;
                }
                arg1->unk1C = 0.0f;
            }
            if (node->uC.b.b21 == 1) {
                func_800C04C8(node->uC.b.f8, node->u10.w.f6, node->u4.e.b6, node->u4.e.b7_4, (s32)_glsplinenode_entrypoint_0);
            }
            break;
        case 6:
            flag_setValue(node->u4.h4, 1);
            break;
        case 1:
        case 2:
        case 3:
        case 4:
        case 5:
            break;
        }
        if (node->uC.b.idx != 0) {
            found = _glsplinefuncs_entrypoint_0(node->uC.b.idx, &sp74, &sp68, sp5C, obj->u0.b.s10, &sp58, &sp54);
            ret = 2;
            obj->u0.c.f10 = sp74;
            obj->unkC = sp68;
            ml_vec3f_copy(arg1->pos, sp5C);
            if (found != 0) {
                if (sp58 != -9999.0f) {
                    arg1->unk48 = sp58;
                    arg1->unk54 = arg1->unk48;
                }
                if (sp54 != -9999.0f) {
                    arg1->unk44 = sp54;
                    arg1->unk50 = arg1->unk44;
                }
            }
        }
        return ret;
    }
    if (node->u8.b.flag) {
        if (node->u10.b.b13 < 0) {
            obj->u24.b.f4 = node->uC.b.idx - 0x69;
        } else {
            obj->unk20 = (f32)node->uC.b.idx / 4;
        }
    }
    if (node->u8.w.b10) {
        anim = func_80104248((Actor *)arg1);
        obj->unk1C = (f32)node->u8.w.f11 / 4;
        obj->u24.h.f15 = _seqdat_entrypoint_0(node->u8.w.f10, 0);
        if (anim == NULL) {
            anim = func_801042B8((Actor *)arg1);
            anctrl_reset(anim);
        }
        anctrl_setIndex(anim, obj->u24.w.f15);
        anctrl_setDuration(anim, obj->unk1C);
        func_8008B188(anim, 1);
        if (anim != NULL) {
            anctrl_start(anim);
        }
    }
    func_800D7754((Actor *)arg1, node->u4.c.f3);
    switch (node->u4.a.sel) {
    case 2:
        v = obj->unk14;
        obj->u28.b.mid2 = 0;
        if (v < 0.0f) {
            obj->unk14 = -v;
        } else {
            obj->unk14 = v;
        }
        func_80101D4C((Actor *)arg1);
        break;
    case 3:
        v = obj->unk14;
        obj->u28.b.mid2 = 0;
        if (v < 0.0f) {
            obj->unk14 = v;
        } else {
            obj->unk14 = -v;
        }
        func_80101D4C((Actor *)arg1);
        break;
    case 4:
        v = obj->unk14;
        obj->u28.b.mid2 = 1;
        if (v < 0.0f) {
            obj->unk14 = -v;
        } else {
            obj->unk14 = v;
        }
        func_80101D7C((Actor *)arg1);
        break;
    case 5:
        v = obj->unk14;
        obj->u28.b.mid2 = 1;
        if (v < 0.0f) {
            obj->unk14 = v;
        } else {
            obj->unk14 = -v;
        }
        func_80101D7C((Actor *)arg1);
        break;
    case 6:
        obj->u28.b.mid2 = 2;
        break;
    }
    if (node->u4.b.f2 != 0) {
        obj->u28.b.hi3 = D_808009B0_glsplinenode[node->u4.b.f2];
    }
    if (obj->u28.w.b4 != node->u10.b.flag) {
        obj->u28.b.b4 = node->u10.b.flag;
    }
    if (node->u8.w.b9) {
        obj->unk14 = func_800D7708(obj->u0.b.s10, obj->unkC, node->uC.a.f11);
    }
    if (node->u4.b.idx != 0) {
        e = data->entries;
        end = e + data->count;
        for (; e->key != node->u4.b.idx && e < end; e++) {
        }
        obj->u44.b.f2 = node->u4.d.f2;
        obj->u44.b.b7 = 0;
        obj->unk38 = node->unk0;
        obj->unk3C = e->unk0;
        if (node->u4.d.f2 & 1) {
            obj->u40.w.f9b = node->uC.a.top9;
            obj->u40.h.f9a = e->fC_23;
            obj->u40.y.f9c = node->u4.f.f9;
            obj->u44.h.f9 = e->f6_7;
            v = (f32)obj->u40.w.f9b;
            arg1->unk48 = v;
            arg1->unk54 = v;
            v = (f32)obj->u40.x.f9c;
            arg1->unk44 = v;
            arg1->unk50 = v;
        }
        if (node->u4.d.f2 & 2) {
            obj->unk30 = obj->unk14;
            obj->unk34 = func_800C7AE4(func_800D7520(obj->u0.b.s10), e->unk0, 1.0f) / ((f32)e->fC_12 / 4);
        }
    }
    if (!obj->u24.w.b13) {
        if (obj->u28.l.low6 == 0 && obj->u24.w.f3 == 0) {
            if (obj->u24.s.s26 < 0) {
                arg1->unk54 = (f32)node->uC.a.top9;
            }
            if (obj->u24.w.b14) {
                arg1->unk50 = (f32)node->u4.f.f9;
            }
        }
    }
    return ret;
}
#endif
