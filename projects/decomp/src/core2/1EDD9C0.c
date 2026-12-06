#include "core2/1EDD9C0.h"

typedef struct {
    void *unk0;
    s32 unk4;
} Struct_80135AB0;

typedef struct {
    u8 pad0[0x14];
} Struct_80136D88;

extern Struct_80135AB0 D_80135AB0;
extern u8 D_80135AB8[];
extern u8 D_80136BC0[];
extern u8 D_80136BE8[];
extern u8 D_80124400[];
extern u8 D_80136BF8[];
extern u8 D_80136D10[];
extern Struct_80136D88 D_80136D88[];

void func_800DFAD0(void *);

s32 func_801040D0(void) {
    D_80135AB0.unk0 = D_80135AB8;
    D_80135AB0.unk4 = 0x6D;
    func_800DFAD0(&D_80135AB0);
    return (s32)&D_80135AB0;
}

void *func_8010410C(void) {
    return D_80136BC0;
}

void *func_80104118(void) {
    return D_80136BE8;
}

void *func_80104124(void) {
    return D_80124400;
}

s32 func_80104130(void) {
    return (s32)D_80136BF8;
}

void *func_8010413C(void) {
    return D_80136D10;
}

Struct_80136D88 *func_80104148(s32 arg0) {
    return &D_80136D88[arg0];
}
