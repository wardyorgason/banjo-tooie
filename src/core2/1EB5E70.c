#include "core2/1EB5E70.h"

void ml_getdiff_vec3f(f32 *, f32 *, f32 *);
void ml_vec3f_subtract(f32 *, f32 *);
extern f32 D_8012CEFC;
extern f32 D_8012CF00[3];
extern f32 D_8012CF10[3];
extern f32 D_8012CF20[3];
extern f32 D_8012CF2C;
extern f32 D_8012CF30[3];
extern f32 D_8012CF40[3];
extern f32 D_8012CF50[3];
extern f32 D_8012CED0[3];
extern f32 D_8012CEE0[3];
extern f32 D_8012CEF0[3];
extern f32 D_8012CEC8;

typedef struct {
    u8 pad0[8];
    f32 unk8[3];
    f32 unk14[3];
    s8 unk20;
    u8 unk21;
    s16 unk22;
    s32 unk24;
} Struct_800DCB58;

extern s32 D_8012C824;
extern s32 D_8012C940;
extern s32 D_8012C850[];

typedef struct {
    u8 pad0[8];
    Gfx dl[1];
} Struct_8012C960;
extern Struct_8012C960 *D_8012C960;
extern void *D_8012C844;
extern f32 D_8012C948;
extern f32 *D_8012C94C;

typedef struct {
    f32 scale;
    f32 *pos;
} Struct_8012C948;

typedef struct {
    void *unk0;
    void *unk4;
    void *unk8;
    void *unkC;
} Struct_8012C9A8;
extern Struct_8012C9A8 D_8012C9A8;

typedef struct {
    s32 unk0[4];
    s32 unk10[4];
} Struct_8012C988;
extern Struct_8012C988 D_8012C988;

typedef struct {
    s32 unk0;
    f32 unk4;
    f32 unk8;
} Struct_8012CA18;
extern Struct_8012CA18 D_8012CA18;

extern f32 D_8012C82C;
extern f32 D_8012C830;
extern s32 D_8012C828;
extern s32 D_8012C834;
extern s32 D_8012C838;
extern s32 D_8012C83C;
extern s32 D_8012C9B8;
extern s32 D_8012CA28;
extern s32 D_80123198[];

typedef struct {
    u8 pad0[8];
    s16 unk8;
    s16 unkA;
    f32 unkC[3];
} Struct_800DD024;

typedef struct {
    s32 unk0;
    s32 unk4;
    u8 pad8[6];
    s16 unkE;
    s16 unk10;
} Cmd800DE2A4;
void func_800DE2A4(s32, Cmd800DE2A4 *);
void func_800DE318(void);
extern u32 D_8012C820;
extern s32 D_8012C968;
typedef struct {
    s16 unk0;
    s16 unk2;
} Struct_8012CA38;
extern Struct_8012CA38 D_8012CA38;
extern f32 D_8012CF60[3];
extern void (*D_8012CEC4)(void *, s32 *, s32);

typedef struct {
    u8 pad0[8];
    s16 unk8;
    s16 unkA;
    s16 unkC;
    s16 unkE;
} Struct_800DD65C;

typedef struct {
    Gfx *gfx;
    Mtx *mtx;
} GfxCtx_800DCF48;

typedef struct {
    u8 pad0[8];
    u8 unk8;
    s8 unk9;
} Struct_800DCF48;
extern s32 D_8012C970;
extern s32 D_8012C848;

typedef struct {
    u8 pad0[8];
    s16 unk8[3];
    s16 unkE[3];
    s16 unk14;
} Struct_800DDD14;

typedef struct {
    u8 pad0[8];
    s16 unk8;
    u8 unkA;
    u8 unkB;
    u8 unkC;
    u8 unkD;
} Struct_800DE03C;

typedef struct {
    u8 pad0[8];
    f32 unk8;
    f32 unkC;
    f32 unk10[3];
    s32 unk1C;
} Struct_800DD2E8;
extern f32 D_8012CF70[3];
extern f32 D_8012CF80[3];
extern f32 D_8012CE98[3];
extern f32 D_8012CE58[3];
extern s32 D_8012CF8C;

void func_800DC580(f32 *arg0, f32 *arg1) {
    arg0[0] = arg1[0] * D_8012C948;
    arg0[1] = arg1[1] * D_8012C948;
    arg0[2] = arg1[2] * D_8012C948;
}

void func_800DC5BC(f32 *arg0, f32 *arg1) {
    Struct_8012C948 *t = (Struct_8012C948 *)&D_8012C948;

    arg0[0] = arg1[0] * t->scale + t->pos[0];
    arg0[1] = arg1[1] * t->scale + t->pos[1];
    arg0[2] = arg1[2] * t->scale + t->pos[2];
}

void func_800DC61C(s32 arg0, s32 arg1) {
}
void func_800DC628(s32 arg0, s32 arg1) {
}
typedef struct {
    u8 pad0[8];
    s16 unk8;
    s16 unkA;
    f32 unkC;
    f32 unk10;
    f32 unk14;
} Struct_800DC634;

extern f32 D_8012CEA8;
extern f32 D_8012CEAC;

void func_800DC634(GfxCtx_800DCF48 *arg0, Struct_800DC634 *arg1) {
    f32 sp28[4];

    if (arg1->unk8) {
        func_800193C4(sp28, &arg1->unkC);
        mlMtx_push_translation(sp28[0], sp28[1], sp28[2]);
        mlMtxRotYaw(D_8012CEAC);
        if (!arg1->unkA) {
            mlMtxRotPitch(D_8012CEA8);
        }
        mlMtxScale(D_8012C948);
        mlMtxTranslate(-arg1->unkC, -arg1->unk10, -arg1->unk14);
        mlMtxApply(arg0->mtx);
        gSPMatrix(arg0->gfx++, arg0->mtx++, G_MTX_PUSH | G_MTX_LOAD | G_MTX_MODELVIEW);
        func_800DE2A4((s32)arg0, (Cmd800DE2A4 *)((u8 *)arg1 + arg1->unk8));
        mlMtxPop();
        gSPPopMatrix(arg0->gfx++, G_MTX_MODELVIEW);
    }
}

void func_800DC740(GfxCtx_800DCF48 *arg0, Struct_800DC634 *arg1) {
    f32 sp28[4];

    if (arg1->unk8) {
        func_800DC580(sp28, &arg1->unkC);
        mlMtx_push_translation(sp28[0], sp28[1], sp28[2]);
        mlMtxRotYaw(D_8012CEAC);
        if (!arg1->unkA) {
            mlMtxRotPitch(D_8012CEA8);
        }
        mlMtxScale(D_8012C948);
        mlMtxTranslate(-arg1->unkC, -arg1->unk10, -arg1->unk14);
        mlMtxApply(arg0->mtx);
        gSPMatrix(arg0->gfx++, arg0->mtx++, G_MTX_PUSH | G_MTX_LOAD | G_MTX_MODELVIEW);
        func_800DE2A4((s32)arg0, (Cmd800DE2A4 *)((u8 *)arg1 + arg1->unk8));
        mlMtxPop();
        gSPPopMatrix(arg0->gfx++, G_MTX_MODELVIEW);
    }
}

