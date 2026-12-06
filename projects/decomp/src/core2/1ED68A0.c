#include "core2/1ED68A0.h"
#include "core2/1E9A960.h"

typedef struct {
    f32 unk0;
    f32 unk4;
    s16 unk8;
    u8 padA[5];
    u8 unkF;
    u8 unk10;
    u8 unk11;
    u8 pad12;
    u8 unk13;
    u8 unk14;
    u8 pad15[1];
    u8 unk16;
    u8 unk17;
    u8 unk18;
    u8 pad19[7];
    s16 unk20;
    s16 unk22;
    u8 pad24[4];
    s32 unk28;
    u8 pad2C[8];
    u8 unk34[2];
    s16 unk36[2];
    u8 pad3A[2];
    f32 unk3C;
    u8 unk40;
    u8 unk41;
} Struct801359C0;

extern Struct801359C0 D_801359C0;
typedef struct {
    s16 unk0;
    s16 unk2;
    f32 unk4;
} Struct80123E64;

extern s16 D_80123E5E[];
extern Struct80123E64 D_80123E64[];
void func_800C3648(u8, s32);
extern u8 D_801359CE;
extern u8 D_801359CF;
extern u8 D_801359D7;
extern u8 D_801359D8;
extern f32 D_801359F0;

void _cothemedll_entrypoint_2(void*, s32);
void _cothemedll_entrypoint_4(void*, s32);
void _cothemedll_entrypoint_5(void*, s32, s32);

extern u8 D_8012762C;
extern u8 D_801359D6;
extern u8 D_80135A10[];
extern s32 D_80123E60;
extern u8 *D_80135A08;
extern s32 D_80135A2C;
extern f32 D_80135A0C;
extern s16 D_801359E2;
typedef struct {
    s32 unk0;
    s32 unk4;
    s16 unk8;
    s16 unkA;
} Struct80123E84;

extern Struct80123E84 D_80123E84[];
extern u8 D_80135A00;
extern u8 *D_80135A04;
extern u8 D_80124010;

typedef struct {
    s32 unk0;
    s32 unk4;
} Struct80124224;

extern Struct80124224 D_80124224[];
extern s16 D_801359C8;
extern s32 D_80135A40;
extern u8 D_80135A3C[];
extern s32 D_80135A20[];
extern u8 D_80135A01;
void func_800C77DC(s32);
void func_800FCA90(u32);
void func_800FC74C(u32);

void func_800FDBB8(s32);
s32 func_800FE7A8(s32);

s32 func_800FEC28(s32);
void func_800FE6F8(u32);
void _cothemedll_entrypoint_3(void*);
s32 _cothemedll_entrypoint_1(s32);
void func_800FEF94(s32, s32, s32, s32*, s16*);

extern u8 D_801359D5;
extern f32 D_80135A30[];
s32 func_800FCED0(s32, s32, f32);
s32 func_800FCCD4(s32);
s32 func_80017764(s32);
void func_800FC688(s32, s32);
void func_800FC97C(s32, f32, f32);
s32 func_800FCDE0(s32, s32, f32);
void func_800FC934(s32, f32, f32);
void func_800FCAE0(u32, u32, u32);
void func_800FE914(s32);
void func_800FD2A0(f32*, s32);
void func_800FCFB0(s32, s32, Struct80123E84*, s32, f32);
f32 time_getDelta(void);
s32 func_80090200(void);
s32 func_8008FF94(void);
void activePlayer_getCoords(f32*);
extern s32 D_801359E8;
extern s32 D_801359EC;
extern u8 D_80135A1E;
extern f32 D_80135A44;
extern u8 D_80123FC8;
extern u8 D_80124064;
extern u8 D_801241CC;
extern u8 D_8012419C;
extern u8 D_80124124;
extern u8 D_801241D8;
extern u8 D_80123F68;
extern u8 D_801359D1;
extern Struct80123E84 D_80124004;
extern Struct80123E84 D_8012401C;
extern Struct80123E84 D_80124028;
extern Struct80123E84 D_80124034;
extern Struct80123E84 D_80124040;
extern f32 D_801241E4[];
extern f32 D_801241F4[];
extern f32 D_80124200[];
extern f32 D_8012420C[];
extern f32 D_80124218[];
f32 ml_vec3f_distance(f32 a[3], f32 b[3]);
f32 ml_map_f(f32 value, f32 in_min, f32 in_max, f32 out_min, f32 out_max);
void func_800FEDC4(s32, s32, f32, f32);
s32 _gcmapsects_entrypoint_7(f32*);

