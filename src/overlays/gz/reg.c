#include "common.h"
#include "core1/heap.h"

typedef struct {
    /* 0x00 */ u32 mask;
    /* 0x04 */ u32 value;
    /* 0x08 */ char* name;
} GzRegEntry;

extern u32 D_A4100000;
extern u32 D_A4100004;
extern u32 D_A4100008;
extern u32 D_A410000C;
extern u32 D_A4040010;
extern GzRegEntry D_80800EA0_gzreg[];
extern GzRegEntry D_80800F30_gzreg[];
extern GzRegEntry D_80800FF0_gzreg[];
extern GzRegEntry D_80801140_gzreg[];
extern GzRegEntry D_808012B4_gzreg[];

void func_8001D37C(const char* fmt, ...);
void gzreg_entrypoint_0(void*);
void gzreg_entrypoint_1(void);
s32 gzreg_entrypoint_2(void*);
void func_80800000_gzreg(u32, char*, GzRegEntry*);
void func_808000CC_gzreg(char*, f32);

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/gz/reg/R_808005A0_gzreg.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/gz/reg/R_808005BC_gzreg.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/gz/reg/R_808005D0_gzreg.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/gz/reg/R_808005E4_gzreg.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/gz/reg/R_808005FC_gzreg.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/gz/reg/R_80800614_gzreg.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/gz/reg/R_8080062C_gzreg.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/gz/reg/R_80800640_gzreg.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/gz/reg/R_80800658_gzreg.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/gz/reg/R_8080066C_gzreg.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/gz/reg/R_80800684_gzreg.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/gz/reg/R_8080069C_gzreg.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/gz/reg/R_808006A0_gzreg.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/gz/reg/R_808006B0_gzreg.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/gz/reg/R_808006C0_gzreg.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/gz/reg/R_808006D4_gzreg.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/gz/reg/R_808006E8_gzreg.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/gz/reg/R_808006FC_gzreg.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/gz/reg/R_8080070C_gzreg.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/gz/reg/R_80800724_gzreg.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/gz/reg/R_80800734_gzreg.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/gz/reg/R_80800748_gzreg.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/gz/reg/R_8080075C_gzreg.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/gz/reg/R_8080076C_gzreg.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/gz/reg/R_8080077C_gzreg.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/gz/reg/R_8080078C_gzreg.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/gz/reg/R_8080079C_gzreg.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/gz/reg/R_808007AC_gzreg.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/gz/reg/R_808007B0_gzreg.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/gz/reg/R_808007B4_gzreg.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/gz/reg/R_808007B8_gzreg.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/gz/reg/R_808007BC_gzreg.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/gz/reg/R_808007C0_gzreg.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/gz/reg/R_808007C4_gzreg.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/gz/reg/R_808007C8_gzreg.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/gz/reg/R_808007CC_gzreg.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/gz/reg/R_808007D0_gzreg.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/gz/reg/R_808007D4_gzreg.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/gz/reg/R_808007E0_gzreg.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/gz/reg/R_808007FC_gzreg.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/gz/reg/R_80800828_gzreg.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/gz/reg/R_80800840_gzreg.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/gz/reg/R_8080086C_gzreg.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/gz/reg/R_80800884_gzreg.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/gz/reg/R_808008B0_gzreg.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/gz/reg/R_808008D8_gzreg.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/gz/reg/R_808008F0_gzreg.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/gz/reg/R_80800908_gzreg.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/gz/reg/R_80800928_gzreg.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/gz/reg/R_80800948_gzreg.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/gz/reg/R_80800968_gzreg.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/gz/reg/R_80800978_gzreg.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/gz/reg/R_808009A8_gzreg.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/gz/reg/R_808009D0_gzreg.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/gz/reg/R_808009E8_gzreg.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/gz/reg/R_80800A18_gzreg.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/gz/reg/R_80800A1C_gzreg.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/gz/reg/R_80800A20_gzreg.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/gz/reg/R_80800A24_gzreg.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/gz/reg/R_80800A28_gzreg.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/gz/reg/R_80800A2C_gzreg.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/gz/reg/R_80800A30_gzreg.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/gz/reg/R_80800A34_gzreg.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/gz/reg/R_80800A38_gzreg.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/gz/reg/R_80800A3C_gzreg.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/gz/reg/R_80800A40_gzreg.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/gz/reg/R_80800A44_gzreg.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/gz/reg/R_80800A48_gzreg.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/gz/reg/R_80800A4C_gzreg.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/gz/reg/R_80800A50_gzreg.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/gz/reg/R_80800A54_gzreg.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/gz/reg/R_80800A58_gzreg.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/gz/reg/R_80800A5C_gzreg.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/gz/reg/R_80800A60_gzreg.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/gz/reg/R_80800A64_gzreg.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/gz/reg/R_80800A68_gzreg.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/gz/reg/R_80800A6C_gzreg.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/gz/reg/R_80800A70_gzreg.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/gz/reg/R_80800A74_gzreg.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/gz/reg/R_80800A78_gzreg.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/gz/reg/R_80800A7C_gzreg.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/gz/reg/R_80800A80_gzreg.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/gz/reg/R_80800A84_gzreg.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/gz/reg/R_80800A88_gzreg.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/gz/reg/R_80800A8C_gzreg.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/gz/reg/R_80800A90_gzreg.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/gz/reg/R_80800A94_gzreg.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/gz/reg/R_80800A98_gzreg.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/gz/reg/R_80800A9C_gzreg.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/gz/reg/R_80800AA0_gzreg.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/gz/reg/R_80800AB8_gzreg.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/gz/reg/R_80800ACC_gzreg.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/gz/reg/R_80800AE0_gzreg.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/gz/reg/R_80800AEC_gzreg.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/gz/reg/R_80800AF8_gzreg.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/gz/reg/R_80800B0C_gzreg.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/gz/reg/R_80800B10_gzreg.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/gz/reg/R_80800B14_gzreg.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/gz/reg/R_80800B18_gzreg.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/gz/reg/R_80800B1C_gzreg.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/gz/reg/R_80800B20_gzreg.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/gz/reg/R_80800B24_gzreg.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/gz/reg/R_80800B28_gzreg.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/gz/reg/R_80800B2C_gzreg.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/gz/reg/R_80800B30_gzreg.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/gz/reg/R_80800B34_gzreg.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/gz/reg/R_80800B38_gzreg.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/gz/reg/R_80800B3C_gzreg.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/gz/reg/R_80800B40_gzreg.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/gz/reg/R_80800B44_gzreg.s")

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/gz/reg/func_80800000_gzreg.s")
#else
// NONMATCHING: -O0 original: spills/reloads, t6/t7 swap; string relocs name .rodata vs R_80800B48_gzreg (earlier R_ pragmas)
void func_80800000_gzreg(u32 mask, char* name, GzRegEntry* entry)
{
    s32 first = 1;

    func_8001D37C("%s: x%08X ", name, mask);
    func_8001D37C("<");

    for (; entry->mask != 0; entry++) {
        if (entry->value == (entry->mask & mask)) {
            if (first) {
                first = 0;
            } else {
                func_8001D37C(",");
            }
            func_8001D37C("%s", entry->name);
        }
    }

    func_8001D37C(">\n");
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/gz/reg/func_808000CC_gzreg.s")
#else
// NONMATCHING: -O0 original: no f12 reload from arg home slot; jump-table and string relocs name .rodata/R_ symbols, not jtbl_/R_
s32 func_800F21C4(char*, f32);

void func_808000CC_gzreg(char* dst, f32 val)
{
    s32 ret = func_800F21C4(dst, val);

    switch (ret) {
    case 0:
        sprintf(dst, "S.NaN");
        break;
    case 1:
        sprintf(dst, "Q.NaN");
        break;
    case 2:
        sprintf(dst, "+ve INF");
        break;
    case 3:
        sprintf(dst, "-ve INF");
        break;
    case 4:
    case 5:
    case 8:
    case 9:
        sprintf(dst, "%.6e", (f64)val);
        break;
    case 6:
    case 7:
        sprintf(dst, "%d", *(s32*)&val);
        break;
    }
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/gz/reg/gzreg_entrypoint_0.s")
#else
// NONMATCHING: -O0 original spills/reloads everything (frame 0x68 vs 0x70, extra s2, temp regs differ, b0/b1/b2 stack slots); string relocs name .rodata not R_80800B90..DB4
void gzreg_entrypoint_0(void* arg0)
{
    u32* ctx = (u32*)((u8*)arg0 + 0x20);
    char b0[16];
    char b1[16];
    char b2[16];
    u8* fp;

    func_8001D37C("pc:x%08X\n", ctx[0x3F]);
    func_80800000_gzreg(ctx[0x40], "cause", D_80800FF0_gzreg);
    func_8001D37C("\n");
    func_8001D37C("at:x%08X v0:x%08X v1:x%08X a0:x%08X\n", ctx[1], ctx[3], ctx[5], ctx[7]);
    func_8001D37C("a1:x%08X a2:x%08X a3:x%08X t0:x%08X\n", ctx[9], ctx[11], ctx[13], ctx[15]);
    func_8001D37C("t1:x%08X t2:x%08X t3:x%08X t4:x%08X\n", ctx[17], ctx[19], ctx[21], ctx[23]);
    func_8001D37C("t5:x%08X t6:x%08X t7:x%08X s0:x%08X\n", ctx[25], ctx[27], ctx[29], ctx[31]);
    func_8001D37C("s1:x%08X s2:x%08X s3:x%08X s4:x%08X\n", ctx[33], ctx[35], ctx[37], ctx[39]);
    func_8001D37C("s5:x%08X s6:x%08X s7:x%08X t8:x%08X\n", ctx[41], ctx[43], ctx[45], ctx[47]);
    func_8001D37C("t9:x%08X gp:x%08X sp:x%08X s8:x%08X\n", ctx[49], ctx[51], ctx[53], ctx[55]);
    func_8001D37C("ra:x%08X %s          badvaddr:x%08X\n", ctx[57], "          ", ctx[65]);
    func_8001D37C("\n");
    func_80800000_gzreg(ctx[67], "fpcsr", D_808012B4_gzreg);
    func_8001D37C("\n");

    fp = (u8*)arg0 + 0x134;
    func_808000CC_gzreg(b2, *(f32*)(fp + 0x0));
    func_808000CC_gzreg(b1, *(f32*)(fp + 0x8));
    func_808000CC_gzreg(b0, *(f32*)(fp + 0x10));
    func_8001D37C("f0  %-13s f2  %-13s f4  %-13s\n", b2, b1, b0);

    func_808000CC_gzreg(b2, *(f32*)(fp + 0x18));
    func_808000CC_gzreg(b1, *(f32*)(fp + 0x20));
    func_808000CC_gzreg(b0, *(f32*)(fp + 0x28));
    func_8001D37C("f6  %-13s f8  %-13s f10 %-13s\n", b2, b1, b0);

    func_808000CC_gzreg(b2, *(f32*)(fp + 0x30));
    func_808000CC_gzreg(b1, *(f32*)(fp + 0x38));
    func_808000CC_gzreg(b0, *(f32*)(fp + 0x40));
    func_8001D37C("f12 %-13s f14 %-13s f16 %-13s\n", b2, b1, b0);

    func_808000CC_gzreg(b2, *(f32*)(fp + 0x48));
    func_808000CC_gzreg(b1, *(f32*)(fp + 0x50));
    func_808000CC_gzreg(b0, *(f32*)(fp + 0x58));
    func_8001D37C("f18 %-13s f20 %-13s f22 %-13s\n", b2, b1, b0);

    func_808000CC_gzreg(b2, *(f32*)(fp + 0x60));
    func_808000CC_gzreg(b1, *(f32*)(fp + 0x68));
    func_808000CC_gzreg(b0, *(f32*)(fp + 0x70));
    func_8001D37C("f24 %-13s f26 %-13s f28 %-13s\n", b2, b1, b0);

    func_808000CC_gzreg(b2, *(f32*)(fp + 0x78));
    func_8001D37C("f30 %-13s\n", b2);
    func_8001D37C("\n");
    func_80800000_gzreg(ctx[62], "sr", D_80801140_gzreg);
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/gz/reg/gzreg_entrypoint_1.s")
#else
// NONMATCHING: -O0-style original: 0xA4100008/0xA4100004 built with lui+ori and each reread twice, ours folds the offset; string relocs name .rodata not R_80800Dxx
void gzreg_entrypoint_1(void)
{
    func_8001D37C("RDP current = 0x%08X   (0x%016llx) \n", *(u32*)0xA4100008 + 0x80000000,
                  *(u64*)(*(u32*)0xA4100008 + 0x80000000));
    func_8001D37C("RDP start   = 0x%08X   (0x%016llx) \n", D_A4100000 + 0x80000000,
                  *(u64*)(D_A4100000 + 0x80000000));
    func_8001D37C("RDP end     = 0x%08X   (0x%016llx) \n", *(u32*)0xA4100004 + 0x80000000,
                  *(u64*)(*(u32*)0xA4100004 + 0x80000000));
    func_80800000_gzreg(D_A410000C, "\nRDP status:", D_80800EA0_gzreg);
    func_80800000_gzreg(D_A4040010, "\nRSP status:", D_80800F30_gzreg);
    func_8001D37C("\nFree memory was %d bytes.\n", heap_bytes_free());
}
#endif

s32 gzreg_entrypoint_2(void* arg0)
{
    return *(s32*)((u8*)arg0 + 0x11C);
}
