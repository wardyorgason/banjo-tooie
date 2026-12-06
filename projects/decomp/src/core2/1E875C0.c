#include "common.h"
#include "core1/mlmtx.h"
#include "memory.h"

typedef struct {
    /* 0x00 */ s32 unk0;
    /* 0x04 */ s32 unk4;
    /* 0x08 */ void *unk8;
    /* 0x0C */ s16 unkC;
    /* 0x10 */ MtxF unk10;
    /* 0x50 */ MtxF unk50[1];
} Unk800ADF98;

typedef struct {
    /* 0x00 */ s32 pad0[3];
    /* 0x0C */ s16 unkC;
    /* 0x0E */ s16 unkE;
} Unk800ADE50Entry;

typedef struct {
    /* 0x00 */ f32 unk0;
    /* 0x04 */ s16 unk4;
    /* 0x08 */ Unk800ADE50Entry unk8[1];
} Unk800ADE50;

void func_80116684(MtxF *, MtxF *, s32);
void func_800AE820(s32, Unk800ADE50 *, MtxF *, void *);
void func_800F23D0(MtxF *, s32, Unk800ADE50Entry *);

s16 func_8001B668(s32, s32);
void *func_8001B710(s16, s32); /* realloc; defined void but its result is used */
void func_8001B754(s16);
void *func_8001B798(s16);
void func_800F293C(MtxF *, MtxF *);
void func_800DFB7C(s32, s32, f32 *, f32 *, f32 *);
s32 func_800D9C4C(f32 *);
void func_800D9CE8(f32 *, f32 *);
void func_80019BB8(f32 *);
void func_800E0A50(void *);
void func_800E0A70(s16);
void *func_800E0A98(void *);
void *func_800E0A28(s16);
Unk800ADF98 *func_800AE080(s16 arg0);
MtxF *func_800ADE50(Unk800ADF98 *arg0, Unk800ADE50 *arg1, s32 arg2);

void func_800ADCD0(Unk800ADF98 **arg0, Unk800ADE50 *arg1) {
    Unk800ADF98 *p = *arg0;
    MtxF *mtx;
    MtxF *end;

    if (p->unk4 < arg1->unk4) {
        p = heap_realloc(p, arg1->unk4 * 0x40 + 0x50);
        p->unk4 = arg1->unk4;
        *arg0 = p;
    }
    p->unk0 = arg1->unk4;
    end = (MtxF *)(p->unk0 * sizeof(MtxF) + (u8 *)p + 0x50);
    func_80019CD4();
    for (mtx = p->unk50; mtx < end; mtx++) {
        mlMtxGet(mtx);
    }
}

void func_800ADD80(s16 arg0, Unk800ADE50 *arg1) {
    Unk800ADF98 *p = func_800AE080(arg0);
    MtxF *mtx;
    MtxF *end;

    if (p->unk4 < arg1->unk4) {
        p = func_8001B710(arg0, arg1->unk4 * 0x40 + 0x50);
        p->unk4 = arg1->unk4;
    }
    p->unk0 = arg1->unk4;
    end = (MtxF *)(p->unk0 * sizeof(MtxF) + (u8 *)p + 0x50);
    func_80019CD4();
    for (mtx = p->unk50; mtx < end; mtx++) {
        mlMtxGet(mtx);
    }
}

MtxF *func_800ADE2C(Unk800ADF98 *arg0, s32 arg1) {
    if (arg1 == -1) {
        return &arg0->unk10;
    }
    return (MtxF *)((u8 *)arg0 + arg1 * 0x40 + 0x50);
}

MtxF *func_800ADE50(Unk800ADF98 *arg0, Unk800ADE50 *arg1, s32 arg2) {
    Unk800ADE50Entry *e = arg1->unk8;
    MtxF *mtx;
    MtxF *end;

    if (arg1->unk4 != arg0->unk0) {
        return NULL;
    }
    mtx = arg0->unk50;
    end = (MtxF *)(arg0->unk0 * sizeof(MtxF) + (u8 *)arg0 + 0x50);
    for (; mtx < end; mtx++, e++) {
        if (e->unkC == arg2) {
            return mtx;
        }
    }
    return NULL;
}

