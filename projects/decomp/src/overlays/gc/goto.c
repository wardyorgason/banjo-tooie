#include "gc/goto.h"

typedef struct
{
    u32 unk0[0x10B];
    u8 unk42C;
    u8 pad42D[3];
    u32 unk430;
} UNKD_80127194;

extern UNKD_80127194 D_80127194;

#include "core1/1E2D890.h"
#include "core2/1E691A0.h"
#include "core2/1EC8070.h"

void func_808001E0_gcgoto(f32 *, s32, s32, s32);
void gcgoto_entrypoint_4(s32, s32, f32, f32, s32);
void gcgoto_entrypoint_7(s32 arg0, s32 arg1);
void func_800FC1CC(s32, s32);
void func_800FE3EC(void);
s32 func_80800000_gcgoto(s8 *, s16);
f32 ml_map_f(f32 value, f32 in_min, f32 in_max, f32 out_min, f32 out_max);
u32 character_getActiveIndex(void);
void _plcamera_entrypoint_11(s32, f32 *);
void func_800A1618(s32);
void func_80090358(f32 *, f32, s32, s32);

extern s8 D_80800710_gcgoto[];
extern s8 D_80800720_gcgoto[];
extern s8 D_8080072C_gcgoto[];
extern s8 D_8080073C_gcgoto[];
extern s8 D_80800740_gcgoto[];

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/gc/goto/func_80800000_gcgoto.s")
#else
// NONMATCHING: registers, loop entry rotated (bnel + duplicated load in delay slot), beq operands commutative
s32 func_80800000_gcgoto(s8 *arg0, s16 arg1) {
    s8 *p;
    s32 c;

    c = *arg0;
    if (c != -1) {
        p = arg0;
        do {
            if (c == arg1) {
                return 1;
            }
            p++;
            c = *p;
        } while (c != -1);
    }
    return 0;
}
#endif

void gcgoto_entrypoint_0(s32 *arg0, s32 *arg1) {
    if (*arg0 == 0xFB) {
        if (func_80800000_gcgoto(D_80800710_gcgoto, *arg1)) {
            *arg0 = 0x1A7;
        } else if (func_80800000_gcgoto(D_80800720_gcgoto, *arg1)) {
            *arg0 = 0x1A8;
        } else if (func_80800000_gcgoto(D_8080072C_gcgoto, *arg1)) {
            *arg0 = 0x1A9;
        } else if (func_80800000_gcgoto(D_8080073C_gcgoto, *arg1)) {
            *arg0 = 0x1A6;
        }
    }
}

void func_8080011C_gcgoto(s32 arg0, s32 arg1, s32 arg2, s32 arg3)
{
    if (D_80127194.unk42C == 0)
    {
        if ((arg0 == 0xCE) && (arg1 == 4))
        {
            flag_setValueTrue(FLAG_503_UNK);
        }
        gcgoto_entrypoint_0(&arg0, &arg1);
        func_800A7990(arg0, arg1, arg3);
        func_800EA334(arg2);
        gcgoto_entrypoint_14(1);
    }
}

void gcgoto_entrypoint_1(u32 a0, u32 a1)
{
    func_8080011C_gcgoto(a0, a1, 0, 1);
}

