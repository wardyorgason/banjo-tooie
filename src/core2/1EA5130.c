#include "common.h"

typedef struct {
    s16 unk0;
    s32 unk4;
} Struct_8012AE70;

extern Struct_8012AE70 D_8012AE70;
extern s32 D_8012AE74;

void func_800CB840(s32 arg0, s32 arg1) {
    D_8012AE70.unk0 = arg0;
    D_8012AE70.unk4 = arg1;
}

s32 func_800CB854(s32 *arg0) {
    if (arg0 != NULL) {
        *arg0 = D_8012AE74;
    }
    return D_8012AE70.unk0;
}

void func_800CB870(void) {
    D_8012AE70.unk0 = 0;
    D_8012AE70.unk4 = 0;
}