#define PLAY_ENTRY(id, tbl, arg3, arg4)                                      if (arg3) {                                                                  if ((tbl)->unkA != -1) {                                                     func_800FCED0(id, 60000000 / (tbl)->unkA, arg4);                     }                                                                        func_800FCDE0(id, (tbl)->unk4, arg4);                                } else {                                                                     if ((tbl)->unk8 != -1) {                                                     func_800FCED0(id, 60000000 / (tbl)->unk8, arg4);                     }                                                                        func_800FCDE0(id, (tbl)->unk0, arg4);                                }

void func_800FCFB0(s32 arg0, s32 arg1, Struct80123E84 *arg2, s32 arg3, f32 arg4) {
    if (arg1 == D_80135A20[arg0]) {
        PLAY_ENTRY(arg1, arg2, arg3, arg4)
        D_80135A3C[arg0] = 1;
    } else if (D_80135A20[arg0] == 0) {
        D_80135A20[arg0] = arg1;
        if (func_800FCCD4(arg1) == 0) {
            func_800FC688(arg1, func_80017764(arg1));
            D_801359D5 = 1;
        }
        if (arg1 == 0x4B) {
            func_800FC97C(arg1, 0.125f, 1.0f);
        } else {
            func_800FC97C(arg1, 0.25f, 1.0f);
        }
        PLAY_ENTRY(arg1, arg2, arg3, arg4)
        D_80135A3C[arg0] = 1;
        D_80135A30[arg0] = arg4;
        if (D_80135A40 == -1) {
            D_80135A40 = 1;
        } else {
            D_80135A40++;
        }
    }
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core2/1ED68A0/func_800FD2A0.s")
#else
// NONMATCHING: stack frame/spill slots, register allocation and operand order, case 1 branch layout (==2 body placed first), D_801241E4 base not shared, 2500.0f rodata label, jump table label
void func_800FD2A0(f32 *arg0, s32 arg1) {
    s32 r;
    s32 v;
    f32 *b;
    f32 t;
    f32 fv;

    switch (D_801359C0.unk20) {
    case 1:
        r = func_800CBBE0(D_801359C0.unk28);
        if (r == 2) {
            if (2000.0f < arg0[1]) {
                func_800FCFB0(0, 0x4A, D_80123E84, arg1, 1.75f);
                D_80135A04 = &D_80123FC8;
            }
        } else if (r == 3) {
            b = D_801241E4;
            if (arg0[0] < b[2] || arg0[2] < b[1] || b[0] < arg0[0] || b[3] < arg0[2]) {
                v = 0;
            } else {
                v = 2;
                if (b[0] < arg0[0] + arg0[2] - b[1]) {
                    v = 1;
                }
            }
            if (v == 2) {
                D_80135A04 = &D_80123F68;
            }
        }
        break;
    case 7:
        func_800FEDC4(0, 1, 1.0f, 1.75f);
        break;
    case 12:
        func_800FEDC4(0, 2, 1.0f, 1.75f);
        func_800FEDC4(1, 3, 1.0f, 1.75f);
        break;
    case 13:
        func_800FEDC4(0, 2, 0.9f, 1.75f);
        func_800FEDC4(1, 3, 0.9f, 1.75f);
        break;
    case 14:
        fv = ml_map_f(ml_vec3f_distance(arg0, D_801241F4), 2500.0f, 3500.0f, 0.8f, 0.0f);
        func_800FEDC4(0, 2, fv, 1.75f);
        func_800FEDC4(1, 3, fv, 1.75f);
        break;
    case 21:
        fv = ml_map_f(ml_vec3f_distance(arg0, D_80124200), 2500.0f, 5000.0f, 1.0f, 0.0f);
        func_800FEDC4(0, 4, fv, 1.75f);
        break;
    case 23:
        func_800FEDC4(0, 2, 0.7f, 1.75f);
        func_800FEDC4(1, 3, 0.7f, 1.75f);
        break;
    case 20:
        fv = ml_map_f(ml_vec3f_distance(arg0, D_8012420C), 2500.0f, 3500.0f, 0.5f, 0.0f);
        func_800FEDC4(0, 2, fv, 1.75f);
        break;
    case 17:
        v = _gcmapsects_entrypoint_7(arg0);
        if (v != -1) {
            D_801359D1 = v;
        }
        if (D_801359C0.unk11 == 2 || D_801359C0.unk11 == 3 || D_801359C0.unk11 == 4) {
            func_800FCFB0(0, 0x4B, &D_8012401C, arg1, 1.75f);
            D_80135A04 = &D_80124010;
        }
        break;
    case 18:
        v = _gcmapsects_entrypoint_7(arg0);
        if (v != -1) {
            D_801359D1 = v;
        }
        switch (D_801359C0.unk11) {
        case 3:
            if (arg1 != 0) {
                func_800FCFB0(0, 0x4B, &D_8012401C, arg1, 1.75f);
            } else {
                func_800FCFB0(0, 0x4B, &D_80124004, arg1, 1.75f);
            }
            D_80135A04 = &D_80124010;
            break;
        case 0:
        case 2:
            func_800FCFB0(0, 0x4B, &D_8012401C, arg1, 1.75f);
            D_80135A04 = &D_80124010;
            D_80135A1E = 0;
            break;
        case 1:
            if (D_80135A1E != 0) {
                func_800FCFB0(0, 0x4B, &D_80124028, arg1, 1.75f);
            } else {
                func_800FCFB0(0, 0x4B, &D_8012401C, arg1, 1.75f);
            }
            D_80135A04 = &D_80124010;
            break;
        default:
            break;
        }
        break;
    case 19:
        v = _gcmapsects_entrypoint_7(arg0);
        if (v != -1) {
            D_801359D1 = v;
        }
        if (D_801359C0.unk11 == 0 || D_801359C0.unk11 == 1 || D_801359C0.unk11 == 2 || D_801359C0.unk11 == 3) {
            if (arg1 != 0) {
                func_800FCFB0(0, 0x4B, &D_80124028, arg1, 1.75f);
            } else {
                func_800FCFB0(0, 0x4B, &D_80124004, arg1, 1.75f);
            }
            D_80135A04 = &D_80124010;
            D_80135A1E = 1;
        }
        break;
    case 22:
        if (arg1 != 0) {
            func_800FCFB0(0, 0x4B, &D_8012401C, arg1, 1.75f);
        } else {
            func_800FCFB0(0, 0x4B, &D_80124004, arg1, 1.75f);
        }
        D_80135A04 = &D_80124010;
        break;
    case 5:
        if (D_801359C0.unk40 == 0) {
            func_800FCFB0(0, 0x4B, &D_80124004, arg1, 1.75f);
        }
        D_80135A04 = &D_80124010;
        break;
    case 6:
        func_800FCFB0(0, 0x4B, &D_80124040, arg1, 1.75f);
        D_80135A04 = &D_80124010;
        break;
    case 8:
        if (flag_getValue(0x9F0) != 0) {
            func_800FCFB0(1, 0x50, D_80123E84, arg1, 1.75f);
        } else {
            func_800FCFB0(0, 0x4F, D_80123E84, arg1, 1.75f);
        }
        D_80135A04 = &D_80124010;
        break;
    case 9:
        func_800FCFB0(0, 0x4B, &D_80124034, arg1, 1.75f);
        D_80135A04 = &D_80124010;
        break;
    case 10:
        func_800FCFB0(0, 0x4B, &D_8012401C, arg1, 1.75f);
        D_80135A04 = &D_80124010;
        break;
    case 11:
        func_800FCFB0(0, 0x4B, &D_80124028, arg1, 1.75f);
        D_80135A04 = &D_80124010;
        break;
    case 15:
        if (flag_getValue(0x360) != 0) {
            if (position_isWithinRangeOf(arg0, 1750.0f, D_80124218) != 0) {
                t = D_80135A44;
                if (t < 0.5f) {
                    D_80135A44 = D_80135A44 + time_getDelta();
                    t = D_80135A44;
                }
            } else {
                t = D_80135A44;
                if (0.0f < t) {
                    D_80135A44 = D_80135A44 - time_getDelta();
                    t = D_80135A44;
                }
            }
            if (0.0f < t) {
                if (0.5f <= t) {
                    D_80135A04 = &D_801241CC;
                } else {
                    D_80135A04 = &D_801241D8;
                }
            }
        }
        break;
    case 16:
        if (1.0f <= D_80135A44) {
            func_800FCFB0(0, 0x8D, D_80123E84, arg1, 1.75f);
        }
        D_80135A44 = 1.0f;
        break;
    case 2:
    case 3:
    case 4:
    default:
        break;
    }
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core2/1ED68A0/func_800FDBB8.s")
#else
// NONMATCHING: id spills to sp+0x24 instead of sp+0x20
void func_800FDBB8(s32 arg0) {
    s32 id;

    id = D_80124224[D_80135A00].unk0;
    if (id != -1) {
        func_800FCFB0(id, D_80124224[D_80135A00].unk4, D_80123E84, arg0, 0.0f);
        D_80135A04 = &D_80124010;
    }
}
#endif

u32 func_800FDC28(u32 arg0) {
    if (arg0 != D_801359C0.unk40) {
        D_801359C0.unk40 = arg0;
        if ((arg0 & 0xFF) == 0) {
            D_801359C0.unk18 = 1;
        }
    }
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core2/1ED68A0/func_800FDC58.s")
#else
// NONMATCHING: stack frame/spill slots, register allocation, scheduling, 666.0f folded to li, jump table label
void func_800FDC58(s32 arg0) {
    f32 vec[3];
    u32 saved;
    s32 i;
    s32 flag;
    f32 fl;
    s32 d;
    s32 idx;
    s32 *p;

    saved = D_801359C0.unkF;
    if (D_801359C0.unk41 == 0) {
        if (D_801359C0.unk16 != 0) {
            if (D_801359C0.unk3C > 0.0f) {
                D_801359C0.unk3C = D_801359C0.unk3C - time_getDelta();
            }
            if (func_80090200() != 0) {
                if (func_8008FF94() == 2) {
                    arg0 = 1;
                } else {
                    arg0 = 0;
                }
                if (D_801359C0.unk17 == 0) {
                    if (D_801359C0.unk22 != -1) {
                        D_80135A04 = (u8 *)&D_80123E84[D_801359C0.unk22];
                    } else {
                        D_80135A04 = 0;
                    }
                    activePlayer_getCoords(vec);
                    for (i = 0; i < 3; i++) {
                        D_80135A3C[i] = 0;
                    }
                    if (func_800CCEF4((unkStruct800C39D0 *)vec, &D_801359E8, &D_801359EC, 0, 0) != 0) {
                        idx = func_800CBBE0(D_801359C0.unk28);
                        if (func_800CBC00(D_801359C0.unk28) == 0) {
                            D_80135A04 = (u8 *)&D_80123E84[idx];
                        } else {
                            switch (func_800CBBE0(D_801359C0.unk28)) {
                            case 0:
                                func_800FCFB0(0, 0x47, D_80123E84, arg0, 1.75f);
                                D_80135A04 = &D_80123FC8;
                                break;
                            case 1:
                                func_800FCFB0(0, 0x4A, D_80123E84, arg0, 1.75f);
                                D_80135A04 = &D_80123FC8;
                                break;
                            case 7:
                                D_80135A1E = 1;
                                break;
                            case 8:
                                D_80135A1E = 0;
                                break;
                            case 9:
                                func_800FCFB0(0, 0x4A, D_80123E84, arg0, 1.75f);
                                D_80135A04 = &D_80124064;
                                break;
                            case 12:
                                if (flag_getValue(0x360) != 0) {
                                    D_80135A04 = &D_801241CC;
                                }
                                break;
                            case 13:
                                D_80135A44 = 0.0f;
                                break;
                            case 14:
                                func_800FCFB0(0, 0x4A, D_80123E84, arg0, 1.75f);
                                break;
                            case 15:
                                func_800FCFB0(0, 0x8D, D_80123E84, arg0, 1.75f);
                                D_80135A04 = &D_8012419C;
                                break;
                            case 16:
                                if (flag_getValue(0x3B) != 0 && flag_getValue(0x43) == 0) {
                                    func_800FCFB0(0, 0x9A, D_80123E84, arg0, 1.75f);
                                    D_80135A04 = &D_80124010;
                                } else {
                                    D_80135A04 = &D_80124124;
                                }
                                break;
                            case 17:
                                if (flag_getValue(0x3B) != 0) {
                                    if (flag_getValue(0x43) == 0) {
                                        func_800FCFB0(0, 0x9A, D_80123E84, arg0, 1.75f);
                                        D_80135A04 = &D_80124010;
                                    }
                                }
                                break;
                            case 2:
                            case 3:
                            case 4:
                            case 5:
                            case 6:
                            case 10:
                            case 11:
                            default:
                                break;
                            }
                        }
                    }
                    if (D_801359C0.unk20 != 0) {
                        func_800FD2A0(vec, arg0);
                    }
                    func_800FDBB8(arg0);
                    if (D_80135A40 > 0) {
                        for (i = 0; i != 3; i++) {
                            if (D_80135A20[i] != 0) {
                                if (D_80135A3C[i] != 0 && func_800FCCD4(D_80135A20[i]) != 0) {
                                    continue;
                                }
                                func_800FCAE0(D_80135A20[i], 0, (s32)666.0f);
                                func_800FCA90(D_80135A20[i]);
                                D_80135A20[i] = 0;
                                D_80135A3C[i] = 0;
                                D_80135A30[i] = 0.0f;
                                D_80135A40 = D_80135A40 - 1;
                            }
                        }
                    }
                }
                func_800FE914(saved);
                if (D_801359C0.unk17 == 0) {
                    if (!(D_80135A08 == D_80135A04 && arg0 == D_801359C0.unk10
                          && D_801359C0.unkF == 0 && D_801359C0.unk18 == 0)) {
                        if (D_801359C0.unkF == 0) {
                            flag = 1;
                        } else {
                            D_801359C0.unkF = D_801359C0.unkF - 1;
                            flag = 0;
                            if (D_801359C0.unk8 != -1) {
                                func_800FC97C(D_801359C0.unk8, 0.25f, 1.0f);
                            }
                        }
                        D_80135A08 = D_80135A04;
                        D_801359C0.unk10 = arg0;
                        if (D_80135A04 != 0) {
                            if (D_801359C0.unk8 != -1) {
                                fl = (f32)flag;
                                if (arg0 != 0) {
                                    if (func_800FCDE0(D_801359C0.unk8, ((Struct80123E84 *)D_80135A04)->unk4, fl) == 0) {
                                        D_801359C0.unkF = 1;
                                    }
                                    d = ((Struct80123E84 *)D_80135A04)->unkA;
                                    if (d != -1) {
                                        if (func_800FCED0(D_801359C0.unk8, (s32)((f32)(60000000 / d) * D_801359C0.unk4), fl) == 0) {
                                            D_801359C0.unkF = 1;
                                        }
                                    }
                                } else {
                                    if (func_800FCDE0(D_801359C0.unk8, ((Struct80123E84 *)D_80135A04)->unk0, fl) == 0) {
                                        D_801359C0.unkF = 1;
                                    }
                                    d = ((Struct80123E84 *)D_80135A04)->unk8;
                                    if (d != -1) {
                                        if (func_800FCED0(D_801359C0.unk8, (s32)((f32)(60000000 / d) * D_801359C0.unk4), fl) == 0) {
                                            D_801359C0.unkF = 1;
                                        }
                                    }
                                }
                            }
                        }
                        D_801359C0.unk18 = D_801359C0.unkF;
                    }
                    if (D_801359C0.unk14 != 0) {
                        if (D_801359C0.unk13 != 0) {
                            if (D_801359C0.unk8 != -1) {
                                func_800FC934(D_801359C0.unk8, D_801359C0.unk0, 1.0f);
                            }
                            p = D_80135A20;
                            do {
                                if (*p != 0) {
                                    func_800FC934(*p, D_801359C0.unk0, 1.0f);
                                }
                                p++;
                            } while (p != &D_80135A2C);
                            D_801359C0.unk14 = 0;
                        } else {
                            if (D_801359C0.unk8 != -1) {
                                func_800FC934(D_801359C0.unk8, 0.0f, 1.0f);
                            }
                            p = D_80135A20;
                            do {
                                if (*p != 0) {
                                    func_800FC934(*p, 0.0f, 1.0f);
                                }
                                p++;
                            } while (p != &D_80135A2C);
                            D_801359C0.unk14 = 0;
                        }
                    }
                }
            }
        }
    }
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core2/1ED68A0/func_800FE3EC.s")
#else
// NONMATCHING: registers (v0 vs a0), beqzl delay slot, store order
void func_800FE3EC(void) {
    s32 i;

    if (D_801359C8 != -1) {
        func_800FCA90(D_801359C8);
    }
    if (D_80135A40 > 0) {
        for (i = 0; i != 3; i++) {
            if (D_80135A20[i] != 0 && D_80135A3C[i] != 0) {
                func_800FCA90(D_80135A20[i]);
                D_80135A20[i] = 0;
                D_80135A3C[i] = 0;
                D_80135A40--;
                D_80135A30[i] = 0.0f;
            }
        }
    }
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core2/1ED68A0/func_800FE4E4.s")
#else
// NONMATCHING: registers (v0 vs a0), beqzl delay slot, store order
s32 func_800FE4E4(void) {
    s32 i;

    if (D_801359D7 != 0) {
        return 0;
    }
    func_800C77DC(1);
    func_800FDC28(0);
    if (D_801359C8 != -1) {
        func_800FC74C(D_801359C8);
    }
    if (D_80135A40 > 0) {
        for (i = 0; i != 3; i++) {
            if (D_80135A20[i] != 0 && D_80135A3C[i] != 0) {
                func_800FC74C(D_80135A20[i]);
                D_80135A20[i] = 0;
                D_80135A3C[i] = 0;
                D_80135A40--;
                D_80135A30[i] = 0.0f;
            }
        }
    }
    D_80135A01 = 1;
    return 1;
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core2/1ED68A0/func_800FE614.s")
#else
// NONMATCHING: the two peeled D_80135A10 stores get a second `lui at` (original shares one); same stores otherwise
void func_800FE614(void) {
    s32 i;

    D_801359C0.unk16 = 1;
    D_801359C0.unk17 = 0;
    D_80135A40 = -1;
    for (i = 0; i < 2; i++) {
        D_801359C0.unk34[i] = 0;
        D_801359C0.unk36[i] = 0;
    }
    for (i = 0; i < 3; i++) {
        D_80135A20[i] = 0;
        D_80135A30[i] = 0.0f;
        D_80135A3C[i] = 0;
    }
    for (i = 0; i < 14; i++) {
        D_80135A10[i] = 0;
    }
    func_800FDC28(0);
}
#endif

void func_800FE6F8(u32 arg0) {
    if (arg0 == 0) {
        if (D_801359D6 != 0) {
            func_800FE4E4();
        }
    }
    D_801359D6 = arg0;
}

void func_800FE734(u32 arg0) {
    D_801359D7 = arg0;
}

void func_800FE740(void) {
    s32 map;

    map = map_getCurrent();
    if (D_80135A10[6] != 0) {
        D_80135A10[6] = 0;
    }
    D_80135A08 = 0;
    D_80135A0C = 0.0f;
    _cothemedll_entrypoint_3(&D_801359C0);
    D_801359E2 = _cothemedll_entrypoint_1(map);
}

s32 func_800FE7A8(s32 arg0) {
    s32 i;

    if (arg0 == D_801359C8) {
        return 1;
    }
    if (D_80135A40 > 0) {
        for (i = 0; i != 3; i++) {
            if (D_80135A3C[i] != 0) {
                if (arg0 == D_80135A20[i]) {
                    return 1;
                }
            }
        }
    }
    return 0;
}

void func_800FE820(f32 arg0) {
    D_801359C0.unk10 = 0xFF;
    D_801359C0.unk4 = 1.0f / arg0;
}

void func_800FE844(u32 arg0) {
    D_801359CE = arg0;
}

void func_800FE850()
{
    flag_setValueTrue(FLAG2_674_UNK);
}

void func_800FE870()
{
    flag_setValueTrue(FLAG2_675_UNK);
}

u8 func_800FE890(void) {
    return D_801359CE;
}

void func_800FE89C(void) {
    D_801359CF = 1;
}

void func_800FE8AC(void) {
    D_801359D8 = 1;
}

void func_800FE8BC(s32 arg0, s32 arg1) {
    _cothemedll_entrypoint_5(&D_801359C0, arg0, arg1);
}

void func_800FE8EC(s32 arg0) {
    _cothemedll_entrypoint_4(&D_801359C0, arg0);
}

typedef struct {
    f32 unk0;
    f32 unk4;
} Struct80124314;

extern s16 D_801359CA;
extern s16 D_801359E4;
extern s32 D_801242DC[];
extern Struct80124314 D_80124314[];
s32 func_800FC4B0(s32, s32, s32, f32);
void func_800FCB00(s32, s32, s32, s32);

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core2/1ED68A0/func_800FE914.s")
#else
// NONMATCHING: register allocation (loop counters s0/v1), D_801359C8/D_801359F0 addresses held in a register vs re-lui, beqzl scheduling
void func_800FE914(s32 arg0) {
    s32 i;
    s32 base;
    s32 s3;
    f32 f20;
    f32 m;
    s32 v;

    base = D_801359CA;
    s3 = base;
    f20 = 1.75f;
    for (i = 0; i != 14; i++) {
        if (D_80135A10[i] != 0) {
            if (i == 3) {
                if ((f32)base * D_801359F0 < (f32)s3) {
                    s3 = (s32)((f32)base * D_801359F0);
                }
            } else if (D_801242DC[i] < s3) {
                s3 = D_801242DC[i];
            }
            if (D_80124314[i].unk0 < f20) {
                f20 = D_80124314[i].unk0;
            }
            if (D_80135A0C < D_80124314[i].unk4) {
                D_80135A0C = D_80124314[i].unk4;
            }
        }
    }
    if (D_801359E4 < s3) {
        f20 = D_80135A0C;
    }
    if (s3 != D_801359E4 || D_80123E60 != 0) {
        if (D_801359C8 != -1) {
            if (func_800FCCD4(D_801359C8) == 0) {
                func_800FC688(D_801359C8, func_80017764(D_801359C8));
            }
            v = func_800FC4B0(D_801359C8, -1, s3, arg0 ? 0.0f : f20);
            if (v != 0) {
                func_800FCB00(D_801359C8, s3, v, 0);
            }
        }
        D_80123E60 = 0;
    }
    if (s3 != D_801359E4 || D_801359D5 != 0 || D_80123E60 != 0) {
        if (D_80135A40 > 0) {
            for (i = 0; i != 3; i++) {
                if (D_80135A20[i] != 0 && D_80135A3C[i] != 0) {
                    if (func_800FCCD4(D_80135A20[i]) != 0) {
                        if (arg0) {
                            f20 = 0.0f;
                        } else {
                            m = (f20 < D_80135A30[i]) ? f20 : D_80135A30[i];
                            f20 = m;
                        }
                        v = func_800FC4B0(D_80135A20[i], -1, s3, f20);
                        if (v != 0) {
                            func_800FCB00(D_80135A20[i], s3, v, 0);
                        }
                    }
                }
            }
        } else {
            D_80135A0C = 0.0f;
        }
        D_801359D5 = 0;
    }
    D_801359E4 = s3;
}
#endif

void func_800FEC1C(f32 arg0) {
    D_801359F0 = arg0;
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core2/1ED68A0/func_800FEC28.s")
#else
// NONMATCHING: 0-result kept in $v0 instead of $v1 (`move v0,zero` vs `move v0,v1`)
s32 func_800FEC28(s32 arg0) {
    s32 ret;

    ret = 0;
    if (arg0 == 0) {
        if (D_8012762C == 0xD) {
            return 7;
        }
        return ret;
    }
    return arg0;
}
#endif

void func_800FEC60(u32 arg0) {
    s32 idx;

    idx = func_800FEC28(arg0);
    D_80135A10[idx] += 1;
    if (idx == 3) {
        D_801359F0 = 1.0f;
    }
    D_80123E60 = 1;
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core2/1ED68A0/func_800FECB8.s")
#else
// NONMATCHING: pointer lands in $a0 (not $v1) and the loop counter in $v1/$v0 swapped
void func_800FECB8(u32 arg0) {
    u8 *p;
    s32 i;

    p = &D_80135A10[func_800FEC28(arg0)];
    *p -= 1;
    i = 2;
    do {
        i += 4;
    } while (i != 0xE);
    D_80123E60 = 1;
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core2/1ED68A0/func_800FED0C.s")
#else
// NONMATCHING: jump table label (.rodata vs jtbl_) only
void func_800FED0C(s32 arg0, s32 arg1) {
    s32 idx;

    switch (arg0) {
    case 2:
        idx = 0xC;
        break;
    case 5:
    case 10:
    case 11:
    case 12:
    case 13:
    case 18:
    case 22:
    case 23:
    case 24:
    case 27:
    case 46:
    case 49:
    case 58:
    case 68:
    case 83:
    case 96:
    case 119:
    case 131:
        idx = 0xD;
        break;
    case 43:
    case 104:
        idx = 0xD;
        break;
    case 1:
    case 3:
    case 4:
    case 6:
    case 7:
    case 8:
    case 9:
    case 14:
    case 15:
    case 16:
    case 17:
    case 19:
    case 20:
    case 21:
    case 25:
    case 26:
    case 28:
    case 29:
    case 30:
    case 31:
    case 32:
    case 33:
    case 34:
    case 35:
    case 36:
    case 37:
    case 38:
    case 39:
    case 40:
    case 41:
    case 42:
    case 44:
    case 45:
    case 47:
    case 48:
    case 50:
    case 51:
    case 52:
    case 53:
    case 54:
    case 55:
    case 56:
    case 57:
    case 59:
    case 60:
    case 61:
    case 62:
    case 63:
    case 64:
    case 65:
    case 66:
    case 67:
    case 69:
    case 70:
    case 71:
    case 72:
    case 73:
    case 74:
    case 75:
    case 76:
    case 77:
    case 78:
    case 79:
    case 80:
    case 81:
    case 82:
    case 84:
    case 85:
    case 86:
    case 87:
    case 88:
    case 89:
    case 90:
    case 91:
    case 92:
    case 93:
    case 94:
    case 95:
    case 97:
    case 98:
    case 99:
    case 100:
    case 101:
    case 102:
    case 103:
    case 105:
    case 106:
    case 107:
    case 108:
    case 109:
    case 110:
    case 111:
    case 112:
    case 113:
    case 114:
    case 115:
    case 116:
    case 117:
    case 118:
    case 120:
    case 121:
    case 122:
    case 123:
    case 124:
    case 125:
    case 126:
    case 127:
    case 128:
    case 129:
    case 130:
    default:
        return;
    }
    D_80135A10[idx] += arg1;
    D_80123E60 = 1;
}
#endif

void func_800FED70(s32 arg0)
{
    func_800FED0C(arg0,1);
}

s16 func_800FED90(s32 arg0) {
    s32 i;

    func_800FED0C(arg0, -1);
    i = 2;
    do {
        i += 4;
    } while (i != 0xE);
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core2/1ED68A0/func_800FEDC4.s")
#else
// NONMATCHING: frame 8 bytes larger, spill slots shifted; same code otherwise
void func_800FEDC4(s32 arg0, s32 arg1, f32 arg2, f32 arg3) {
    Struct80123E64 *t;

    if (arg1 == D_801359C0.unk36[arg0] && arg1 != 0) {
        func_800C3648(D_801359C0.unk34[arg0], map_getCurrent());
        func_800C3058(D_801359C0.unk34[arg0], D_80123E5E[arg1 * 4] * arg2);
        return;
    }
    if (D_801359C0.unk34[arg0] != 0) {
        if (arg3 != 0.0f) {
            func_800C3A40(D_801359C0.unk34[arg0], 0.0f, 0.0f, arg3);
        } else {
            func_800C2FDC(D_801359C0.unk34[arg0]);
        }
        D_801359C0.unk34[arg0] = 0;
    }
    if (arg1 != 0) {
        D_801359C0.unk34[arg0] = func_800C2E04();
        func_800C330C(D_801359C0.unk34[arg0], 3);
        t = &D_80123E64[arg1];
        func_800C301C(D_801359C0.unk34[arg0], t[-1].unk0);
        func_800C3058(D_801359C0.unk34[arg0], t[-1].unk2 * arg2);
        func_800C31DC(D_801359C0.unk34[arg0], t[-1].unk4);
        func_800C36F4(D_801359C0.unk34[arg0], 0xFF);
        func_800C368C(D_801359C0.unk34[arg0], 0);
        func_800C33DC(D_801359C0.unk34[arg0], 0);
        func_800C3BDC(D_801359C0.unk34[arg0]);
    }
    D_801359C0.unk36[arg0] = arg1;
}
#endif

void func_800FEF94(s32 arg0, s32 arg1, s32 arg2, s32 *arg3, s16 *arg4) {
    if (arg2 != 0) {
        *arg3 = D_80123E84[arg1].unk4;
        *arg4 = D_80123E84[arg1].unkA;
    } else {
        *arg3 = D_80123E84[arg1].unk0;
        *arg4 = D_80123E84[arg1].unk8;
    }
}

void func_800FF000(s32 arg0) {
    D_801359C0.unk13 = arg0;
    D_801359C0.unk0 = 0.2f;
}

void func_800FF01C(f32 arg0) {
    D_801359C0.unk13 = 1;
    D_801359C0.unk14 = 1;
    D_801359C0.unk0 = arg0;
}

void func_800FF038(s32 arg0) {
    _cothemedll_entrypoint_2(&D_801359C0, arg0);
}

f32 sqrtf(f32);

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core2/1ED68A0/func_800FF060.s")
#else
// NONMATCHING: register allocation/spills (d3 in f22 vs stack), 2.0f*x emitted as x+x, branch-likely scheduling; same operations
f32 func_800FF060(f32 arg0, f32 *arg1, f32 arg2, f32 arg3, f32 arg4, f32 arg5) {
    s32 isign;
    f32 sign;
    f32 v;
    f32 vn;
    f32 a;
    f32 p;
    f32 q;
    f32 vp;
    f32 t1;
    f32 t2;
    f32 t3;
    f32 t4;
    f32 d1;
    f32 d2;
    f32 d3;
    f32 d4;

    isign = (arg0 < 0.0f) ? -1 : 1;
    sign = isign;
    arg0 = arg0 * sign;
    v = *arg1 * sign;
    if (v < 0.0f) {
        a = (-arg3 < arg2) ? arg2 : -arg3;
        t1 = 0.0f - (v / a);
        if (arg5 < t1) {
            t1 = arg5;
        }
        vn = a * t1 + v;
        d1 = (v + vn) * t1 * 0.5f;
    } else {
        t1 = 0.0f;
        vn = v;
        d1 = 0.0f;
    }
    arg0 -= d1;
    v = vn;
    arg5 = arg5 - t1;
    p = (v * v * 0.5f + arg3 * arg0) / (arg3 - arg2);
    if (p > 0.0f) {
        vp = sqrtf(v * v + 2.0f * arg2 * p);
        if (arg4 <= vp) {
            vp = arg4;
        }
        t2 = (vp - v) / arg2;
        if (arg5 < t2) {
            t2 = arg5;
        }
        vn = arg2 * t2 + v;
        d2 = (v + vn) * 0.5f * t2;
    } else {
        vn = v;
        t2 = 0.0f;
        d2 = 0.0f;
    }
    if (vn == 0.0f) {
        *arg1 = 0.0f;
        return sign * d1;
    }
    arg5 -= t2;
    arg0 -= d2;
    v = vn;
    if (arg5 > 0.0f) {
        q = -(v * v) / (2.0f * arg3);
        if (q < arg0) {
            t3 = (arg0 - q) / v;
            if (arg5 < t3) {
                t3 = arg5;
            }
            d3 = t3 * v;
        } else {
            t3 = 0.0f;
            d3 = 0.0f;
        }
    } else {
        t3 = 0.0f;
        d3 = 0.0f;
    }
    arg5 -= t3;
    if (arg5 > 0.0f) {
        t4 = arg5;
        vn = arg3 * arg5 + v;
        if (vn < 0.0f) {
            t4 = -v / arg3;
            vn = 0.0f;
        }
        d4 = (v + vn) * 0.5f * t4;
    } else {
        d4 = 0.0f;
    }
    *arg1 = sign * vn;
    return (d1 + d2 + d3 + d4) * sign;
}
#endif
