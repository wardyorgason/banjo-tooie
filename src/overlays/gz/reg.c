#include "common.h"

typedef struct {
    /* 0x00 */ u32 mask;
    /* 0x04 */ u32 value;
    /* 0x08 */ char* name;
} GzRegEntry;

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

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/gz/reg/gzreg_entrypoint_0.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/gz/reg/gzreg_entrypoint_1.s")

s32 gzreg_entrypoint_2(void* arg0)
{
    return *(s32*)((u8*)arg0 + 0x11C);
}
