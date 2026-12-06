#include "core2/1E97EF0.h"

extern s32 D_801285B0;
extern s32 D_80128728;
extern s32 D_8012872C;
extern s32 D_80128760;

typedef struct {
    s32 unk0;
    s32 unk4;
    s32 unk8;
    s32 unkC;
    s32 unk10[6];
    u8 pad28;
    u8 unk29;
    u8 unk2A;
    u8 unk2B;
} Struct1E97EF0_2C;

typedef struct {
    Struct1E97EF0_2C unk0[3];
    s8 unk84;
    u8 unk85;
    u8 unk86;
    u8 unk87;
    s32 unk88[1];
} Struct_801285B0;

#define D_801285B0_s (*(Struct_801285B0 *)&D_801285B0)
#define D_801285B0_u8(off) (((u8 *)&D_801285B0)[off])
#define D_801285B0_s32(off) (*(s32 *)((u8 *)&D_801285B0 + (off)))

extern Struct1E97EF0_2C D_801285B4[];
extern Struct1E97EF0_2C D_801285BC[];
extern Struct1E97EF0_2C D_801285C4[];
extern Struct1E97EF0_2C D_801285D0[];
extern u8 D_80128627;
extern s8 D_80128634;
extern s32 D_80128730[3];
extern s32 D_80128734;
extern s32 D_8012873C[3];
extern s32 D_80128748[3];
extern s32 D_80128754[3];
extern u8 D_801285B3;
extern u8 D_80128608;

void _gcmapsects_entrypoint_17(void *);
void _gcmapsects_entrypoint_8(void *);
void _gcmapsects_entrypoint_9(void *);
void _gcmapDll_entrypoint_1(void *);
void _gcmapsects_entrypoint_18(void *, s32);
void _gcmapsects_entrypoint_19(void *, s32);
s32 _gcmapsects_entrypoint_6(void *, s32, s32);
s32 _gcmapsects_entrypoint_24(void *);
void _gcmapDll_entrypoint_3(void *);
void _gcmapDll_entrypoint_6(void *, s32);
void _idworldmake_entrypoint_6(s32);
void _idworldmake_entrypoint_7(s32, s32, s32);
void _vpmodule_entrypoint_4(s32, s32, s32, s32);
void func_800C6A28(void *, void *, void *, void *);
s32 func_800BF0E0(f32 *, f32 *, f32, f32 *, s32, s32);
s32 func_800BF228(s32, s32, s32, s32);
s32 func_800BEB4C(void);
void func_800BE7F8(s32, s32);
void ml_vec3i_copy(s32 dst[3], s32 src[3]);
s32 func_800B27A0(s32);
u8 *func_800BF704(void);
void func_800BF774(void);
void func_800DF738(void *);
void func_800DF83C(s32);
void func_800DF830(s32);
void func_800DF7E8(u8);
void func_800DF5D8(u32, u32, u32, s32);
void func_800DF7DC(s32);
void func_800DF818(s32);
f32 func_800DF428(f32);
void func_800DF440(s32);
void func_800DF4B0(s32);
void *func_800DE448(f32 *, f32 *, f32, f32 *, s32);
void _vpmodule_entrypoint_3(s32, s32, s32);
s32 func_800EA340(void);
void _glid_entrypoint_5(s32, s32);
void _glid_entrypoint_6(s32, s32);
void ml_vec3f_clear(f32[3]);
s32 func_800AD2C8(s32, s32, s32, s32, f32 *, s32, s32, f32);
s32 _gcmapsects_entrypoint_20(void *, s32, s32, s32, s32, f32);
s32 func_800BED70(s32, s32, s32, s32, f32);
s32 _gcmapsects_entrypoint_26(void *, s32, s32, s32, s32);
s32 func_800AC978(s32, s32, s32, s32, s32, s32);
s32 func_800F9F90(s32, s32);
s32 func_800EE5D8(s32);
s32 defrag(s32);
s32 func_800DC060(s32);
s32 _rtlight_entrypoint_2(s32, s32, s32, s32);
void _vpmodule_entrypoint_2(s32, s32);

