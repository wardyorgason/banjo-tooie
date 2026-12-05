#include "common.h"

extern void func_80020AD0(u8 arg0);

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

/* node of the D_800411D0 / D_800411D4 / D_800411D8 lists */
typedef struct {
    /* 0x00 */ s16 unk0;
    /* 0x02 */ u8 pad2[0x02];
    /* 0x04 */ u8 *unk4;
    /* 0x08 */ s32 unk8;
} Unk800411D0Msg;

typedef struct Unk800411D0Node {
    /* 0x00 */ struct Unk800411D0Node *unk0;
    /* 0x04 */ struct Unk800411D0Node *unk4;
    union {
        /* 0x08 */ s32 size;
        /* 0x08 */ void *ptr;
    } unk8;
    /* 0x0C */ u16 unkC;
    /* 0x0E */ u8 padE[0x02];
    /* 0x10 */ void *unk10;
    /* 0x14 */ s32 unk14;
    /* 0x18 */ u8 pad18[0x0C];
    /* 0x24 */ s16 unk24;
    /* 0x26 */ u8 pad26[0x02];
    /* 0x28 */ f32 unk28;
    /* 0x2C */ f32 unk2C;
    /* 0x30 */ struct Unk800411D0Node *unk30;
    /* 0x34 */ s32 unk34;
    /* 0x38 */ s16 unk38;
    /* 0x3A */ s16 unk3A;
    /* 0x3C */ s32 unk3C;
    /* 0x40 */ u8 unk40;
    /* 0x41 */ u8 unk41;
    /* 0x42 */ u8 unk42;
    /* 0x43 */ u8 unk43;
    /* 0x44 */ u8 unk44;
    /* 0x45 */ u8 unk45;
    /* 0x46 */ u8 pad46[0x02];
    /* 0x48 */ s32 unk48;
    /* 0x4C */ s32 unk4C;
    /* 0x50 */ s32 unk50;
} Unk800411D0Node;

/* game object the list nodes belong to */
typedef struct Unk800411D0Obj {
    /* 0x00 */ u8 pad0[0x04];
    /* 0x04 */ s32 unk4;
    /* 0x08 */ Unk800411D0Node *unk8;
    /* 0x0C */ u8 padC[0x07];
    /* 0x13 */ u8 unk13;
    /* 0x14 */ u8 unk14;
    /* 0x15 */ u8 unk15;
    /* 0x16 */ u8 pad16[0x12];
    /* 0x28 */ s16 unk28;
    /* 0x2A */ u8 pad2A[0x1E];
    /* 0x48 */ s32 unk48;
    /* 0x4C */ s32 unk4C;
    /* 0x50 */ s32 unk50;
} Unk800411D0Obj;

extern u32 osSetIntMask(u32 arg0);
extern s32 func_8002645C(void *arg0, void *arg1);
extern void func_80020E74(void *arg0);
extern void func_80020E40(void *arg0, void *arg1);
extern void func_800E9070(void *arg0, s32 arg1);
extern void func_800E90A4(void *arg0, s32 arg1);
extern void func_8001EE34(void *arg0);
extern Unk800411D0Node *D_800411D0;
extern Unk800411D0Node *D_800411D4;
extern Unk800411D0Node *D_800411D8;
extern s16 D_800411E0;
extern u16 *D_8007EA24;

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core1/1E36640/func_8001EB10.s")
#else
// NONMATCHING: -O0 original homes a0 (0x40(sp)), the loop counter (0x3C(sp)) and the node (0x24/0x38(sp)) and
// reloads them at each use; frame 0x40 with msg at sp+0x28, nop delay slots, dead `b; nop` before the epilogue.
// Same stores (same offsets/widths, each on the same side of every call), constants, loops (sltiu/sltu
// unsigned bounds) and call order.

/* argument block of func_8001EB10 (D_8012C800 in core2/1EB5C70.c) */
typedef struct {
    /* 0x00 */ u32 unk0;
    /* 0x04 */ s32 unk4;
    /* 0x08 */ s32 unk8;
    /* 0x0C */ void *unkC;
    /* 0x10 */ u16 unk10;
} Unk8001EB10Args;

