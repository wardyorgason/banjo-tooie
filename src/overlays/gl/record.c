#include "common.h"
#include "core2/1EAED30.h"
#include "gc/sectionDll.h"

typedef struct {
    u8 unk0;
    u8 unk1;
    u16 unk2;
    u8 unk4;
    u8 pad5;
} GlRecordEntry;

typedef struct {
    u16 unk0;
    u8 unk2;
    u8 unk3;
} GlRecordOut;

typedef struct {
    /* 0x00 */ GlRecordEntry *unk0;
    /* 0x04 */ u32 *unk4;
    /* 0x08 */ s32 unk8;
    /* 0x0C */ s32 unkC;
    /* 0x10 */ GlRecordEntry unk10;
} GlRecordState;

extern GlRecordState D_8012D5B0;

void func_800D56C4(void *);
void func_800D5B24(void);
void glrecord_entrypoint_4(void);

s32 glrecord_entrypoint_0(GlRecordOut *arg0, s32 *arg1) {
    GlRecordEntry *entry;
    s32 ret;

    entry = &D_8012D5B0.unk0[D_8012D5B0.unk8++];
    ret = D_8012D5B0.unk8 < D_8012D5B0.unkC;
    if (!ret) {
        entry = &D_8012D5B0.unk10;
    }
    arg0->unk2 = entry->unk0;
    arg0->unk3 = entry->unk1;
    arg0->unk0 = entry->unk2;
    *arg1 = entry->unk4;
    return ret;
}

void glrecord_entrypoint_1(GlRecordEntry *arg0, u32 arg1, s32 arg2) {
    D_8012D5B0.unk0 = arg0;
    D_8012D5B0.unkC = arg1 / 6;
    D_8012D5B0.unk8 = 0;
}

s32 glrecord_entrypoint_2(void) {
    return D_8012D5B0.unk8 * 6;
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/gl/record/glrecord_entrypoint_3.s")

void glrecord_entrypoint_4(void) {
    if (D_8012D5B0.unk4 != NULL) {
        func_800D56C4(D_8012D5B0.unk4);
        D_8012D5B0.unk4 = NULL;
    }
}
