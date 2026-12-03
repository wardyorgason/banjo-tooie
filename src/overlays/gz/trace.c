#include "common.h"

s32 func_80800000_gztrace(u32 arg0) {
    if (arg0 < 0x80000000 || arg0 > 0x80800000 || (arg0 & 3)) {
        return 0;
    }
    return 1;
}

void func_80800038_gztrace(char *dst, char *src) {
    while ((*dst++ = *src++) != 0) {
    }
}

void func_80800068_gztrace(char *dst, char *src) {
    char *p = dst;

    while (*p++) {
    }
    p--;
    while ((*p++ = *src++)) {
    }
}

s32 func_808000B8_gztrace(char *str) {
    s32 n;
    char *p;

    n = 0;
    p = str;

    while (*p != 0) {
        n++;
        p++;
    }
    return n;
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/gz/trace/func_808000E8_gztrace.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/gz/trace/func_80800290_gztrace.s")

typedef struct {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
    s16 unk8;
    s16 unkA;
    s16 unkC;
    u8 unkE;
    u8 padF[0x2C - 0xF];
    s16 unk2C;
    u8 pad2E[0x34 - 0x2E];
    s32 unk34;
    s32 unk38[1];
} GzTraceHdr;

typedef struct {
    s32 unk0;
    GzTraceHdr *unk4;
    s32 *unk8;
    s32 unkC;
    u32 unk10;
    u32 unk14;
    s32 *unk18;
    s32 *unk1C;
    u32 unk20;
    u32 unk24;
    u32 unk28;
    u32 unk2C;
    u32 unk30;
} GzTraceInfo;

extern GzTraceInfo B_80800A70_gztrace;

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/gz/trace/func_808003D0_gztrace.s")
#else
// NONMATCHING: register allocation only (base in v0 instead of v1, mask in v1 instead of a1)
void func_808003D0_gztrace(GzTraceHdr *arg0) {
    GzTraceInfo *info = &B_80800A70_gztrace;

    info->unk0 = arg0->unk2C;
    info->unkC = arg0->unk8;
    info->unk4 = arg0;
    info->unk18 = &arg0->unk34;
    info->unk8 = arg0->unk38;
    info->unk1C = &arg0->unk38[arg0->unk8];
    info->unk10 = ((u32)info->unk1C + arg0->unkE + 3) & ~3;
    info->unk14 = arg0->unkA * 2 + info->unk10;
    info->unk14 += 3;
    info->unk14 &= ~3;
    info->unk20 = arg0->unkC * 4 + info->unk14;
    info->unk20 += 0xF;
    info->unk20 &= ~0xF;
    info->unk24 = arg0->unk0 * 16 + info->unk20;
    info->unk28 = arg0->unk2 * 16 + info->unk24;
    info->unk2C = arg0->unk4 * 16 + info->unk28;
    info->unk30 = arg0->unk6 * 16 + info->unk2C;
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/gz/trace/func_808004B0_gztrace.s")
#else
// NONMATCHING: register allocation only (pc/sp/ra/done registers, original has an extra move v1,t0)
s32 func_808004B0_gztrace(u32 **arg0, u32 **arg1, u32 *arg2, u32 **arg3, u32 *ra) {
    u32 *sp;
    u32 *pc;
    s32 done;
    u32 inst;

    pc = *arg1;
    sp = *arg0;
    done = 0;
    *arg3 = pc - 2;
    do {
        inst = *pc++;
        switch (inst >> 16) {
            case 0x8FBF:
                ra = *(u32 **)((u8 *)sp + (s16)inst);
                break;
            case 0x27BD:
                sp += (s16)inst >> 2;
                break;
            case 0x3E0:
                done = 1;
                break;
        }
    } while (!done);
    inst = *pc;
    if ((inst >> 16) == 0x27BD) {
        sp += (s16)inst >> 2;
    }
    *arg1 = ra;
    *arg0 = sp;
    if (ra != NULL) {
        inst = ra[-2];
        switch (inst >> 26) {
            case 3:
                *arg2 = ((inst - 0x0C000000) << 2) + 0x80000000;
                return 1;
            case 0:
                if ((inst & 0x3F) == 9) {
                    *arg2 = 0;
                    return 1;
                }
                break;
            default:
                return 0;
        }
    }
    return 0;
}
#endif

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/gz/trace/func_808005C4_gztrace.s")

void gztrace_entrypoint_0(void) {
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/gz/trace/gztrace_entrypoint_1.s")