void func_800ADEC4(Unk800ADF98 *arg0, Unk800ADE50 *arg1, s32 arg2, MtxF *arg3) {
    Unk800ADE50Entry *e = arg1->unk8;
    MtxF *mtx;
    MtxF *end;

    if (arg1->unk4 == arg0->unk0) {
        mtx = arg0->unk50;
        end = (MtxF *)(arg0->unk0 * sizeof(MtxF) + (u8 *)arg0 + 0x50);
        for (; mtx < end; mtx++, e++) {
            if (e->unkC == arg2) {
                func_800F293C(mtx, arg3);
            }
        }
    }
}

void func_800ADF5C(Unk800ADF98 *arg0) {
    if (arg0->unk8 != NULL) {
        func_800E0A50(arg0->unk8);
    }
    heap_free(arg0);
}

Unk800ADF98 *func_800ADF98(void) {
    Unk800ADF98 *p = heap_alloc(0x50);

    p->unk0 = 0;
    p->unk4 = 0;
    p->unk8 = NULL;
    p->unkC = 0;
    func_80019CD4();
    mlMtxGet(&p->unk10);
    return p;
}

void func_800ADFE0(s16 arg0) {
    Unk800ADF98 *p = func_800AE080(arg0);

    if (p->unkC != 0) {
        func_800E0A70(p->unkC);
    }
    func_8001B754(arg0);
}

s16 func_800AE020(void) {
    s16 id = func_8001B668(0, 0x50);
    Unk800ADF98 *p = func_800AE080(id);

    p->unk0 = 0;
    p->unk4 = 0;
    p->unk8 = NULL;
    p->unkC = 0;
    func_80019CD4();
    mlMtxGet(&p->unk10);
    return id;
}

Unk800ADF98 *func_800AE080(s16 arg0) {
    if (arg0 == 0) {
        return NULL;
    }
    return func_8001B798(arg0);
}

s32 func_800AE0B8(Unk800ADF98 *arg0) {
    if (arg0 != NULL) {
        return arg0->unk0;
    }
    return 1;
}

s32 func_800AE0D0(Unk800ADF98 *arg0) {
    if (arg0 != NULL) {
        return arg0->unk0;
    }
    return 0;
}

s32 func_800AE0E8(s16 arg0) {
    if (arg0 != 0) {
        return func_800AE080(arg0)->unk0;
    }
    return 1;
}

s32 func_800AE124(s16 arg0) {
    if (arg0 != 0) {
        return func_800AE080(arg0)->unk0;
    }
    return 0;
}

void func_800AE160(Unk800ADF98 **arg0, Unk800ADE50 *arg1, s32 arg2) {
    Unk800ADF98 *p = *arg0;

    if (p->unk4 < arg1->unk4) {
        p = heap_realloc(p, arg1->unk4 * 0x40 + 0x50);
        p->unk4 = arg1->unk4;
        *arg0 = p;
    }
    p->unk0 = arg1->unk4;
    func_800AE820(arg2, arg1, p->unk50, p->unk8);
}

void func_800AE1E8(s16 arg0, Unk800ADE50 *arg1, s32 arg2) {
    Unk800ADF98 *p = func_800AE080(arg0);

    if (p->unk4 < arg1->unk4) {
        p = func_8001B710(arg0, arg1->unk4 * 0x40 + 0x50);
        p->unk4 = arg1->unk4;
    }
    p->unk0 = arg1->unk4;
    func_800AE820(arg2, arg1, p->unk50, (p->unkC != 0) ? func_800E0A28(p->unkC) : NULL);
}

void func_800AE290(s16 arg0, Unk800ADE50 *arg1, s32 arg2) {
    MtxF *end;
    Unk800ADF98 *p;
    f32 sp84[9];
    f32 sp74[4];
    f32 sp68[3];
    f32 sp5C[3];
    Unk800ADE50Entry *e;
    MtxF *mtx;
    MtxF *base;

    p = func_800AE080(arg0);
    if (p->unk4 < arg1->unk4) {
        p = func_8001B710(arg0, arg1->unk4 * 0x40 + 0x50);
        p->unk4 = arg1->unk4;
    }
    p->unk0 = arg1->unk4;
    end = (MtxF *)(p->unk0 * sizeof(MtxF) + (u8 *)p + 0x50);
    for (mtx = p->unk50, e = arg1->unk8; mtx < end; mtx++, e++) {
        func_800DFB7C(arg2, e->unkC, sp74, sp68, sp5C);
        base = p->unk50;
        if (-1 == e->unkE) {
            func_80019CD4();
        } else if (e->unkE + 1 != mtx - base) {
            mlMtxSet(&base[e->unkE]);
        }
        if (!func_800D9C4C(sp74)) {
            func_800D9CE8(sp74, sp84);
            func_80019BB8(sp84);
        }
        mlMtxGet(mtx);
    }
}

