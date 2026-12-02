#include "common.h"
#include "core1/1E34F80.h"

extern s32 D_8007D160;

s32 func_8001D340(s32 arg0, s32 arg1, s32 arg2) {
    if (D_8007D160 & 1) {
        func_8001DA00(arg1, arg2);
    }
    return 1;
}


extern s32 _Printf(void *, s32, const char *, char *);
void func_8001D9CC(u16 arg0, u16 arg1);

void func_8001D37C(const char *fmt, ...) {
    char *ap;

    D_8007D160 = 1;
    ap = (char *)(((s32)&fmt + 4 + 3) & ~3);
    _Printf(func_8001D340, 0, fmt, ap);
}

void func_8001D3D8(s16 x, s16 y, const char *fmt, ...) {
    char *ap;

    D_8007D160 = 1;
    func_8001D9CC(x, y);
    ap = (char *)(((s32)&fmt + 4 + 3) & ~3);
    _Printf(func_8001D340, 0, fmt, ap);
}
