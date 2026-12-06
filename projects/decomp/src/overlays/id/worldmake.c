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

typedef struct {
    /* 0x00 */ s16 id;
    /* 0x02 */ s16 n;
    /* 0x04 */ s16 data[1];
} IdWorldMakeRec;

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

void idworldmake_entrypoint_0(s32 arg0, s32 arg1) {
    s16 *hdr;
    IdWorldMakeRec *p;
    s32 i;
    s16 id;

    hdr = _glidmake_entrypoint_1(arg0);
    p = (IdWorldMakeRec *)(hdr + 1);
    for (i = 0; i < hdr[0]; i++) {
        id = p->id;
        if (id >= 0x65 && id < 0xC8) {
            func_80800000_idworldmake(arg0, id, 1, id - 0x64, arg1);
        } else if (id >= 0xC8 && id < 0x12C) {
            func_80800000_idworldmake(arg0, id, 0, id - 0xC8, arg1);
        } else if (id >= 0x12C && id < 0x190) {
            func_80800000_idworldmake(arg0, id, 3, id - 0x12C, arg1);
        } else if (id >= 0x190 && id < 0x1F4) {
            func_80800000_idworldmake(arg0, id, 2, id - 0x190, arg1);
        } else if (id >= 0x1F4 && id < 0x258) {
            func_80800000_idworldmake(arg0, id, 4, id - 0x1F4, arg1);
        } else if (id >= 0x258 && id < 0x2BC) {
            func_80800000_idworldmake(arg0, id, 2, id - 0x258, arg1);
        } else if (id >= 0x2BC && id < 0x320) {
            func_80800000_idworldmake(arg0, id, 5, id - 0x2BC, arg1);
        } else if (id >= 0x320 && id < 0x384) {
            func_80800000_idworldmake(arg0, id, 6, id - 0x320, arg1);
        } else if (id >= 0x384 && id < 0x3E8) {
            func_80800000_idworldmake(arg0, id, 8, id - 0x384, arg1);
        } else if (id >= 0x3E8 && id < 0x44C) {
            func_80800000_idworldmake(arg0, id, 7, id - 0x3E8, arg1);
        } else if (id >= 0x44C && id < 0x4B0) {
            func_80800000_idworldmake(arg0, id, 9, id - 0x44C, arg1);
        } else if (id >= 0x4B0 && id < 0x6A4) {
            func_80800000_idworldmake(arg0, id, 0xA, id - 0x4B0, arg1);
        } else if (id >= 0x6A4 && id < 0x708) {
            func_80800000_idworldmake(arg0, id, 0xB, id - 0x6A4, arg1);
        } else if (id >= 0x708 && id < 0x76C) {
            func_80800000_idworldmake(arg0, id, 0xC, id - 0x708, arg1);
        } else if (id >= 0x76C && id < 0x7D0) {
            func_80800000_idworldmake(arg0, id, 0xD, id - 0x76C, arg1);
        } else if (id >= 0x7D0 && id < 0x834) {
            func_80800000_idworldmake(arg0, id, 0xE, id - 0x7D0, arg1);
        } else if (id >= 0x834 && id < 0x898) {
            func_80800000_idworldmake(arg0, id, 0xA, id - 0x4B0, arg1);
        } else if (id >= 0x898 && id < 0x8FC) {
            func_80800000_idworldmake(arg0, id, 0xF, id - 0x898, arg1);
        }
        p = (IdWorldMakeRec *)((s16 *)p + p->n + 2);
    }
}

void idworldmake_entrypoint_1(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    s16 *hdr;
    IdWorldMakeRec *p;
    s32 i;

    hdr = _glidmake_entrypoint_1(arg0);
    p = (IdWorldMakeRec *)(hdr + 1);
    for (i = 0; i < hdr[0]; i++) {
        if (arg2 == p->id) {
            if (arg1 >= 0x65 && arg1 < 0xC8) {
                func_80800000_idworldmake(arg0, p->id, 1, arg1 - 0x64, arg3);
            } else if (arg1 >= 0xC8 && arg1 < 0x12C) {
                func_80800000_idworldmake(arg0, p->id, 0, arg1 - 0xC8, arg3);
            } else if (arg1 >= 0x12C && arg1 < 0x190) {
                func_80800000_idworldmake(arg0, p->id, 3, arg1 - 0x12C, arg3);
            } else if (arg1 >= 0x190 && arg1 < 0x1F4) {
                func_80800000_idworldmake(arg0, p->id, 2, arg1 - 0x190, arg3);
            } else if (arg1 >= 0x1F4 && arg1 < 0x258) {
                func_80800000_idworldmake(arg0, p->id, 4, arg1 - 0x1F4, arg3);
            } else if (arg1 >= 0x258 && arg1 < 0x2BC) {
                func_80800000_idworldmake(arg0, p->id, 2, arg1 - 0x258, arg3);
            } else if (arg1 >= 0x320 && arg1 < 0x384) {
                func_80800000_idworldmake(arg0, p->id, 6, arg1 - 0x320, arg3);
            } else if (arg1 >= 0x384 && arg1 < 0x3E8) {
                func_80800000_idworldmake(arg0, p->id, 8, arg1 - 0x384, arg3);
            } else if (arg1 >= 0x3E8 && arg1 < 0x44C) {
                func_80800000_idworldmake(arg0, p->id, 7, arg1 - 0x3E8, arg3);
            } else if (arg1 >= 0x44C && arg1 < 0x4B0) {
                func_80800000_idworldmake(arg0, p->id, 9, arg1 - 0x44C, arg3);
            } else if (arg1 >= 0x6A4 && arg1 < 0x708) {
                func_80800000_idworldmake(arg0, p->id, 0xB, arg1 - 0x6A4, arg3);
            } else if (arg1 >= 0x708 && arg1 < 0x76C) {
                func_80800000_idworldmake(arg0, p->id, 0xC, arg1 - 0x708, arg3);
            } else if (arg1 >= 0x76C && arg1 < 0x7CF) {
                func_80800000_idworldmake(arg0, p->id, 0xD, arg1 - 0x76C, arg3);
            } else if (arg1 >= 0x2BC && arg1 < 0x320) {
                func_80800000_idworldmake(arg0, p->id, 5, arg1 - 0x2BC, arg3);
            } else if (arg1 >= 0x4B0 && arg1 < 0x6A4) {
                func_80800000_idworldmake(arg0, p->id, 0xA, arg1 - 0x4B0, arg3);
            } else if (arg1 >= 0x898 && arg1 < 0x8FC) {
                func_80800000_idworldmake(arg0, p->id, 0xF, arg1 - 0x898, arg3);
            }
        }
        p = (IdWorldMakeRec *)((s16 *)p + p->n + 2);
    }
}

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
