#include "common.h"

void func_800E39A8(f32 *, f32 *);
f32 ml_absNormalizeAngle_f(f32);
f32 ml_normalizeAngle_f(f32);
s32 func_800E3E8C(void *, f32);

extern f32 D_80800720_gcmapsects_lagoontop;
extern f32 D_8080072C_gcmapsects_lagoontop;
extern f32 D_80800738_gcmapsects_lagoontop;
extern f32 D_80800744_gcmapsects_lagoontop;

typedef struct {
    u8 pad0[0x68];
    u8 *unk68;
    u8 pad6C[0x12];
    u8 unk7E;
} LagoontopBase;

typedef struct {
    u8 pad0[0x4C];
    u8 unk4C;
    u8 pad4D[0xB];
} LagoontopSectByte;

typedef struct {
    u8 pad0[0x4C];
    u32 unk4C_31 : 1;
    u32 unk4C_30 : 1;
    u32 pad4C_29 : 30;
    u8 pad50[8];
} LagoontopSectBits;

extern s16 D_80800630_gcmapsects_lagoontop[];
extern s16 D_8080063C_gcmapsects_lagoontop[];
extern s16 D_80800648_gcmapsects_lagoontop[];
extern s16 D_8080070C_gcmapsects_lagoontop[];
extern s16 D_8080071C_gcmapsects_lagoontop[];
extern s16 D_80800724_gcmapsects_lagoontop[];
void _gcmapsects_entrypoint_0(s16, s16, void *, void *, u32, f32);
void _gcmapsects_entrypoint_1(s16, s32);
void _gcmapsects_entrypoint_2(s16, s32);
void _gcmapsects_entrypoint_3(s16, s16);
void _gcmapsects_entrypoint_10(s32);
void _gcmapsects_entrypoint_12(void *);
void _gcmapsects_lagoontop_entrypoint_1(s32);

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/gc/mapsects/_lagoontop/gcmapsects_lagoontop_entrypoint_0.s")
#else
// NONMATCHING: register allocation (s2/s3 swapped), middle loop is bne with li 4 instead of sltiu, scheduling
void gcmapsects_lagoontop_entrypoint_0(void)
{
    s16 *p1;
    s16 *p2;
    s16 *p3;
    s16 *lim;
    u32 i;

    _gcmapsects_entrypoint_10(5);
    p1 = D_80800630_gcmapsects_lagoontop;
    p2 = D_8080063C_gcmapsects_lagoontop;
    p3 = D_80800648_gcmapsects_lagoontop;
    lim = D_80800724_gcmapsects_lagoontop;
    do {
        _gcmapsects_entrypoint_0(p1[0x13], p1[0x14], p1, p2, (u32)p3, (f32)p1[0x12]);
        p3 += 0x16;
        p1 += 0x16;
        p2 += 0x16;
    } while (p3 < lim);

    p1 = D_8080070C_gcmapsects_lagoontop;
    i = 0;
    do {
        _gcmapsects_entrypoint_3(p1[0], p1[1]);
        i += 1;
        p1 += 2;
    } while (i < 4U);

    p1 = D_8080071C_gcmapsects_lagoontop;
    p2 = (s16 *)&D_80800720_gcmapsects_lagoontop;
    do {
        _gcmapsects_entrypoint_1(*p1, 0);
        _gcmapsects_entrypoint_2(*p1, 0);
        p1++;
    } while (p1 != p2);

    _gcmapsects_entrypoint_12(&_gcmapsects_lagoontop_entrypoint_1);
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/gc/mapsects/_lagoontop/gcmapsects_lagoontop_entrypoint_1.s")
#else
// NONMATCHING: .rodata vs R_ labels for the 9 float constants, register choice (v0/v1 for the 0x7E flag, t8/t9 tail), and the original's `andi v0,zero,0xff` vs `move v1,zero` after clearing 0x7E
void gcmapsects_lagoontop_entrypoint_1(LagoontopBase *arg0)
{
    f32 sp34[3];
    f32 sp28[3];
    u8 flag;

    func_800E39A8(sp34, sp28);
    sp28[0] = ml_absNormalizeAngle_f(sp28[0]);
    sp28[1] = ml_normalizeAngle_f(sp28[1]);
    if (((LagoontopSectBits *)arg0->unk68)[1].unk4C_31 != 0) {
        if (sp34[1] < 5100.0f) {
            ((LagoontopSectByte *)arg0->unk68)[1].unk4C &= 0xFF7F;
            ((LagoontopSectByte *)arg0->unk68)[1].unk4C &= 0xFFBF;
        }
        if (-5800.0f < sp34[2] && 95.0f < sp28[1] && sp28[1] < 240.0f) {
            ((LagoontopSectByte *)arg0->unk68)[1].unk4C &= 0xFF7F;
            ((LagoontopSectByte *)arg0->unk68)[1].unk4C &= 0xFFBF;
        }
    }
    if (((LagoontopSectBits *)arg0->unk68)[0].unk4C_31 != 0) {
        if (sp34[1] < 4200.0f && sp28[0] < 0.0f) {
            ((LagoontopSectByte *)arg0->unk68)[0].unk4C &= 0xFF7F;
        } else if (sp34[1] < 5050.0f &&
                func_800E3E8C(&D_80800720_gcmapsects_lagoontop, 1250.0f) == 0) {
            ((LagoontopSectByte *)arg0->unk68)[0].unk4C &= 0xFF7F;
            ((LagoontopSectByte *)arg0->unk68)[0].unk4C &= 0xFFBF;
        }
    }
    if (((LagoontopSectBits *)arg0->unk68)[4].unk4C_31 != 0) {
        if (4300.0f < sp34[1]) {
            ((LagoontopSectByte *)arg0->unk68)[4].unk4C &= 0xFF7F;
            ((LagoontopSectByte *)arg0->unk68)[4].unk4C &= 0xFFBF;
        }
    }
    if (((LagoontopSectBits *)arg0->unk68)[2].unk4C_31 != 0) {
        if (0.0f < sp34[2] && 160.0f < sp28[1] && sp28[1] < 320.0f) {
            ((LagoontopSectByte *)arg0->unk68)[2].unk4C &= 0xFF7F;
            ((LagoontopSectByte *)arg0->unk68)[2].unk4C &= 0xFFBF;
        } else if (5150.0f < sp34[1] &&
                func_800E3E8C(&D_8080072C_gcmapsects_lagoontop, 1000.0f) == 0) {
            ((LagoontopSectByte *)arg0->unk68)[2].unk4C &= 0xFF7F;
            ((LagoontopSectByte *)arg0->unk68)[2].unk4C &= 0xFFBF;
        } else if (-4700.0f < sp34[0] && sp34[1] < 10000.0f) {
            ((LagoontopSectByte *)arg0->unk68)[2].unk4C &= 0xFF7F;
            ((LagoontopSectByte *)arg0->unk68)[2].unk4C &= 0xFFBF;
        }
    }
    if (((LagoontopSectBits *)arg0->unk68)[4].unk4C_31 != 0) {
        if (4000.0f < sp34[2]) {
            if (90.0f < sp28[1] && sp28[1] < 270.0f) {
                ((LagoontopSectByte *)arg0->unk68)[4].unk4C &= 0xFF7F;
                ((LagoontopSectByte *)arg0->unk68)[4].unk4C &= 0xFFBF;
            }
        } else if (((LagoontopSectBits *)arg0->unk68)[4].unk4C_30 == 0 &&
                func_800E3E8C(&D_80800738_gcmapsects_lagoontop, 450.0f) == 0) {
            ((LagoontopSectByte *)arg0->unk68)[4].unk4C &= 0xFF7F;
            ((LagoontopSectByte *)arg0->unk68)[4].unk4C &= 0xFFBF;
        }
    }
    flag = arg0->unk7E;
    if (flag != 0) {
        if ((sp34[1] < 8000.0f && sp28[0] < -20.0f) ||
            (sp34[1] < 6000.0f && sp28[0] < 0.0f)) {
            arg0->unk7E = 0;
            flag = 0;
        }
    }
    if (flag != 0) {
        if (sp34[1] < 4000.0f && 0.0f <= sp28[0]) {
            arg0->unk7E = func_800E3E8C(&D_80800744_gcmapsects_lagoontop, 982.0f);
        }
    }
    if (((LagoontopSectBits *)arg0->unk68)[0].unk4C_30 != 0) {
        ((LagoontopSectByte *)arg0->unk68)[1].unk4C |= 0x40;
    }
}
#endif
