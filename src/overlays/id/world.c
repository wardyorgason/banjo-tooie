#include "common.h"
#include "vector.h"

typedef struct {
    s32 unk0;
    s16 unk4;
    u8 unk6;
    u8 unk7;
    u8 unk8[0xA0];
} IdWorldEntry;

extern Vector *D_80127EF0[3];
extern Vector *D_80127EF8;
extern void (*D_808002C0_idworld[])(void *, s32, s32);

IdWorldEntry *func_80800000_idworld(s32 arg0, s32 arg1) {
    IdWorldEntry *p;
    IdWorldEntry *end;
    Vector *vec;
    IdWorldEntry *begin;

    vec = D_80127EF8;
    if (vec == NULL) {
        return NULL;
    }
    end = vector_end(vec);
    begin = vector_begin(D_80127EF8);
    for (p = begin; p < end; p++) {
        if (arg1 == p->unk6 && arg0 == p->unk4) {
            return p;
        }
    }
    return NULL;
}

void *idworld_entrypoint_0(s32 arg0) {
    IdWorldEntry *p;
    void *ret;

    p = func_80800000_idworld(arg0, 6);
    if (p != NULL) {
        ret = p->unk8;
    } else {
        ret = NULL;
    }
    return ret;
}

void *idworld_entrypoint_1(s32 arg0) {
    IdWorldEntry *p;
    void *ret;

    p = func_80800000_idworld(arg0, 8);
    if (p != NULL) {
        ret = p->unk8;
    } else {
        ret = NULL;
    }
    return ret;
}

void *idworld_entrypoint_2(s32 arg0) {
    IdWorldEntry *p;
    void *ret;

    p = func_80800000_idworld(arg0, 12);
    if (p != NULL) {
        ret = p->unk8;
    } else {
        ret = NULL;
    }
    return ret;
}

void *idworld_entrypoint_3(s32 arg0) {
    IdWorldEntry *p;
    void *ret;

    p = func_80800000_idworld(arg0, 2);
    if (p != NULL) {
        ret = p->unk8;
    } else {
        ret = NULL;
    }
    return ret;
}

void *idworld_entrypoint_4(s32 arg0, s32 arg1) {
    IdWorldEntry *p;
    IdWorldEntry *end;
    Vector *vec;
    IdWorldEntry *begin;

    vec = D_80127EF8;
    if (vec == NULL) {
        return NULL;
    }
    end = vector_end(vec);
    begin = vector_begin(D_80127EF8);
    for (p = begin; p < end; p++) {
        if (p->unk6 == 10 && arg0 == p->unk0 && arg1 == p->unk4) {
            return p->unk8;
        }
    }
    return NULL;
}

void idworld_entrypoint_5(void) {
    IdWorldEntry *end;
    IdWorldEntry *p;

    end = vector_end(D_80127EF0[2]);
    for (p = vector_begin(D_80127EF0[2]); p < end; p++) {
        if (p->unk7) {
            D_808002C0_idworld[p->unk6](p->unk8, p->unk0, p->unk4);
        }
    }
}
