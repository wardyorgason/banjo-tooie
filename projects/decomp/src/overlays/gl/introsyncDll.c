#include "common.h"

typedef struct {
    u32 unk0;
    s32 unk4;
    f32 unk8;
    f32 unkC;
    u8 unk10;
} IntroSyncState;

typedef struct {
    u8 pad0[0x43C];
    IntroSyncState unk43C;
} UNKD_80127194;

typedef struct {
    s32 unk0;
    s32 unk4;
} IntroSyncKey;

typedef struct {
    s32 unk0;
    f32 unk4;
} IntroSyncSpeed;

extern UNKD_80127194 D_80127194;
extern IntroSyncKey D_808004A0_glintrosyncDll[];
extern IntroSyncSpeed D_808004F8_glintrosyncDll[];

u32 osGetCount(void);
s32 func_800C954C();
f32 func_800D9004();
f32 time_getDelta(void);
s32 _gcsectionDll_entrypoint_4();

s32 func_80800000_glintrosyncDll(s32 arg0) {
    s32 i;

    for (i = 0; i < 11; i++) {
        if (arg0 == D_808004A0_glintrosyncDll[i].unk0) {
            return i;
        }
    }
    return -1;
}

u32 func_808000BC_glintrosyncDll(s32 arg0) {
    u32 now;

    now = osGetCount();
    if (now >= D_80127194.unk43C.unk0) {
        arg0 = now - D_80127194.unk43C.unk0;
    } else {
        arg0 = now - D_80127194.unk43C.unk0;
    }
    return arg0 * 0.021333333f;
}

void glintrosyncDll_entrypoint_0(s32 arg0) {
    D_80127194.unk43C.unk0 = osGetCount();
    D_80127194.unk43C.unk4 = func_80800000_glintrosyncDll(arg0);
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/gl/introsyncDll/glintrosyncDll_entrypoint_1.s")
#else
// NONMATCHING: base register is D_80127194 with 0x440/0x444 displacements instead of D_80127194+0x43C with 4/8, and .rodata instead of the R_80800484/R_80800488 labels
typedef struct {
    f32 unk0;
    f32 unk4;
} IntroSyncTime;

extern IntroSyncTime D_808004A4_glintrosyncDll[];

void glintrosyncDll_entrypoint_1(void)
{
    s32 idx;
    f32 d;
    u32 n;

    idx = D_80127194.unk43C.unk4;
    if (idx < 0) {
        return;
    }
    d = D_808004A4_glintrosyncDll[idx].unk0 - D_80127194.unk43C.unk8;
    d = d * 1000000.0f;
    if (d < 0.0f) {
        n = 0;
    } else {
        n = (u32)d;
    }
    while (func_808000BC_glintrosyncDll(D_80127194.unk43C.unk0) < n) {
    }
    D_80127194.unk43C.unk8 += (f32)func_808000BC_glintrosyncDll(D_80127194.unk43C.unk0) / 1000000.0f;
}
#endif

void glintrosyncDll_entrypoint_2(f32 arg0) {
    D_80127194.unk43C.unk8 = arg0;
}

f32 glintrosyncDll_entrypoint_3(void) {
    return D_80127194.unk43C.unk8;
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/gl/introsyncDll/glintrosyncDll_entrypoint_4.s")
#else
// NONMATCHING: base register is D_80127194 with 0x444/0x448 displacements instead of D_80127194+0x43C with 8/0xC, and .rodata instead of the R_8080048C/R_80800490 labels
void glintrosyncDll_entrypoint_4(f32 arg0) {
    if (D_80127194.unk43C.unk8 < 364.5f) {
        if (364.5f <= D_80127194.unk43C.unk8 + arg0) {
            D_80127194.unk43C.unkC = 0.86f;
        }
    }
    D_80127194.unk43C.unk8 += arg0;
}
#endif

f32 glintrosyncDll_entrypoint_5(void) {
    if (func_800C954C()) {
        return time_getDelta() * D_80127194.unk43C.unkC;
    } else {
        return func_800D9004() * D_80127194.unk43C.unkC;
    }
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/gl/introsyncDll/glintrosyncDll_entrypoint_6.s")
#else
// NONMATCHING: base register is D_80127194 with displacement 1100/1096 instead of D_80127194+0x43C with 0x10/0xC, and the two loop-bound addius are scheduled in the other order
void glintrosyncDll_entrypoint_6(s32 arg0) {
    IntroSyncSpeed *p;
    IntroSyncSpeed *end;

    if (_gcsectionDll_entrypoint_4() == 0xD) {
        D_80127194.unk43C.unk10 = 1;
    } else {
        D_80127194.unk43C.unk10 = 0;
    }
    D_80127194.unk43C.unkC = 1.0f;
    if (D_80127194.unk43C.unk10) {
        p = D_808004F8_glintrosyncDll;
        end = p + 27;
        for (; p != end; p++) {
            if (p->unk0 == arg0) {
                D_80127194.unk43C.unkC = p->unk4;
                break;
            }
        }
    }
}
#endif
