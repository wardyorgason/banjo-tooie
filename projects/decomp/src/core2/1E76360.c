#include "core2/1E76360.h"

typedef void (*Func_1E76360_Ret)(PlayerState *);

typedef struct {
    s16 unk0;
    u8 pad2[10];
} Struct_1E76360_S16;

typedef struct {
    s32 unk0;
    u8 pad4[8];
} Struct_1E76360_S32;

typedef struct {
    Func_1E76360_Ret (*unk0)(s32);
    u8 pad4[8];
} Struct_1E76360_Fn;

extern Struct_1E76360_S16 D_80117F32[];
extern Struct_1E76360_S32 D_80117F34[];
extern Struct_1E76360_Fn D_80117F38[];

s32 func_8009CA70(PlayerState *arg0, BanjoStateId arg1, s32 arg2) {
    return (D_80117F34[arg1].unk0 & arg2) ? 1 : 0;
}

void (*func_8009CAAC(PlayerState *arg0, BanjoStateId arg1))(PlayerState *) {
    Func_1E76360_Ret (*fn)(s32) = D_80117F38[arg1].unk0;

    if (fn != NULL) {
        return fn(0);
    }
    return NULL;
}

void (*func_8009CAF8(PlayerState *arg0, BanjoStateId arg1))(PlayerState *) {
    Func_1E76360_Ret (*fn)(s32) = D_80117F38[arg1].unk0;

    if (fn != NULL) {
        return fn(1);
    }
    return NULL;
}

void (*func_8009CB44(PlayerState *arg0, BanjoStateId arg1))(PlayerState *) {
    Func_1E76360_Ret (*fn)(s32) = D_80117F38[arg1].unk0;

    if (fn != NULL) {
        return fn(3);
    }
    return NULL;
}

void (*func_8009CB90(PlayerState *arg0, BanjoStateId arg1))(PlayerState *) {
    Func_1E76360_Ret (*fn)(s32) = D_80117F38[arg1].unk0;

    if (fn != NULL) {
        return fn(2);
    }
    return NULL;
}

s32 func_8009CBDC(PlayerState *arg0, s32 arg1) {
    return D_80117F32[arg1].unk0;
}

void func_8009CBFC(PlayerState *arg0) {
}