void func_800DC84C(GfxCtx_800DCF48 *arg0, Struct_800DC634 *arg1) {
    f32 sp28[4];

    if (arg1->unk8) {
        func_800DC5BC(sp28, &arg1->unkC);
        mlMtx_push_translation(sp28[0], sp28[1], sp28[2]);
        mlMtxRotYaw(D_8012CEAC);
        if (!arg1->unkA) {
            mlMtxRotPitch(D_8012CEA8);
        }
        mlMtxScale(D_8012C948);
        mlMtxTranslate(-arg1->unkC, -arg1->unk10, -arg1->unk14);
        mlMtxApply(arg0->mtx);
        gSPMatrix(arg0->gfx++, arg0->mtx++, G_MTX_PUSH | G_MTX_LOAD | G_MTX_MODELVIEW);
        func_800DE2A4((s32)arg0, (Cmd800DE2A4 *)((u8 *)arg1 + arg1->unk8));
        mlMtxPop();
        gSPPopMatrix(arg0->gfx++, G_MTX_MODELVIEW);
    }
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EB5E70/func_800DC958.s")
#else
// NONMATCHING: same calls and stores; dot product loads and float add order differ in register/scheduling only
void func_800DC958(GfxCtx_800DCF48 *arg0, Struct_800DCB58 *arg1) {
    f32 dot;

    if (arg1->unk21 & 2) {
        func_80019AA0(D_8012CE58, func_800ADE2C(D_8012C968, arg1->unk20));
    }
    func_800193C4(D_8012CEE0, arg1->unk8);
    func_800193C4(D_8012CEF0, arg1->unk14);
    if (arg1->unk21 & 2) {
        mlMtxPop();
    }
    ml_getdiff_vec3f(D_8012CED0, D_8012CEF0, D_8012CEE0);
    ml_vec3f_subtract(D_8012CEE0, D_8012CE98);
    dot = D_8012CED0[0] * D_8012CEE0[0] + D_8012CED0[1] * D_8012CEE0[1];
    dot = dot + D_8012CED0[2] * D_8012CEE0[2];
    dot = -dot;
    if (arg1->unk21 & 1) {
        D_8012CEC8 = dot;
        if (dot >= 0) {
            if (arg1->unk24) {
                func_800DE2A4((s32)arg0, (Cmd800DE2A4 *)((u8 *)arg1 + arg1->unk24));
            }
        } else if (arg1->unk22) {
            func_800DE2A4((s32)arg0, (Cmd800DE2A4 *)((u8 *)arg1 + arg1->unk22));
        }
    } else {
        D_8012CEC8 = dot;
        if (dot >= 0) {
            if (arg1->unk22) {
                func_800DE2A4((s32)arg0, (Cmd800DE2A4 *)((u8 *)arg1 + arg1->unk22));
            }
            if (arg1->unk24) {
                func_800DE2A4((s32)arg0, (Cmd800DE2A4 *)((u8 *)arg1 + arg1->unk24));
            }
        } else {
            if (arg1->unk24) {
                func_800DE2A4((s32)arg0, (Cmd800DE2A4 *)((u8 *)arg1 + arg1->unk24));
            }
            if (arg1->unk22) {
                func_800DE2A4((s32)arg0, (Cmd800DE2A4 *)((u8 *)arg1 + arg1->unk22));
            }
        }
    }
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EB5E70/func_800DCB58.s")
#else
// NONMATCHING: same calls and stores; register choice and float add/load scheduling differ in the dot product
void func_800DCB58(GfxCtx_800DCF48 *arg0, Struct_800DCB58 *arg1) {
    f32 dot;

    func_800DC580(D_8012CF10, arg1->unk8);
    func_800DC580(D_8012CF20, arg1->unk14);
    ml_getdiff_vec3f(D_8012CF00, D_8012CF20, D_8012CF10);
    ml_vec3f_subtract(D_8012CF10, D_8012CE98);
    dot = D_8012CF00[0] * D_8012CF10[0] + D_8012CF00[1] * D_8012CF10[1];
    dot = dot + D_8012CF00[2] * D_8012CF10[2];
    dot = -dot;
    if (arg1->unk21 & 1) {
        D_8012CEFC = dot;
        if (dot >= 0) {
            if (arg1->unk24) {
                func_800DE2A4((s32)arg0, (Cmd800DE2A4 *)((u8 *)arg1 + arg1->unk24));
            }
        } else if (arg1->unk22) {
            func_800DE2A4((s32)arg0, (Cmd800DE2A4 *)((u8 *)arg1 + arg1->unk22));
        }
    } else {
        D_8012CEFC = dot;
        if (dot >= 0) {
            if (arg1->unk22) {
                func_800DE2A4((s32)arg0, (Cmd800DE2A4 *)((u8 *)arg1 + arg1->unk22));
            }
            if (arg1->unk24) {
                func_800DE2A4((s32)arg0, (Cmd800DE2A4 *)((u8 *)arg1 + arg1->unk24));
            }
        } else {
            if (arg1->unk24) {
                func_800DE2A4((s32)arg0, (Cmd800DE2A4 *)((u8 *)arg1 + arg1->unk24));
            }
            if (arg1->unk22) {
                func_800DE2A4((s32)arg0, (Cmd800DE2A4 *)((u8 *)arg1 + arg1->unk22));
            }
        }
    }
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EB5E70/func_800DCD10.s")
#else
// NONMATCHING: same calls and stores as the original; register choice and float scheduling differ in the dot product
void func_800DCD10(GfxCtx_800DCF48 *arg0, Struct_800DCB58 *arg1) {
    f32 dot;

    func_800DC5BC(D_8012CF40, arg1->unk8);
    func_800DC5BC(D_8012CF50, arg1->unk14);
    ml_getdiff_vec3f(D_8012CF30, D_8012CF50, D_8012CF40);
    ml_vec3f_subtract(D_8012CF40, D_8012CE98);
    dot = D_8012CF30[0] * D_8012CF40[0] + D_8012CF30[1] * D_8012CF40[1];
    dot = dot + D_8012CF30[2] * D_8012CF40[2];
    dot = -dot;
    if (arg1->unk21 & 1) {
        D_8012CF2C = dot;
        if (dot >= 0) {
            if (arg1->unk24) {
                func_800DE2A4((s32)arg0, (Cmd800DE2A4 *)((u8 *)arg1 + arg1->unk24));
            }
        } else if (arg1->unk22) {
            func_800DE2A4((s32)arg0, (Cmd800DE2A4 *)((u8 *)arg1 + arg1->unk22));
        }
    } else {
        D_8012CF2C = dot;
        if (dot >= 0) {
            if (arg1->unk22) {
                func_800DE2A4((s32)arg0, (Cmd800DE2A4 *)((u8 *)arg1 + arg1->unk22));
            }
            if (arg1->unk24) {
                func_800DE2A4((s32)arg0, (Cmd800DE2A4 *)((u8 *)arg1 + arg1->unk24));
            }
        } else {
            if (arg1->unk24) {
                func_800DE2A4((s32)arg0, (Cmd800DE2A4 *)((u8 *)arg1 + arg1->unk24));
            }
            if (arg1->unk22) {
                func_800DE2A4((s32)arg0, (Cmd800DE2A4 *)((u8 *)arg1 + arg1->unk22));
            }
        }
    }
}
#endif

void func_800DCEC8(Gfx **gfx, s32 *arg1) {
    switch (arg1[2]) {
    case 1:
        gSPDisplayList((*gfx)++, D_8012C820 + 0x80000068);
        break;
    case 2:
        gSPDisplayList((*gfx)++, D_8012C820 + 0x80000000);
        break;
    }
}

void func_800DCF48(GfxCtx_800DCF48 *arg0, Struct_800DCF48 *arg1) {
    Struct_800DCF48 *cmd = arg1;

    if (D_8012C968) {
        func_80019AA0(D_8012CE58, func_800ADE2C(D_8012C968, cmd->unk9));
        mlMtxApply(arg0->mtx);
        gSPMatrix(arg0->gfx++, arg0->mtx++, G_MTX_PUSH | G_MTX_LOAD | G_MTX_MODELVIEW);
    }
    if (cmd->unk8) {
        func_800DE2A4((s32)arg0, (Cmd800DE2A4 *)((u8 *)cmd + cmd->unk8));
    }
    if (D_8012C968) {
        mlMtxPop();
        gSPPopMatrix(arg0->gfx++, G_MTX_MODELVIEW);
    }
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EB5E70/func_800DD024.s")
#else
// NONMATCHING: only the osVirtualToPhysical result spill slot differs (24(sp) vs 28(sp))
void func_800DD024(Gfx **gfx, Struct_800DD024 *arg1) {
    s32 pad[2];
    void *dl = &D_8012C960->dl[arg1->unk8];

    gSPDisplayList((*gfx)++, osVirtualToPhysical(dl));
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EB5E70/func_800DD07C.s")
#else
// NONMATCHING: register allocation only (s8/s7 base regs, frame 0x40 vs 0x38, one pointer recomputed)
typedef struct {
    u8 pad0[8];
    s16 unk8;
    s16 unkA[1];
} Struct_800DD07C;

typedef struct {
    f32 scale;
    f32 *pos;
    u8 pad8[0x10];
    Struct_8012C960 *unk18;
} Struct_8012C948_800DD07C;

void func_800DD07C(GfxCtx_800DCF48 *arg0, Struct_800DD07C *arg1) {
    Gfx *gfx;
    s16 *p;

    gfx = arg0->gfx;
    gSPDisplayList(gfx++, osVirtualToPhysical(&((Struct_8012C948_800DD07C *)&D_8012C948)->unk18->dl[arg1->unk8]));
    mlMtxApply(arg0->mtx);
    if (arg1->unkA[0] != 0) {
        p = arg1->unkA;
        do {
            gSPMatrix(gfx++, arg0->mtx, G_MTX_PUSH | G_MTX_LOAD | G_MTX_MODELVIEW);
            gSPDisplayList(gfx++, osVirtualToPhysical(&((Struct_8012C948_800DD07C *)&D_8012C948)->unk18->dl[*p]));
            p++;
        } while (*p != 0);
    }
    arg0->gfx = gfx;
    arg0->mtx++;
}
#endif

typedef struct {
    u8 pad0[8];
    s32 unk8;
} Struct_800DD19C;

void func_800DD19C(s32 arg0, Struct_800DD19C *arg1) {
    func_800DE2A4(arg0, (Cmd800DE2A4 *)((u8 *)arg1 + arg1->unk8));
}

void func_800DD1C0(Gfx **gfx, Struct_800DD024 *arg1) {
    gSPDisplayList((*gfx)++, osVirtualToPhysical(&D_8012C960->dl[arg1->unkA]));
}

void func_800DD214(s32 arg0, Struct_800DD2E8 *arg1) {
    f32 d;
    s16 n;

    if (arg1->unk1C) {
        n = D_8012CA38.unk0;
        if (n != 0) {
            D_8012CA38.unk2++;
            if (n == D_8012CA38.unk2) {
                func_800DE2A4(arg0, (Cmd800DE2A4 *)((u8 *)arg1 + arg1->unk1C));
            }
        } else {
            func_800193C4(D_8012CF60, arg1->unk10);
            d = ml_vec3f_distance_sq(D_8012CF60, D_8012CE98);
            if (arg1->unkC * arg1->unkC < d && d <= arg1->unk8 * arg1->unk8) {
                func_800DE2A4(arg0, (Cmd800DE2A4 *)((u8 *)arg1 + arg1->unk1C));
            }
        }
    }
}

void func_800DD2E8(s32 arg0, Struct_800DD2E8 *arg1) {
    f32 d;

    if (arg1->unk1C) {
        func_800DC580(D_8012CF70, arg1->unk10);
        d = ml_vec3f_distance_sq(D_8012CF70, D_8012CE98);
        if (arg1->unkC * arg1->unkC < d && d <= arg1->unk8 * arg1->unk8) {
            func_800DE2A4(arg0, (Cmd800DE2A4 *)((u8 *)arg1 + arg1->unk1C));
        }
    }
}

void func_800DD37C(s32 arg0, Struct_800DD2E8 *arg1) {
    f32 d;

    if (arg1->unk1C) {
        func_800DC5BC(D_8012CF80, arg1->unk10);
        d = ml_vec3f_distance_sq(D_8012CF80, D_8012CE98);
        if (arg1->unkC * arg1->unkC < d && d <= arg1->unk8 * arg1->unk8) {
            func_800DE2A4(arg0, (Cmd800DE2A4 *)((u8 *)arg1 + arg1->unk1C));
        }
    }
}

void func_800DD410(Gfx **gfx, Struct_800DD024 *arg1) {
    f32 sp20[4];

    if (D_8012C844) {
        if (D_8012C968) {
            func_80019AA0(D_8012CE58, func_800ADE2C(D_8012C968, arg1->unkA));
            func_800193C4(sp20, arg1->unkC);
            mlMtxPop();
        } else {
            func_800193C4(sp20, arg1->unkC);
        }
        func_800DC028(D_8012C844, arg1->unk8, sp20);
    }
}

void func_800DD4AC(Gfx **gfx, Struct_800DD024 *arg1) {
    f32 sp18[4];

    if (D_8012C844) {
        ml_getScaledVec3f(sp18, arg1->unkC, D_8012C948);
        func_800DC028(D_8012C844, arg1->unk8, sp18);
    }
}

void func_800DD504(Gfx **gfx, Struct_800DD024 *arg1) {
    f32 sp18[4];

    if (D_8012C844) {
        ml_getScaledVec3f(sp18, arg1->unkC, D_8012C948);
        ml_vec3f_add(sp18, D_8012C94C);
        func_800DC028(D_8012C844, arg1->unk8, sp18);
    }
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EB5E70/func_800DD56C.s")
#else
// NONMATCHING: n-1 scheduled after the compare, addu operand order, m/p s-regs swapped, loop tail order
typedef struct {
    u8 pad0[8];
    s16 unk8;
    s16 unkA;
    s32 unkC[1];
} Struct_800DD56C;

void func_800DD56C(s32 arg0, Struct_800DD56C *arg1) {
    Struct_800DD56C *s = arg1;
    s32 n = D_8012C850[arg1->unkA];
    s32 i;
    s32 *p;
    s32 m;

    if (arg1->unkA == 0) {
        return;
    }
    if (n == 0) {
        return;
    }
    if (n > 0) {
        if (arg1->unk8 < n) {
            return;
        }
        n--;
        func_800DE2A4(arg0, (Cmd800DE2A4 *)(arg1->unkC[n] + (u8 *)arg1));
    } else {
        m = -n;
        p = arg1->unkC;
        for (i = 0; i < s->unk8; i++, p++) {
            if (m & 1) {
                func_800DE2A4(arg0, (Cmd800DE2A4 *)(*p + (u8 *)arg1));
            }
            m >>= 1;
        }
    }
}
#endif

void func_800DD65C(Gfx **gfx, Struct_800DD65C *arg1) {
    s32 pad[1];
    s32 sp38;
    void *mtx;
    Gfx *addr;
    s32 sp2C;

    sp38 = arg1->unkA;
    mtx = mlMtx_get_stack_pointer();
    if (arg1->unkE) {
        sp2C = sp38;
        if (arg1->unkE & 1) {
            func_8010F070(mtx, &sp2C, arg1->unkC);
        }
    }
    if (D_8012CEC4) {
        D_8012CEC4(mtx, &sp38, arg1->unkC);
    }
    addr = &D_8012C960->dl[arg1->unk8];
    gSPDisplayList((*gfx)++, osVirtualToPhysical(addr));
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EB5E70/func_800DD728.s")
#else
// NONMATCHING: same calls, stores and DLs; frame is 8 bytes smaller and the loop cursor/arg1 registers differ
void func_800DD728(GfxCtx_800DCF48 *arg0, s16 *arg1) {
    void *mtx1;
    void *mtx2;
    s32 sp6C;
    s32 sp68;
    s16 *cur;
    s16 next;

    sp6C = arg1[0x16];
    sp68 = arg1[0x16];
    mtx1 = mlMtx_get_stack_pointer();
    mtx2 = func_80018BB4();
    mlMtxApply(arg0->mtx);
    if (arg1[0x17] & 1) {
        if (arg1[0x10]) {
            func_8010F070(mtx1, &sp68, arg1[0x10]);
        }
        if (arg1[0xA]) {
            func_8010F070(mtx2, &sp68, arg1[0xA]);
        }
    }
    if (D_8012CEC4) {
        if (arg1[0x10]) {
            D_8012CEC4(mtx1, &sp6C, arg1[0x10]);
        }
        if (arg1[0xA]) {
            D_8012CEC4(mtx2, &sp6C, arg1[0xA]);
        }
    }
    gSPDisplayList(arg0->gfx++, osVirtualToPhysical(&D_8012C960->dl[arg1[4]]));
    if (arg1[5] != 0) {
        cur = arg1 + 1;
        do {
            if (arg1[0x17] & 1) {
                if (cur[0x10]) {
                    func_8010F070(mtx1, &sp68, cur[0x10]);
                }
                if (cur[0xA]) {
                    func_8010F070(mtx2, &sp68, cur[0xA]);
                }
            }
            if (D_8012CEC4) {
                if (cur[0x10]) {
                    D_8012CEC4(mtx1, &sp6C, cur[0x10]);
                }
                if (cur[0xA]) {
                    D_8012CEC4(mtx2, &sp6C, cur[0xA]);
                }
            }
            gSPMatrix(arg0->gfx++, arg0->mtx, G_MTX_PUSH | G_MTX_LOAD | G_MTX_MODELVIEW);
            gSPDisplayList(arg0->gfx++, osVirtualToPhysical(&D_8012C960->dl[cur[4]]));
            next = cur[5];
            cur++;
        } while (next != 0);
    }
    arg0->mtx++;
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EB5E70/func_800DD998.s")
#else
// NONMATCHING: frame 0x68 vs 0x70 (arg1 spilled to sp+0x6C instead of kept in s1/s0), mtx1/mtx2 in s7/s8 instead of sp+0x5C/0x58, cursor in s2 instead of s3, operand order of the DL address add; same calls in the same order
void func_800DD998(GfxCtx_800DCF48 *arg0, s16 *arg1) {
    void *mtx1;
    void *mtx2;
    s32 sp64;
    s32 sp60;
    s16 *cur;

    sp64 = arg1[0x16];
    sp60 = arg1[0x16];
    mtx1 = mlMtx_get_stack_pointer();
    mtx2 = func_80018BB4();
    mlMtxApply(arg0->mtx);
    cur = arg1;
    do {
        if (arg1[0x17]) {
            if (arg1[0x17] & 1) {
                if (cur[0x10]) {
                    func_8010F070(mtx1, &sp60, cur[0x10]);
                }
                if (cur[0xA]) {
                    func_8010F070(mtx2, &sp60, cur[0xA]);
                }
            }
        }
        if (D_8012CEC4) {
            if (cur[0x10]) {
                D_8012CEC4(mtx1, &sp64, cur[0x10]);
            }
            if (cur[0xA]) {
                D_8012CEC4(mtx2, &sp64, cur[0xA]);
            }
        }
        gSPDisplayList(arg0->gfx++, osVirtualToPhysical(&D_8012C960->dl[cur[4]]));
        gSPMatrix(arg0->gfx++, arg0->mtx, G_MTX_PUSH | G_MTX_LOAD | G_MTX_MODELVIEW);
        cur++;
    } while (cur[4] != 0);
    arg0->mtx++;
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EB5E70/func_800DDB38.s")
#else
// NONMATCHING: s-register allocation only (original also saves s8; frame 0x40 vs 0x38)
typedef struct {
    u8 pad0[8];
    s16 unk8[1];
} Struct_800DDB38;

typedef struct {
    f32 scale;
    f32 *pos;
    u8 pad8[0x10];
    Struct_8012C960 *unk18;
} Struct_8012C948_800DDB38;

void func_800DDB38(GfxCtx_800DCF48 *arg0, Struct_800DDB38 *arg1) {
    s32 i;
    Struct_800DDB38 *s;

    s = arg1;
    mlMtxApply(arg0->mtx);
    i = 0;
    do {
        gSPDisplayList(arg0->gfx++, osVirtualToPhysical(arg1->unk8[i] + ((Struct_8012C948_800DDB38 *)&D_8012C948)->unk18->dl));
        gSPMatrix(arg0->gfx++, arg0->mtx, G_MTX_PUSH | G_MTX_LOAD | G_MTX_MODELVIEW);
        i++;
    } while (s->unk8[i] != 0);
    arg0->mtx++;
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EB5E70/func_800DDC28.s")
#else
// NONMATCHING: v0/v1 swapped between the arg1 and sp30 loop pointers, one move scheduled differently
void func_800DDC28(s32 arg0, Struct_800DDD14 *arg1) {
    f32 sp3C[3];
    f32 sp30[3];
    s32 i;

    if (arg1->unk14 != 0) {
        for (i = 0; i < 3; i++) {
            sp3C[i] = arg1->unk8[i] * D_8012C948;
            sp30[i] = arg1->unkE[i] * D_8012C948;
        }
        if (func_800E3D0C(sp3C, sp30)) {
            func_800DE2A4(arg0, (Cmd800DE2A4 *)((u8 *)arg1 + arg1->unk14));
        }
    }
}
#endif

void func_800DDD14(s32 arg0, Struct_800DDD14 *arg1) {
    f32 sp34[3];
    f32 sp28[3];
    s32 pad[2];

    if (arg1->unk14 != 0) {
        ml_vec3s_to_vec3f(sp34, arg1->unk8);
        ml_vec3s_to_vec3f(sp28, arg1->unkE);
        ml_vec3f_apply_scale(sp34, D_8012C948);
        ml_vec3f_apply_scale(sp28, D_8012C948);
        ml_vec3f_add(sp34, D_8012C94C);
        ml_vec3f_add(sp28, D_8012C94C);
        if (func_800E3D0C(sp34, sp28)) {
            func_800DE2A4(arg0, (Cmd800DE2A4 *)((u8 *)arg1 + arg1->unk14));
        }
    }
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EB5E70/func_800DDDC4.s")
#else
// NONMATCHING: s0/s1 swapped and float array slot 0x2C vs 0x34 (register numbers / stack offsets only)
typedef struct {
    f32 scale;
    f32 *pos;
    u8 pad8[0x18];
    s32 unk20;
} Struct_8012C948_800DDDC4;

typedef struct {
    u8 pad0[8];
    s16 unk8[3];
    s16 unkE;
    s16 unk10;
    s16 unk12;
} Struct_800DDDC4;

void func_800DDDC4(s32 arg0, Struct_800DDDC4 *arg1) {
    s32 pad[2];
    f32 sp34[3];
    f32 radius;

    if (arg1->unk12 == -1) {
        ml_vec3s_to_vec3f(sp34, arg1->unk8);
        ml_vec3f_apply_scale(sp34, D_8012C948);
        radius = arg1->unkE * D_8012C948;
        if (func_800E3E8C((s32)sp34, radius) && arg1->unk10 != 0) {
            func_800DE2A4(arg0, (Cmd800DE2A4 *)((u8 *)arg1 + arg1->unk10));
        }
    } else {
        ml_vec3s_to_vec3f(sp34, arg1->unk8);
        radius = arg1->unkE * D_8012C948;
        if (((Struct_8012C948_800DDDC4 *)&D_8012C948)->unk20) {
            func_80019AA0(D_8012CE58, func_800ADE2C(((Struct_8012C948_800DDDC4 *)&D_8012C948)->unk20, arg1->unk12));
            func_80019224(sp34, sp34);
            mlMtxPop();
        } else {
            func_80019224(sp34, sp34);
        }
        if (func_800E3E8C((s32)sp34, radius) && arg1->unk10 != 0) {
            func_800DE2A4(arg0, (Cmd800DE2A4 *)((u8 *)arg1 + arg1->unk10));
        }
    }
}
#endif

void func_800DDF14(s32 arg0, Cmd800DE2A4 *arg1) {
    struct {
        f32 v[3];
    } sp2C;
    Cmd800DE2A4 *cmd = arg1;
    f32 radius;

    ml_vec3s_to_vec3f(sp2C.v, (s16 *)&cmd->pad8);
    ml_vec3f_apply_scale(sp2C.v, D_8012C948);
    radius = cmd->unkE * D_8012C948;
    if (func_800E3E8C((s32)sp2C.v, radius) && cmd->unk10 != 0) {
        func_800DE2A4(arg0, (Cmd800DE2A4 *)((u8 *)cmd + cmd->unk10));
    }
}

void func_800DDFA0(s32 arg0, Cmd800DE2A4 *arg1) {
    struct {
        f32 v[3];
    } sp2C;
    Cmd800DE2A4 *cmd = arg1;
    f32 radius;

    ml_vec3s_to_vec3f(sp2C.v, (s16 *)&cmd->pad8);
    ml_vec3f_apply_scale(sp2C.v, D_8012C948);
    ml_vec3f_add(sp2C.v, D_8012C94C);
    radius = cmd->unkE * D_8012C948;
    if (func_800E3E8C((s32)sp2C.v, radius) && cmd->unk10 != 0) {
        func_800DE2A4(arg0, (Cmd800DE2A4 *)((u8 *)cmd + cmd->unk10));
    }
}

void func_800DE03C(s32 arg0, Struct_800DE03C *arg1) {
    s32 v;

    v = _dbzone_entrypoint_0(D_8012C970, &arg1->unkD, arg1->unkA);
    if ((!v && (arg1->unkB & 1)) || (v && (arg1->unkB & 2))) {
        if (D_8012C848 && arg1->unkC) {
            _glzone_entrypoint_3(D_8012C848, arg1->unkC);
        }
        func_800DE2A4(arg0, (Cmd800DE2A4 *)((u8 *)arg1 + arg1->unk8));
    }
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EB5E70/func_800DE0D8.s")
#else
// NONMATCHING: s-register allocation, spill slot 76 vs 72, base-setup order
typedef struct {
    s16 unk0;
    s16 unk2;
} Cmd800DE0D8;

typedef struct {
    u8 pad0[8];
    s16 unk8;
    s16 unkA;
    Cmd800DE0D8 unkC[1];
} Struct_800DE0D8;

typedef struct {
    f32 scale;
    f32 *pos;
    u8 pad8[0x18];
    s32 unk20;
} Struct_8012C948_800DE0D8;

void func_800DE0D8(s32 arg0, Struct_800DE0D8 *arg1) {
    s32 sp48;
    s32 *p;
    s32 i;

    sp48 = arg1->unkA;
    p = &sp48;
    if (D_8012CEC4) {
        for (i = 0; i < arg1->unk8; i++) {
            func_80019AA0(D_8012CE58, func_800ADE2C(((Struct_8012C948_800DE0D8 *)&D_8012C948)->unk20, arg1->unkC[i].unk0));
            D_8012CEC4(mlMtx_get_stack_pointer(), p, arg1->unkC[i].unk2);
            mlMtxPop();
        }
    }
}
#endif

void func_800DE1C4(Gfx **gfx, Struct_800DD65C *arg1) {
    s32 pad[1];
    s32 sp38;
    void *mtx1;
    void *mtx2;
    s32 sp2C;

    sp38 = arg1->unk8;
    mtx1 = mlMtx_get_stack_pointer();
    mtx2 = func_80018BB4();
    if (arg1->unkE) {
        sp2C = sp38;
        if (arg1->unkE & 1) {
            if (arg1->unkA) {
                func_8010F070(mtx1, &sp2C, arg1->unkA);
            }
            if (arg1->unkC) {
                func_8010F070(mtx2, &sp2C, arg1->unkC);
            }
        }
    }
    if (D_8012CEC4) {
        if (arg1->unkA) {
            D_8012CEC4(mtx1, &sp38, arg1->unkA);
        }
        if (arg1->unkC) {
            D_8012CEC4(mtx2, &sp38, arg1->unkC);
        }
    }
}

void func_800DE2A4(s32 arg0, Cmd800DE2A4 *arg1) {
    while (TRUE) {
        ((void (**)(s32, Cmd800DE2A4 *))D_8012CF8C)[arg1->unk0](arg0, arg1);
        if (arg1->unk4 == 0) {
            break;
        }
        arg1 = (Cmd800DE2A4 *)((u8 *)arg1 + arg1->unk4);
    }
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EB5E70/func_800DE318.s")
#else
// NONMATCHING: 30000.0f loads from .rodata not late_rodata D_80125D50; one register choice (t9 vs v1)
typedef struct {
    f32 scale;
    f32 *pos;
    u8 pad8[0x0C];
    s32 unk14;
    s32 unk18;
    s32 unk1C;
    s32 unk20;
    u8 unk24;
    u8 pad25[3];
    s32 unk28;
    s32 unk2C;
    s32 unk30;
    s32 unk34;
    s32 unk38;
} Struct_8012C948_800DE318;

void func_800DE318(void) {
    Struct_8012C948_800DE318 *p = (Struct_8012C948_800DE318 *)&D_8012C948;

    D_8012C824 = 0;
    D_8012C82C = 30000.0f;
    D_8012C828 = 1;
    D_8012C830 = 1.0f;
    D_8012C834 = 0;
    D_8012C838 = 0;
    D_8012C83C = 0;
    D_8012C844 = NULL;
    D_8012C848 = 0;
    p->unk18 = 0;
    p->unk20 = 0;
    p->unk14 = 0;
    p->unk24 = 0;
    p->unk1C = 0;
    p->unk28 = 0;
    p->unk30 = 0;
    p->unk34 = 0;
    p->unk2C = 0;
    p->unk38 = 0;
    D_8012C9A8.unk0 = NULL;
    D_8012C9A8.unk8 = NULL;
    D_8012C9B8 = 0;
    D_8012CA18.unk0 = 0;
    D_8012CA28 = 0;
    D_8012CA38.unk2 = 0;
    D_8012CA38.unk0 = D_8012CA38.unk2;
    D_8012CF8C = D_80123198[0];
    func_800DF744(1, 1);
    func_800DF744(2, 0);
    D_8012C988.unk0[3] = 0;
    D_8012C988.unk0[2] = 0;
    D_8012C988.unk0[1] = 0;
    D_8012C988.unk0[0] = 0;
    D_8012C988.unk10[3] = 0xFF;
    D_8012C988.unk10[2] = 0xFF;
    D_8012C988.unk10[1] = 0xFF;
    D_8012C988.unk10[0] = 0xFF;
}
#endif

// modelRender_draw?
void* func_800DE448(f32* position, f32* arg1, f32 scale, f32* arg3, s32 arg4) {
    return func_800DE498(graphics_getGraphicsBuffer(), position, arg1, scale, arg3, arg4);
}

// the real modelRender_draw?
typedef struct {
    u8 pad0[0x400];
    void *unk400;
    void *unk404;
    f32 unk408;
    f32 unk40C;
    f32 unk410;
} Struct_8012CA40;
extern Struct_8012CA40 D_8012CA40;

typedef struct {
    s32 unk0;
    s32 unk4;
    u8 unk8;
    u8 unk9;
} Struct_8012CA08;
extern Struct_8012CA08 D_8012CA08;

typedef struct {
    s32 unk0;
    s32 unk4;
} Struct_80122DC8;
extern Struct_80122DC8 D_80122DC8[];

typedef struct {
    void (*unk0)(void *, s32, s32, f32 *);
    void (*unk4)(void *, s32 *, s32);
    void (*unk8)(void);
} Struct_80123030;
extern Struct_80123030 D_80123030[];

typedef struct {
    f32 scale;
    f32 *pos;
    f32 *rot;
    f32 *unkC;
    f32 *unk10;
    u8 *unk14;
    u8 *unk18;
    u8 *unk1C;
    s32 unk20;
    u8 unk24;
    u8 pad25[3];
    void *unk28;
    void *unk2C;
    void *unk30;
    void *unk34;
    void *unk38;
} State_800DE498;

typedef struct {
    u8 pad0[4];
    s32 unk4;
    s16 unk8;
    s16 unkA;
    s32 unkC;
    s32 unk10;
    u8 pad14[4];
    s32 unk18;
    u8 pad1C[4];
    s32 unk20;
    u8 pad24[4];
    s32 unk28;
    u8 pad2C[0xC];
    s32 unk38;
} Asset_800DE498;

extern s32 D_8012C840;
extern s32 D_8012C9A4;
extern f32 D_8012C9BC[3];
extern f32 D_8012C9C8[3];
extern f32 D_8012CEB8[3];
extern u8 D_80122DB0[];
extern u8 D_80122DF0[];
extern u8 D_80122EB0[];
extern u8 D_80122F70[];
extern void (*D_8012C9B0)(s32);
extern s32 D_8012C9B4;
void func_800E39A8(void *, void *);
f32 func_800E42C0(void);
void func_80013C80(Mtx *, s32, f32, f32, f32, f32, f32, f32, f32, f32, f32);
void func_800D2C54(Gfx **);
void func_800ADCD0(s32 *, void *);
void func_800AE160(s32 *, void *, s32);
void func_800AE598(s32, void *);
void _dbzone_entrypoint_1(void *, f32 *, f32, f32 *);
void _glzone_entrypoint_2(s32);
void _dbanim_entrypoint_0(void *, void *, s32);
void _dbanim_entrypoint_1(void *, void *, s32, void *);
void func_8010EF70(void *, s32, s32, f32 *);
void func_8010F270(void);

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EB5E70/func_800DE498.s")
#else
// NONMATCHING: registers, frame size (232 vs 248), D_8012C948 state block addressed via lui/lw instead of s0, scheduling; original's dead "if (unkA & 4) {}" read at the end omitted
void *func_800DE498(GraphicsBuffers *arg0, f32 *position, f32 *rot, f32 scale, f32 *arg3, s32 arg4) {
    State_800DE498 *p;
    Asset_800DE498 *as;
    Gfx *gfx;
    f32 spE0[3];
    f32 spEC[3];
    f32 w;
    f32 h;
    f32 dist;
    f32 d;
    s32 spAC;
    s32 i;

    D_8012C940 = 0;
    func_800E39A8(D_8012CE98, &D_8012CEA8);
    if (position) {
        ml_vec3f_copy(spE0, position);
    } else {
        ml_vec3f_clear(spE0);
    }
    ml_getdiff_vec3f(spEC, spE0, D_8012CE98);
    if (mlAbsF(spEC[0]) > 30000.0f || mlAbsF(spEC[1]) > 30000.0f || mlAbsF(spEC[2]) > 30000.0f) {
        func_800DE318();
        return NULL;
    }
    as = (Asset_800DE498 *)arg4;
    p = (State_800DE498 *)&D_8012C948;
    if (as) {
        u8 *hdr = p->unk1C ? p->unk1C : (u8 *)as + as->unk10;
        h = (f32)(u32) * (u16 *)(hdr + 0x14);
        w = (f32)(u32) * (u16 *)(hdr + 0x12);
    } else {
        h = D_8012CA18.unk8;
        w = D_8012CA18.unk4;
    }
    dist = ml_vec3f_magnitude(spEC);
    if (dist >= 4000.0f && D_8012C82C == 30000.0f) {
        d = w * scale * D_8012C830 * 50.0f;
        if (d < D_8012C82C) {
            D_8012C82C = d;
        }
    }
    D_8012C82C = D_8012C82C * func_800E42C0();
    if (D_8012C82C <= dist) {
        func_800DE318();
        return NULL;
    }
    if (D_8012C828) {
        D_8012C940 = func_800E3E8C((s32)spE0, h * scale);
    } else {
        D_8012C940 = 1;
    }
    if (!D_8012C940) {
        func_800DE318();
        return NULL;
    }
    if (D_8012C9A8.unk0) {
        ((void (*)(void *))D_8012C9A8.unk0)(D_8012C9A8.unk4);
    }
    if (!as) {
        as = (Asset_800DE498 *)asset_load(D_8012CA18.unk0);
        if (!as) {
            func_800DE318();
            return NULL;
        }
    }
    if (!p->unk18) {
        p->unk18 = (u8 *)as + as->unkC;
    }
    if (!p->unk14) {
        p->unk14 = (u8 *)as + as->unk8;
    }
    if (!p->unk1C) {
        p->unk1C = (u8 *)as + as->unk10;
    }
    if (as->unk20) {
        p->unk28 = (u8 *)as + as->unk20;
    } else {
        p->unk28 = NULL;
    }
    if (!p->unk30) {
        if (as->unk38) {
            p->unk30 = (u8 *)as + as->unk38;
        } else {
            p->unk30 = NULL;
        }
    }
    if (D_8012C834) {
        d = D_8012C82C - 700.0f;
        if (d < dist) {
            D_8012C9A4 = (D_8012C9A4 * (s32)((1.0f - (dist - d) / 700.0f) * 256.0f)) / 256;
        }
    }
    gfx = arg0->gfx;
    gSPSegment(gfx++, 1, osVirtualToPhysical(p->unk1C + 0x18));
    gSPSegment(gfx++, 2, osVirtualToPhysical(p->unk14 + ((s16 *)p->unk14)[2] * 8 + 8));
    if (p->unk24) {
        for (i = 0; i < 7; i++) {
            if (func_800DB9FC(p->unk24, i, &spAC)) {
                gSPSegment(gfx++, 15 - i, osVirtualToPhysical(p->unk14 + ((s16 *)p->unk14)[2] * 8 + spAC + 8));
            }
        }
    }
    if (D_8012C988.unk0[3] != 0 && D_8012C83C != 3) {
        s32 old = D_8012C988.unk10[3];
        s32 c = D_8012C988.unk0[3];
        D_8012C988.unk0[3] = 0;
        D_8012C988.unk10[3] = (0xFF - old) * c / 0xFF + old;
    }
    gDPPipeSync(gfx++);
    gDPPipelineMode(gfx++, G_PM_1PRIMITIVE);
    gDPSetCycleType(gfx++, G_CYC_2CYCLE);
    gDPSetBlendColor(gfx++, 0, 0, 0, 0x80);
    gDPSetPrimColor(gfx++, 0, 0, D_8012C988.unk0[0], D_8012C988.unk0[1], D_8012C988.unk0[2], D_8012C988.unk0[3]);
    gDPSetEnvColor(gfx++, D_8012C988.unk10[0], D_8012C988.unk10[1], D_8012C988.unk10[2], D_8012C988.unk10[3]);
    if (D_8012CA28) {
        gSPSetGeometryMode(gfx++, G_ZBUFFER);
    } else {
        gSPClearGeometryMode(gfx++, G_ZBUFFER);
    }
    if (D_8012C988.unk10[3] == 0xFF) {
        gSPSegment(gfx++, 3, osVirtualToPhysical(D_80122DC8[D_8012CA28].unk0));
    } else {
        gSPSegment(gfx++, 3, osVirtualToPhysical(D_80122DC8[D_8012CA28].unk4));
    }
    if (as->unkA & 2) {
        D_8012C820 = (u32)D_80122DF0;
    } else if (as->unkA & 0x80) {
        D_8012C820 = (u32)D_80122EB0;
    } else if (as->unkA & 0x100) {
        D_8012C820 = (u32)D_80122F70;
    } else {
        D_8012C820 = 0;
    }
    if (D_8012C820) {
        gSPDisplayList(gfx++, OS_K0_TO_PHYSICAL(D_8012C820));
    }
    if (as->unkA & 4) {
        if (spEC[2] == 0.0f) {
            spEC[2] = -0.1f;
        }
        func_80013C80(arg0->mtx, (s32)D_8012CA40.unk400, D_8012CA40.unk408, D_8012CA40.unk40C, D_8012CA40.unk410, spEC[0], spEC[1], spEC[2], 0.0f, 1.0f, 0.0f);
        gSPLookAtX(gfx++, D_8012CA40.unk400);
        gSPLookAtY(gfx++, (u8 *)D_8012CA40.unk400 + 0x10);
        osWritebackDCache(D_8012CA40.unk400, 0x20);
        D_8012CA40.unk400 = (u8 *)D_8012CA40.unk400 + 0x20;
        if (D_8012CA40.unk404 == D_8012CA40.unk400) {
            D_8012CA40.unk400 = &D_8012CA40;
        }
    }
    if (as->unkA & 0x20) {
        func_800D2C54(&gfx);
    }
    if (p->unk20 && !as->unk18) {
        p->unk20 = 0;
    } else if (!p->unk20 && as->unk18) {
        if (!D_8012C824) {
            func_800ADCD0(&D_8012C840, func_800B27E0(as));
        } else {
            func_800AE160(&D_8012C840, func_800B27E0(as), D_8012C824);
        }
        p->unk20 = D_8012C840;
    }
    if (p->unk28) {
        _dbzone_entrypoint_1(p->unk28, D_8012CE98, scale, spE0);
        if (D_8012C848) {
            _glzone_entrypoint_2(D_8012C848);
        }
    }
    if (as->unk28 && p->unk20) {
        p->unk34 = (u8 *)as + as->unk28;
        if (p->unk30 && D_8012C838 == 1 && D_8012CA08.unk9 != 2 && D_8012CA08.unk9 != 3) {
            _dbanim_entrypoint_1(p->unk34, p->unk1C, p->unk20, p->unk30);
        } else {
            _dbanim_entrypoint_0(p->unk34, p->unk1C, p->unk20);
        }
    }
    func_80019CD4();
    func_80019750(spE0, rot, scale, arg3);
    switch (D_8012C9B8) {
    case 1:
        mlMtxRotatePYR(D_8012C9BC[0], D_8012C9BC[1], D_8012C9BC[2]);
        break;
    case 2:
        mlMtxScale_xyz(D_8012C9BC[0], D_8012C9BC[1], D_8012C9BC[2]);
        break;
    case 3:
        func_80018C50((MtxF *)D_8012C9C8);
        break;
    }
    mlMtxGet((MtxF *)D_8012CE58);
    mlMtxApply(arg0->mtx);
    if (as->unkA & 0x40) {
        gSPMatrix(gfx++, OS_K0_TO_PHYSICAL(arg0->mtx++), G_MTX_PROJECTION | G_MTX_MUL | G_MTX_NOPUSH);
        if (!p->unk38) {
            Mtx *nm = arg0->mtx;
            func_800AE598(p->unk20, &arg0->mtx);
            p->unk38 = nm + 1;
        }
        gSPSegment(gfx++, 5, osVirtualToPhysical(p->unk38));
        if (D_8012C820) {
            gSPSegment(gfx++, 6, osVirtualToPhysical((void *)D_8012C820));
        }
    } else {
        gSPMatrix(gfx++, arg0->mtx++, G_MTX_PUSH | G_MTX_LOAD | G_MTX_MODELVIEW);
    }
    p->pos = spE0;
    p->rot = rot;
    p->scale = scale;
    p->unkC = arg3;
    if (D_8012C9B8 == 1) {
        p->unk10 = D_8012C9BC;
    } else {
        p->unk10 = NULL;
    }
    if (rot) {
        ml_vec3f_copy(D_8012CEB8, rot);
    } else {
        ml_vec3f_clear(D_8012CEB8);
    }
    arg0->gfx = gfx;
    if (as->unkA & 0x10) {
        func_8010EF70(p, 0, 0, D_8012CE98);
    }
    if (D_8012C838 == 1) {
        if (D_80123030[D_8012CA08.unk9].unk0) {
            D_80123030[D_8012CA08.unk9].unk0(p, D_8012CA08.unk0, D_8012CA08.unk4, D_8012CE98);
        }
        D_8012CEC4 = D_80123030[D_8012CA08.unk9].unk4;
    }
    func_800DE2A4((s32)arg0, (Cmd800DE2A4 *)((u8 *)as + as->unk4));
    if (as->unkA & 0x40) {
        func_800E4640((Gfx **)arg0);
    } else {
        gSPPopMatrix(arg0->gfx++, G_MTX_MODELVIEW);
    }
    if (as->unkA & 0x182) {
        gSPDisplayList(arg0->gfx++, OS_K0_TO_PHYSICAL(D_80122DB0));
    }
    if (D_8012C838 == 1) {
        if (D_80123030[D_8012CA08.unk9].unk8) {
            D_80123030[D_8012CA08.unk9].unk8();
        }
        D_8012CEC4 = NULL;
    }
    if (as->unkA & 0x10) {
        func_8010F270();
    }
    if (D_8012C9B0) {
        D_8012C9B0(D_8012C9B4);
    }
    func_800DE318();
    return as;
}
#endif

s32 func_800DF324()
{
    return D_8012C824;
}

extern s32 D_8012C840;

s32 *func_800DF330(void) {
    return &D_8012C840;
}

s32 func_800DF33C(s32 arg0) {
    return D_8012C850[arg0];
}

s32 func_800DF350()
{
    return D_8012C940;
}

void func_800DF35C(void) {
    func_800ADF5C(D_8012C840);
    D_8012C840 = 0;
    func_8010E390();
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EB5E70/func_800DF38C.s")
#else
// NONMATCHING: &D_8012CA40+0x400 rebuilt with its own lui/addiu instead of v0+0x400 (register/addressing only)
extern f32 D_8012CE48[4];
extern void *func_800ADF98(void);
extern void func_8010E334(void);
extern s32 D_8012C840;
void func_800DE318(void);
void ml_vec3f_clear(f32 vec[3]);

void func_800DF38C(void) {
    func_800DE318();
    D_8012CA40.unk400 = &D_8012CA40;
    D_8012CA40.unk404 = (u8 *)&D_8012CA40 + 0x400;
    ml_vec3f_clear(D_8012CE48);
    D_8012C840 = (s32)func_800ADF98();
    func_8010E334();
}
#endif

void func_800DF3E0(void) {
    s32 i;

    for (i = 0; i < 60; i++) {
        D_8012C850[i] = 0;
    }
}

extern s32 D_8012C9A4;

void func_800DF410(s32 arg0) {
    D_8012C9A4 = arg0;
}

void func_800DF41C(s32 arg0) {
    D_8012C824 = arg0;
}

extern f32 D_8012C82C;

f32 func_800DF428(f32 arg0) {
    f32 prev = D_8012C82C;
    D_8012C82C = arg0;
    return prev;
}

extern s32 D_8012C828;

void func_800DF440(s32 arg0) {
    if (arg0) {
        D_8012C828 = 1;
    } else {
        D_8012C828 = 0;
    }
}

extern f32 D_8012C830;

void func_800DF464(f32 arg0) {
    D_8012C830 = arg0;
}

extern s32 D_8012C834;

void func_800DF470(s32 arg0) {
    D_8012C834 = arg0;
}

void func_800DF47C(s32 (*arg0)(Actor *), Actor *arg1) {
    D_8012C9A8.unk0 = arg0;
    D_8012C9A8.unk4 = arg1;
}

void func_800DF490(void *arg0, void *arg1) {
    D_8012C9A8.unk8 = arg0;
    D_8012C9A8.unkC = arg1;
}

void func_800DF4A4(s32 arg0) {
    D_8012C960 = (Struct_8012C960 *)arg0;
}

extern s32 D_80123198[];

void func_800DF4B0(s32 arg0) {
    D_8012CF8C = D_80123198[arg0];
}

extern s32 D_8012C9B8;
extern f32 D_8012C9BC[3];
extern f32 D_8012C9C8[3];

void func_800DF4CC(f32 *arg0) {
    D_8012C9B8 = 1;
    ml_vec3f_copy(D_8012C9BC, arg0);
}

void func_800DF500(f32 arg0, f32 arg1, f32 arg2) {
    D_8012C9B8 = 2;
    ml_vec3f_assign_value(D_8012C9BC, arg0, arg1, arg2);
}

void func_800DF540(f32 *arg0) {
    D_8012C9B8 = 3;
    func_800F293C(D_8012C9C8, arg0);
}

void func_800DF574(s32 arg0) {
    D_8012CA38.unk0 = arg0;
}

extern s32 D_8012C83C;

void func_800DF580(s32 *arg0, s32 *arg1) {
    D_8012C83C = 1;
    D_8012C988.unk10[0] = arg0[0];
    D_8012C988.unk10[1] = arg0[1];
    D_8012C988.unk10[2] = arg0[2];
    D_8012C988.unk10[3] = arg0[3];
    D_8012C988.unk0[0] = arg1[0];
    D_8012C988.unk0[1] = arg1[1];
    D_8012C988.unk0[2] = arg1[2];
    D_8012C988.unk0[3] = arg1[3];
}

void func_800DF5D8(u32 arg0, u32 arg1, u32 arg2, s32 arg3) {
    D_8012C83C = 2;
    D_8012C988.unk10[0] = ((s32)arg0 >= 0x100) ? 0xFF : arg0;
    D_8012C988.unk10[1] = ((s32)arg1 >= 0x100) ? 0xFF : arg1;
    D_8012C988.unk10[2] = ((s32)arg2 >= 0x100) ? 0xFF : arg2;
    func_800DF410(arg3);
}

extern s32 D_8012C838;

void func_800DF660(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    if (arg1 == 0 && arg2 == 0) {
        D_8012C838 = 0;
    } else {
        D_8012C838 = 1;
        D_8012CA08.unk0 = arg1;
        D_8012CA08.unk4 = arg2;
        D_8012CA08.unk9 = arg0;
        func_800DF410(arg3);
    }
}

void func_800DF6BC(s32 arg0, s32 arg1) {
    s32 v;

    D_8012C83C = 3;
    v = (arg0 >= 0x100) ? 0xFF : arg0;
    D_8012C988.unk0[3] = v;
    D_8012C988.unk0[2] = v;
    D_8012C988.unk0[1] = v;
    D_8012C988.unk0[0] = v;
    func_800DF410(arg1);
}

extern s32 D_8012C980;

void func_800DF714(s32 arg0) {
    D_8012C980 = arg0;
}

extern s32 D_8012C974;

void func_800DF720(s32 arg0) {
    D_8012C974 = arg0;
}

void func_800DF72C(s32 arg0) {
    D_8012C968 = arg0;
}

extern void *D_8012C844;

void func_800DF738(void *arg0) {
    D_8012C844 = arg0;
}

void func_800DF744(s32 arg0, s32 arg1) {
    D_8012C850[arg0] = arg1;
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EB5E70/func_800DF758.s")
#else
// NONMATCHING: register choice and instruction scheduling only (base reg vs offset, store order)
extern s32 D_8012C854;
extern s32 D_8012C858;
extern s32 D_8012C85C;
extern s32 D_8012C860[];

void func_800DF758(s32 *arg0) {
    s32 *src;
    s32 *dst;

    D_8012C854 = arg0[1];
    D_8012C858 = arg0[2];
    D_8012C85C = arg0[3];
    src = arg0 + 4;
    dst = D_8012C860;
    do {
        *dst++ = *src++;
        *dst++ = *src++;
        *dst++ = *src++;
        *dst++ = *src++;
    } while (dst != &D_8012C940);
}
#endif

extern s32 D_8012C850[];

void func_800DF7C4(s32 arg0, s32 arg1) {
    D_8012C850[arg0] = -arg1;
}

extern s32 D_8012C95C;

void func_800DF7DC(s32 arg0) {
    D_8012C95C = arg0;
}

extern u8 D_8012C96C;

void func_800DF7E8(u8 arg0) {
    D_8012C96C = arg0;
}

void func_800DF7F8(s32 arg0, f32 arg1, f32 arg2) {
    D_8012CA18.unk0 = arg0;
    D_8012CA18.unk4 = arg1;
    D_8012CA18.unk8 = arg2;
}

extern s32 D_8012C964;

void func_800DF818(s32 arg0) {
    D_8012C964 = arg0;
}

extern s32 D_8012C978;

void func_800DF824(s32 arg0) {
    D_8012C978 = arg0;
}

extern s32 D_8012CA28;

void func_800DF830(s32 arg0) {
    D_8012CA28 = arg0;
}

void func_800DF83C(s32 arg0) {
    D_8012C848 = arg0;
}

void func_800DF848(s32 arg0, s32 arg1) {
    D_8012CA28 = 4;
    ((s32 *)D_80122DC8)[D_8012CA28 * 2] = arg0;
    ((s32 *)D_80122DC8)[D_8012CA28 * 2 + 1] = arg1;
}

void func_800DF874(void) {
    if (D_8012C840) {
        D_8012C840 = func_800AE5F0(D_8012C840);
    }
    func_8010E358();
}

s32 func_800DF8B4(s32 *arg0) {
    return arg0[7];
}

s32 func_800DF8BC(s32 *arg0) {
    return arg0[11];
}

f32 func_800DF8C4(f32 *arg0) {
    return arg0[0];
}

s32 func_800DF8CC(s32 *arg0) {
    return arg0[12];
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EB5E70/func_800DF8D4.s")
#else
// NONMATCHING: register choice only (v1 where the original uses v0) plus one trailing move
s32 func_800DF8D4(u32 *arg0) {
    return arg0[8] != 0 && arg0[13] < 1;
}
#endif

s32 func_800DF8F8(s32 *arg0) {
    return arg0[1];
}

typedef struct {
    s32 unk0;
    s32 unk4;
    s32 unk8;
    s32 unkC;
} Struct_800DF900;
void func_8001980C(s32, s32, s32, s32);

void func_800DF900(Struct_800DF900 *arg0) {
    mlMtx_push_translation(0.0f, 0.0f, 0.0f);
    func_8001980C(arg0->unk4, arg0->unk8, arg0->unk0, arg0->unkC);
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EB5E70/func_800DF944.s")
#else
// NONMATCHING: 1.3333334f from .rodata not D_80125D68 label; mul/div result registers (f8/f10)
f32 func_800A8AF0(s32);
void func_800E42F0(GraphicsBuffers*, s32);
void func_800DF830(s32);

void *func_800DF944(GraphicsBuffers* arg0, f32* arg1, f32 arg2, f32 arg3, f32* arg4, s32 arg5, void *arg6) {
    f32 sp44[3];
    f32 sp38[3];
    f32 sp2C[3];
    f32 f0;

    func_800E42F0(arg0, arg5);
    if (arg1 != NULL) {
        ml_vec3f_assign_value(sp44, arg1[0] * 4.0f - 608.0f, 456.0f - arg1[1] * 4.0f, -10.0f);
    } else {
        ml_vec3f_assign_value(sp44, 0.0f, 0.0f, -10.0f);
    }
    f0 = 0.0f;
    if (arg5 != 0 && widescreen_enabled != 0) {
        sp44[0] = sp44[0] * (func_800A8AF0(func_800A89F8()) / 1.3333334f);
        f0 = 0.0f;
    }
    ml_vec3f_assign_value(sp38, f0, f0, arg2);
    if (arg4 != NULL) {
        ml_vec3f_assign_value(sp2C, arg4[0], arg4[1], 0.0f);
    } else {
        ml_vec3f_clear(sp2C);
    }
    func_800DF830(0);
    func_800DF440(0);
    arg6 = func_800DE498(arg0, sp44, sp38, 4.0f * arg3, sp2C, (s32)arg6);
    func_800E4640(arg0);
    return arg6;
}
#endif
