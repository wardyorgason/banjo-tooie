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

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/gz/trace/func_808000E8_gztrace.s")
#else
// NONMATCHING: stack slots only (len/total spilled around the strcpy call at 0x3C/0x38 instead of 0x34/0x30)
void func_808000E8_gztrace(char *dst, char *src, s32 pos, char sep, s32 width) {
    s32 len;
    s32 total;
    s32 i;
    s32 j;

    len = func_808000B8_gztrace(src);
    total = pos + width + 1;
    if (total >= len) {
        func_80800038_gztrace(dst, src);
        for (i = len; i < total; i++) {
            dst[i] = ' ';
        }
    } else {
        for (i = 0; i < pos; i++) {
            dst[i] = src[i];
        }
        dst[i++] = sep;
        for (j = len - width; i < total; i++, j++) {
            dst[i] = *(j + src);
        }
    }
    dst[total] = 0;
}
#endif

char *func_80800290_gztrace(u32 value, s32 n, char *buf) {
    s32 i;
    char *p = buf;
    u8 *bytes = (u8 *)&value;

    for (i = 4 - n; i < 4; i++) {
        *p = (bytes[i] >> 4) + '0';
        if (*p > '9') {
            *p += 0x27;
        }
        p++;
        *p = (bytes[i] & 0xF) + '0';
        if (*p > '9') {
            *p += 0x27;
        }
        p++;
    }
    return p;
}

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

void func_808000E8_gztrace(char *dst, char *src, s32 pos, char sep, s32 width);
s32 func_808004B0_gztrace(u32 **arg0, u32 **arg1, u32 *arg2, u32 **arg3, u32 *arg4);
void func_8001D37C(const char *fmt, ...);
GzTraceHdr *func_80081AA4(u32 addr);

extern u8 overlay_syscalls[];
extern u8 overlay_syscalls_end[];
extern char B_80800AA8_gztrace[];
extern char B_80800ABA_gztrace[];
extern char B_80800ABD_gztrace[];
extern char B_80800AC3_gztrace[];
extern char B_80800ACD_gztrace[];
extern char B_80800AD5_gztrace[];
extern char B_80800AD6_gztrace[];

void func_808005C4_gztrace(u32 *pc, u32 *sp, u32 *ra, s32 mode, s32 quiet) {
    u32 func;
    u32 call;
    u32 f;
    u32 c;
    s32 i;
    GzTraceHdr *hdr;

    i = 0;
    while (i < 16 && func_808004B0_gztrace(&sp, &pc, &func, (u32 **)&call, ra)) {
        f = func;
        c = call;
        hdr = func_80081AA4(func ? func : call);
        if (hdr != NULL) {
            func_808003D0_gztrace(hdr);
            func_808000E8_gztrace(B_80800AA8_gztrace, (char *)B_80800A70_gztrace.unk1C, 0xD, '~', 2);
            if (mode == 0) {
                if (f != 0 && ((s32)f < (s32)overlay_syscalls || (s32)overlay_syscalls_end < (s32)f)) {
                    f -= B_80800A70_gztrace.unk20;
                }
                c -= B_80800A70_gztrace.unk20;
            }
        } else {
            func_808000E8_gztrace(B_80800AA8_gztrace, "core", 0xD, '~', 2);
        }
        switch (mode) {
            case 0:
                func_80800068_gztrace(B_80800AA8_gztrace, " (********,********) ");
                func_80800290_gztrace(sp[0], 4, B_80800ABA_gztrace);
                func_80800290_gztrace(sp[1], 4, B_80800AC3_gztrace);
                break;
            case 1:
                func_80800068_gztrace(B_80800AA8_gztrace, " SP: ********    PC: ");
                func_80800290_gztrace((u32)sp, 4, B_80800ABD_gztrace);
                break;
        }
        if (func != 0) {
            func_80800290_gztrace(f, 4, B_80800ACD_gztrace);
        } else {
            func_80800068_gztrace(B_80800ACD_gztrace, " (*f)() ");
        }
        func_80800068_gztrace(B_80800AD5_gztrace, "-********");
        func_80800290_gztrace(c, 4, B_80800AD6_gztrace);
        B_80800AA8_gztrace[0x36] = 0;
        if (!quiet) {
            func_8001D37C("%s\n", B_80800AA8_gztrace);
        }
        i++;
    }
}

void gztrace_entrypoint_0(void) {
}

typedef struct {
    u8 pad0[0xF0];
    u64 sp;
    u8 padF8[0x100 - 0xF8];
    u64 ra;
    u8 pad108[0x11C - 0x108];
    u32 pc;
} GzTraceThread;

void func_8001D37C(const char *fmt, ...);
void func_808005C4_gztrace(u32 *pc, u32 *sp, u32 *ra, s32 arg3, s32 arg4);

void gztrace_entrypoint_1(GzTraceThread *thread, s32 skip, s32 arg2, s32 arg3) {
    u32 *ra;
    u32 *pc;
    u32 *sp;
    u32 *unk40;
    u32 *unk3C;

    pc = (u32 *)thread->pc;
    sp = (u32 *)(u32)thread->sp;
    ra = (u32 *)(u32)thread->ra;
    func_8001D37C("Stack trace: %s\n\nSP = %08X, PC = %08X, RA = %08X\n\n", arg2 == 0 ? "Work-Station" : "N64", sp, pc, ra);
    if (!func_80800000_gztrace((u32)pc)) {
        pc = ra;
        ra = NULL;
        if (!func_80800000_gztrace((u32)pc)) {
            func_8001D37C("Unable to trace, invalid PC,RA!\n");
            return;
        }
    }
    while (skip--) {
        func_808004B0_gztrace(&sp, &pc, (u32 *)&unk40, &unk3C, ra);
        ra = NULL;
    }
    func_808005C4_gztrace(pc, sp, ra, arg2, arg3);
}
