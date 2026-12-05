#include "common.h"
#ifdef NONMATCHING
/* func_800ED964 is defined K&R below; the header prototype (f32, f32) does not fit its pointer argument */
#define func_800ED964 func_800ED964_hdr
#endif
#include "core2/1EC6180.h"
#ifdef NONMATCHING
#undef func_800ED964
#endif

#include "gl/id.h"
#include "core2/1EB5980.h"
#include "core2/1EB2840.h"

extern s16 D_80123580[];
extern void ml_vec3f_assign_value(f32 *, f32, f32, f32);
extern void func_800EF9A8(f32 *, f32 *, f32);

void func_800EC890(s32 arg0) 
{
}
void func_800EC898(unkStruct800EC898* arg0, s32 arg1, s32 arg2, s32 arg3) {
    unkStruct800EC898_var_t0* var_t0;
    unkStruct800EC898_var_t0* var_t7;
    s32 var_v1;
    s32 temp_lo;
    s32 temp_v0;
    s16 temp_v0_2;
    int new_var;

    temp_v0 = map_getCurrent();
    var_t0 = (unkStruct800EC898_var_t0*) D_80123580;
    var_t7 = (unkStruct800EC898_var_t0*) D_80123580;
    while (var_t0->unk0 != 0) {
        if ((temp_v0 != var_t0->unk0) || (arg3 != var_t0->unk2)) {
        }
        else { 
            break; 
        }
        var_t0++;
    }
    arg0->unk14 = 2048.0f / ((f32)(var_t0->unk4));
    arg0->unkC = (f32)((var_t0->unk6 << 6));
    _glidmake_entrypoint_2(arg2, arg3, arg0, (s32)(((u8*)arg0) + 6));
    temp_lo = arg1 / 10;
    do {
    } while (0);
    if (temp_lo & 1) {
        arg0->unk1A = 0;
    } else {
        arg0->unk1A = 1;
    }
    if (temp_lo & 2) {
        arg0->unk1B = 0;
    } else {
        arg0->unk1B = 1;
    }
    if (temp_lo & 4) {
        arg0->unk1C = 0;
    } else {
        arg0->unk1C = 1;
    }
    temp_v0_2 = arg0->unk18;
    if (temp_v0_2 == 0) {
        arg0->unk1C = (new_var = 0);
        return;
    }
    arg0->unk10 = (f32)(50.0f / ((f32)temp_v0_2));
}

typedef struct {
    u8 unk0;
    u8 unk1;
    u8 unk2;
    u8 unk3;
    u8 unk4;
    u8 unk5;
    u8 unk6;
    u8 unk7;
    u8 unk8;
    u8 unk9;
    u8 unkA;
    u8 unkB;
    u8 unkC;
    u8 unkD;
    u8 unkE;
    u8 unkF;
} unkStruct800ED144_arg2;

void func_800EC9E0(s32 arg0, s32 arg1, s32 arg2) {
}
typedef struct {
    u8 pad00[0x50];
    f32 unk50;
    f32 unk54;
    f32 unk58;
    f32 unk5C;
    f32 unk60;
    f32 unk64;
    f32 unk68;
    f32 unk6C;
    f32 unk70;
    f32 unk74;
} unkStruct800EC9F0;

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EC6180/func_800EC9F0.s")
#else
// NONMATCHING: load order of the scale field vs the stack delta, commutative mul operand order, last sb not in delay slot
void func_800EC9F0(s32 arg0, unkStruct800ED144_arg2 *arg1, unkStruct800ED144_arg2 *arg2, s32 arg3, unkStruct800EC9F0 *arg4) {
    unkStruct800ED144_arg2 *end;
    f32 d[4];
    f32 r;

    end = (unkStruct800ED144_arg2 *)((arg3 * 0x10) + (u8 *)arg1);
    r = arg4->unk70 / arg4->unk74;
    d[0] = (arg4->unk60 - arg4->unk50) * r;
    d[1] = (arg4->unk64 - arg4->unk54) * r;
    d[2] = (arg4->unk68 - arg4->unk58) * r;
    d[3] = (arg4->unk6C - arg4->unk5C) * r;

    if (arg1 < end) {
        do {
            arg2->unkC = (u8)((f32)arg1->unkC * (arg4->unk50 + d[0]));
            arg2->unkD = (u8)((f32)arg1->unkD * (arg4->unk54 + d[1]));
            arg2->unkE = (u8)((f32)arg1->unkE * (arg4->unk58 + d[2]));
            arg2->unkF = (u8)((f32)arg1->unkF * (arg4->unk5C + d[3]));
            arg1 = (unkStruct800ED144_arg2 *)((u8 *)arg1 + 0x10);
            arg2++;
        } while (arg1 < end);
    }
}
#endif