f32 func_800BE600(f32 arg0[3], u32 arg1) {
    s32 phi_s2;
    f32 sp70[3];
    f32 sp64[3];
    f32 sp58[3];
    s32 temp_s1;
    s32 phi_s1;

    sp64[0] = arg0[0];
    sp64[1] = arg0[1];
    sp64[2] = arg0[2];
    sp64[1] += 200.0f;

    sp58[0] = arg0[0];
    sp58[1] = arg0[1];
    sp58[2] = arg0[2];
    sp58[1] -= 2000.0f;
    if (func_800BEF00(sp64, sp58, sp70, arg1)) {
        return sp58[1];
    }
    phi_s2 = 150;
    phi_s1 = 1000;
    do {
        sp64[0] = arg0[0];
        sp64[1] = arg0[1];
        sp64[2] = arg0[2];
        sp64[0] += rand_fBounded(-1.0f, 1.0f);
        sp64[1] += (f32)phi_s2;
        sp64[2] += rand_fBounded(-1.0f, 1.0f);
        sp58[0] = arg0[0];
        sp58[1] = arg0[1];
        sp58[2] = arg0[2];
        sp58[0] += rand_fBounded(-1.0f, 1.0f);
        sp58[1] -= (f32)phi_s1;
        sp58[2] += rand_fBounded(-1.0f, 1.0f);
        if (func_800BEF00(&sp64, &sp58, &sp70, arg1)) {
            return sp58[1];
        }
        phi_s1 += 2000;
        phi_s2 += 300;
    } while (phi_s1 != 51000);
    return 0.0f;
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core2/1E97EF0/func_800BE7F8.s")
#else
// NONMATCHING: D_801285B0 colour bytes loaded via own lui each, original uses one base register
extern f32 D_801257B0;
void func_800BE7F8(s32 arg0, s32 arg1) {
    Struct1E97EF0_2C *p = &D_801285B0_s.unk0[arg1];
    u8 c0, c1, c2;

    if (p->unkC != 0 && p->unk2B != 0) {
        func_800BF774();
        func_800DF738((void *)D_80128728);
        if (p == D_801285B0_s.unk0) {
            func_800DF83C(D_8012872C);
        }
        func_800DF830(p != D_801285B0_s.unk0 ? 2 : 1);
        if (p->pad28 != 0) {
            func_800DF7E8(p->pad28);
        }
        c0 = ((u8 *)&D_801285B0)[0x85];
        c1 = ((u8 *)&D_801285B0)[0x86];
        c2 = ((u8 *)&D_801285B0)[0x87];
        func_800DF5D8(c0, c1, c2, 0xFF);
        func_800DF7DC(p->unk10[5]);
        func_800DF818(p->unk10[p->unk29]);
        func_800DF428(D_801257B0);
        func_800DF440(0);
        func_800DF4B0(1);
        func_800DE448(NULL, NULL, 1.0f, NULL, p->unkC);
        if (p->unk10[3] != 0) {
            _vpmodule_entrypoint_3(p->unk10[3], p->unk10[2], p->unk10[p->unk29]);
        }
        if (p->unk10[1] != 0) {
            if (func_800EA340()) {
                if (p->unk4 != 0) {
                    _glid_entrypoint_6(p->unk4, p->unk10[p->unk29]);
                }
                p->unk29 ^= 1;
                if (p->unk4 != 0) {
                    _glid_entrypoint_5(p->unk4, p->unk10[p->unk29]);
                }
            }
        }
    }
}
#endif

void func_800BE9B0(void) {
    if (D_801285B0_u8(0x77)) {
        _gcmapsects_entrypoint_17(&D_801285B0);
    }
}

void func_800BE9E4(s32 arg0) {
    func_800BE7F8(arg0, 0);
    if (D_801285B0_u8(0x77)) {
        _gcmapsects_entrypoint_18(&D_801285B0, arg0);
    }
}

void func_800BEA24(s32 arg0) {
    func_800BE7F8(arg0, 1);
    if (D_801285B0_u8(0x77)) {
        _gcmapsects_entrypoint_19(&D_801285B0, arg0);
    }
}

f32 func_800BEA64(f32 arg0[3]) {
    return func_800BE600(arg0, 0x20020);
}

s32 func_800BEA88(s32 arg0) {
    return D_801285B4[arg0].unk0;
}

s32 func_800BEAAC(s32 arg0, s32 arg1);

s32 func_800BEAAC(s32 arg0, s32 arg1) {
    if (D_80128627) {
        return _gcmapsects_entrypoint_6(&D_801285B0, arg0, arg1);
    }
    return 0;
}

void func_800BEAF4(void) {
    if (D_801285B0_u8(0x77)) {
        _gcmapsects_entrypoint_8(&D_801285B0);
    }
}

s32 func_800BEB28(s32 arg0) {
    return D_801285BC[arg0].unk0;
}

s32 func_800BEB4C()
{
    return D_80128760;
}

void func_800BEB58(s32 arg0) {
    D_80128760 = arg0;
}

s32 func_800BEB64(s32 arg0) {
    Struct1E97EF0_2C *p = &D_801285B0_s.unk0[arg0];

    return p->unk10[p->unk29];
}

s32 func_800BEB98(s32 arg0) {
    return D_801285C4[arg0].unk0 ? 2 : 1;
}

s32 func_800BEBD4(s32 arg0) {
    return func_800B27A0(D_801285BC[arg0].unk0);
}

s32 func_800BEC10()
{
    return D_80128728;
}

s32 func_800BEC1C()
{
    return D_8012872C;
}

s32 func_800BEC28(s32 arg0) {
    return D_801285D0[arg0].unk0;
}

void func_800E37E8(s32 *, s32 *, s32);
void func_800BECE0(s32 *, s32 *);

typedef struct {
    u8 pad0[0x5E];
    s8 unk5E[3];
    s8 unk61[3];
} Struct_800BEC4C;

void func_800BEC4C(s32 *arg0, s32 *arg1, s32 arg2) {
    s32 i;

    func_800BECE0(arg0, arg1);
    func_800E37E8(arg0, arg1, arg2);
    for (i = 0; i < 3; i++) {
        arg0[i] += ((Struct_800BEC4C *)&D_801285B0)->unk5E[i];
        arg1[i] += ((Struct_800BEC4C *)&D_801285B0)->unk61[i];
    }
}

f32 func_800BECCC(void) {
    return D_80128734;
}

void func_800BECE0(s32 *arg0, s32 *arg1) {
    ml_vec3i_copy(arg0, D_80128730);
    ml_vec3i_copy(arg1, D_8012873C);
}

void func_800BED18(s32 *arg0, s32 *arg1) {
    ml_vec3i_copy(arg0, D_80128748);
    ml_vec3i_copy(arg1, D_80128754);
}

void func_800BED50(f32 arg0[3])
{
    func_800BE600(arg0,0x1F00);
}

s32 func_800BED70(s32 arg0, s32 arg1, s32 arg2, s32 arg3, f32 arg4) {
    f32 sp34[3];
    s32 ret;

    if (D_801285B0_s.unk0[0].unk2A != 0) {
        ml_vec3f_clear(sp34);
        ret = func_800AD2C8(D_801285B0_s.unk0[0].unk0, D_801285B0_s.unk0[0].unk10[D_801285B0_s.unk0[0].unk29], arg0, arg1, sp34, arg2, arg3, arg4);
        if (ret != 0) {
            return ret;
        }
    }
    if (D_801285B0_u8(0x77)) {
        return _gcmapsects_entrypoint_20(&D_801285B0, arg0, arg1, arg2, arg3, arg4);
    }
    return 0;
}

s32 func_800AD894(s32, s32, s32, s32, s32, f32 *, f32);
s32 _gcmapsects_entrypoint_21(void *, s32, s32, s32, f32);

s32 func_800BEE40(f32 *arg0, f32 *arg1, f32 *arg2, f32 arg3) {
    f32 sp30[4];

    if (D_801285B0_s.unk0[0].unk2A != 0) {
        ml_vec3f_clear(sp30);
        if (func_800AD894(D_801285B0_s.unk0[0].unk0, D_801285B0_s.unk0[0].unk10[D_801285B0_s.unk0[0].unk29], arg0, arg1, arg2, sp30, arg3) != 0) {
            return 1;
        }
    }
    if (D_801285B0_u8(0x77)) {
        return _gcmapsects_entrypoint_21(&D_801285B0, arg0, arg1, arg2, arg3);
    }
    return 0;
}

s32 _gcmapsects_entrypoint_22(void *, f32 *, f32 *, f32 *, s32);
s32 func_800AB0BC(s32, s32, f32 *, f32 *, f32 *, s32);
typedef struct {
    u8 pad0[0x1B0];
    s32 unk1B0;
} Struct_1B0;
s32 func_800BEF00(f32 *arg0, f32 *arg1, f32 *arg2, s32 arg3) {
    s32 ret;
    s32 r;

    ret = 0;
    ((Struct_1B0 *)&D_801285B0)->unk1B0 = 0;
    if (((u8 *)&D_801285B0)[0x56] != 0) {
        if ((arg3 & 0x1F00) != 0x1F00) {
            if (D_801285B0_u8(0x77)) {
                ret = _gcmapsects_entrypoint_22(&D_801285B0, arg0, arg1, arg2, arg3);
            }
            if (ret == 0) {
                if (D_801285B0_s.unk0[0].unk2A != 0) {
                    ret = func_800AB0BC(D_801285B0_s.unk0[0].unk0, D_801285B0_s.unk0[0].unk10[D_801285B0_s.unk0[0].unk29], arg0, arg1, arg2, arg3);
                }
            }
        }
        r = func_800AB0BC(D_801285B0_s32(0x2C), ((s32 *)((u8 *)&D_801285B0 + 0x3C))[D_801285B0_u8(0x55)], arg0, arg1, arg2, arg3);
        if (r != 0) {
            ((Struct_1B0 *)&D_801285B0)->unk1B0 = D_801285B0_s32(0x38);
            return r;
        }
        if (D_801285B0_u8(0x77)) {
            r = _gcmapsects_entrypoint_22(&D_801285B0, arg0, arg1, arg2, arg3);
            if (r != 0) {
                return r;
            }
        }
        if (ret != 0) {
            ((Struct_1B0 *)&D_801285B0)->unk1B0 = D_801285B0_s.unk0[0].unkC;
        }
        return ret;
    } else {
        if (D_801285B0_u8(0x77)) {
            ret = _gcmapsects_entrypoint_22(&D_801285B0, arg0, arg1, arg2, arg3);
        }
        if (ret == 0) {
            if (D_801285B0_s.unk0[0].unk2A != 0) {
                ret = func_800AB0BC(D_801285B0_s.unk0[0].unk0, D_801285B0_s.unk0[0].unk10[D_801285B0_s.unk0[0].unk29], arg0, arg1, arg2, arg3);
            }
        }
        if (ret != 0) {
            ((Struct_1B0 *)&D_801285B0)->unk1B0 = D_801285B0_s.unk0[0].unkC;
            return ret;
        }
        return 0;
    }
}

s32 _gcmapsects_entrypoint_23(void *, f32 *, f32 *, f32, f32 *, s32, s32);
s32 func_800AC638(s32, s32, f32 *, f32 *, f32, f32 *, s32, s32);
s32 func_800BF0E0(f32 *arg0, f32 *arg1, f32 arg2, f32 *arg3, s32 arg4, s32 arg5) {
    s32 ret;
    s32 r;

    ret = 0;
    ((Struct_1B0 *)&D_801285B0)->unk1B0 = 0;
    if (D_801285B0_u8(0x77) != 0) {
        ret = _gcmapsects_entrypoint_23(&D_801285B0, arg0, arg1, arg2, arg3, arg4, arg5);
    }
    if (ret == 0) {
        if (D_801285B0_s.unk0[0].unk2A != 0) {
            ret = func_800AC638(D_801285B0_s.unk0[0].unk0, D_801285B0_s.unk0[0].unk10[D_801285B0_s.unk0[0].unk29], arg0, arg1, arg2, arg3, arg4, arg5);
        }
    }
    if (ret != 0) {
        ((Struct_1B0 *)&D_801285B0)->unk1B0 = D_801285B0_s.unk0[0].unkC;
    }
    if (D_801285B0_u8(0x56) == 0) {
        return ret;
    }
    r = func_800AC638(D_801285B0_s32(0x2C), ((s32 *)((u8 *)&D_801285B0 + 0x3C))[D_801285B0_u8(0x55)], arg0, arg1, arg2, arg3, arg4, arg5);
    if (r != 0) {
        ((Struct_1B0 *)&D_801285B0)->unk1B0 = D_801285B0_s32(0x38);
        return r;
    }
    return ret;
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core2/1E97EF0/func_800BF228.s")
#else
// NONMATCHING: addu operand order swapped (addu t1,s0,t0 vs addu t1,t0,s0) x2
s32 func_800BF228(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    s32 ret;
    s32 r;

    ret = 0;
    D_801285B0_s32(0x1B0) = 0;
    if (D_801285B0_u8(0x77)) {
        ret = _gcmapsects_entrypoint_26(&D_801285B0, arg0, arg1, arg2, arg3);
    }
    if (ret == 0) {
        if (D_801285B0_u8(0x2A)) {
            ret = func_800AC978(D_801285B0_s32(0), D_801285B0_s32(0x10 + D_801285B0_u8(0x29) * 4), arg0, arg1, arg2, arg3);
        }
    }
    if (ret != 0) {
        D_801285B0_s32(0x1B0) = D_801285B0_s32(0xC);
    }
    if (D_801285B0_u8(0x56) == 0) {
        return ret;
    }
    r = func_800AC978(D_801285B0_s32(0x2C), ((s32 *)((u8 *)&D_801285B0 + 0x3C))[D_801285B0_u8(0x55)], arg0, arg1, arg2, arg3);
    if (r != 0) {
        D_801285B0_s32(0x1B0) = D_801285B0_s32(0x38);
        return r;
    }
    return ret;
}
#endif

void ml_vec3f_copy(f32 *, f32 *);
void ml_getdiff_vec3f(f32 *, f32 *, f32 *);
void ml_vec3f_set_length(f32 *, s32);
void ml_vec3f_add(f32 *, f32 *);
void ml_vec3f_subtract(f32 *, f32 *);

s32 func_800BF340(f32 *arg0, f32 *arg1, f32 *arg2, s32 arg3, s32 arg4) {
    f32 sp34[3];
    f32 sp28[3];
    s32 ret;

    ml_vec3f_copy(sp28, arg1);
    ml_getdiff_vec3f(sp34, sp28, arg0);
    ml_vec3f_set_length(sp34, arg4);
    ml_vec3f_add(sp28, sp34);
    ret = func_800BEF00(arg0, sp28, arg2, arg3);
    if (ret == 0) {
        return 0;
    }
    ml_vec3f_subtract(sp28, sp34);
    ml_vec3f_copy(arg1, sp28);
    return ret;
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core2/1E97EF0/func_800BF3E4.s")
#else
// NONMATCHING: original materialises both != 0 with sltu; compiler folds and uses beqzl + extra move
s32 func_800BF3E4(void)
{
    if (*(u16 *)((u8 *)&D_801285B0 + 0x5A) != 0 || *(u8 *)((u8 *)&D_801285B0 + 0x77) != 0) {
        return *(u16 *)((u8 *)&D_801285B0 + 0x5C) != 0;
    }
    return 0;
}
#endif

void func_800BF420()
{
    _gcmapDll_entrypoint_4(&D_801285B0);
}

void func_800BF444(void) {
    _gcmapDll_entrypoint_3(&D_801285B0);
    func_800C6A28(func_800BEF00, func_800BF0E0, func_800BF228, func_800BEB4C);
}

void func_800BF48C(s32 arg0, s32 arg1, s32 arg2) {
    D_801285B0_s.unk85 = arg0;
    D_801285B0_s.unk86 = arg1;
    D_801285B0_s.unk87 = arg2;
}

void func_800BF4A4(s32 arg0, s32 arg1) {
    Struct1E97EF0_2C *p = &D_801285B0_s.unk0[arg0];

    if (p->unk0 != 0) {
        p->unk2A = arg1;
    }
}

typedef struct {
    s32 unk0;
    s32 unk4;
    u8 pad8[0x23];
    u8 unk2B;
} Struct_800BF4DC;

void _idworldmake_entrypoint_5(s32);

void func_800BF4DC(s32 arg0, s32 arg1)
{
    if (arg1 != ((Struct_800BF4DC *)&D_801285B0)[arg0].unk2B) {
        if (((Struct_800BF4DC *)&D_801285B0)[arg0].unk4 != 0) {
            _idworldmake_entrypoint_5(((Struct_800BF4DC *)&D_801285B0)[arg0].unk4);
        }
    }
    ((Struct_800BF4DC *)&D_801285B0)[arg0].unk2B = arg1;
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core2/1E97EF0/func_800BF544.s")
#else
// NONMATCHING: temp register $a3 in original, $a1 in mine; everything else same
void func_800BF544(s32 arg0) {
    if (D_801285B4[arg0].unk0 != 0) {
        _idworldmake_entrypoint_6(D_801285B4[arg0].unk0);
    }
}
#endif

void func_800BF58C(void) {
    if (D_801285B0_s32(0x178)) {
        D_801285B0_s32(0x178) = func_800DC060(D_801285B0_s32(0x178));
    }
    if (D_801285B0_s32(0x17C)) {
        D_801285B0_s32(0x17C) = defrag(D_801285B0_s32(0x17C));
    }
    if (D_801285B0_s32(0x4)) {
        D_801285B0_s32(0x4) = func_800EE5D8(D_801285B0_s32(0x4));
    }
    if (D_801285B0_s32(0x30)) {
        D_801285B0_s32(0x30) = func_800EE5D8(D_801285B0_s32(0x30));
    }
    if (D_801285B0_s32(0x1C)) {
        D_801285B0_s32(0x1C) = func_800F9F90(D_801285B0_s32(0x1C), D_801285B0_s32(0x18));
    }
    if (D_801285B0_s32(0x48)) {
        D_801285B0_s32(0x48) = func_800F9F90(D_801285B0_s32(0x48), D_801285B0_s32(0x44));
    }
    if (D_801285B0_s32(0x8)) {
        D_801285B0_s32(0x8) = defrag(D_801285B0_s32(0x8));
    }
    if (D_801285B0_s32(0x34)) {
        D_801285B0_s32(0x34) = defrag(D_801285B0_s32(0x34));
    }
    if (D_801285B0_u8(0x77)) {
        D_801285B0_s32(0x68) = defrag(D_801285B0_s32(0x68));
    }
}

void func_800BF68C(void) {
    _gcmapDll_entrypoint_1(&D_801285B0);
    D_80128634 = -1;
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core2/1E97EF0/func_800BF6B8.s")
#else
// NONMATCHING: same instructions as the original; &D_801285B0 is the argument of _gcmapsects_entrypoint_24
s32 func_800BF6B8(void) {
    if (D_801285B0_u8(0x77)) {
        if (_gcmapsects_entrypoint_24(&D_801285B0)) {
            return 2;
        }
        return 1;
    }
    return 0;
}
#endif

u8 *func_800BF704(void) {
    return (u8 *)&D_801285B0;
}

void func_800BF710(void) {
    if (D_801285B0_u8(0x77)) {
        _gcmapsects_entrypoint_9(&D_801285B0);
    }
}

void func_800BF744(s32 arg0, s32 arg1) {
    D_801285B0_s.unk88[arg0] = arg1;
    if (D_801285B0_s.unk88[0] < arg0) {
        D_801285B0_s.unk88[0] = arg0;
    }
}

void func_800DF744(s32, s32);

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core2/1E97EF0/func_800BF774.s")
#else
// NONMATCHING: $s1 spill and D_801285B4 address load scheduled before the loop test
void func_800BF774(void) {
    u8 *p;
    s32 i;

    p = (u8 *)&D_801285B4;
    for (i = 1; i <= D_801285B0_s.unk88[0]; i++) {
        func_800DF744(i, *(s32 *)(p + 0x88));
        p += 4;
    }
}
#endif

void func_800BF7E0(void) {
    if (D_801285B0_s32(0x8)) {
        _rtlight_entrypoint_2(D_801285B0_s32(0x8), func_800BEB64(0), func_800BEBD4(0), func_800BEB98(0));
    }
    if (D_801285B0_s32(0x34)) {
        _rtlight_entrypoint_2(D_801285B0_s32(0x34), func_800BEB64(1), func_800BEBD4(1), func_800BEB98(1));
    }
    if (D_801285B0_s32(0x1C)) {
        _vpmodule_entrypoint_2(D_801285B0_s32(0x1C), D_801285B0_s32(0x18));
    }
    if (D_801285B0_s32(0x48)) {
        _vpmodule_entrypoint_2(D_801285B0_s32(0x48), D_801285B0_s32(0x44));
    }
}

u8 func_800BF8B0(void) {
    return D_80128627;
}

void func_800BF8BC(s32 arg0) {
    _gcmapDll_entrypoint_6(&D_801285B0, arg0);
}

s32 _dbvpl_entrypoint_0(s32);

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core2/1E97EF0/func_800BF8E4.s")
#else
// NONMATCHING: register allocation/scheduling only (bases CSEd, 1/2 swapped between s2/s3, dead move a1,zero)
s32 func_800BF8E4(void) {
    u8 *p;
    s32 t;

    if (D_801285B0_s.unk84 == -1) {
        D_801285B0_s.unk84 = 0;
        for (p = (u8 *)&D_801285B0; p != &D_80128608; p += 0x2C) {
            t = *(s32 *)(p + 0x8);
            if (t != 0) {
                D_801285B0_s.unk84 = 1;
            }
            if (*(s32 *)(p + 0x1C) != 0) {
                if (_dbvpl_entrypoint_0(*(s32 *)(p + 0x18)) != 0) {
                    D_801285B0_s.unk84 = 2;
                }
            }
        }
    }
    return D_80128634;
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core2/1E97EF0/func_800BF99C.s")
#else
// NONMATCHING: frame 0x28 vs 0x20, stack slots shifted 8 (one local too many)
void func_800BF99C(s32 arg0, s32 arg1, s32 arg2) {
    Struct1E97EF0_2C *p;
    s32 t;

    p = &D_801285B0_s.unk0[arg0];
    t = p->unk10[3];
    if (t != 0) {
        _vpmodule_entrypoint_4(t, p->unk10[2], arg1, arg2);
    }
    if (p->unk4 != 0) {
        _idworldmake_entrypoint_7(p->unk4, arg1, arg2);
    }
}
#endif

typedef struct {
    u8 pad0[0x180];
    s32 unk180[3];
    s32 unk18C[3];
} Struct_800BFA1C;

s32 func_800BFA1C(f32 *arg0) {
    s32 i;

    for (i = 0; i < 3; i++) {
        if (arg0[i] < (f32)(((Struct_800BFA1C *)&D_801285B0)->unk180[i] - 100)) {
            return 0;
        }
        if ((f32)(((Struct_800BFA1C *)&D_801285B0)->unk18C[i] + 100) < arg0[i]) {
            return 0;
        }
    }
    return 1;
}

s32 func_800BFAA4(void) {
    return func_800BF704()[0x77];
}
