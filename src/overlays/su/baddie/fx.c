#include "common.h"

void *func_80104118(void);
u8 _subaddieaudioloop_entrypoint_3(u8);

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/su/baddie/fx/subaddiefx_entrypoint_0.s")

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/su/baddie/fx/subaddiefx_entrypoint_1.s")
#else
// NONMATCHING: register names (t8/t9 vs v1/t8) and the original reloads 0xE after storing it (redundant-load elimination)
void subaddiefx_entrypoint_1(u8 *arg0, u8 *arg1)
{
    u8 *v;
    u8 b;
    s16 t;

    if ((*(u32 *)arg1 & 3) == 0) {
        return;
    }
    v = func_80104118();
    b = arg1[3];
    *(u16 *)(arg1 + 4) = 0;
    *(u16 *)(arg1 + 6) = 0;
    arg1[3] = b & 0xFFFC;
    t = *(s16 *)(v + 0xE);
    v[0xD] = 0;
    *(s16 *)(v + 0xE) = t - 1;
    if (*(s16 *)(v + 0xE) == 0) {
        v[0xC] = _subaddieaudioloop_entrypoint_3(v[0xC]);
    }
}
#endif