extern void *func_80020EE4(s32 arg0, s32 arg1, void *arg2, s32 arg3, s32 arg4);
extern void func_800263C0(void *arg0, void *arg1, s32 arg2);
extern void func_800267F0(void *arg0);
extern s32 func_8001ED68(Unk800411D0Obj *arg0);

void func_8001EB10(Unk8001EB10Args *arg0) {
    Unk800411D0Node *node;
    Unk80020A60 msg;
    u32 i;

    *(s32 *)(D_800411DC + 0x44) = arg0->unk8;
    *(s32 *)(D_800411DC + 0x3C) = 0;
    *(s32 *)(D_800411DC + 0x48) = 0x3E80;
    node = func_80020EE4(0, 0, arg0->unkC, 1, arg0->unk0 * 0x48);
    *(Unk800411D0Node **)(D_800411DC + 0x40) = node;
    func_800263C0(D_800411DC + 0x14, func_80020EE4(0, 0, arg0->unkC, 1, arg0->unk4 * 0x1C), arg0->unk4);
    D_800411D8 = *(Unk800411D0Node **)(D_800411DC + 0x40);
    for (i = 1; i < arg0->unk0; i++) {
        node = *(Unk800411D0Node **)(D_800411DC + 0x40);
        func_80020E40((u8 *)node + i * 0x48, (u8 *)node + i * 0x48 - 0x48);
    }
    D_8007EA24 = func_80020EE4(0, 0, arg0->unkC, 2, arg0->unk10);
    for (i = 0; i < arg0->unk10; i++) {
        D_8007EA24[i] = 0x7FFF;
    }
    *(s32 *)D_800411DC = 0;
    *(void **)(D_800411DC + 0x8) = (void *)func_8001ED68;
    *(u8 **)(D_800411DC + 0x4) = D_800411DC;
    func_800267F0(D_800411DC);
    msg.unk0 = 0x20;
    func_80026500(D_800411DC + 0x14, &msg, *(s32 *)(D_800411DC + 0x48), 1);
    *(s32 *)(D_800411DC + 0x4C) = func_8002645C(D_800411DC + 0x14, D_800411DC + 0x28);
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core1/1E36640/func_8001ED68.s")
#else
// NONMATCHING: -O0 original homes a0 and reloads it at each use, has nop delay slots and dead `b; nop` tails.
// Same offsets (0x28, message at 0x14+0x1C, 0x48, 0x4C, 0x50), widths (lh 0x28, sh 0x20 to the message),
// add, loop test (== 0) and call order (func_80026500 / func_8001EE34 / func_8002645C).
s32 func_8001ED68(Unk800411D0Obj *arg0) {
    Unk80020A60 msg;

    do {
        if (arg0->unk28 == 0x20) {
            msg.unk0 = 0x20;
            func_80026500((u8 *)arg0 + 0x14, &msg, arg0->unk48, 1);
        } else {
            func_8001EE34((u8 *)arg0 + 0x28);
        }
        arg0->unk4C = func_8002645C((u8 *)arg0 + 0x14, (u8 *)arg0 + 0x28);
    } while (arg0->unk4C == 0);
    arg0->unk50 += arg0->unk4C;
    return arg0->unk4C;
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core1/1E36640/func_8001EE34.s")
#else
// NONMATCHING: -O0 original homes every argument and local on the stack and reloads them at each use, leaves
// nop delay slots, dead `b; nop` tails and the 16-entry jtbl_80041940 dispatch (kept here as a plain switch).
// Same loads (lhu 0x0, lw 0x4/0x8, lh 0x38/0x3A, lbu 0x40..0x45, lbu 0xC/0xD/0xD4/0xD5 and 0x12/0x13 of the
// payload), stores (sh 0x24/0x38/0x3A, sb 0x41/0x42/0x43, sw 0x30/0x34/0x3C, ori 1/4/0x10), constants
// (0x3E8, 0x3E9, 0x3F01, 0x7FFF, 0x8235, 0x2D1, 0x80/0x7F clamps) and the call order.

typedef struct {
    /* 0x00 */ s32 unk0;
    /* 0x04 */ s32 unk4;
    /* 0x08 */ s32 unk8;
    /* 0x0C */ u8 unkC;
    /* 0x0D */ u8 unkD;
    /* 0x0E */ u8 padE[0x04];
    /* 0x12 */ u8 unk12;
    /* 0x13 */ u8 unk13;
    /* 0x14 */ u8 pad14[0xC0];
    /* 0xD4 */ u8 unkD4;
    /* 0xD5 */ u8 unkD5;
} Unk8001EE34Info;

/* queue message; unk8 is a pointer, a byte count or an f32 depending on the type */
typedef struct {
    /* 0x00 */ u16 unk0;
    /* 0x02 */ u16 pad2;
    /* 0x04 */ Unk800411D0Node *unk4;
    /* 0x08 */ void *unk8;
} Unk8001EE34Msg;

/* volume/pitch source handed to func_800268D0 (same shape as Unk1E3DEF0Src) */
typedef struct {
    /* 0x00 */ s16 unk0;
    /* 0x02 */ s16 unk2;
    /* 0x04 */ u8 unk4;
} Unk8001EE34Src;

extern s32 func_800268D0(void *arg0, Unk8001EE34Src *arg1);
extern void func_80026BE0(void *arg0, s16 arg1, void *arg2);
extern void func_80026CB0(void *arg0, void *arg1, f32 arg2, s16 arg3, u8 arg4, u8 arg5, u8 arg6, f32 arg7, u8 arg8, s32 arg9);
extern void func_80026DE0(void *arg0, u8 arg1);
extern void func_80026E90(void *arg0, f32 arg1);
extern void func_80026F40(void *arg0, u8 arg1);
extern s32 func_80020298(s16 *arg0, s16 *arg1);
extern void func_800200B8(void *arg0);
extern void func_800201A4(void *arg0, void *arg1, u16 arg2);
extern void func_80020128(u8 *arg0);
extern void *func_80020790(s16 arg0, u16 arg1, u8 arg2, f32 arg3, u8 arg4, s32 arg5, s32 arg6);
extern void *D_800411F4;

/* volume table sample for the payload band at info->unk12 & 0x1F (signed halfword) */
#define EE34_SAMPLE(i) (*(s16 *)&D_8007EA24[(*(u8 *)((u8 *)(i) + 0x12)) & 0x1F])
/* current note length: (unk3A * unk38 * info->unkD5 / 0x3F01 * sample) / 0x7FFF */
#define EE34_SCALE(n, i) ((s32)((u32)(s32)(n)->unk3A * (u32)(s32)(n)->unk38 * (u32)*(u8 *)((u8 *)(i) + 0xD5) / 0x3F01 * (u32)EE34_SAMPLE(i) / 0x7FFF))

void func_8001EE34(void *arg0p) {
    Unk8001EE34Msg *arg0;
    Unk800411D0Node *cur;
    Unk800411D0Node *next;
    Unk800411D0Node *node;
    Unk8001EE34Info *info;
    u16 type;
    s32 len;
    s32 flag;
    s32 typeMask;
    s32 cond;
    s32 delta;
    s32 pitch;
    s32 t;
    s16 c0;
    s16 c1;
    s16 snd40;
    s16 snd43;
    u8 vol;
    u8 pan;
    Unk8001EE34Msg msg3;
    Unk80020A60 msg;
    Unk8001EE34Src src;

    arg0 = arg0p;
    flag = 1;
    len = 0;
    cur = NULL;
    next = NULL;
    for (;;) {
        if (next != NULL) {
            msg3.unk0 = arg0->unk0;
            msg3.unk4 = cur;
            msg3.unk8 = arg0->unk8;
            arg0 = &msg3;
        }
        cur = arg0->unk4;
        info = cur->unk8.ptr;
        if (info == NULL) {
            func_80020298(&c0, &c1);
            return;
        }
        next = cur->unk0;
        type = arg0->unk0;
        switch (type) {
        case 0x1:
            if (cur->unk45 != 5 && cur->unk45 != 4) {
                return;
            }
            snd43 = cur->unk43;
            snd40 = cur->unk40;
            cond = !((s32)D_800411E0 < *(s32 *)(D_800411DC + 0x44));
            src.unk0 = snd40;
            src.unk2 = snd43;
            src.unk4 = 0;
            if (cond == 0 || (cur->unk44 & 0x10) != 0) {
                len = func_800268D0((u8 *)cur + 0xC, &src);
            }
            if (len == 0) {
                if ((cur->unk44 & 0x12) != 0 || cur->unk34 > 0) {
                    cur->unk45 = 4;
                    cur->unk34 = cur->unk34 - 1;
                    func_80026500(D_800411DC + 0x14, arg0, 0x8235, 0);
                } else if (cond != 0) {
                    node = D_800411D4;
                    for (;;) {
                        if ((node->unk44 & 0x12) == 0 && (node->unk44 & 0x4) != 0 && node->unk45 != 3) {
                            cond = 0;
                            msg.unk0 = 0x80;
                            msg.unk4 = node;
                            node->unk45 = 3;
                            func_80026500(D_800411DC + 0x14, &msg, 0x3E8, 0);
                            func_80026BE0((u8 *)node + 0xC, 0, (void *)0x3E8);
                        }
                        node = node->unk4;
                        if (cond == 0 || node == NULL) {
                            break;
                        }
                    }
                    if (cond == 0) {
                        cur->unk34 = 2;
                        func_80026500(D_800411DC + 0x14, arg0, 0x3E9, 0);
                    } else {
                        func_800200B8(cur);
                    }
                } else {
                    func_800200B8(cur);
                }
                return;
            } else {
                cur->unk44 |= 4;
                cur->unk3A = info->unkC;
                cur->unk43 = snd43;
                delta = (s32)((f32)info->unk0 / cur->unk2C / cur->unk28);
                cur->unk3C = *(s32 *)(D_800411DC + 0x50) + delta;
                if (EE34_SCALE(cur, info) <= 0) {
                    pitch = 0;
                } else {
                    pitch = EE34_SCALE(cur, info) - 1;
                }
                t = cur->unk41 + info->unkD4 - 0x40;
                t = (t > 0) ? t : 0;
                vol = (t < 0x7F) ? t : 0x7F;
                t = (cur->unk42 & 0x7F) + ((info->unk13 & 0xF) << 3);
                t = (t >= 0) ? t : 0;
                pan = ((t < 0x80) ? t : 0x7F) | (cur->unk42 & 0x80);
                func_80026CB0((u8 *)cur + 0xC, (u8 *)info + 0x18, cur->unk2C * cur->unk28, pitch, vol, pan, 0, 0.0f, 0, delta);
                cur->unk45 = 1;
                D_800411E0 = D_800411E0 + 1;
                if ((cur->unk44 & 2) == 0) {
                    if (delta == 0) {
                        cur->unk3A = info->unkD;
                        if (EE34_SCALE(cur, info) <= 0) {
                            pitch = 0;
                        } else {
                            pitch = EE34_SCALE(cur, info) - 1;
                        }
                        delta = (s32)((f32)info->unk4 / cur->unk28 / cur->unk2C);
                        cur->unk3C = *(s32 *)(D_800411DC + 0x50) + delta;
                        func_80026BE0((u8 *)cur + 0xC, pitch, (void *)delta);
                        msg.unk0 = 2;
                        msg.unk4 = cur;
                        func_80026500(D_800411DC + 0x14, &msg, delta, 0);
                        if (cur->unk44 & 0x20) {
                            func_80020128((u8 *)cur);
                        }
                    } else {
                        msg.unk0 = 0x40;
                        msg.unk4 = cur;
                        delta = (s32)((f32)info->unk0 / cur->unk2C / cur->unk28);
                        func_80026500(D_800411DC + 0x14, &msg, delta, 0);
                    }
                }
            }
            break;
        case 0x2:
        case 0x400:
        case 0x1000:
            if (type == 0x1000 && (cur->unk44 & 2) != 0) {
                break;
            }
            if (cur->unk45 == 1) {
                func_800201A4(D_800411DC + 0x14, cur, 0x40);
                delta = (s32)((f32)info->unk8 / cur->unk28 / cur->unk2C);
                func_80026BE0((u8 *)cur + 0xC, 0, (void *)delta);
                if (delta != 0) {
                    msg.unk0 = 0x80;
                    msg.unk4 = cur;
                    func_80026500(D_800411DC + 0x14, &msg, delta, 0);
                    cur->unk45 = 2;
                } else {
                    func_800200B8(cur);
                }
            } else if (cur->unk45 == 4 || cur->unk45 == 5) {
                func_800200B8(cur);
            }
            if (type == 0x2) {
                arg0->unk0 = 0x1000;
            }
            break;
        case 0x4:
            cur->unk41 = *(s32 *)&arg0->unk8;
            if (cur->unk45 != 1) {
                break;
            }
            t = cur->unk41 + info->unkD4 - 0x40;
            t = (t > 0) ? t : 0;
            vol = (t < 0x7F) ? t : 0x7F;
            func_80026DE0((u8 *)cur + 0xC, vol);
            break;
        case 0x10:
            cur->unk2C = *(f32 *)&arg0->unk8;
            if (cur->unk45 != 1) {
                break;
            }
            func_80026E90((u8 *)cur + 0xC, cur->unk2C * cur->unk28);
            if (cur->unk44 & 0x20) {
                func_80020128((u8 *)cur);
            }
            break;
        case 0x100:
            cur->unk42 = *(s32 *)&arg0->unk8;
            if (cur->unk45 != 1) {
                break;
            }
            t = (cur->unk42 & 0x7F) + ((info->unk13 & 0xF) << 3);
            t = (t >= 0) ? t : 0;
            pan = ((t < 0x80) ? t : 0x7F) | (cur->unk42 & 0x80);
            func_80026F40((u8 *)cur + 0xC, pan);
            break;
        case 0x2000:
            cur->unk43 = *(s32 *)&arg0->unk8;
            if ((s32)cur->unk43 >= *(s32 *)((u8 *)D_800411F4 + 0x3C)) {
                cur->unk43 = 0;
            }
            if (cur->unk45 == 1) {
                cur->unk24 = cur->unk43;
            }
            break;
        case 0x8:
            cur->unk38 = *(s32 *)&arg0->unk8;
            if (cur->unk45 != 1) {
                break;
            }
            if (EE34_SCALE(cur, info) <= 0) {
                pitch = 0;
            } else {
                pitch = EE34_SCALE(cur, info) - 1;
            }
            delta = cur->unk3C - *(s32 *)(D_800411DC + 0x50);
            if (delta < 0x3E8) {
                delta = 0x3E8;
            }
            func_80026BE0((u8 *)cur + 0xC, pitch, (void *)delta);
            break;
        case 0x800:
            if (cur->unk45 != 1) {
                break;
            }
            delta = (s32)((f32)info->unk8 / cur->unk28 / cur->unk2C);
            if (EE34_SCALE(cur, info) <= 0) {
                pitch = 0;
            } else {
                pitch = EE34_SCALE(cur, info) - 1;
            }
            func_80026BE0((u8 *)cur + 0xC, pitch, (void *)delta);
            break;
        case 0x40:
            if (cur->unk44 & 2) {
                break;
            }
            cur->unk3A = info->unkD;
            if (EE34_SCALE(cur, info) <= 0) {
                pitch = 0;
            } else {
                pitch = EE34_SCALE(cur, info) - 1;
            }
            delta = (s32)((f32)info->unk4 / cur->unk28 / cur->unk2C);
            cur->unk3C = *(s32 *)(D_800411DC + 0x50) + delta;
            func_80026BE0((u8 *)cur + 0xC, pitch, (void *)delta);
            msg.unk0 = 2;
            msg.unk4 = cur;
            func_80026500(D_800411DC + 0x14, &msg, delta, 0);
            if (cur->unk44 & 0x20) {
                func_80020128((u8 *)cur);
            }
            break;
        case 0x80:
            func_800200B8(cur);
            break;
        case 0x200:
            if (cur->unk44 & 0x10) {
                func_80020790(*(s32 *)&arg0->unk8, cur->unk38, cur->unk41, cur->unk2C, cur->unk42, cur->unk43, (s32)cur->unk30);
            }
            break;
        default:
            break;
        }
        typeMask = arg0->unk0 & 0x2D1;
        /* the original stores next into cur unconditionally (delay slot), so the loop ends at the list end */
        cur = next;
        if (next != NULL) {
            if (typeMask == 0) {
                flag = cur->unk44 & 1;
            }
        }
        if (flag != 0) {
            break;
        }
        if (cur == NULL) {
            break;
        }
        if (typeMask != 0) {
            break;
        }
    }
}
#undef EE34_SAMPLE
#undef EE34_SCALE
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core1/1E36640/func_800200B8.s")
#else
// NONMATCHING: original (unoptimised-style core1) spills a0 and reloads it before every use; 24-byte frame, nop delay slots, dead b before the epilogue
extern void func_80026FF0(void *arg0);
extern void func_80027090(void *arg0);
extern void func_800205D0(void *arg0);
extern void func_800201A4(void *arg0, void *arg1, u16 arg2);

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

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core1/1E36640/func_800201A4.s")
#else
// NONMATCHING: -O0 original homes the three args and every local and reloads them at each use, leaves nop
// delay slots and a dead `b; nop` before the epilogue. Same offsets (arg0->unk8 list, node->unk0 next,
// payload at node+0xC: lhu 0, lw 4; the size at node+8), widths (lhu/and with the u16 mask arg2), the add of
// node->unk8 into next->unk8, and call order (func_80020E74 then func_80020E40).
void func_800201A4(void *arg0p, void *arg1, u16 arg2) {
    Unk800411D0Node *arg0 = arg0p;
    Unk800411D0Node *node;
    Unk800411D0Node *next;
    u32 mask;

    mask = osSetIntMask(1);
    node = arg0->unk8.ptr;
    while (node != NULL) {
        next = node->unk0;
        if (((Unk800411D0Msg *)((u8 *)node + 0xC))->unk4 == arg1 &&
            (((Unk800411D0Msg *)((u8 *)node + 0xC))->unk0 & arg2) != 0) {
            if (next != NULL) {
                next->unk8.size += node->unk8.size;
            }
            func_80020E74(node);
            func_80020E40(node, arg0);
        }
        node = next;
    }
    osSetIntMask(mask);
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core1/1E36640/func_80020298.s")
#else
// NONMATCHING: -O0 original homes both args, the three list heads and every u16 counter and reloads them at
// each use, leaves nop delay slots and dead `b; nop` tails. Same lists (D_800411D0 -> unk0, D_800411D8 ->
// unk0, D_800411D4 -> unk4), store widths (sh to arg0 / arg1), u16 counters and call order.
s32 func_80020298(s16 *arg0, s16 *arg1) {
    Unk800411D0Node *n0;
    Unk800411D0Node *n1;
    Unk800411D0Node *n2;
    u32 mask;
    u16 c0;
    u16 c1;
    u16 c2;

    mask = osSetIntMask(1);
    n0 = D_800411D0;
    n1 = D_800411D8;
    n2 = D_800411D4;
    c0 = 0;
    while (n0 != NULL) {
        c0++;
        n0 = n0->unk0;
    }
    c1 = 0;
    while (n1 != NULL) {
        c1++;
        n1 = n1->unk0;
    }
    c2 = 0;
    while (n2 != NULL) {
        c2++;
        n2 = n2->unk4;
    }
    *arg0 = c1;
    *arg1 = c0;
    osSetIntMask(mask);
    return c2;
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core1/1E36640/func_8002039C.s")
#else
// NONMATCHING: -O0 original homes the argument and every local and reloads them at each use, leaves nop delay
// slots and dead `b; nop` tails. Same offsets, widths (swc1 0x28/0x2C, sb 0x40/0x41/0x42/0x44/0x45, sh 0x38),
// constants (0x40, 5, 1.0f, 2, 0x7FFF, 0xF0, 0x20, -6000), the flag from arg0->unk4 == -1 and the call order
// (osSetIntMask, func_80020E74, osSetIntMask, func_800E9070, func_80027170 x1 or x2, osSetIntMask).
Unk800411D0Node *func_8002039C(void *arg0p) {
    Unk800411D0Obj *arg0 = arg0p;
    Unk800411D0Node *node;
    u32 mask;
    s32 flag;

    mask = osSetIntMask(1);
    node = D_800411D8;
    if (node == NULL) {
        osSetIntMask(mask);
        return node;
    }
    D_800411D8 = node->unk0;
    func_80020E74(node);
    if (D_800411D0 != NULL) {
        node->unk0 = D_800411D0;
        node->unk4 = NULL;
        D_800411D0->unk4 = node;
        D_800411D0 = node;
    } else {
        node->unk4 = NULL;
        node->unk0 = node->unk4;
        D_800411D0 = node;
        D_800411D4 = node;
    }
    osSetIntMask(mask);
    func_800E9070(arg0, 0);
    flag = (arg0->unk4 == -1);
    node->unk8.ptr = arg0;
    node->unk40 = flag + 0x40;
    node->unk45 = 5;
    node->unk2C = 1.0f;
    node->unk34 = 2;
    node->unk44 = arg0->unk13 & 0xF0;
    node->unk30 = NULL;
    if (node->unk44 & 0x20) {
        node->unk28 = func_80027170(arg0->unk14 * 100 - 6000);
    } else {
        node->unk28 = func_80027170(arg0->unk14 * 100 + (s8)arg0->unk15 - 6000);
    }
    if (flag != 0) {
        node->unk44 |= 2;
    }
    node->unk42 = 0;
    node->unk41 = 0x40;
    node->unk38 = 0x7FFF;
    return node;
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core1/1E36640/func_800205D0.s")
#else
// NONMATCHING: -O0 original homes a0 and the saved mask and reloads them at each use, reloads the list heads
// with their own lui for every access, leaves nop delay slots and a dead `b; nop` before the epilogue. Same
// offsets, widths (lbu 0x44, lh/sh D_800411E0, sb 0x45, sb 0), masks (0x4) and call order (func_80020E74,
// func_800E90A4, osSetIntMask).
void func_800205D0(void *arg0p) {
    Unk800411D0Node *arg0 = arg0p;
    u32 mask;

    mask = osSetIntMask(1);
    if (D_800411D0 == arg0) {
        D_800411D0 = arg0->unk0;
    }
    if (D_800411D4 == arg0) {
        D_800411D4 = arg0->unk4;
    }
    func_80020E74(arg0);
    if (D_800411D8 != NULL) {
        arg0->unk0 = D_800411D8;
        arg0->unk4 = NULL;
        D_800411D8->unk4 = arg0;
        D_800411D8 = arg0;
    } else {
        arg0->unk4 = NULL;
        arg0->unk0 = arg0->unk4;
        D_800411D8 = arg0;
    }
    if (arg0->unk44 & 4) {
        D_800411E0--;
    }
    arg0->unk45 = 0;
    if (arg0->unk30 != NULL) {
        if (arg0->unk30->unk0 == arg0) {
            arg0->unk30->unk0 = NULL;
        }
        arg0->unk30 = NULL;
    }
    func_800E90A4(arg0->unk8.ptr, 0);
    osSetIntMask(mask);
}
#endif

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

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core1/1E36640/func_80020790.s")
#else
// NONMATCHING: -O0 original homes the seven arguments in the caller's argument area (sp+0x60..sp+0x78) and the
// locals in its own 0x60 frame (msg at sp+0x2C, msg2 at sp+0x1C), reloading each at every use, with nop delay
// slots and dead `b; nop` tails. Same loads (lh arg0, lhu arg1, lbu arg2, lbu arg4, lbu arg5, lw arg6),
// stores (sb 0x41/0x42/0x43/0x44, sh 0x38, swc1 0x2C, sw 0x30), constants (0x40, 0x80, 0x7F, 0x10, 0x200,
// 0x8235, 0xC0), the multu/srl 15, the clamp (>=0x80 -> 0x7F, <0 -> 0) and the call order
// (func_800E9320, func_8002039C, func_80026500).

typedef struct {
    /* 0x00 */ s16 unk0;
    /* 0x04 */ void *unk4;
    /* 0x08 */ s32 unk8;
} Unk80020790Msg;

extern void *func_800E9320(s32 arg0, s32 arg1);
extern Unk800411D0Node *func_8002039C(void *arg0);

void *func_80020790(s16 arg0, u16 arg1, u8 arg2, f32 arg3, u8 arg4, s32 arg5, s32 arg6) {
    Unk800411D0Node *node;
    Unk800411D0Node *n;
    u8 *p;
    u8 *q;
    s16 count;
    s32 total;
    s32 size;
    s32 msg2size;
    s32 t;
    Unk80020A60 msg;
    Unk80020790Msg msg2;

    node = NULL;
    count = 0;
    total = 0;
    while (arg0 != 0) {
        p = func_800E9320(0, arg0 - 1);
        n = func_8002039C(p);
        if (n != NULL) {
            *(Unk800411D0Node **)(D_800411DC + 0x3C) = n;
            msg.unk0 = 1;
            msg.unk4 = n;
            t = arg2 + n->unk41 - 0x40;
            if (t >= 0x80) {
                t = 0x7F;
            }
            if (t < 0) {
                t = 0;
            }
            n->unk41 = t;
            n->unk38 = ((u32)arg1 * (u32)n->unk38) >> 15;
            n->unk2C = n->unk2C * arg3;
            n->unk42 = arg4;
            *(u8 *)((u8 *)n + 0x43) = arg5;
            size = p[0x11] * 0x8235;
            if (n->unk44 & 0x10) {
                n->unk44 &= ~0x10;
                func_80026500(D_800411DC + 0x14, &msg, total + 1, 0);
                msg2size = size + 1;
                count = arg0;
            } else {
                func_80026500(D_800411DC + 0x14, &msg, size + 1, 0);
            }
            node = n;
        }
        total += size;
        q = p + 0x10;
        arg0 = q[0] + ((q[2] & 0xC0) << 2);
        if (arg0 == 0) {
            break;
        }
        if (n == NULL) {
            break;
        }
    }
    if (node != NULL) {
        node->unk44 |= 1;
        node->unk30 = (Unk800411D0Node *)arg6;
        if (count != 0) {
            node->unk44 |= 0x10;
            msg2.unk0 = 0x200;
            msg2.unk4 = node;
            msg2.unk8 = count;
            func_80026500(D_800411DC + 0x14, &msg2, msg2size, 0);
        }
    }
    if (arg6 != 0) {
        *(u8 **)arg6 = (u8 *)node;
    }
    return node;
}
#endif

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

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core1/1E36640/func_80020AD0.s")
#else
// NONMATCHING: -O0 original: homes a0 and the saved mask and reloads them and the list node at each use,
// tests the byte argument with `lbu` from the high byte of its home slot, has nop delay slots and a dead
// `b; nop` before the epilogue. Same offsets (0x44, 0x0 -> 0x400, 0x4 -> node), widths (sh 0x400, sb 0x44),
// mask (0x10), constant (0x400) and call order.
void func_80020AD0(u8 arg0) {
    Unk800411D0Node *node;
    Unk80020A60 msg;
    u32 mask;

    mask = osSetIntMask(1);
    node = D_800411D0;
    while (node != NULL) {
        msg.unk0 = 0x400;
        msg.unk4 = node;
        if ((node->unk44 & arg0) == arg0) {
            node->unk44 &= ~0x10;
            func_80026500(D_800411DC + 0x14, &msg, 0, 0);
        }
        node = node->unk0;
    }
    osSetIntMask(mask);
}
#endif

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

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core1/1E36640/func_80020CA0.s")
#else
// NONMATCHING: -O0 original homes both args and the list node and reloads them at each use, leaves nop delay
// slots and a dead `b; nop` before the epilogue. Same offsets (D_8007EA24 index, node->unk8->0x12 & 0x1F,
// message 0x800 / node), widths (sh to D_8007EA24, lbu 0x12, lbu of the u8 arg), masks (0x1F) and calls.
void func_80020CA0(u8 arg0, s16 arg1) {
    Unk800411D0Node *node;
    Unk80020A60 msg;
    u32 mask;

    mask = osSetIntMask(1);
    node = D_800411D0;
    D_8007EA24[arg0] = arg1;
    while (node != NULL) {
        if ((*(u8 *)((u8 *)node->unk8.ptr + 0x12) & 0x1F) == arg0) {
            msg.unk0 = 0x800;
            msg.unk4 = node;
            func_80026500(D_800411DC + 0x14, &msg, 0, 0);
        }
        node = node->unk0;
    }
    osSetIntMask(mask);
}
#endif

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
