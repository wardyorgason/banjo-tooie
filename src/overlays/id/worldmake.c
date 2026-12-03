#include "common.h"
#include "vector.h"

typedef struct {
    /* 0x00 */ s32 unk0;
    /* 0x04 */ s16 unk4;
    /* 0x06 */ u8 unk6;
    /* 0x07 */ u8 unk7;
    /* 0x08 */ u8 unk8[0xA0];
} IdWorldMakeEntry;

typedef struct {
    /* 0x00 */ void (*unk0)(void *, s32, s32, s16, s32);
    /* 0x04 */ void (*unk4)(void *);
} IdWorldMakeDll;

extern Vector *D_80127EF8;
extern Vector *D_80127EF0[3];
extern IdWorldMakeDll D_80800AB0_idworldmake[];

s16 *_glidmake_entrypoint_1(s32);
void func_80800000_idworldmake(s32, s32, s32, s32, s32);
void idworldmake_entrypoint_0(s32, s32);
void idworldmake_entrypoint_1(s32, s32, s32, s32);
void idworldmake_entrypoint_2(s32);
void idworldmake_entrypoint_3(void);
void idworldmake_entrypoint_4(void);
void idworldmake_entrypoint_5(s32, s32);
void idworldmake_entrypoint_6(s32, s32, s32);
void idworldmake_entrypoint_7(s32, s32, s32);

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/id/worldmake/func_80800000_idworldmake.s")
#else
// NONMATCHING: store scheduling (sb 7 hoisted above sw 0); registers differ
void func_80800000_idworldmake(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4) {
    IdWorldMakeEntry *p;

    if (D_80127EF8 == NULL) {
        D_80127EF8 = vector_new(0xA8, 2);
    }
    p = vector_push_back(&D_80127EF8);
    p->unk6 = arg2;
    p->unk0 = arg0;
    p->unk7 = 1;
    p->unk4 = arg1;
    D_80800AB0_idworldmake[p->unk6].unk0(p->unk8, arg3, arg0, p->unk4, arg4);
}
#endif

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/id/worldmake/idworldmake_entrypoint_0.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/id/worldmake/idworldmake_entrypoint_1.s")

void idworldmake_entrypoint_2(s32 arg0) {
    IdWorldMakeEntry *p;
    IdWorldMakeEntry *end;

    end = vector_end(D_80127EF0[2]);
    for (p = vector_begin(D_80127EF0[2]); p < end; p++) {
        if (arg0 == p->unk0) {
            D_80800AB0_idworldmake[p->unk6].unk4(p->unk8);
            vector_erase(D_80127EF0[2], vector_index_of(D_80127EF0[2], p));
            p = vector_begin(D_80127EF0[2]);
            end = vector_end(D_80127EF0[2]);
        }
    }
}

void idworldmake_entrypoint_3(void) {
    IdWorldMakeEntry *p;
    IdWorldMakeEntry *end;

    if (D_80127EF8 != NULL) {
        end = vector_end(D_80127EF8);
        for (p = vector_begin(D_80127EF8); p < end; p++) {
            D_80800AB0_idworldmake[p->unk6].unk4(p->unk8);
        }
        vector_free(D_80127EF8);
        D_80127EF8 = NULL;
    }
}

void idworldmake_entrypoint_4(void) {
}

void idworldmake_entrypoint_5(s32 arg0, s32 arg1) {
    IdWorldMakeEntry *p;
    IdWorldMakeEntry *end;

    end = vector_end(D_80127EF8);
    for (p = vector_begin(D_80127EF8); p < end; p++) {
        if (p->unk0 == arg0) {
            p->unk7 = arg1;
        }
    }
}

void idworldmake_entrypoint_6(s32 arg0, s32 arg1, s32 arg2) {
    IdWorldMakeEntry *p;
    IdWorldMakeEntry *end;

    end = vector_end(D_80127EF8);
    for (p = vector_begin(D_80127EF8); p < end; p++) {
        if (p->unk0 == arg0 && !((1 << p->unk6) & arg2)) {
            p->unk7 = arg1;
        }
    }
}

void idworldmake_entrypoint_7(s32 arg0, s32 arg1, s32 arg2) {
    IdWorldMakeEntry *p;
    IdWorldMakeEntry *end;

    end = vector_end(D_80127EF8);
    for (p = vector_begin(D_80127EF8); p < end; p++) {
        if (p->unk0 == arg0 && p->unk4 == arg1) {
            p->unk7 = arg2;
        }
    }
}
