#include "common.h"

typedef struct {
    s16 cur;
    s16 max;
} Struct_1ED37B0;

extern Struct_1ED37B0 D_80135530[];
extern Struct_1ED37B0 D_80135532[];

void func_800FC660(s32);
s32 func_800F9F04(s32 arg0);
void func_800F9F2C(s32 arg0, s32 arg1);

void func_800F9EC0(s32 arg0, s32 arg1) {
    if (arg1 < 0) {
        func_800FC660(0x74);
    }
    func_800F9F2C(arg0, func_800F9F04(arg0) + arg1);
}

s32 func_800F9F04(s32 arg0) {
    return D_80135530[arg0].cur;
}

s32 func_800F9F18(s32 arg0) {
    return D_80135532[arg0].cur;
}

void func_800F9F2C(s32 arg0, s32 arg1) {
    if (arg1 < 0) {
        arg1 = 0;
    } else if (D_80135530[arg0].max < arg1) {
        arg1 = D_80135530[arg0].max;
    }
    D_80135530[arg0].cur = arg1;
}

void func_800F9F74(s32 arg0, s32 arg1) {
    D_80135532[arg0].cur = arg1;
}