void gcgoto_entrypoint_2(s32 arg0, s32 arg1, s32 arg2) {
    func_8080011C_gcgoto(arg0, arg1, 0, arg2);
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/gc/goto/func_808001E0_gcgoto.s")
#else
// NONMATCHING: frame 0x58 vs 0x50 (spill slots shifted by 8), 1000.0f materialised as
// mtc1+mov.s instead of two mtc1, and bne/bnel differences; jal list identical
void func_808001E0_gcgoto(f32 *arg0, s32 arg1, s32 arg2, s32 arg3) {
    f32 sp44[3];
    f32 sp38[3];
    f32 dist;
    Prop *p;
    u32 w;

    if (D_80127194.unk42C == 0) {
        if (arg0 != NULL) {
            p = _gccubesearch_entrypoint_5((PropId *)D_80800740_gcgoto, arg0);
        } else {
            p = NULL;
        }
        activePlayer_getCoords(sp44);
        if (p != NULL) {
            _gspropctrl_entrypoint_11(p, sp38);
            dist = 1000.0f;
            if (arg3 != 0) {
                dist = 500.0f;
                if (p->PropID == 0x24F) {
                    dist = 1000.0f;
                }
            }
            if (ml_vec3f_distance(arg0, sp38) < dist) {
                if (p->PropID == 0x24D) {
                    _plcamera_entrypoint_11(character_getActiveIndex(), sp38);
                    func_8080011C_gcgoto(arg1, arg2, 1, 1);
                    func_800A1618(1);
                    func_80090358(sp38, 1.0f, 0, 0);
                    return;
                }
                if (p->PropID == 0x24E) {
                    w = *(u32 *)((u8 *)p + 0xC);
                    gcgoto_entrypoint_4(arg1, arg2, sp38[1], (f32)(w >> 23), w & 0x7FFFFF);
                    return;
                }
                w = *(u32 *)((u8 *)p + 0xC);
                gcgoto_entrypoint_4(arg1, arg2, sp44[1], (f32)(w >> 23), w & 0x7FFFFF);
                return;
            }
        }
        func_8080011C_gcgoto(arg1, arg2, 0, 1);
    }
}
#endif

void func_808003D0_gcgoto(s32 arg0, s32 arg1) {
    f32 pos[3];
    f32 pad[2];

    if (D_80127194.unk42C == 0) {
        if (arg0 != 0) {
            ml_vec3s_to_vec3f(pos, (s16 *)arg0);
            func_808001E0_gcgoto(pos, arg1 >> 8, arg1 & 0xFF, 0);
        } else {
            func_808001E0_gcgoto(NULL, arg1 >> 8, arg1 & 0xFF, 1);
        }
    }
}

void gcgoto_entrypoint_3(s32 arg0, s32 arg1, s32 arg2) {
    func_808003D0_gcgoto(arg0, (arg1 << 8) + arg2);
}

void gcgoto_entrypoint_4(s32 arg0, s32 arg1, f32 arg2, f32 arg3, s32 arg4) {
    f32 sp44[3];
    f32 sp38[3];
    f32 sp2C[3];

    activePlayer_getCoords(sp44);
    ml_vec3f_getVecFromYaw(sp2C, arg3, ml_map_f((f32)arg4, 0.0f, 200.0f, 10.0f, 800.0f));
    sp2C[0] += sp44[0];
    sp2C[1] += sp44[1];
    sp2C[2] += sp44[2];
    sp38[0] = sp2C[0];
    sp38[1] = arg2;
    sp38[2] = sp2C[2];
    _plcamera_entrypoint_11(character_getActiveIndex(), sp38);
    func_8080011C_gcgoto(arg0, arg1, 1, 1);
    func_800A1618(1);
    func_80090358(sp38, 1.0f, 0, 0);
}

void gcgoto_entrypoint_5(s32 arg0, s32 arg1, f32 arg2) {
    f32 pos[3];

    activePlayer_getCoords(pos);
    gcgoto_entrypoint_4(arg0, arg1, pos[1], arg2, 0x25);
}

void gcgoto_entrypoint_6(s32 arg0, s32 arg1) {
    func_8080011C_gcgoto(arg0, arg1, 0, 1);
}

void gcgoto_entrypoint_7(s32 arg0, s32 arg1) {
}
void gcgoto_entrypoint_8(s32 arg0, s32 arg1) {
    if (func_80015FA0(0) == 1) {
        func_800A7AD4(1, 2);
        func_800FC1CC(0, 0x320);
        func_800FE3EC();
        gcgoto_entrypoint_7(arg0, arg1);
    }
}

void gcgoto_entrypoint_9(s32 arg0, s32 arg1) {
    if (activePlayer_getTransformation() == 8) {
        func_808003D0_gcgoto(arg0, 0xBC02);
    }
}

void gcgoto_entrypoint_10(s32 arg0, s32 arg1) {
    if (activePlayer_getTransformation() == 8) {
        func_808003D0_gcgoto(arg0, 0xC403);
    }
}

void gcgoto_entrypoint_11(s32 arg0, u32 arg1)
{
    s32 sp1C;
    s32 sp18;

    _sutempleboss_entrypoint_0(arg0, &sp1C, &sp18);
    if (sp1C != 0)
    {
        func_808003D0_gcgoto(arg0, (sp1C << 8) + sp18);
    }
}

void gcgoto_entrypoint_12(void) {
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/gc/goto/gcgoto_entrypoint_13.s")
#else
// NONMATCHING: address formed as base register + 0x42C/0x430 offsets; original folds 0x42C into the addiu
void gcgoto_entrypoint_13(void) {
    D_80127194.unk42C = 0;
    D_80127194.unk430 = 0;
}
#endif

void gcgoto_entrypoint_14(s32 arg0) {
    D_80127194.unk42C = arg0;
}

s32 gcgoto_entrypoint_15(void) {
    return D_80127194.unk42C;
}
