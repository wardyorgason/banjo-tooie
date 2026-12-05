#include "common.h"

extern void func_80020AD0(s32 arg0);

extern u8 *D_800411DC;
extern void func_80026500(void *arg0, void *arg1, s32 arg2, s32 arg3);
extern f32 func_80027170(s32 arg0);

typedef struct {
    /* 0x00 */ s16 unk0;
    /* 0x04 */ void *unk4;
    /* 0x08 */ f32 unk8;
} Unk80020128;

typedef struct {
    /* 0x00 */ s16 unk0;
    /* 0x04 */ void *unk4;
} Unk80020A60;

#pragma GLOBAL_ASM("asm/nonmatchings/core1/1E36640/func_8001EB10.s")

#pragma GLOBAL_ASM("asm/nonmatchings/core1/1E36640/func_8001ED68.s")

#pragma GLOBAL_ASM("asm/nonmatchings/core1/1E36640/func_8001EE34.s")

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core1/1E36640/func_800200B8.s")
#else
// NONMATCHING: original (unoptimised-style core1) spills a0 and reloads it before every use; 24-byte frame, nop delay slots, dead b before the epilogue
extern void func_80026FF0(void *arg0);
extern void func_80027090(void *arg0);
extern void func_800205D0(void *arg0);
extern void func_800201A4(void *arg0, void *arg1, s32 arg2);

void func_800200B8(void *arg0) {
    if (*(u8 *)((u8 *)arg0 + 0x44) & 4) {
        func_80026FF0((u8 *)arg0 + 0xC);
        func_80027090((u8 *)arg0 + 0xC);
    }
    func_800205D0(arg0);
    func_800201A4(D_800411DC + 0x14, arg0, 0xFFFF);
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core1/1E36640/func_80020128.s")
#else
// NONMATCHING: original (unoptimised-style core1) homes a0 to sp+0x30 and reloads it, 0x30 frame, nop delay slots
void func_80020128(u8 *arg0) {
    Unk80020128 sp1C;

    sp1C.unk8 = func_80027170(*(s8 *)(*(u8 **)(arg0 + 8) + 0x15)) * *(f32 *)(arg0 + 0x2C);
    sp1C.unk0 = 0x10;
    sp1C.unk4 = arg0;
    func_80026500(D_800411DC + 0x14, &sp1C, 0x8235, 0);
}
#endif

#pragma GLOBAL_ASM("asm/nonmatchings/core1/1E36640/func_800201A4.s")

#pragma GLOBAL_ASM("asm/nonmatchings/core1/1E36640/func_80020298.s")

#pragma GLOBAL_ASM("asm/nonmatchings/core1/1E36640/func_8002039C.s")

#pragma GLOBAL_ASM("asm/nonmatchings/core1/1E36640/func_800205D0.s")

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core1/1E36640/func_80020738.s")
#else
// NONMATCHING: original (unoptimised-style core1) sign-extends the byte with sll/sra before the sb and leaves a nop delay slot
void func_80020738(void *arg0, u8 arg1) {
    if (arg0 != 0) {
        *(s8 *)((u8 *)arg0 + 0x40) = (s16)arg1;
    }
}
#endif

void func_80020758(void) {
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core1/1E36640/func_80020760.s")
#else
// NONMATCHING: original (unoptimised-style core1) has a nop delay slot, a dead `b; nop` and a third epilogue
s32 func_80020760(s32 arg0) {
    if (arg0 != 0) {
        return ((u8 *)arg0)[0x45];
    }
    return 0;
}
#endif

void func_80020788(void) {
}

#pragma GLOBAL_ASM("asm/nonmatchings/core1/1E36640/func_80020790.s")

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core1/1E36640/func_80020A60.s")
#else
// NONMATCHING: original (unoptimised-style core1) homes a0 to sp+0x28 and reloads it, 0x28 frame, nop delay slots,
// dead `b; nop` tail; it clears bit 4 with `li at,-17; and` where mine uses `andi 0xffef` (same mask on the same byte)
void func_80020A60(u8 *arg0) {
    Unk80020A60 sp18;

    sp18.unk0 = 0x400;
    sp18.unk4 = arg0;
    if (arg0 != 0) {
        *(u8 *)(arg0 + 0x44) &= ~0x10;
        func_80026500(D_800411DC + 0x14, &sp18, 0, 0);
    }
}
#endif

#pragma GLOBAL_ASM("asm/nonmatchings/core1/1E36640/func_80020AD0.s")

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core1/1E36640/func_80020B90.s")
#else
// NONMATCHING: original (unoptimised-style core1) has a dead `b .L80020BA8; nop` before the epilogue
void func_80020B90(void) {
    func_80020AD0(1);
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core1/1E36640/func_80020BB8.s")
#else
// NONMATCHING: original (unoptimised-style core1) has a dead `b .L80020BD0; nop` before the epilogue
void func_80020BB8(void) {
    func_80020AD0(0x11);
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core1/1E36640/func_80020BE0.s")
#else
// NONMATCHING: original (unoptimised-style core1) has a dead `b .L80020BF8; nop` before the epilogue
void func_80020BE0(void) {
    func_80020AD0(3);
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core1/1E36640/func_80020C08.s")
#else
// NONMATCHING: original (unoptimised-style core1) spills all args and reloads them to build the struct and for the test; dead b before the epilogue
typedef struct {
    /* 0x00 */ s16 unk0;
    /* 0x04 */ void *unk4;
    /* 0x08 */ void *unk8;
} Unk80020C08;

void func_80020C08(void *arg0, s16 arg1, void *arg2) {
    Unk80020C08 sp18;

    sp18.unk0 = arg1;
    sp18.unk4 = arg0;
    sp18.unk8 = arg2;
    if (arg0 != 0) {
        func_80026500(D_800411DC + 0x14, &sp18, 0, 0);
    }
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core1/1E36640/func_80020C74.s")
#else
// NONMATCHING: original (unoptimised-style core1) schedules `andi a0,a0,0xff` after the global load; temp registers differ
extern u16 *D_8007EA24;

u16 func_80020C74(s32 arg0) {
    arg0 &= 0xFF;
    return D_8007EA24[arg0];
}
#endif

void func_80020C90(void) {
}

void func_80020C98(void) {
}

#pragma GLOBAL_ASM("asm/nonmatchings/core1/1E36640/func_80020CA0.s")

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core1/1E36640/func_80020D80.s")
#else
// NONMATCHING: original (unoptimised-style core1) spills args, reloads D_800411F0 with its own lui, nop delay slots, dead b before the epilogue
extern void *D_800411F0;
extern void *D_800411F4;
extern void func_80020F70(void *arg0);

void func_80020D80(void *arg0, void *arg1) {
    if (D_800411F0 == 0) {
        D_800411F0 = arg0;
        if (D_800411F4 == 0) {
            D_800411F4 = D_800411F0;
            func_80020F70(arg1);
        }
    }
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core1/1E36640/func_80020DEC.s")
#else
// NONMATCHING: original (unoptimised-style core1) builds the frame first, spills the unused arg, nop delay slots, dead b before the epilogue
extern void *D_800411F0;
extern void *D_800411F4;
extern void func_80027200(void);

void func_80020DEC(s32 arg0) {
    if (D_800411F0 != 0) {
        func_80027200();
        D_800411F0 = 0;
        D_800411F4 = 0;
    }
}
#endif