void func_800AE40C(s16 arg0, Unk800ADE50 *arg1, s32 arg2) {
    MtxF *end;
    Unk800ADF98 *p;
    f32 sp84[9];
    f32 sp74[4];
    f32 sp68[3];
    f32 sp5C[3];
    Unk800ADE50Entry *e;
    MtxF *mtx;
    MtxF *base;

    p = func_800AE080(arg0);
    if (p->unk4 < arg1->unk4) {
        p = func_8001B710(arg0, arg1->unk4 * 0x40 + 0x50);
        p->unk4 = arg1->unk4;
    }
    p->unk0 = arg1->unk4;
    end = (MtxF *)(p->unk0 * sizeof(MtxF) + (u8 *)p + 0x50);
    for (mtx = p->unk50, e = arg1->unk8; mtx < end; mtx++, e++) {
        func_800DFB7C(arg2, e->unkC, sp74, sp68, sp5C);
        base = p->unk50;
        if (-1 == e->unkE) {
            func_80019CD4();
        } else if (e->unkE + 1 != mtx - base) {
            mlMtxSet(&base[e->unkE]);
        }
        if (!func_800D9C4C(sp74)) {
            func_800D9CE8(sp74, sp84);
            func_80019BB8(sp84);
        }
        mlMtxScale_xyz(sp68[0], sp68[1], sp68[2]);
        mlMtxGet(mtx);
    }
}

void func_800AE598(Unk800ADF98 *arg0, MtxF **arg1) {
    func_80116684(&arg0->unk10, *arg1, arg0->unk0 + 1);
    *arg1 += arg0->unk0 + 1;
}

void *func_800AE5F0(Unk800ADF98 *arg0) {
    if (arg0->unk8 != NULL) {
        arg0->unk8 = func_800E0A98(arg0->unk8);
    }
    return defrag(arg0);
}

s32 func_800AE630(Unk800ADF98 *arg0, Unk800ADE50 *arg1, s32 arg2, s32 arg3) {
    Unk800ADE50Entry *e = arg1->unk8;
    MtxF *mtx;
    MtxF *end;

    if (arg1->unk4 != arg0->unk0) {
        return 0;
    }
    mtx = arg0->unk50;
    end = (MtxF *)(arg0->unk0 * sizeof(MtxF) + (u8 *)arg0 + 0x50);
    for (; mtx < end; mtx++, e++) {
        if (e->unkC == arg2) {
            func_800F23D0(mtx, arg3, e);
            return 1;
        }
    }
    return 0;
}

void *func_800AE6BC(Unk800ADF98 *arg0) {
    if (arg0->unkC != 0) {
        return func_800E0A28(arg0->unkC);
    }
    return arg0->unk8;
}

void func_800AE6FC(Unk800ADF98 *arg0, s16 arg1) {
    arg0->unkC = arg1;
}

s32 func_800AE708(Unk800ADF98 *arg0, Unk800ADE50 *arg1, Unk800ADF98 **arg2, Unk800ADE50 *arg3) {
    Unk800ADE50Entry *e;
    Unk800ADE50Entry *end;
    MtxF *mtx;
    MtxF *m;

    if (!func_800AE0B8(arg0)) {
        return 0;
    }
    if (arg1->unk4 < arg3->unk4) {
        return 0;
    }
    if (arg1->unk0 != arg3->unk0) {
        return 0;
    }
    func_800ADCD0(arg2, arg3);
    e = arg3->unk8;
    end = (Unk800ADE50Entry *)(arg3->unk4 * sizeof(Unk800ADE50Entry) + (u8 *)arg3 + 8);
    mtx = (*arg2)->unk50;
    for (; e < end; e++, mtx++) {
        m = func_800ADE50(arg0, arg1, e->unkC);
        if (m == NULL) {
            return 0;
        }
        func_800F293C(mtx, m);
    }
    return 1;
}
