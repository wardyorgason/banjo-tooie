#include "common.h"

void func_800221B0(void *, void *);
void func_80022E20(void *, s32);
void func_80022ECC(void *, s32);
void func_80024A5C(void *, void *);
void func_80024C9C(void *, void *);
void func_80024D90(void *, f32);
void func_80024DD8(void *);

typedef struct {
    /* 0x00 */ u8 pad00[0x8];
    /* 0x08 */ f32 unk8;
} Unk80024D90B;

typedef struct {
    /* 0x00 */ u8 pad00[0x18];
    /* 0x18 */ Unk80024D90B *unk18;
    /* 0x1C */ u8 pad1C[0x8];
    /* 0x24 */ s32 unk24;
} Unk80024D90;

#pragma GLOBAL_ASM("asm/nonmatchings/core1/1E39CE0/func_800221B0.s")

#pragma GLOBAL_ASM("asm/nonmatchings/core1/1E39CE0/func_8002241C.s")

#pragma GLOBAL_ASM("asm/nonmatchings/core1/1E39CE0/func_80022D1C.s")

#pragma GLOBAL_ASM("asm/nonmatchings/core1/1E39CE0/func_80022E20.s")

#pragma GLOBAL_ASM("asm/nonmatchings/core1/1E39CE0/func_80022ECC.s")

#pragma GLOBAL_ASM("asm/nonmatchings/core1/1E39CE0/func_80023008.s")

#pragma GLOBAL_ASM("asm/nonmatchings/core1/1E39CE0/func_80024A5C.s")

typedef struct {
    /* 0x00 */ u32 unk0;
    /* 0x04 */ u32 unk4;
    /* 0x08 */ s32 unk8;
} Unk80024C9C;

extern void func_80020E40(void *, void *);

#pragma GLOBAL_ASM("asm/nonmatchings/core1/1E39CE0/func_80024C9C.s")

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core1/1E39CE0/func_80024D90.s")
#else
// NONMATCHING: unoptimised original stores the f32 arg to its home slot and reloads it, loads unk18 twice, and ends both branches with a dead b;nop
void func_80024D90(void *arg0, f32 arg1) {
    Unk80024D90 *a = (Unk80024D90 *)arg0;
    s32 v;

    if (a->unk18 != 0) {
        v = (s32)(arg1 * a->unk18->unk8);
    } else {
        v = 0x1E8;
    }
    a->unk24 = v;
}
#endif

typedef struct {
    /* 0x00 */ u8 pad00[0x18];
    /* 0x18 */ void *unk18;
    /* 0x1C */ u8 pad1C[0x8];
    /* 0x24 */ u32 unk24;
    /* 0x28 */ u8 pad28[0x4];
    /* 0x2C */ s32 unk2C;
} Unk80024DD8;

typedef struct {
    /* 0x00 */ s16 unk0;
} Unk80024DD8C;

extern s32 func_8002ABE0(void *, s32 *);
extern void func_80026500(void *, Unk80024DD8C *, u32, s32);

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core1/1E39CE0/func_80024DD8.s")
#else
// NONMATCHING: unoptimised original spills every arg to its home slot and reloads it, dead b;nop after each branch, nop delay slot
void func_80024DD8(void *arg0) {
    Unk80024DD8 *a = (Unk80024DD8 *)arg0;
    s32 sp1C;
    Unk80024DD8C sp20;

    if (a->unk2C == 1 && a->unk18 != 0) {
        if (func_8002ABE0(a->unk18, &sp1C) == 0) {
            return;
        }
        sp20.unk0 = 0;
        func_80026500((u8 *)arg0 + 0x48, &sp20, a->unk24 * sp1C, 0);
    }
}
#endif

#pragma GLOBAL_ASM("asm/nonmatchings/core1/1E39CE0/func_80024E70.s")

void func_80024E80(void) {
}