void func_800ECD60(s32 arg0, unkStruct800ECD60_var1 *arg1, unkStruct800ECD60_var1 *arg2, s32 arg3, unkStruct800ECD60 *arg4) {
    unkStruct800ECD60_var1 *end;
    f32 sp28[3];
    f32 temp_f0;

    temp_f0 = arg4->unk44 / arg4->unk48;
    temp_f0 = temp_f0 * temp_f0 * temp_f0 * temp_f0;

    func_800EFE50(
        sp28,
        &arg4->unk2C,
        &arg4->unk38,
        temp_f0
    );

    end = (unkStruct800ECD60_var1 *)((arg3 * 0x10) + (u8 *)arg1);

    if (arg1 < end) {
        do {
            arg2->unk0 = (s16)((f32)arg1->unk0 + sp28[0]);
            arg2->unk2 = (s16)((f32)arg1->unk2 + sp28[1]);
            arg2->unk4 = (s16)((f32)arg1->unk4 + sp28[2]);

            arg1 = (unkStruct800ECD60_var1 *)((u8 *)arg1 + 0x10);
            arg2 = (unkStruct800ECD60_var1 *)((u8 *)arg2 + 0x10);
        } while (arg1 < end);
    }
}

void func_800ECEEC(s32 arg0, unkStruct800ECD60_var1 *arg1, unkStruct800ECD60_var1 *arg2, s32 arg3, unkStruct800ECD60 *arg4) {
    unkStruct800ECD60_var1 *end;
    f32 sp28[3];
    f32 temp_f0;

    temp_f0 = arg4->unk44 / arg4->unk48;

    func_800EFE50(
        sp28,
        &arg4->unk2C,
        &arg4->unk38,
        temp_f0
    );

    end = (unkStruct800ECD60_var1 *)((arg3 * 0x10) + (u8 *)arg1);

    if (arg1 < end) {
        do {
            arg2->unk0 = (s16)((f32)arg1->unk0 + sp28[0]);
            arg2->unk2 = (s16)((f32)arg1->unk2 + sp28[1]);
            arg2->unk4 = (s16)((f32)arg1->unk4 + sp28[2]);

            arg1 = (unkStruct800ECD60_var1 *)((u8 *)arg1 + 0x10);
            arg2 = (unkStruct800ECD60_var1 *)((u8 *)arg2 + 0x10);
        } while (arg1 < end);
    }
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EC6180/func_800ED064.s")
#else
// NONMATCHING: same ops; float regs, loop store order and delay slot differ
typedef struct {
    u8 pad00[4];
    f32 unk4;
    f32 unk8;
    u8 pad0C[0x44 - 0xC];
    f32 unk44;
    f32 unk48;
} unkStruct800ED064;

void func_800ED064(s32 arg0, unkStruct800ECD60_var1 *arg1, unkStruct800ECD60_var1 *arg2, s32 arg3, unkStruct800ED064 *arg4) {
    unkStruct800ECD60_var1 *end;
    f32 r;
    s16 val;
    s16 t;

    r = arg4->unk44 / arg4->unk48;
    val = (s16)((arg4->unk8 - arg4->unk4) * r + arg4->unk4);
    end = (unkStruct800ECD60_var1 *)((arg3 * 0x10) + (u8 *)arg1);

    if (arg1 < end) {
        do {
            t = arg1->unk2;
            arg1 = (unkStruct800ECD60_var1 *)((u8 *)arg1 + 0x10);
            arg2 = (unkStruct800ECD60_var1 *)((u8 *)arg2 + 0x10);
            arg2->unk2 = t + val;
        } while (arg1 < end);
    }
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EC6180/func_800ED0D4.s")
#else
// NONMATCHING: same ops; float regs, loop store order and delay slot differ
typedef struct {
    u8 pad00[4];
    f32 unk4;
    f32 unk8;
    u8 pad0C[0x44 - 0xC];
    f32 unk44;
    f32 unk48;
} unkStruct800ED0D4;

void func_800ED0D4(s32 arg0, unkStruct800ECD60_var1 *arg1, unkStruct800ECD60_var1 *arg2, s32 arg3, unkStruct800ED0D4 *arg4) {
    unkStruct800ECD60_var1 *end;
    f32 r;
    s16 val;
    s16 t;

    r = arg4->unk44 / arg4->unk48;
    val = (s16)((arg4->unk8 - arg4->unk4) * r + arg4->unk4);
    end = (unkStruct800ECD60_var1 *)((arg3 * 0x10) + (u8 *)arg1);

    if (arg1 < end) {
        do {
            t = arg1->unk4;
            arg1 = (unkStruct800ECD60_var1 *)((u8 *)arg1 + 0x10);
            arg2 = (unkStruct800ECD60_var1 *)((u8 *)arg2 + 0x10);
            arg2->unk4 = t + val;
        } while (arg1 < end);
    }
}
#endif

typedef struct {
    u8 pad00[0x78];
    f32 unk78;
    f32 unk7C;
    f32 unk80;
    f32 unk84;
    f32 unk88;
    f32 unk8C;
    f32 unk90;
    f32 unk94;
    f32 unk98;
    f32 unk9C;
} unkStruct800ED144;

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EC6180/func_800ED144.s")
#else
// NONMATCHING: scheduling only (lui/add.s/addiu order, and the last sb sits before bnez not in its delay slot)
void func_800ED144(s32 arg0, unkStruct800ECD60_var1 *arg1, unkStruct800ED144_arg2 *arg2, s32 arg3, unkStruct800ED144 *arg4) {
    unkStruct800ECD60_var1 *end;
    f32 d[4];
    f32 r;

    end = (unkStruct800ECD60_var1 *)((arg3 * 0x10) + (u8 *)arg1);
    r = arg4->unk98 / arg4->unk9C;
    d[0] = (arg4->unk88 - arg4->unk78) * r;
    d[1] = (arg4->unk8C - arg4->unk7C) * r;
    d[2] = (arg4->unk90 - arg4->unk80) * r;
    d[3] = (arg4->unk94 - arg4->unk84) * r;

    if (arg1 < end) {
        do {
            arg2->unkC = (u8)(d[0] + arg4->unk78);
            arg2->unkD = (u8)(d[1] + arg4->unk7C);
            arg2->unkE = (u8)(d[2] + arg4->unk80);
            arg2->unkF = (u8)(d[3] + arg4->unk84);
            arg1 = (unkStruct800ECD60_var1 *)((u8 *)arg1 + 0x10);
            arg2++;
        } while (arg1 < end);
    }
}
#endif

typedef struct {
    u8 pad00[0x78];
    f32 unk78;
    f32 unk7C;
    f32 unk80;
    f32 unk84;
    f32 unk88;
    f32 unk8C;
    f32 unk90;
    f32 unk94;
    f32 unk98;
    f32 unk9C;
} unkStruct800ED424;

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EC6180/func_800ED424.s")
#else
// NONMATCHING: scheduling only (two loads vs addiu a1 order; final sb not in the bnez delay slot)
void func_800ED424(s32 arg0, unkStruct800ED144_arg2 *arg1, unkStruct800ED144_arg2 *arg2, s32 arg3, unkStruct800ED424 *arg4) {
    unkStruct800ED144_arg2 *end;
    f32 d[4];
    f32 r;

    end = (unkStruct800ED144_arg2 *)((arg3 * 0x10) + (u8 *)arg1);
    r = arg4->unk98 / arg4->unk9C;
    d[0] = ((arg4->unk88 - arg4->unk78) * r + arg4->unk78) / 255.0f;
    d[1] = ((arg4->unk8C - arg4->unk7C) * r + arg4->unk7C) / 255.0f;
    d[2] = ((arg4->unk90 - arg4->unk80) * r + arg4->unk80) / 255.0f;
    d[3] = ((arg4->unk94 - arg4->unk84) * r + arg4->unk84) / 255.0f;

    if (arg1 < end) {
        do {
            arg2->unkC = (u8)(d[0] * (f32)arg1->unkC);
            arg2->unkD = (u8)(d[1] * (f32)arg1->unkD);
            arg2->unkE = (u8)(d[2] * (f32)arg1->unkE);
            arg2->unkF = (u8)(d[3] * (f32)arg1->unkF);
            arg1 = (unkStruct800ED144_arg2 *)((u8 *)arg1 + 0x10);
            arg2++;
        } while (arg1 < end);
    }
}
#endif

typedef struct {
    u8 pad00[0x84];
    f32 unk84;
    u8 pad88[0xC];
    f32 unk94;
    f32 unk98;
    f32 unk9C;
} unkStruct800ED79C;

void func_800ED79C(s32 arg0, unkStruct800ECD60_var1 *arg1, u8 *arg2, s32 arg3, unkStruct800ED79C *arg4) {
    unkStruct800ECD60_var1 *end;
    f32 r;
    s32 val;

    r = arg4->unk98 / arg4->unk9C;
    val = (arg4->unk94 - arg4->unk84) * r + arg4->unk84;
    end = (unkStruct800ECD60_var1 *)((arg3 * 0x10) + (u8 *)arg1);

    if (arg1 < end) {
        do {
            arg1 = (unkStruct800ECD60_var1 *)((u8 *)arg1 + 0x10);
            arg2 += 0x10;
            arg2[-1] = val;
        } while (arg1 < end);
    }
}

typedef struct {
    u8 pad00[4];
    f32 unk4;
    f32 unk8;
    u8 pad0C[0x14 - 0xC];
    s16 unk14;
    s16 unk16;
    s16 unk18;
    s16 unk1A;
    s16 unk1C;
    u8 pad1E[0x44 - 0x1E];
    f32 unk44;
    f32 unk48;
} unkStruct800ED7F8;

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EC6180/func_800ED7F8.s")
#else
// NONMATCHING: zero centre value reloaded from the stack instead of kept in $f22; frame 88 vs 96
void func_800ED7F8(s32 arg0, unkStruct800ECD60_var1 *arg1, unkStruct800ECD60_var1 *arg2, s32 arg3, unkStruct800ED7F8 *arg4) {
    unkStruct800ECD60_var1 *end;
    f32 v[3];
    f32 c[3];
    f32 r;
    f32 level;

    r = arg4->unk44 / arg4->unk48;
    level = (arg4->unk8 - arg4->unk4) * r + arg4->unk4;
    c[0] = (f32)(arg4->unk14 + arg4->unk1A) * 0.5f;
    c[2] = 0.0f;
    c[1] = (f32)(arg4->unk16 + arg4->unk1C) * 0.5f;

    end = (unkStruct800ECD60_var1 *)((arg3 * 0x10) + (u8 *)arg1);

    if (arg1 < end) {
        do {
            ml_vec3f_assign_value(v, (f32)arg1->unk0 - c[0], (f32)arg1->unk2 - c[1], c[2]);
            func_800EF9A8(v, v, level);
            arg2->unk0 = (s16)(v[0] + c[0]);
            arg2->unk2 = (s16)(v[1] + c[1]);
            arg1 = (unkStruct800ECD60_var1 *)((u8 *)arg1 + 0x10);
            arg2 = (unkStruct800ECD60_var1 *)((u8 *)arg2 + 0x10);
        } while (arg1 < end);
    }
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EC6180/func_800ED964.s")
#else
// NONMATCHING: same code; 1e-05f literal relocates against .rodata, not late_rodata D_80125E60
typedef struct {
    u8 pad0[0xC];
    void (*unkC)(void *);
    u8 pad10[0x48 - 0x10];
    f32 unk48;
} unkStruct800ED964;

f32 func_800ED964(arg0)
unkStruct800ED964 *arg0;
{
    if (arg0->unk48 == 0.0f) {
        arg0->unk48 = 9.999999747e-06f;
    }
    if (arg0->unkC != NULL) {
        arg0->unkC(arg0);
    }
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EC6180/func_800ED9B4.s")
#else
// NONMATCHING: depends on the K&R func_800ED964 above (header prototype is wrong)
typedef struct {
    u8 pad0[0x29];
    s8 unk29;
    u8 pad2A[0x2C - 0x2A];
    f32 unk2C;
    f32 unk30;
    f32 unk34;
    f32 unk38;
    f32 unk3C;
    f32 unk40;
    f32 unk44;
    f32 unk48;
    s16 unk4C;
    s16 unk4E;
} unkStruct800ED9B4;

typedef struct {
    f32 unk0;
    f32 unk4;
    f32 unk8;
} unkStruct800ED9B4_vec;

void func_800ED9B4(unkStruct800ED9B4 *arg0, unkStruct800ED9B4_vec *arg1, unkStruct800ED9B4_vec *arg2, f32 arg3, s32 arg4) {
    arg0->unk2C = arg1->unk0;
    arg0->unk30 = arg1->unk4;
    arg0->unk34 = arg1->unk8;
    arg0->unk38 = arg2->unk0;
    arg0->unk3C = arg2->unk4;
    arg0->unk40 = arg2->unk8;
    arg0->unk29 = 1;
    arg0->unk4C = 0;
    arg0->unk48 = arg3;
    arg0->unk44 = 0.0f;
    arg0->unk4E = arg4;
    func_800ED964(arg0);
}
#endif

s32 func_800EDA24(unkStruct800EE100* arg0) {
    return arg0->unk4C;
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EC6180/func_800EDA2C.s")
#else
// NONMATCHING: same code; result register is v1 instead of v0 (plus final move v0,v1)
typedef struct {
    u8 pad00[0x14];
    s16 unk14;
    s16 unk16;
    s16 unk18;
    s16 unk1A;
    s16 unk1C;
    s16 unk1E;
} unkStruct800EDA2C;

typedef struct {
    f32 unk0;
    f32 unk4;
    f32 unk8;
} unkStruct800EDA2C_vec;

s32 func_800EDA2C(unkStruct800EDA2C *arg0, unkStruct800EDA2C_vec *arg1) {
    s32 r;

    r = 0;
    if ((f32)arg0->unk14 <= arg1->unk0) {
        r = 1;
    }
    if (r != 0) {
        r = 0;
        if (arg1->unk0 < (f32)arg0->unk1A) {
            r = 1;
        }
        if (r != 0) {
            r = 0;
            if ((f32)arg0->unk18 <= arg1->unk8) {
                r = 1;
            }
            if (r != 0) {
                r = 0;
                if (arg1->unk8 < (f32)arg0->unk1E) {
                    r = 1;
                }
            }
        }
    }
    return r;
}
#endif

void func_800EDAF4(unkStruct800EE040* arg0) {
    u8 v = arg0->unk0;

    if (v != 0) {
        func_800C2FDC(v);
    }
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EC6180/func_800EDB20.s")
#else
// NONMATCHING: same ops; the two zero constants land in f0/f4 instead of one f2
typedef struct {
    u8 unk0;
    u8 pad1[0xB];
    s32 unkC;
    s32 unk10;
    s16 unk14;
    s16 unk16;
    s16 unk18;
    s16 unk1A;
    s16 unk1C;
    s16 unk1E;
    u8 pad20[0x28 - 0x20];
    u8 unk28;
    u8 unk29;
    u8 pad2A[0x44 - 0x2A];
    f32 unk44;
    f32 unk48;
    s16 unk4C;
    s16 unk4E;
    u8 pad50[0x70 - 0x50];
    f32 unk70;
    f32 unk74;
    u8 pad78[0x98 - 0x78];
    f32 unk98;
    f32 unk9C;
} unkStruct800EDB20;

void func_800EDB20(unkStruct800EDB20 *arg0, s32 arg1, s32 arg2, s32 arg3) {
    arg0->unk0 = 0;
    arg0->unkC = 0;
    arg0->unk10 = 0;
    arg0->unk29 = 0;
    arg0->unk28 = 0;
    arg0->unk4C = 0;
    arg0->unk4E = 0;
    arg0->unk70 = 0.0f;
    arg0->unk74 = 0.0f;
    arg0->unk9C = 0.0f;
    arg0->unk98 = 0.0f;
    arg0->unk44 = 0.0f;
    arg0->unk48 = 0;
    _glidmake_entrypoint_2(arg2, arg3, &arg0->unk14, &arg0->unk1A);
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EC6180/func_800EDBA0.s")
#else
// NONMATCHING: depends on the K&R func_800ED964 above (header prototype is wrong)
void func_800EDBA0(unkStruct800ED9B4 *arg0, unkStruct800ED9B4_vec *arg1, unkStruct800ED9B4_vec *arg2, f32 arg3, s32 arg4) {
    arg0->unk2C = arg1->unk0;
    arg0->unk30 = arg1->unk4;
    arg0->unk34 = arg1->unk8;
    arg0->unk38 = arg2->unk0;
    arg0->unk3C = arg2->unk4;
    arg0->unk40 = arg2->unk8;
    arg0->unk29 = 2;
    arg0->unk4C = 0;
    arg0->unk48 = arg3;
    arg0->unk44 = 0.0f;
    arg0->unk4E = arg4;
    func_800ED964(arg0);
}
#endif

void func_800EDC10(unkStruct800EDC64* arg0, f32 arg1, f32 arg2, f32 arg3, s32 arg4) {
    arg0->unk29 = 3;
    arg0->unk4 = arg1;
    arg0->unk48 = arg3;
    arg0->unk44 = 0.0f;
    arg0->unk8 = arg2;
    arg0->unk4C = 0;
    arg0->unk4E = arg4;
    func_800ED964(arg1, arg3);
}

void func_800EDC64(unkStruct800EDC64* arg0, f32 arg1, f32 arg2, f32 arg3, s32 arg4) {
    arg0->unk29 = 7;
    arg0->unk4 = arg1;
    arg0->unk48 = arg3;
    arg0->unk44 = 0.0f;
    arg0->unk8 = arg2;
    arg0->unk4C = 0;
    arg0->unk4E = arg4;
    func_800ED964(arg1, arg3);
}

void func_800EDC10(unkStruct800EDC64*, f32, f32, f32, s32);

void func_800EDCB8(unkStruct800EDC64* arg0, f32 arg1) {
    func_800EDC10(arg0, arg1, arg1, 0.0f, 1);
}

void func_800EDCEC(unkStruct800EDC64* arg0, f32 arg1) {
    func_800EDC64(arg0, arg1, arg1, 0.0f, 1);
}

void func_800EE010(unkStruct800EE040* arg0);

void func_800EDD20(unkStruct800EDC64* arg0, f32 arg1, f32 arg2, f32 arg3, s32 arg4) {
    func_800EE010((unkStruct800EE040*)arg0);
    func_800EDC10(arg0, arg1, arg2, arg3, arg4);
}

typedef struct {
    f32 unk0;
    f32 unk4;
    f32 unk8;
    f32 unkC;
} unkStruct800EDD68_vec;

typedef struct {
    u8 pad00[0x28];
    u8 unk28;
    s8 unk29;
    u8 pad2A[0x50 - 0x2A];
    f32 unk50;
    f32 unk54;
    f32 unk58;
    f32 unk5C;
    f32 unk60;
    f32 unk64;
    f32 unk68;
    f32 unk6C;
    f32 unk70;
    f32 unk74;
} unkStruct800EDD68;

void func_800EDD68(unkStruct800EDD68 *arg0, unkStruct800EDD68_vec *arg1, unkStruct800EDD68_vec *arg2, f32 arg3) {
    arg0->unk50 = arg1->unk0;
    arg0->unk54 = arg1->unk4;
    arg0->unk58 = arg1->unk8;
    arg0->unk5C = arg1->unkC;
    arg0->unk60 = arg2->unk0;
    arg0->unk64 = arg2->unk4;
    arg0->unk68 = arg2->unk8;
    arg0->unk6C = arg2->unkC;
    arg0->unk28 = 0;
    arg0->unk70 = 0.0f;
    if (arg3 > 0.0f) {
        arg0->unk74 = arg3;
    } else {
        arg0->unk74 = 0.001000000047f;
    }
}

void func_800EDDDC(unkStruct800EDD68 *arg0, unkStruct800EDD68_vec *arg1, unkStruct800EDD68_vec *arg2, f32 arg3) {
    arg0->unk50 = arg1->unk0;
    arg0->unk54 = arg1->unk4;
    arg0->unk58 = arg1->unk8;
    arg0->unk5C = arg1->unkC;
    arg0->unk60 = arg2->unk0;
    arg0->unk64 = arg2->unk4;
    arg0->unk68 = arg2->unk8;
    arg0->unk6C = arg2->unkC;
    arg0->unk28 = 0;
    arg0->unk70 = 0.0f;
    if (arg3 > 0.0f) {
        arg0->unk74 = arg3;
    } else {
        arg0->unk74 = 0.001000000047f;
    }
    arg0->unk29 = 6;
}

void func_800EDE54(unkStruct800EDE54_arg0* arg0, unkStruct800EDE54_arg1* arg1, unkStruct800EDE54_arg2* arg2, f32 arg3) {
    arg0->unk78 = arg1->unk0;
    arg0->unk7C = arg1->unk4;
    arg0->unk80 = arg1->unk8;
    arg0->unk84 = arg1->unkC;
    arg0->unk88 = arg2->unk0;
    arg0->unk8C = arg2->unk4;
    arg0->unk90 = arg2->unk8;
    arg0->unk94 = arg2->unkC;
    arg0->unk28 = 0;
    if (arg3 > 0.0f) {
        arg0->unk9C = arg3;
    } else {
        arg0->unk9C = 0.001000000047f;
    }
    arg0->unk98 = 0/*.0f*/;
}

void func_800EDF2C(unkStruct800EDF2C *arg0, s32 arg1, s32 arg2, f32 arg3)
{
    int new_var;
    new_var = 0;
    arg0->unk29 = 5;
    arg0->unk28 = new_var;
    arg0->unk84 = (f32) arg1;
    arg0->unk80 = 0.0f;
    arg0->unk7C = 0.0f;
    arg0->unk78 = 0.0f;
    arg0->unk94 = (f32) arg2;
    arg0->unk90 = 0.0f;
    arg0->unk8C = 0.0f;
    arg0->unk88 = 0.0f;
    if (arg3 > (0.0f * 0.0f))
    {
        arg0->unk9C = arg3;
    }
    else
    {
        arg0->unk9C = 0.001000000047f;
    }
    arg0->unk98 = 0.0f;
}


void func_800EDF98(unkStruct800EDF2C *arg0, s32 arg1) {
    func_800EDF2C(arg0, arg1, arg1, 0.0f);
}

void func_800EDFBC(unkStruct800EDFBC* arg0, f32 arg1, f32 arg2, f32 arg3, s32 arg4) {
    arg0->unk29 = 4;
    arg0->unk4 = arg1;
    arg0->unk48 = arg3;
    arg0->unk44 = 0.0f;
    arg0->unk8 = arg2;
    arg0->unk4C = 0;
    arg0->unk4E = arg4;
    func_800ED964(arg1, arg3);
}

void func_800EE010(unkStruct800EE040 *arg0) {
    func_800EE040(arg0, 0x3EC, 0.7f, 0.9f);
}

void func_800EE040(unkStruct800EE040* arg0, s32 arg1, f32 arg2, f32 arg3) {
    u8 var_a2;
    var_a2 = arg0->unk0;
    if (var_a2 == 0) {
        var_a2 = (arg0->unk0 = func_800C2E04());
        if (!arg0) {
        }
    }
    arg0->unk20 = arg2;
    arg0->unk24 = arg3;
    func_800C301C(var_a2, arg1);
    func_800C330C(arg0->unk0, 3);
    func_800C31DC(arg0->unk0, (arg2 + arg3) * 0.5f);
    func_800C3058(arg0->unk0, 0x7D00);
    func_800C3BDC(arg0->unk0);
}


void func_800EE0F0(unkStruct800EE0F0* arg0, s32 arg1) {
    arg0->unkC = arg1;
}

void func_800EE0F8(unkStruct800EE0F8* arg0, s32 arg1) {
    arg0->unk10 = arg1;
}

void func_800EE100(unkStruct800EE100 *arg0, s32 arg1) {
    arg0->unk4C = arg1;
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EC6180/func_800EE108.s")
#else
// NONMATCHING: float register allocation and load scheduling, empty switch cases emit their own branch, .rodata vs jtbl_80125E7C/D_80125E74 labels
typedef struct unkStruct800EE108 {
    /* 0x00 */ u8 unk0;
    /* 0x01 */ u8 pad1[0xF];
    /* 0x10 */ void (*unk10)(struct unkStruct800EE108 *);
    /* 0x14 */ u8 pad14[0xC];
    /* 0x20 */ f32 unk20;
    /* 0x24 */ f32 unk24;
    /* 0x28 */ u8 unk28;
    /* 0x29 */ u8 unk29;
    /* 0x2A */ u8 pad2A[0x44 - 0x2A];
    /* 0x44 */ f32 unk44;
    /* 0x48 */ f32 unk48;
    /* 0x4C */ s16 unk4C;
    /* 0x4E */ s16 unk4E;
    /* 0x50 */ u8 pad50[0x70 - 0x50];
    /* 0x70 */ f32 unk70;
    /* 0x74 */ f32 unk74;
    /* 0x78 */ u8 pad78[0x98 - 0x78];
    /* 0x98 */ f32 unk98;
    /* 0x9C */ f32 unk9C;
} unkStruct800EE108;

void func_800EE108(unkStruct800EE108 *arg0, s32 arg1, s32 arg2) {
    f32 delta;
    f32 progress;
    f32 pitch;
    s32 volume;

    delta = time_getDelta();
    if (arg0->unk74 > 0.0f) {
        arg0->unk70 += delta;
        if (arg0->unk70 >= arg0->unk74) {
            arg0->unk70 = arg0->unk74;
            if (arg0->unk28 == 0) {
                arg0->unk28 = 2;
            }
        }
        _glid_entrypoint_0(arg1, arg2, (void *)func_800EC9F0, (Unk80132ED0 *)arg0);
        if (arg0->unk28 != 0) {
            if (--arg0->unk28 == 0) {
                arg0->unk74 = 0.0f;
            }
        }
    }
    if (arg0->unk9C > 0.0f) {
        arg0->unk98 += delta;
        if (arg0->unk98 >= arg0->unk9C) {
            arg0->unk98 = arg0->unk9C;
            if (arg0->unk28 == 0) {
                arg0->unk28 = 2;
            }
        }
        switch (arg0->unk29) {
        case 5:
            _glid_entrypoint_0(arg1, arg2, (void *)func_800ED79C, (Unk80132ED0 *)arg0);
            break;
        case 6:
            _glid_entrypoint_0(arg1, arg2, (void *)func_800ED424, (Unk80132ED0 *)arg0);
            break;
        default:
            _glid_entrypoint_0(arg1, arg2, (void *)func_800ED144, (Unk80132ED0 *)arg0);
            break;
        }
        if (arg0->unk28 != 0) {
            if (--arg0->unk28 == 0) {
                arg0->unk9C = 0.0f;
            }
        }
    }
    if (arg0->unk29 != 0 && arg0->unk29 != 5) {
        arg0->unk44 += delta;
        if (arg0->unk48 < arg0->unk44) {
            arg0->unk44 = arg0->unk48;
        }
        if (arg0->unk0 != 0) {
            progress = arg0->unk44 / arg0->unk48;
            pitch = func_800C395C(arg0->unk0);
            volume = func_800C3920(arg0->unk0);
            pitch += rand2_fBounded(-1.0f, 1.0f) * delta;
            if (pitch < arg0->unk20) {
                pitch = arg0->unk20;
            }
            if (arg0->unk24 < pitch) {
                pitch = arg0->unk24;
            }
            volume += rand2_iBounded(-15, 15);
            if (volume >= 0x8000) {
                volume = 0x7FFF;
            }
            if (volume < 0x7918) {
                volume = 0x7918;
            }
            if (progress >= 0.85f) {
                volume = (s32)((1.0f - (progress - 0.85f) / 0.15f) * (f32)volume);
            }
            func_800C31DC(arg0->unk0, pitch);
            func_800C3058(arg0->unk0, volume);
        }
        switch (arg0->unk29) {
        case 1:
            _glid_entrypoint_0(arg1, arg2, (void *)func_800ECD60, (Unk80132ED0 *)arg0);
            break;
        case 2:
            _glid_entrypoint_0(arg1, arg2, (void *)func_800ECEEC, (Unk80132ED0 *)arg0);
            break;
        case 3:
            _glid_entrypoint_0(arg1, arg2, (void *)func_800ED064, (Unk80132ED0 *)arg0);
            break;
        case 4:
            _glid_entrypoint_0(arg1, arg2, (void *)func_800ED7F8, (Unk80132ED0 *)arg0);
            break;
        case 5:
        case 6:
            break;
        case 7:
            _glid_entrypoint_0(arg1, arg2, (void *)func_800ED0D4, (Unk80132ED0 *)arg0);
            break;
        default:
            break;
        }
        if (arg0->unk48 <= arg0->unk44) {
            arg0->unk29 = 0;
            arg0->unk4C = arg0->unk4E;
            if (arg0->unk10 != NULL) {
                arg0->unk10(arg0);
            }
            if (arg0->unk0 != 0) {
                func_800C2FDC(arg0->unk0);
                arg0->unk0 = 0;
            }
        }
    }
}
#endif
