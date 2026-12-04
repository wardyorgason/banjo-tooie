#include "common.h"
#include "gc/sectionDll.h"
#include "gc/statusDll.h"
#include "core2/1ECE0B0.h"

typedef struct {
    s16 unk0;
    s16 unk2;
    u8 unk4;
    u8 unk5;
} GcSection;

extern GcSection D_80800210_gcsectionDll[];
extern u8 D_8012762C;

s32 gcsectionDll_entrypoint_2(s32 arg0);
s32 gcsectionDll_entrypoint_3(s32 arg0, s32 arg1);
GcSection *func_808000F0_gcsectionDll(s32 arg0, s32 arg1);

void gcsectionDll_entrypoint_0(s32 arg0, s32 arg1) {
    s32 level;

    level = _gclevel_entrypoint_2(arg0);
    if (level >= 0xF && level < 0x20) {
        if (gcsectionDll_entrypoint_3(gcsectionDll_entrypoint_2(arg0), 0x20)) {
            func_8001A578(_gcstatusDll_entrypoint_11());
        } else if (arg0 == 0x189) {
            func_8001A578(0);
        }
        func_800F9178();
        func_800A13B0(arg0);
    }
}

void gcsectionDll_entrypoint_1(s32 arg0) {
    s32 level;

    level = D_8012762C;
    if (arg0) {
        func_800D389C();
        _glglobalsettings_entrypoint_2();
    }
    if (level > 0 && level < 0x20) {
        func_8001A63C();
    }
    func_80018634();
    func_800C0A2C();
}

GcSection *func_808000F0_gcsectionDll(s32 arg0, s32 arg1) {
    GcSection *p;

    for (p = &D_80800210_gcsectionDll[1]; p->unk0 != 0; p++) {
        if (arg0 == p->unk0) {
            return p;
        }
    }
    if (arg1) {
        return NULL;
    }
    return NULL;
}

s32 gcsectionDll_entrypoint_2(s32 arg0) {
    return func_808000F0_gcsectionDll(arg0, 0) - D_80800210_gcsectionDll;
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/gc/sectionDll/gcsectionDll_entrypoint_3.s")
#else
// NONMATCHING: zero kept in v0 instead of v1 with final move v0,v1 (registers only)
extern s16 D_80800212_gcsectionDll[][3];

s32 gcsectionDll_entrypoint_3(s32 arg0, s32 arg1) {
    s32 ret = 0;

    if (D_80800212_gcsectionDll[arg0][0] & arg1) {
        return 1;
    }
    return ret;
}
#endif

u8 gcsectionDll_entrypoint_4(s32 arg0) {
    return func_808000F0_gcsectionDll(arg0, 0)->unk4;
}

s32 gcsectionDll_entrypoint_5(s32 arg0) {
    if (func_808000F0_gcsectionDll(arg0, 1)) {
        return 1;
    } else {
        return 0;
    }
}
