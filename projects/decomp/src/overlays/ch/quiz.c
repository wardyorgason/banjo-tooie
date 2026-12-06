#include "common.h"
#include "core2/1EC8070.h"

typedef struct {
    u8 pad0[0x60];
    s8 unk60[4];
    s32 unk64[7];
    s32 unk80;
    f32 unk84;
    f32 unk88;
    f32 unk8C;
    u8 unk90;
} ChQuiz;

typedef struct {
    union {
        f32 f;
        s32 i;
    } v;
    u8 pad4[0x14];
} ChQuizEntry;

typedef struct {
    u8 pad0[0x94];
    s32 unk94;
    u8 unk98;
    u8 unk99;
    u8 pad9A[0x32];
    s32 unkCC;
    s32 unkD0;
} ChQuizMem;

typedef struct {
    u8 pad0[0x34];
    s32 unk34;
} ChQuiz34;

typedef struct {
    u8 pad0[0x5C];
    u8 unk5C;
} ChQuiz5C;

typedef struct {
    u8 pad0[0x60];
    s8 unk60[4];
    u8 pad64[0x68];
    s32 unkCC;
} ChQuizE44Mem;

s32 func_80800E44_chquiz(ChQuizE44Mem *);
s32 func_8080154C_chquiz(s32);
void func_80800CE8_chquiz(Actor *, s32 *, s32 *);
s32 func_80801600_chquiz(ChQuiz *);
s32 func_80800A70_chquiz(Actor *);
void func_80802004_chquiz(Actor *);
void func_80803368_chquiz(Actor *, s32);
void func_80803470_chquiz(Actor *);
s32 func_80801794_chquiz(Actor *);
s32 func_80801784_chquiz(ChQuiz *, s32);
s32 func_80801930_chquiz(Actor *, s32 *);
s32 _suquiz_entrypoint_9(s32);
s32 func_80801A54_chquiz(Actor *, s32 *);
void func_80800728_chquiz(Actor *, s32);
s32 func_808039D4_chquiz(Actor *, s32, s32);
void *func_808000FC_chquiz(Actor *, s32);

u32 *_gldbstring_entrypoint_0(u32 *, u32);
void _gldbstring_entrypoint_2(s32);
void *heap_alloc(s32);
s32 _gcnewoption_entrypoint_2(void);
u32 _gcnewoption_entrypoint_35();
void _gcnewoption_entrypoint_5(void *, void *, u32, s32, s32);
void _gcnewoption_entrypoint_8(void *, u32);
void _gcnewoption_entrypoint_9(void *, u32);
void _gcnewoption_entrypoint_10(void *, u32);
void _gcnewoption_entrypoint_11(void *);
void _gcnewoption_entrypoint_14(void *, u32, u32, u32, f32);
void _gcnewoption_entrypoint_25(void *, u32);
void _gcnewoption_entrypoint_26(void *, u32);
void _gcnewoption_entrypoint_28(void *);
void _gcnewoption_entrypoint_32(void *, u32);
void _gcnewoption_entrypoint_40(void *, s32, s32, s32, f32, f32);
s32 func_800D3948(void);
s32 func_800D28A0(s32);
s32 _gcstatusDll_entrypoint_17(void);
s32 _gcstatusDll_entrypoint_18(void);
s32 _suquiz_entrypoint_12(void);
s32 _suquiz_entrypoint_16(void);
f32 func_800D9004(void);
f32 ml_remainder_f(f32, f32);
void func_800C3FC0(s32, f32, s32);
void func_800D2498(s32, s32, s32);
void ml_vec3f_copy(f32[3], f32[3]);
void ml_vec3f_getVecFromYaw(f32[3], f32, f32);
void ml_vec3f_add(f32[3], f32[3]);
s32 _suquiz_entrypoint_28(s32, s32, s32);
s32 func_80101DDC(Actor *);
s32 func_80101E14(Actor *, f32);
f32 func_80103EF4(Actor *);
s32 _subaddieskeleton_entrypoint_2(Unk80132ED0 *, s32, f32 *);
s32 _ncpod_entrypoint_13(s32);
void func_80800DA8_chquiz(s32, ChQuiz *);
s32 func_80800944_chquiz(Actor *, s32);
void func_808009D8_chquiz(Actor *, s32);
void func_80800BD4_chquiz(Actor *, s32);
s32 func_80800B6C_chquiz(Actor *);
s16 func_80800C8C_chquiz(u8 *, s32 *);
s32 rand_iBounded(s32, s32);

void *actor_getAdditionalMem(Actor *, u32);
s32 _subaddiedialog_entrypoint_11(Unk80132ED0 *, u32, u32, f32 *, u32);

extern s8 D_808071B1_chquiz[];

typedef struct {
    u8 pad0[0x24];
    s32 unk24;
} ChQuiz24;

void func_800C8B84(s32);
void func_80108B04(Actor *, u32);
s32 func_800A5800(s32);
void _cadbfunc_entrypoint_0(s32);
void _cadbfunc_entrypoint_2(s32);
void func_80804170_chquiz(ChQuiz34 *, s32);
Actor *_subaddiefind_entrypoint_11(s32, s32);
void func_80102424(Actor *, s32);
u32 func_8010A828(Actor *, u32);
void _suquiz_entrypoint_0();
s32 func_800EB854();
void func_801018A4();
s32 func_800A89F8();
s32 func_800A9478();
s32 func_80110024();
void _ncpod_entrypoint_15();
void func_80800C24_chquiz();
void func_808002F0_chquiz();
typedef struct {
    f32 unk0[3];
    f32 unkC[3];
    f32 unk18;
    f32 unk1C[3];
    f32 unk28[3];
    f32 unk34;
    f32 unk38[3];
    f32 unk44[3];
    s16 unk50;
    s16 unk52;
    f32 unk54;
    f32 unk58;
    u8 unk5C;
} ChQuiz1058State;

void func_80801058_chquiz(s32, ChQuiz1058State *, s32, s8, s8, s8);
void func_808005C0_chquiz(Actor *, s32, s32);
s32 func_8080414C_chquiz(Actor *);
s32 _suquiz_entrypoint_4(void);
void _suquiz_entrypoint_19(s32);
void func_808040D4_chquiz(ChQuiz34 *);
void func_80804110_chquiz(ChQuiz34 *);
void func_80801710_chquiz(ChQuiz *);
void func_80800218_chquiz(s32, s32);
s32 func_80800C00_chquiz(Actor *);
void func_808008D4_chquiz(Actor *);
s32 _ncpod_entrypoint_18();
void _ncpod_entrypoint_17();
s32 _gcnewoption_entrypoint_45();
void _gcnewoption_entrypoint_0();
void _gcnewoption_entrypoint_1();
typedef struct {
    u8 pad0[4];
    f32 unk4;
    u8 pad8[4];
    f32 unkC[3];
    u8 pad18[4];
    f32 unk1C[3];
    f32 unk28[3];
    u8 pad34[4];
    f32 unk38[3];
    f32 unk44[3];
    u8 pad50[4];
    f32 unk54;
    f32 unk58;
    u8 unk5C;
} ChQuiz170;
s32 func_80801170_chquiz(s32 *, ChQuiz170 *);
void func_800F16AC(f32 *, f32 *, f32 *, f32);
void func_800EFE50(f32 *, f32 *, f32 *, f32);
f32 func_800F12D4(f32, f32, f32, f32, f32);
f32 func_800F15F8(f32, f32, f32);
f32 ml_mapNormal_f(f32, f32, f32);
void _ncpod_entrypoint_8(s32, f32 *, f32 *);
void _ncpod_entrypoint_9(s32, f32);
f32 _ncpod_entrypoint_10(s32);
s32 func_80800B90_chquiz(s32);

typedef struct {
    s8 unk0;
    s8 unk1;
    s8 unk2;
    s32 unk4;
} ChQuizEntry8;

extern ChQuizEntry8 D_808070E4_chquiz[];
typedef struct {
    s32 unk0;
    u8 pad4[0x14];
} ChQuizTable0;
extern ChQuizTable0 D_80807000_chquiz[];
extern ChQuizEntry D_80807004_chquiz[];
extern ChQuizEntry D_80807008_chquiz[];
extern ChQuizEntry D_8080700C_chquiz[];
extern ChQuizEntry D_80807010_chquiz[];
extern ChQuizEntry D_80807014_chquiz[];

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/quiz/func_80800000_chquiz.s")
#else
// NONMATCHING: branch delay-slot filling and register choice only
s32 func_80800000_chquiz(s32 arg0) {
    s32 v;

    if (arg0 == 2) {
        if (bs_getDragonKazooieState()) {
            return 0x838;
        } else {
            v = D_80807000_chquiz[arg0].unk0;
        }
    } else {
        v = D_80807000_chquiz[arg0].unk0;
    }
    return v;
}
#endif

f32 func_80800070_chquiz(s32 arg0) {
    return D_80807004_chquiz[arg0].v.f;
}

s32 func_8080008C_chquiz(s32 arg0) {
    return D_80807008_chquiz[arg0].v.i;
}

f32 func_808000A8_chquiz(s32 arg0) {
    return D_8080700C_chquiz[arg0].v.f;
}

s32 func_808000C4_chquiz(s32 arg0) {
    return D_80807010_chquiz[arg0].v.i;
}

f32 func_808000E0_chquiz(s32 arg0) {
    return D_80807014_chquiz[arg0].v.f;
}

void *func_808000FC_chquiz(Actor *arg0, s32 arg1) {
    void *m;

    m = heap_alloc(_gcnewoption_entrypoint_2());
    bzero(m, _gcnewoption_entrypoint_2());
    _gcnewoption_entrypoint_5(m, _gcnewoption_entrypoint_35, 0, arg1, (s32)arg0->unk0);
    ((ChQuizMem *)actor_getAdditionalMem(arg0, 0))->unk94 = (s32)m;
    _gcnewoption_entrypoint_40(m, 0x41, 0x22, 0x20, 0.8f, 1.0f);
    _gcnewoption_entrypoint_8(m, 3);
    _gcnewoption_entrypoint_9(m, 3);
    _gcnewoption_entrypoint_10(m, 2);
    _gcnewoption_entrypoint_32(m, 0x4D);
    _gcnewoption_entrypoint_14(m, 0, 0, 0, 0.0f);
    _gcnewoption_entrypoint_28(m);
    _gcnewoption_entrypoint_25(m, 0);
    _gcnewoption_entrypoint_26(m, 0);
    _gcnewoption_entrypoint_11(m);
    return m;
}

void _gcnewoption_entrypoint_30(s32, s32 *);
void _gcnewoption_entrypoint_12(s32, s32, s16);
s32 func_80800E38_chquiz(ChQuiz *, s32);
extern s32 D_808070A8_chquiz[];

void func_80800218_chquiz(s32 arg0, s32 arg1) {
    s32 i;

    _gcnewoption_entrypoint_30(arg0, D_808070A8_chquiz);
    for (i = 0; i < 3; i++) {
        _gcnewoption_entrypoint_12(arg0, i, func_80800E38_chquiz((ChQuiz *)arg1, i) + 0xA);
    }
}

void func_80800298_chquiz(Actor *arg0) {
    s32 option;

    option = ((ChQuizMem *)actor_getAdditionalMem(arg0, 0))->unk94;
    if (option && ((ChQuizMem *)actor_getAdditionalMem(arg0, 0))->unk99) {
        _gcnewoption_entrypoint_0(option);
    }
}

void func_808002F0_chquiz(Actor *arg0, s32 arg1) {
    s32 option;

    option = ((ChQuizMem *)actor_getAdditionalMem(arg0, 0))->unk94;
    if (option && ((ChQuizMem *)actor_getAdditionalMem(arg0, 0))->unk99) {
        _gcnewoption_entrypoint_1(option, arg1);
    }
}

void _gcnewoption_entrypoint_37(void *, s32);
void _gcnewoption_entrypoint_46(void *, s32);
void _gcnewoption_entrypoint_29(void *, u32);
void _gcnewoption_entrypoint_44(void *, s32);
void _gcnewoption_entrypoint_43(void *, s32, s32);
void _gcnewoption_entrypoint_13(void *, s32, void *);
void _gcnewoption_entrypoint_41(s32, s32);
s32 _suquiz_entrypoint_6(void);
s32 _suquiz_entrypoint_10(s32);
extern s32 D_808070B0_chquiz;

void func_8080034C_chquiz(Actor *arg0, s32 arg1) {
    void *option;

    option = (void *)((ChQuizMem *)actor_getAdditionalMem(arg0, 0))->unk94;
    if (((ChQuizMem *)actor_getAdditionalMem(arg0, 0))->unk98 == 0) {
        if (arg1 == 0) {
            return;
        }
        option = func_808000FC_chquiz(arg0, func_80800B6C_chquiz(arg0));
    }
    switch (arg1) {
    case 0:
        if (option) {
            _gcnewoption_entrypoint_37((void *)((ChQuizMem *)actor_getAdditionalMem(arg0, 0))->unk94, 1);
        }
        ((ChQuizMem *)actor_getAdditionalMem(arg0, 0))->unk99 = 0;
        break;
    case 1:
        ((ChQuizMem *)actor_getAdditionalMem(arg0, 0))->unk99 = 1;
        _gcnewoption_entrypoint_46(option, -1);
        break;
    case 2:
        _gcnewoption_entrypoint_25(option, 1);
        _gcnewoption_entrypoint_26(option, 1);
        _gcnewoption_entrypoint_29(option, 1);
        _gcnewoption_entrypoint_46(option, _suquiz_entrypoint_10(_suquiz_entrypoint_6()));
        _gcnewoption_entrypoint_44(option, 1);
        _gcnewoption_entrypoint_41((s32)option, 0);
        ((ChQuizMem *)actor_getAdditionalMem(arg0, 0))->unk99 = 1;
        break;
    case 3:
        _gcnewoption_entrypoint_25(option, 1);
        _gcnewoption_entrypoint_26(option, 0);
        _gcnewoption_entrypoint_29(option, 0);
        _gcnewoption_entrypoint_46(option, -1);
        _gcnewoption_entrypoint_44(option, 0);
        if (func_80800C00_chquiz(arg0) != -1) {
            _gcnewoption_entrypoint_43(option, func_80800C00_chquiz(arg0), 0);
            _gcnewoption_entrypoint_13(option, func_80800C00_chquiz(arg0), &D_808070B0_chquiz);
        }
        ((ChQuizMem *)actor_getAdditionalMem(arg0, 0))->unk99 = 1;
        break;
    case 4:
        _gcnewoption_entrypoint_26(option, 1);
        _gcnewoption_entrypoint_29(option, 1);
        _gcnewoption_entrypoint_41((s32)option, func_80800C00_chquiz(arg0) == 0 ? 1 : 0);
        _gcnewoption_entrypoint_46(option, _suquiz_entrypoint_10(_suquiz_entrypoint_6()));
        ((ChQuizMem *)actor_getAdditionalMem(arg0, 0))->unk99 = 1;
        break;
    }
    ((ChQuizMem *)actor_getAdditionalMem(arg0, 0))->unk98 = arg1;
}

void func_808005C0_chquiz(Actor *arg0, s32 arg1, s32 arg2) {
    s32 option;

    option = ((ChQuizMem *)actor_getAdditionalMem(arg0, 0))->unk94;
    switch (arg2) {
    case 4:
        if (func_8080414C_chquiz(arg0)) {
            if (func_80800C00_chquiz(arg0) == arg1) {
                func_800C3FC0(0x42B, 1.0f, 0x7D00);
            } else if (func_80800E44_chquiz((ChQuizE44Mem *)actor_getAdditionalMem(arg0, 0)) == arg1) {
                func_808040D4_chquiz((ChQuiz34 *)arg0);
            } else {
                func_80804110_chquiz((ChQuiz34 *)arg0);
                func_80800BD4_chquiz(arg0, arg1);
            }
        }
        break;
    case 0:
        func_80800218_chquiz(option, (s32)actor_getAdditionalMem(arg0, 0));
        break;
    case 9:
        func_80801710_chquiz((ChQuiz *)actor_getAdditionalMem(arg0, 0));
        if (_suquiz_entrypoint_4() != 2) {
            _gcnewoption_entrypoint_25((void *)option, 1);
            if (((ChQuizMem *)actor_getAdditionalMem(arg0, 0))->unk98 == 1) {
                _suquiz_entrypoint_19(3);
            }
        }
        break;
    case 2:
    case 3:
        func_808008D4_chquiz(arg0);
        break;
    case 1:
    case 5:
    case 6:
    case 7:
    case 8:
        break;
    }
}

typedef struct {
    s32 v[3];
} ChQuizPick3;

extern ChQuizPick3 D_808070B8_chquiz;
s32 _suquiz_entrypoint_15(s32);
void _gcnewoption_entrypoint_41(s32, s32);
s32 func_80800C00_chquiz(Actor *);

void func_80800728_chquiz(Actor *arg0, s32 arg1) {
    s32 option;
    s32 val;
    ChQuizPick3 arr;
    s32 pick;

    option = ((ChQuizMem *)actor_getAdditionalMem(arg0, 0))->unk94;
    val = func_80800E44_chquiz((ChQuizE44Mem *)actor_getAdditionalMem(arg0, 0));
    arr = D_808070B8_chquiz;
    if (_suquiz_entrypoint_15(arg1) == 0) {
        pick = rand_iBounded(0, 3);
        arr.v[val] = -1;
        if (func_80800C00_chquiz(arg0) != -1) {
            arr.v[func_80800C00_chquiz(arg0)] = -1;
        }
        while (arr.v[pick] != 0) {
            pick = rand_iBounded(0, 3);
        }
        _gcnewoption_entrypoint_41(option, pick);
    } else {
        _gcnewoption_entrypoint_41(option, val);
    }
    _gcnewoption_entrypoint_26((void *)option, 1);
}

void func_8080085C_chquiz(Actor *arg0) {
    if (((ChQuizMem *)actor_getAdditionalMem(arg0, 0))->unk98) {
        func_808005C0_chquiz(arg0, _gcnewoption_entrypoint_45(((ChQuizMem *)actor_getAdditionalMem(arg0, 0))->unk94), 4);
    }
}

void func_808008B0_chquiz(Actor *arg0) {
    ((ChQuizMem *)actor_getAdditionalMem(arg0, 0))->unk99 = 0;
}

void func_808008D4_chquiz(Actor *arg0) {
    s32 option;

    option = ((ChQuizMem *)actor_getAdditionalMem(arg0, 0))->unk94;
    if (option) {
        _gcnewoption_entrypoint_7(option);
        heap_free(option);
        ((ChQuizMem *)actor_getAdditionalMem(arg0, 0))->unk94 = 0;
        ((ChQuizMem *)actor_getAdditionalMem(arg0, 0))->unk98 = 0;
        ((ChQuizMem *)actor_getAdditionalMem(arg0, 0))->unk99 = 0;
    }
}

typedef struct {
    u8 pad0[0x9C];
    u8 unk9C[0x1E];
    u8 unkBA[0x11];
} ChQuizBits;

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/quiz/func_80800944_chquiz.s")
#else
// NONMATCHING: register choice and the order of the two stack reloads only
s32 func_80800944_chquiz(Actor *arg0, s32 arg1) {
    ChQuizBits *mem;
    s32 idx;

    mem = actor_getAdditionalMem(arg0, 0);
    switch (func_80800B90_chquiz(arg1)) {
    case 0:
        idx = arg1 - 0x1910;
        return (1 << (idx & 7)) & mem->unk9C[idx >> 3];
    case 1:
        idx = arg1 - 0x1A00;
        return (1 << (idx & 7)) & mem->unkBA[idx >> 3];
    }
    return 0;
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/quiz/func_808009D8_chquiz.s")
#else
// NONMATCHING: register choice and stack-reload order only
void func_808009D8_chquiz(Actor *arg0, s32 arg1) {
    ChQuizBits *mem;
    s32 idx;

    mem = actor_getAdditionalMem(arg0, 0);
    switch (func_80800B90_chquiz(arg1)) {
    case 0:
        idx = arg1 - 0x1910;
        mem->unk9C[idx >> 3] |= 1 << (idx & 7);
        break;
    case 1:
        idx = arg1 - 0x1A00;
        mem->unkBA[idx >> 3] |= 1 << (idx & 7);
        break;
    }
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/quiz/func_80800A70_chquiz.s")
#else
// NONMATCHING: order of two delay-slot moves only (move s1,v0 before/after move a0,s2)
s32 func_80800A70_chquiz(Actor *arg0) {
    ChQuizE44Mem *mem;
    s32 lo;
    s32 hi;
    s32 pick;
    s32 count;

    mem = actor_getAdditionalMem(arg0, 0);
    func_80800DA8_chquiz((s32)arg0, (ChQuiz *)mem);
    if (_suquiz_entrypoint_12() != 0) {
        lo = 0x1A00;
        hi = 0x1A88;
    } else {
        lo = 0x1910;
        hi = 0x19FF;
    }
    count = hi - lo;
    pick = rand_iBounded(lo, hi + 1);
    if (func_80800944_chquiz(arg0, pick) != 0) {
        do {
            if (--count == 0) {
                func_80800C24_chquiz(arg0);
            }
            pick = rand_iBounded(lo, hi + 1);
        } while (func_80800944_chquiz(arg0, pick) != 0);
    }
    func_808009D8_chquiz(arg0, pick);
    func_80800BD4_chquiz(arg0, -1);
    mem->unkCC = pick;
    return pick;
}
#endif

s32 func_80800B6C_chquiz(Actor *arg0) {
    return ((ChQuizMem *)actor_getAdditionalMem(arg0, 0))->unkCC;
}

s32 func_80800B90_chquiz(s32 arg0) {
    if (arg0 >= 0x1910 && arg0 < 0x1A00) {
        return 0;
    }
    if (arg0 >= 0x1A00 && arg0 < 0x1A89) {
        return 1;
    }
    return 2;
}

void func_80800BD4_chquiz(Actor *arg0, s32 arg1) {
    ((ChQuizMem *)actor_getAdditionalMem(arg0, 0))->unkD0 = arg1;
}

s32 func_80800C00_chquiz(Actor *arg0) {
    return ((ChQuizMem *)actor_getAdditionalMem(arg0, 0))->unkD0;
}

typedef struct {
    u8 pad0[0x9C];
    u8 unk9C[0x1E];
    u8 unkBA[0x11];
} ChQuizMem9C;

void func_80800C24_chquiz(Actor *arg0) {
    ChQuizMem9C *mem;
    s32 i;

    mem = actor_getAdditionalMem(arg0, 0);
    for (i = 0; i < 0x1E; i++) {
        mem->unk9C[i] = 0;
    }
    for (i = 0; i < 0x11; i++) {
        mem->unkBA[i] = 0;
    }
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/quiz/func_80800C8C_chquiz.s")
#else
// NONMATCHING: register choice/operand order only (v0 vs a2 for the index, lbu ordering)
s16 func_80800C8C_chquiz(u8 *arg0, s32 *arg1) {
    s32 val;
    u8 c;

    val = 0;
    c = arg0[*arg1];
    do {
        (*arg1)++;
        val = c + val * 10 - 0x30;
        c = arg0[*arg1];
    } while (c != 0x2C && c != 0);
    return val;
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/quiz/func_80800CE8_chquiz.s")
#else
// NONMATCHING: frame 0x30 vs 0x28, stack slots and register choice only
void func_80800CE8_chquiz(Actor *arg0, s32 *arg1, s32 *arg2) {
    s32 text;
    s32 idx;
    u8 *base;
    u8 *p;

    text = func_80800B6C_chquiz(arg0);
    base = _gldbstring_entrypoint_0(NULL, text);
    idx = 3;
    p = base + idx;
    if (base[3] != 0x8E) {
        do {
            idx = idx + p[1] + 2;
            p = base + idx;
        } while (p[0] != 0x8E);
    }
    idx += 3;
    *arg1 = func_80800C8C_chquiz(base, &idx);
    idx++;
    *arg2 = func_80800C8C_chquiz(base, &idx);
    _gldbstring_entrypoint_2(text);
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/quiz/func_80800DA8_chquiz.s")
#else
// NONMATCHING: register choice only (loads land in a0/a1 instead of t6/a0)
void func_80800DA8_chquiz(s32 arg0, ChQuiz *arg1) {
    s32 i;
    s32 r;
    s8 t;
    s8 u;

    for (i = 0; i < 3; i++) {
        *(s8 *)((u8 *)arg1 + 0x60 + i) = i;
    }
    for (i = 0; i < 3; i++) {
        r = rand_iBounded(0, 3);
        t = *(s8 *)((u8 *)arg1 + 0x60 + r);
        u = *(s8 *)((u8 *)arg1 + 0x60 + i);
        *(s8 *)((u8 *)arg1 + 0x60 + i) = t;
        *(s8 *)((u8 *)arg1 + 0x60 + r) = u;
    }
}
#endif

s32 func_80800E38_chquiz(ChQuiz *arg0, s32 arg1) {
    return arg0->unk60[arg1];
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/quiz/func_80800E44_chquiz.s")
#else
// NONMATCHING: frame 0x20 vs 0x28 (one spare word), register numbers (idx a1 vs v1, 0x8D const a2 vs a1), spill slot 0x18 vs 0x1C
s32 func_80800E44_chquiz(ChQuizE44Mem *arg0) {
    s32 idx;
    s32 val;
    s32 i;
    u8 *base;
    u8 *p;

    base = (u8 *)_gldbstring_entrypoint_0(NULL, arg0->unkCC);
    idx = 3;
    p = base + 3;
    if (p[0] != 0x8D) {
        do {
            idx += p[1] + 2;
            p = base + idx;
        } while (p[0] != 0x8D);
    }
    val = base[idx + 2] - 0x31;
    _gldbstring_entrypoint_2(arg0->unkCC);
    for (i = 0; i < 3; i++) {
        if (arg0->unk60[i] == val) {
            return i;
        }
    }
    return i;
}
#endif

void func_80800EF4_chquiz(s16 arg0, s32 arg1, s32 arg2) {
    func_800A5800(arg0);
    _cadbfunc_entrypoint_0(arg1);
    _cadbfunc_entrypoint_2(arg2);
}

s32 _ncpod_entrypoint_16(s32, s32, s32, s32);
void _ncpod_entrypoint_12(s32, s32);
void func_8010FD88(s32);

typedef struct {
    u8 pad0[0x50];
    s16 unk50;
    u8 pad52[0xA];
    u8 unk5C;
} ChQuiz5CF;

void func_80800F34_chquiz(s32 *arg0, ChQuiz5CF *arg1) {
    s32 v;

    v = func_800F5EF8(func_800A9478(func_800A89F8()));
    arg1->unk5C = 3;
    arg1->unk50 = 0;
    _ncpod_entrypoint_16(v, *(s32 *)arg0, 0x2C, 0x804);
    _ncpod_entrypoint_12(func_80110024(v), 0);
    func_80801170_chquiz(arg0, (ChQuiz170 *)arg1);
    func_8010FD88(v);
}

void func_80800FBC_chquiz(s32 arg0) {
    s32 v;

    v = func_800F5EF8(func_800A9478(func_800A89F8()));
    if (_ncpod_entrypoint_18(v) == 0x2C) {
        _ncpod_entrypoint_17(v, 0);
    }
}

void func_8080100C_chquiz(s32 arg0, s32 arg1, u8 arg2) {
    ChQuizEntry8 *e;

    e = &D_808070E4_chquiz[arg2];
    func_80801058_chquiz(arg0, arg1, e->unk4, e->unk2, e->unk0, e->unk1);
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/quiz/func_80801058_chquiz.s")
#else
// NONMATCHING: frame 0x40 vs 0x48 (IDO homes the arguments and has one spare word); the two vec-pointer temps spill 4 bytes lower; everything else matches
extern s8 D_808070C4_chquiz[][10];

void func_80801058_chquiz(s32 arg0, ChQuiz1058State *arg1, s32 arg2, s8 arg3, s8 arg4, s8 arg5)
{
    s16 a;
    s32 v;
    s32 pod;
    f32 f;

    a = D_808070C4_chquiz[arg3][arg4];
    v = func_800F5EF8(func_800A9478(func_800A89F8()));
    pod = func_80110024(v);
    if (_ncpod_entrypoint_13(pod) != 0) {
        func_8010FFB0(v, (s32)arg1->unk38, (s32)arg1->unk44);
        _ncpod_entrypoint_12(pod, 0);
    }
    if (a != arg1->unk50) {
        func_80800EF4_chquiz(a, (s32)arg1->unk1C, (s32)arg1->unk28);
        ml_vec3f_copy(arg1->unk0, arg1->unk38);
        ml_vec3f_copy(arg1->unkC, arg1->unk44);
        if (arg5 == 0) {
            f = 0.0f;
        } else {
            f = *(f32 *)&arg2;
        }
        arg1->unk58 = f;
        arg1->unk54 = f;
        arg1->unk5C = arg5;
        arg1->unk50 = a;
    }
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/quiz/func_80801170_chquiz.s")
#else
// NONMATCHING: two address-temp spill slots are 4 bytes lower (0x28/0x2C vs original 0x2C/0x30), plus jump-table label
s32 func_80801170_chquiz(s32 *arg0, ChQuiz170 *arg1) {
    f32 a[3];
    f32 b[3];
    s32 ret;
    f32 t;
    f32 f;
    s32 handle;

    ret = timer_reachedZero_dupe(&arg1->unk54);
    t = func_800F12D4(arg1->unk54, arg1->unk58, 0.0f, 0.0f, 1.0f);
    handle = func_80110024(func_800F5EF8(func_800A9478(func_800A89F8())));
    if (arg1->unk5C != 4) {
        f = _ncpod_entrypoint_10(handle);
        if (f != 40.0f) {
            _ncpod_entrypoint_9(handle, func_800F15F8(f, 40.0f, 0.5f));
        }
    }
    switch (arg1->unk5C) {
    case 0:
        ml_vec3f_copy(arg1->unk38, arg1->unk1C);
        ml_vec3f_copy(arg1->unk44, arg1->unk28);
        _ncpod_entrypoint_8(handle, arg1->unk1C, arg1->unk28);
        break;
    case 1:
        func_800EFE50(a, (f32 *)arg1, arg1->unk1C, t);
        func_800F16AC(b, arg1->unkC, arg1->unk28, t);
        ml_vec3f_copy(arg1->unk38, a);
        ml_vec3f_copy(arg1->unk44, b);
        _ncpod_entrypoint_8(handle, a, b);
        break;
    case 2:
        func_800EFE50(a, (f32 *)arg1, arg1->unk1C, 0.5f);
        ml_getdiff_vec3f(b, (f32 *)arg1, a);
        func_800EF934(b, b, 180.0f * t);
        ml_vec3f_add(a, b);
        a[1] = ml_mapNormal_f(t, arg1->unk4, arg1->unk1C[1]);
        func_800F16AC(b, arg1->unkC, arg1->unk28, t);
        ml_vec3f_copy(arg1->unk38, a);
        ml_vec3f_copy(arg1->unk44, b);
        _ncpod_entrypoint_8(handle, a, b);
        break;
    case 3:
    case 4:
        break;
    }
    if (ret) {
        if (arg1->unk5C != 3 && arg1->unk5C != 4) {
            arg1->unk5C = 3;
            ml_vec3f_copy((f32 *)arg1, arg1->unk1C);
            ml_vec3f_copy(arg1->unkC, arg1->unk28);
        }
    }
    return ret;
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/quiz/func_808013E0_chquiz.s")
#else
// NONMATCHING: result computed in v1 plus a final move v0,v1 (registers only)
s32 func_808013E0_chquiz(Actor *arg0, ChQuiz *arg1) {
    u8 v = ((ChQuiz5C *)arg1)->unk5C;

    return v == 3 || v == 4;
}
#endif

void func_80801408_chquiz(void *arg0, ChQuiz5C *arg1, s32 arg2, s32 arg3) {
    s32 v;

    v = func_800F5EF8(func_800A9478(func_800A89F8()));
    _ncpod_entrypoint_20(v, *(s32 *)arg0, arg2, arg3 | 0x20);
    arg1->unk5C = 4;
}

void func_80801470_chquiz(s32 arg0, ChQuiz5C *arg1) {
    s32 v;

    if (arg1->unk5C == 4) {
        v = func_800F5EF8(character_getActiveIndex());
        func_8010FFB0(v, (s32)((u8 *)arg1 + 0x38), (s32)((u8 *)arg1 + 0x44));
        arg1->unk5C = 3;
        _ncpod_entrypoint_12(func_80110024(func_800F5EF8(func_800A9478(func_800A89F8()))), 0);
    }
}

void func_808014F8_chquiz(s32 arg0, s32 arg1) {
    _ncpod_entrypoint_15(func_80110024(func_800F5EF8(func_800A9478(func_800A89F8()))), arg0, arg1);
}

s32 func_80801544_chquiz(s32 arg0) {
    return arg0;
}

s32 func_8080154C_chquiz(s32 arg0) {
    s32 v;
    s32 i;
    s32 ret;

    if (func_800D3948()) {
        if (_gcstatusDll_entrypoint_17()) {
            return _suquiz_entrypoint_16();
        }
        v = _gcstatusDll_entrypoint_18();
        ret = 0;
        for (i = 3; i != 7; i++) {
            ret |= func_80801784_chquiz((ChQuiz *)arg0, i) >= v;
        }
        return ret;
    }
    return _suquiz_entrypoint_16();
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/quiz/func_80801600_chquiz.s")
#else
// NONMATCHING: register choice, spill slot and branch-likely/epilogue scheduling only
s32 func_80801600_chquiz(ChQuiz *arg0) {
    s32 ret;

    if (arg0->unk90 == 0) {
        return 0;
    }
    arg0->unk88 = arg0->unk84;
    arg0->unk84 -= func_800D9004();
    ret = 0;
    if (arg0->unk84 <= 0.0f) {
        ret = 1;
    }
    if (ret) {
        func_800C3FC0(0x4D5, 1.0f, 0x2710);
    } else {
        if (ml_remainder_f(arg0->unk88, 1.0f) < ml_remainder_f(arg0->unk84, 1.0f)) {
            func_800C3FC0(0x3E9, 1.2f, 0x7D00);
        }
    }
    func_800D2498(0x116, (s32)arg0->unk84, 0);
    return ret;
}
#endif

void func_808016F8_chquiz(ChQuiz *arg0, s32 arg1, f32 arg2) {
    arg0->unk90 = arg1;
    arg0->unk8C = arg2;
    arg0->unk88 = arg2;
    arg0->unk84 = arg2;
}

void func_80801710_chquiz(ChQuiz *arg0) {
    arg0->unk90 = 1;
}

u8 func_8080171C_chquiz(ChQuiz *arg0) {
    return arg0->unk90;
}

void func_80801724_chquiz(ChQuiz *arg0) {
    s32 i;

    for (i = 0; i < 7; i++) {
        arg0->unk64[i] = 0;
    }
    arg0->unk80 = -1;
}

void func_80801758_chquiz(ChQuiz *arg0, s32 arg1) {
    arg0->unk80 = arg1;
}

void func_80801760_chquiz(ChQuiz *arg0, s32 arg1, s32 arg2) {
    arg0->unk64[arg2] += D_808071B1_chquiz[arg1];
}

s32 func_80801784_chquiz(ChQuiz *arg0, s32 arg1) {
    return arg0->unk64[arg1];
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/quiz/func_80801794_chquiz.s")
#else
// NONMATCHING: -O0 original: arg0 spilled and reloaded instead of kept in s-regs, the 4-item set call loop unrolled, and no return value built at the end
s32 func_80801794_chquiz(Actor *arg0) {
    ChQuiz *q;

    q = (ChQuiz *)arg0;
    if (func_800D3948()) {
        switch (q->unk80 >= 0) {
        case 3:
            func_800D28A0(0x112);
            break;
        case 4:
            func_800D28A0(0x114);
            break;
        case 5:
            func_800D28A0(0x115);
            break;
        case 6:
            func_800D28A0(0x113);
            break;
        }
        func_800D2498(0x112, func_80801784_chquiz(q, 3), 0);
        func_800D2498(0x114, func_80801784_chquiz(q, 4), 0);
        func_800D2498(0x115, func_80801784_chquiz(q, 5), 0);
        func_800D2498(0x113, func_80801784_chquiz(q, 6), 0);
    } else {
        if (!flag_getValue(0x582)) {
            func_800D2498(0x10F, func_80801784_chquiz(q, 1), 0);
        }
        if (!flag_getValue(0x583)) {
            func_800D2498(0x110, func_80801784_chquiz(q, 0), 0);
        }
        func_800D2498(0x111, func_80801784_chquiz(q, 2), 0);
        if (_suquiz_entrypoint_4() == 2) {
            func_800D2498(0x118, 0xF, 0);
        }
    }
    return 0;
}
#endif

s32 func_80801930_chquiz(Actor *arg0, s32 *arg1) {
    s32 best;
    s32 i;
    s32 n;
    s32 v;

    best = 0x186A0;
    n = 1;
    arg1[2] = -1;
    arg1[1] = -1;
    arg1[0] = -1;
    for (i = 0; i < 3; i++) {
        if (_suquiz_entrypoint_9(i) == 0) {
            v = func_80801784_chquiz((ChQuiz *)arg0, i);
            if (v < best) {
                best = v;
                arg1[0] = i;
            }
        }
    }
    for (i = arg1[0] + 1; i < 3; i++) {
        if (_suquiz_entrypoint_9(i) == 0) {
            if (func_80801784_chquiz((ChQuiz *)arg0, i) == best) {
                if (i != arg1[0] && i != arg1[1] && i != arg1[2]) {
                    arg1[n] = i;
                    n++;
                }
            }
        }
    }
    return n;
}

s32 func_80801A54_chquiz(Actor *arg0, s32 *arg1) {
    s32 best;
    s32 i;
    s32 n;
    s32 v;
    s32 j;

    best = -0x186A0;
    n = 1;
    arg1[0] = -1;
    arg1[1] = -1;
    arg1[2] = -1;
    arg1[3] = -1;
    for (i = 3; i < 7; i++) {
        v = func_80801784_chquiz((ChQuiz *)arg0, i);
        if (best < v) {
            best = v;
            arg1[0] = i;
        }
    }
    for (i = 3; i < 7; i++) {
        v = func_80801784_chquiz((ChQuiz *)arg0, i);
        if (v == best) {
            if (i != arg1[0] && i != arg1[1] && i != arg1[2]) {
                j = 1;
                while (arg1[j] != -1) {
                    j++;
                }
                arg1[j] = i;
                n++;
            }
        }
    }
    return n;
}

s32 func_80801B7C_chquiz(ChQuiz *arg0) {
    s32 i;
    s32 v;
    s32 best;

    best = 0x186A0;
    for (i = 0; i != 3; i++) {
        v = func_80801784_chquiz(arg0, i);
        if (v < best && _suquiz_entrypoint_9(i) == 0) {
            best = v;
        }
    }
    return best;
}

s32 func_80801C08_chquiz(ChQuiz *arg0, s32 arg1) {
    s32 i;

    for (i = 3; i != 7; i++) {
        if (func_80801784_chquiz(arg0, i) >= arg1) {
            return i;
        }
    }
    return -1;
}

Unk80132ED0 *func_80801C7C_chquiz(s32 arg0) {
    Actor *actor;

    actor = _subaddiefind_entrypoint_11(0x52C, arg0);
    func_80102424(actor, 2);
    actor->unk64_16 = 1;
    return actor->unk0;
}

typedef struct {
    u16 unk0;
    u8 pad2[6];
} ChQuizTblEntry;

extern ChQuizTblEntry D_80807220_chquiz[];
extern s32 D_8080723C_chquiz[];
extern s32 D_80807274_chquiz[];
extern u32 D_808072BC_chquiz[];
void _chbadshad_entrypoint_1(Actor *, f32 *, f32);
f32 func_80101F24(Actor *);
s32 func_80101E14(Actor *, f32);
s32 func_80101DDC(Actor *);
f32 ml_map_f(f32, f32, f32, f32, f32);
f32 func_800138D0(f32);
void func_800187B4(s32, f32, f32, f32);
s32 func_800E15CC(s32, f32, f32);
s32 func_800BBCB8(f32[3], f32[3], f32, s32, s32 *);
s32 _subaddieaudioloop_entrypoint_4(Actor *, f32 *, u32, u32 *);
void func_8010C908(Actor *, f32 *);
s32 event_sendToActorsOfType(s32, s32, s32);

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/quiz/func_80801CC4_chquiz.s")
#else
// NONMATCHING: stack frame 8 bytes larger (local slot layout only)
void func_80801CC4_chquiz(Actor *arg0) {
    f32 pos[3];
    f32 sp50;
    f32 dist;
    f32 off[3];
    f32 extra;
    f32 *vec;
    s32 id;

    dist = func_80101F24(arg0);
    vec = (f32 *)&arg0->actorData[4];
    ml_vec3f_copy(pos, vec);
    id = D_80807220_chquiz[arg0->unk70_10].unk0;
    switch (id) {
    case 0x596:
        ml_vec3f_getVecFromYaw(off, arg0->rotation[1] - 90.0f, func_800138D0(ml_map_f(dist, 0.0f, 1.0f, 0.0f, 360.0f)) * 30.0f);
        ml_vec3f_add(pos, off);
        sp50 = 2.0f;
        ml_vec3f_assign_value(arg0->position, *(f32 *)&arg0->actorData[4], *(f32 *)&arg0->actorData[5] + -80.0f, *(f32 *)&arg0->actorData[6]);
        break;
    case 0x597:
        if (dist < 0.65f) {
            sp50 = ml_map_f(dist, 0.0f, 0.65f, 2.0f, 3.0f);
            extra = ml_map_f(dist, 0.0f, 0.65f, 0.0f, 0.0f);
        } else {
            sp50 = 3.0f;
            extra = 0.0f;
        }
        ml_vec3f_assign_value(arg0->position, *(f32 *)&arg0->actorData[4], *(f32 *)&arg0->actorData[5] + extra + -80.0f, *(f32 *)&arg0->actorData[6]);
        break;
    }
    _chbadshad_entrypoint_1(arg0, pos, sp50);
    switch (arg0->unk70_10) {
    case 1:
        break;
    case 2:
        if (func_80101E14(arg0, 0.1f)) {
            event_sendToActorsOfType(0x528, 0x6C, 0);
        } else if (func_80101E14(arg0, 0.65f)) {
            func_800BBCB8(vec, vec, 1.0f, 4, D_8080723C_chquiz);
            func_800BBCB8(vec, vec, 1.0f, 0x14, D_80807274_chquiz);
            func_800C3F48(0x7FFB5E84);
            func_800187B4(0, 1.0f, 0.2f, 0.3f);
            arg0->actorData[3] = func_800E15CC(0, 10.0f, 0.6f);
            _subaddieaudioloop_entrypoint_2(arg0);
        } else if (func_80101DDC(arg0)) {
            func_80101238(0x88, 0);
            func_80102424(arg0, 3);
            if (arg0->actorData[3]) {
                func_800E1720(arg0->actorData[3] - 1);
            }
        }
        if (func_80101F24(arg0) < 0.65f) {
            _subaddieaudioloop_entrypoint_4(arg0, arg0->position, 1, D_808072BC_chquiz);
        }
        break;
    case 3:
        func_8010C908(arg0, arg0->position);
        break;
    }
}
#endif

extern ActorData D_808072CC_chquiz;
ActorData* chquiz_entrypoint_0()
{
    return &D_808072CC_chquiz;
}
extern f32 D_80807314_chquiz[];
extern u32 D_8080731C_chquiz[];

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/quiz/func_80802004_chquiz.s")
#else
// NONMATCHING: two `move`/`addiu` set-up instructions emitted in a different order only
void func_80802004_chquiz(Actor *arg0) {
    f32 pos[3];
    f32 off[3];
    s32 ofs;
    s32 i;

    ml_vec3f_copy(pos, arg0->position);
    ml_vec3f_getVecFromYaw(off, arg0->rotation[1], 50.0f);
    ml_vec3f_add(pos, off);
    ofs = 0;
    i = 0;
    while (i != 8) {
        *(s32 *)((u8 *)arg0 + ofs + 0x28) = func_800C8A98();
        func_800C8F64(*(s32 *)((u8 *)arg0 + ofs + 0x28), 0xF);
        func_800C8E84(*(s32 *)((u8 *)arg0 + ofs + 0x28), D_8080731C_chquiz);
        func_800C8D4C(*(s32 *)((u8 *)arg0 + ofs + 0x28), D_80807314_chquiz);
        func_800C8CB8(*(s32 *)((u8 *)arg0 + ofs + 0x28), pos);
        func_800C8FE0(*(s32 *)((u8 *)arg0 + ofs + 0x28), 1);
        pos[1] += func_80103EF4(arg0);
        i += 4;
        ofs += 4;
    }
}
#endif

void func_80802108_chquiz(ChQuiz24 *arg0, s32 arg1) {
    s32 i;
    s32 off;

    i = 0;
    off = 0;
    while (i != 8) {
        if (*(s32 *)((u8 *)arg0 + off + 0x28)) {
            func_800C8FE0(*(s32 *)((u8 *)arg0 + off + 0x28), arg1);
        }
        i += 4;
        off += 4;
    }
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/quiz/func_8080216C_chquiz.s")
#else
// NONMATCHING: two `move`s at the top emitted in the opposite order
void func_8080216C_chquiz(ChQuiz24 *arg0) {
    s32 i;
    s32 off;
    s32 obj;

    i = 0;
    off = 0;
    while (i != 8) {
        obj = *(s32 *)((u8 *)arg0 + off + 0x28);
        if (obj) {
            func_800C8B84(obj);
            *(s32 *)((u8 *)arg0 + off + 0x28) = 0;
        }
        i += 4;
        off += 4;
    }
}
#endif

void ml_vec3f_assign_value(f32[3], f32, f32, f32);

void func_808021C8_chquiz(void *arg0, s32 arg1, s32 arg2) {
    f32 v[3];

    if (arg1 < _gcstatusDll_entrypoint_11()) {
        if (func_800F6438(arg1)) {
            func_800F8294(arg1, (f32 *)arg2);
            ml_vec3f_assign_value(v, 0.0f, *(f32 *)((u8 *)arg0 + 0x48), 0.0f);
            func_800F832C(arg1, v);
            func_800F4CEC(arg1, 0);
        }
    }
}

s16 _chblink_entrypoint_1(s32);
s32 func_80800000_chquiz(s32);
void func_80102FDC(Actor *, f32);
extern s32 D_80807328_chquiz[];

void func_80802250_chquiz(Actor *arg0) {
    s16 *mem;

    mem = actor_getAdditionalMem(arg0, 0);
    if (_suquiz_entrypoint_9(arg0->unk74_7)) {
        actor_mark_delete(arg0);
        return;
    }
    switch (arg0->unk74_7) {
    case 2:
        if (flag_getValue(0x441)) {
            actor_mark_delete(arg0);
            return;
        }
        mem[0] = _chblink_entrypoint_1(0);
        mem[1] = _chblink_entrypoint_1(1);
        func_808021C8_chquiz(arg0, 0, (s32)D_80807328_chquiz);
        break;
    case 1:
        mem[0] = _chblink_entrypoint_1(2);
        mem[1] = 0;
        arg0->unk64_24 = 1;
        break;
    case 0:
        arg0->unk64_24 = 1;
        break;
    case 3:
        func_808021C8_chquiz(arg0, 0, (s32)arg0->position);
        break;
    case 4:
        func_808021C8_chquiz(arg0, 1, (s32)arg0->position);
        break;
    case 5:
        mem[0] = _chblink_entrypoint_1(3);
        mem[1] = _chblink_entrypoint_1(1);
        func_808021C8_chquiz(arg0, 2, (s32)arg0->position);
        break;
    case 6:
        func_808021C8_chquiz(arg0, 3, (s32)arg0->position);
        break;
    default:
        mem[0] = 0;
        mem[1] = 0;
        break;
    }
    func_80103140(arg0, (u16)func_80800000_chquiz(arg0->unk74_7), arg0->unk0->unk16);
    func_80102FDC(arg0, func_80800070_chquiz(arg0->unk74_7));
    func_80802004_chquiz(arg0);
    func_80102424(arg0, arg0->unk70_10);
}

void func_80803320_chquiz(s32, s32);
s32 func_800D395C();

void func_80802434_chquiz(Actor *arg0, s32 arg1) {
    Unk80132ED0 *child;

    switch (arg1) {
    case 1:
        func_80802108_chquiz((ChQuiz24 *)arg0, 1);
        break;
    case 3:
        func_80802108_chquiz((ChQuiz24 *)arg0, 1);
        break;
    case 4:
        func_80802108_chquiz((ChQuiz24 *)arg0, 1);
        break;
    case 5:
        func_80803368_chquiz((Actor *)arg0->unk74_7, 1);
        break;
    case 7:
        func_80802108_chquiz((ChQuiz24 *)arg0, 0);
        break;
    case 8:
        func_80802108_chquiz((ChQuiz24 *)arg0, 1);
        break;
    case 11:
        func_80802108_chquiz((ChQuiz24 *)arg0, 1);
        break;
    case 10:
        func_80802108_chquiz((ChQuiz24 *)arg0, 0);
        break;
    case 12:
        func_8080216C_chquiz((ChQuiz24 *)arg0);
        break;
    case 13:
        child = func_80801C7C_chquiz(arg0->unk74_7);
        arg0->unk3C = child;
        func_80803320_chquiz(arg0->unk74_7, (s32)child);
        break;
    case 14:
        func_80802108_chquiz((ChQuiz24 *)arg0, 1);
        break;
    case 15:
        actor_mark_delete(_subaddiefind_entrypoint_11(0x52B, arg0->unk74_7));
        actor_mark_delete(arg0);
        if (arg0->unk74_7 == 2) {
            if (func_800D395C() == 0) {
                func_800F4CC0(character_getActiveIndex());
                func_800F4CEC(character_getActiveIndex(), 0x20);
                func_800F7B9C(character_getActiveIndex(), 0x91);
            }
        }
        break;
    case 16:
        func_800F4CC0(character_getActiveIndex());
        actor_mark_delete(arg0);
        break;
    case 2:
    case 6:
    case 9:
        break;
    }
    func_80102424(arg0, arg1);
}

void func_80802628_chquiz(Actor *arg0) {
    arg0->unk74_7 = arg0->unk74_7 - 0x32;
    func_80108B04(arg0, 0);
}

void func_80802434_chquiz(Actor *, s32);
s32 func_801039E4(Unk80132ED0 *);
Actor *func_80106790(Unk80132ED0 *);
void _suexpression_entrypoint_10(void *, Unk80132ED0 *, u32);
s32 _suquiz_entrypoint_6(void);

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/quiz/func_80802664_chquiz.s")
#else
// NONMATCHING: tail state value kept in a register across the switch (lhu/srl/move in each case), jump-table label
void func_80802664_chquiz(Actor *arg0) {
    void *mem;

    switch (arg0->unk70_10) {
    case 3:
    case 4:
        if (_suquiz_entrypoint_6() == arg0->unk74_7) {
            func_80802434_chquiz(arg0, 5);
        }
        break;
    case 5:
        if (func_80101E14(arg0, func_808000E0_chquiz(arg0->unk74_7))) {
            event_sendToActorsOfType(0x529, 0x83, arg0->unk74_7);
            if (event_sendToActorsOfType(0x528, 0x83, arg0->unk74_7)) {
                func_80802434_chquiz(arg0, 8);
            } else {
                func_80802434_chquiz(arg0, 7);
            }
        } else if (func_80101DDC(arg0)) {
            func_80802434_chquiz(arg0, 6);
        }
        break;
    case 2:
    case 14:
        if (func_80101DDC(arg0)) {
            func_80802434_chquiz(arg0, 1);
        } else if (func_80101E14(arg0, 0.3f)) {
            _suquiz_entrypoint_28(1, arg0->unk74_7, (s32)arg0->position);
        }
        break;
    case 11:
        if (func_80101DDC(arg0)) {
            func_80802434_chquiz(arg0, 1);
        } else if (func_80101E14(arg0, 0.3f)) {
            _suquiz_entrypoint_28(1, arg0->unk74_7, (s32)arg0->position);
        }
        break;
    case 9:
        if (func_80101DDC(arg0)) {
            func_80802434_chquiz(arg0, 0xA);
        } else if (func_80101E14(arg0, 0.3f)) {
            _suquiz_entrypoint_28(2, arg0->unk74_7, (s32)arg0->position);
        }
        break;
    case 12:
        if (func_80101DDC(arg0)) {
            func_80802434_chquiz(arg0, 0xD);
        }
        break;
    case 13:
        if (func_80101E14(func_80106790(arg0->unk3C), 0.85f)) {
            _suquiz_entrypoint_28(3, arg0->unk74_7, (s32)arg0->position);
            _suquiz_entrypoint_28(3, arg0->unk74_7, (s32)arg0->position);
        } else if (func_80101E14(func_80106790(arg0->unk3C), 0.9f)) {
            if (arg0->unk74_7 == 1) {
                func_800C3F48(0x7FFFFE70);
            }
        }
        break;
    case 1:
    case 6:
    case 7:
    case 8:
    case 10:
    default:
        break;
    }
    switch (arg0->unk74_7) {
    case 3:
    case 4:
    case 5:
    case 6:
        func_801039E4(arg0->unk0);
        break;
    }
    mem = actor_getAdditionalMem(arg0, 1);
    if (arg0->unk70_3) {
        if (mem) {
            _suexpression_entrypoint_10(mem, arg0->unk0, 0);
        }
    }
}
#endif

void _chblink_entrypoint_3(s32);

void func_808029A4_chquiz(Actor *arg0) {
    u8 *p;
    s32 i;

    p = actor_getAdditionalMem(arg0, 0);
    for (i = 0; i != 4; i += 2) {
        if (*(s16 *)(p + i) != 0) {
            _chblink_entrypoint_3(*(s16 *)(p + i));
        }
    }
    if (actor_getAdditionalMem(arg0, 1)) {
        _suexpression_entrypoint_8(arg0, 1);
    }
    func_8080216C_chquiz(arg0);
}

void _chblink_entrypoint_2(s32);
void _chblink_entrypoint_4(s32);
s32 _suquiz_entrypoint_11(s32);
void _suquiz_entrypoint_21(s32, s32);
void func_800DF500(f32, f32, f32);
void _suexpression_entrypoint_12(void *, f32, f32);

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/quiz/func_80802A2C_chquiz.s")
#else
// NONMATCHING: frame 80 vs 88 and stack slots, loop-init/v0 reload placement in the 0x1F case, v1 vs v0 for found, jump-table/rodata labels
s32 func_80802A2C_chquiz(Actor *arg0, s32 arg1, s32 arg2) {
    Actor *found;
    f32 sp44[3];
    void *mem;
    f32 dist;
    Actor *tgt;
    s32 v;
    s16 *p;
    s32 i;

    switch (arg1) {
    case 0x3D:
        found = _subaddiefind_entrypoint_11(0x52C, arg0->unk74_7);
        if (found == 0) {
            found = func_80108528(0x52C, arg0->position, (s32)arg0->rotation[1], &arg0);
            ml_vec3f_assign_value((f32 *)&found->actorData[4], arg0->position[0], arg0->position[1], arg0->position[2]);
            ml_vec3f_assign_value(found->position, arg0->position[0], arg0->position[1] + -80.0f, arg0->position[2]);
            func_8010A800(found, 1);
            found->unk74_7 = arg0->unk74_7;
        }
        if (func_800D3948()) {
            v = 0;
        } else if (func_800D395C() == 0 && flag_getValue(0x441)) {
            v = 1;
        } else {
            v = _suquiz_entrypoint_9(arg0->unk74_7);
        }
        if (v) {
            func_80102424(found, 3);
            actor_mark_delete(arg0);
            return 1;
        }
        found = func_80108528(0x52B, arg0->position, (s32)arg0->rotation[1], &arg0);
        found->unk74_7 = arg0->unk74_7;
        return 1;
    case 0x99:
        func_80101074((void *)func_808000C4_chquiz(arg0->unk74_7));
        return 1;
    case 0x95:
        func_80802250_chquiz(arg0);
        return 1;
    case 0x82:
        func_80802434_chquiz(arg0, 3);
        return 1;
    case 0x83:
        if (arg2 != arg0->unk74_7) {
            func_80802434_chquiz(arg0, 7);
        }
        return 1;
    case 0x84:
        if (arg2 == arg0->unk74_7) {
            func_80802434_chquiz(arg0, 0xB);
        }
        return 1;
    case 0x85:
        if (arg2 == arg0->unk74_7) {
            func_80802434_chquiz(arg0, 9);
        }
        return 1;
    case 0x86:
        if (arg0->unk70_10 != 0xA && arg0->unk70_10 != 9) {
            func_80802434_chquiz(arg0, 4);
        }
        return 1;
    case 0x87:
        if (func_800D3948()) {
            if (arg2 == arg0->unk74_7) {
                func_80802434_chquiz(arg0, 0xE);
            } else {
                func_80802434_chquiz(arg0, 0xC);
            }
        } else {
            if (arg2 == arg0->unk74_7) {
                func_80802434_chquiz(arg0, 0xC);
            } else {
                func_80802434_chquiz(arg0, 0xE);
            }
        }
        return 1;
    case 0x88:
        if (arg0->unk70_10 == 0xD) {
            func_80802434_chquiz(arg0, 0xF);
        }
        return 1;
    case 0x89:
        if (_suquiz_entrypoint_6() == arg0->unk74_7) {
            func_80802434_chquiz(arg0, 6);
            func_80803368_chquiz((Actor *)arg0->unk74_7, 0);
        } else {
            func_80802434_chquiz(arg0, 7);
        }
        return 1;
    case 0x8A:
        if (arg2 == arg0->unk74_7) {
            func_80802434_chquiz(arg0, 0x10);
        }
        return 1;
    case 0x8B:
        if (arg2 == arg0->unk74_7) {
            func_80802434_chquiz(arg0, 2);
        }
        return 1;
    case 0x3B:
        func_80802434_chquiz(arg0, 1);
        return 1;
    case 1:
        if (_suquiz_entrypoint_11(arg0->unk74_7)) {
            return 0;
        }
        _suquiz_entrypoint_21(arg0->unk74_7, 1);
        return 1;
    case 2:
        if (arg0->unk74_7 != 2) {
            _suquiz_entrypoint_21(arg0->unk74_7, -1);
        }
        return 1;
    case 0x97:
        ml_vec3f_assign_value(sp44, 0.0f, 1.0f / arg0->scale * 400.0f, 0.0f);
        func_80101010(sp44);
        return 1;
    case 0x1F:
        mem = actor_getAdditionalMem(arg0, 0);
        func_801015D0(arg0);
        switch (arg0->unk74_7) {
        case 2:
            func_800DF744(3, 1);
            func_800DF744(4, 1);
            func_800DF744(9, 1);
            func_800DF744(0xF, 1);
            break;
        case 0:
            func_800DF744(3, 0);
            break;
        case 3:
            func_800DF744(4, 0);
            func_800DF744(5, 0);
            break;
        case 4:
            func_800DF744(3, 0);
            func_800DF744(4, 0);
            func_800DF744(5, 1);
            func_800DF744(6, 1);
            func_800DF744(7, 0);
            func_800DF744(8, 0);
            break;
        case 5:
            func_800DF744(7, 1);
            func_800DF744(0xF, 1);
            func_800DF744(0x12, 1);
            break;
        case 6:
            func_800DF744(3, 0);
            func_800DF744(5, 0);
            break;
        case 1:
        default:
            break;
        }
        p = (s16 *)mem;
        for (i = 0; i != 4; i += 2) {
            if (*p != 0) {
                _chblink_entrypoint_2(*p);
                _chblink_entrypoint_4(*p);
            }
            p++;
        }
        if (arg0->unk70_10 == 0xD) {
            tgt = func_80106790(arg0->unk3C);
            if (tgt != 0) {
                dist = func_80101F24(tgt);
            } else {
                return 1;
            }
            if (0.5f < dist) {
                if (dist < 0.65f) {
                    dist = ml_map_f(dist, 0.5f, 0.65f, 1.0f, 0.01f);
                } else {
                    dist = 0.01f;
                }
                func_800DF500(1.0f, dist, 1.0f);
            }
        }
        return 1;
    case 0x29:
        switch (arg0->unk74_7) {
        case 0:
            _suexpression_entrypoint_7(arg0, 1, 0x7D);
            _suexpression_entrypoint_12(actor_getAdditionalMem(arg0, 1), 60.0f, 15.0f);
            return 1;
        case 1:
            _suexpression_entrypoint_7(arg0, 1, 0x7E);
            _suexpression_entrypoint_12(actor_getAdditionalMem(arg0, 1), 60.0f, 15.0f);
            return 1;
        case 3:
            _suexpression_entrypoint_7(arg0, 1, 0x10);
            _suexpression_entrypoint_12(actor_getAdditionalMem(arg0, 1), 60.0f, 15.0f);
            return 1;
        case 4:
            _suexpression_entrypoint_7(arg0, 1, 0x6F);
            _suexpression_entrypoint_12(actor_getAdditionalMem(arg0, 1), 60.0f, 15.0f);
            return 1;
        case 6:
            _suexpression_entrypoint_7(arg0, 1, 0x40);
            _suexpression_entrypoint_12(actor_getAdditionalMem(arg0, 1), 60.0f, 15.0f);
            return 1;
        case 2:
        case 5:
        default:
            return 0;
        }
    case 0x2A:
        switch (arg0->unk74_7) {
        case 0:
        case 1:
        case 3:
        case 4:
        case 6:
            _suexpression_entrypoint_8(arg0, 1);
            return 1;
        case 2:
        case 5:
        default:
            return 0;
        }
    case 0x20: case 0x21: case 0x22: case 0x23: case 0x24: case 0x25: case 0x26: case 0x27: case 0x28:
    case 0x2B: case 0x2C: case 0x2D: case 0x2E: case 0x2F: case 0x30: case 0x31: case 0x32:
    case 0x33: case 0x34: case 0x35: case 0x36: case 0x37: case 0x38: case 0x39: case 0x3A:
    case 0x3C:
    case 0x8C: case 0x8D: case 0x8E: case 0x8F: case 0x90: case 0x91: case 0x92: case 0x93: case 0x94:
    case 0x96:
    case 0x98:
    default:
        break;
    }
    return 0;
}
#endif

extern ActorData D_80807334_chquiz;
ActorData* chquiz_entrypoint_1()
{
    return &D_80807334_chquiz;
}
void func_80803320_chquiz(s32 arg0, s32 arg1) {
    Actor *actor;

    actor = _subaddiefind_entrypoint_11(0x52B, arg0);
    func_80102424(actor, 4);
    actor->unk3C = (Unk80132ED0 *)arg1;
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/quiz/func_80803368_chquiz.s")
#else
// NONMATCHING: register numbers (t7-t9, f4/f6/f8) and the final add.s has its operands swapped
extern f32 D_8080746C_chquiz[];
extern u32 D_80807474_chquiz[];

void func_80803368_chquiz(Actor *arg0, s32 arg1) {
    Actor *actor;
    f32 v[3];

    actor = _subaddiefind_entrypoint_11(0x52B, (s32)arg0);
    if (arg1) {
        *(u8 *)((u8 *)actor + 0x65) |= 0x10;
    } else {
        *(u8 *)((u8 *)actor + 0x65) &= 0xFFEF;
    }
    func_80102424(actor, 2);
    if (_subaddieskeleton_entrypoint_2(actor->unk0, 4, v) == 0) {
        ml_vec3f_assign_value(v, actor->position[0], func_80103EF4(actor) * 0.5f + actor->position[1], actor->position[2]);
    }
    *(s32 *)((u8 *)actor + 0x24) = func_800C8A98();
    func_800C8F64(*(s32 *)((u8 *)actor + 0x24), 0xF);
    func_800C8E84(*(s32 *)((u8 *)actor + 0x24), D_80807474_chquiz);
    func_800C8D4C(*(s32 *)((u8 *)actor + 0x24), D_8080746C_chquiz);
    func_800C8CB8(*(s32 *)((u8 *)actor + 0x24), v);
    func_800C8FE0(*(s32 *)((u8 *)actor + 0x24), 0);
}
#endif

void func_80803470_chquiz(Actor *arg0) {
    switch (arg0->unk70_10) {
    case 1:
        break;
    case 2:
        if (func_80101DDC(arg0)) {
            arg0->unk58 = 1.0f;
            func_80102424(arg0, 3);
            break;
        }
        if (func_80101E14(arg0, func_808000E0_chquiz(arg0->unk74_7)) == 0) {
            break;
        }
        if (arg0->unk64_20) {
            _suquiz_entrypoint_28(0, arg0->unk74_7, (s32)arg0->position);
        }
        if (*(s32 *)((u8 *)arg0 + 0x24)) {
            func_800C8FE0(*(s32 *)((u8 *)arg0 + 0x24), 1);
        }
        break;
    case 3:
        if (timer_reachedZero_dupe(&arg0->unk58) == 0) {
            break;
        }
        if (*(s32 *)((u8 *)arg0 + 0x24)) {
            func_800C8B84(*(s32 *)((u8 *)arg0 + 0x24));
            *(s32 *)((u8 *)arg0 + 0x24) = 0;
        }
        func_80102424(arg0, 1);
        break;
    }
}

extern u8 D_8080737C_chquiz[];
extern u8 D_808073A4_chquiz[];
extern u8 D_808073CC_chquiz[];
extern u8 D_8080741C_chquiz[];
extern u8 D_80807444_chquiz[];
void func_800DF500(f32, f32, f32);
Actor *func_80106790(Unk80132ED0 *);

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/quiz/func_80803588_chquiz.s")
#else
// NONMATCHING: frame 48 vs 56 and spill slots, small block-order differences, jump-table/rodata labels
s32 func_80803588_chquiz(Actor *arg0, s32 arg1, s32 arg2) {
    Actor *p;
    f32 v;
    f32 g;

    switch (arg1) {
    case 0x95:
        func_80103140(arg0, (u16)func_8080008C_chquiz(arg0->unk74_7), arg0->unk0->unk16);
        func_80102FDC(arg0, func_808000A8_chquiz(arg0->unk74_7));
        func_80102424(arg0, arg0->unk70_10);
        return 1;
    case 0x99:
        switch (arg0->unk74_7) {
        case 1:
            func_80101074(D_8080737C_chquiz);
            return 1;
        case 0:
            func_80101074(D_808073A4_chquiz);
            return 1;
        case 2:
            func_80101074(D_808073CC_chquiz);
            return 1;
        case 3:
            func_80101074(D_808073CC_chquiz);
            return 1;
        case 4:
            func_80101074(D_8080741C_chquiz);
            return 1;
        case 5:
            func_80101074(D_808073CC_chquiz);
            return 1;
        case 6:
            func_80101074(D_80807444_chquiz);
            return 1;
        default:
            return 0;
        }
    case 0x1F:
        func_801015D0(arg0);
        switch (arg0->unk74_7) {
        case 1:
            func_800DF744(1, 2);
            break;
        case 0:
            func_800DF744(1, 1);
            break;
        case 2:
            func_800DF744(1, 3);
            break;
        case 3:
            func_800DF744(1, 1);
            break;
        case 4:
            func_800DF744(1, 2);
            break;
        case 5:
            func_800DF744(1, 3);
            break;
        case 6:
            func_800DF744(1, 4);
            break;
        }
        switch (arg0->unk70_10) {
        case 1:
            func_800DF744(2, 1);
            return 1;
        case 2:
            g = func_80101F24(arg0);
            func_800DF744(2, func_808000E0_chquiz(arg0->unk74_7) < g ? 2 : 1);
            return 1;
        case 3:
            func_800DF744(2, 2);
            return 1;
        case 4:
            p = func_80106790(arg0->unk3C);
            func_800DF744(2, 1);
            if (p != 0) {
                v = func_80101F24(p);
                if (0.5f < v) {
                    if (v < 0.65f) {
                        v = ml_map_f(v, 0.5f, 0.65f, 1.0f, 0.01f);
                    } else {
                        v = 0.01f;
                    }
                    func_800DF500(1.0f, v, 1.0f);
                }
            }
            return 1;
        }
        return 1;
    }
    return 0;
}
#endif

void func_80803910_chquiz(ChQuiz24 *arg0) {
    if (arg0->unk24) {
        func_800C8B84(arg0->unk24);
        arg0->unk24 = 0;
    }
}

extern ActorData D_80807480_chquiz;
ActorData* chquiz_entrypoint_2()
{
    return &D_80807480_chquiz;
}
void func_80803954_chquiz(Actor *arg0) {
    switch (arg0->unk70_10) {
    case 1:
        func_80103110(arg0, 0);
        break;
    case 2:
        if (timer_reachedZero_dupe(&arg0->unk58)) {
            func_800C8B84(arg0->actorData[7]);
            arg0->actorData[7] = 0;
            func_80101FDC(arg0, 1);
        }
        break;
    }
}

extern u32 D_808074D0_chquiz[];
extern f32 D_808074C8_chquiz[];

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/quiz/func_808039D4_chquiz.s")
#else
// NONMATCHING: block layout of the arg2==2 early-out (placed after the main body in the original) and one register (v0 vs v1)
s32 func_808039D4_chquiz(Actor *arg0, s32 arg1, s32 arg2) {
    f32 pos[3];

    switch (arg1) {
    case 0x8C:
        if (arg2 == 2) {
            func_800C3F48(0x7FFFFD3A);
            return 1;
        } else {
            ml_vec3f_copy(pos, arg0->position);
            ml_translateAngleDist(pos, arg0->rotation[1], 10.0f);
            arg0->actorData[7] = func_800C8A98();
            func_800C8F64(arg0->actorData[7], 0xF);
            func_800C8E84(arg0->actorData[7], D_808074D0_chquiz);
            func_800C8D4C(arg0->actorData[7], D_808074C8_chquiz);
            func_800C8CB8(arg0->actorData[7], pos);
            func_800C8FE0(arg0->actorData[7], 1);
            if (arg0->unk74_7 == 0x33) {
                func_800C3F48(0x7FFFFD3B);
        }
        arg0->unk58 = 1.5f;
        func_80103110(arg0, 1);
        func_80101FDC(arg0, 2);
        }
        return 1;
    case 0x1F:
        func_801015D0(arg0);
        switch (arg0->unk70_10) {
        case 1:
            func_800DF744(1, 1);
            func_800DF744(2, 0);
            break;
        case 2:
            func_800DF744(1, 0);
            func_800DF744(2, 1);
            break;
        }
        return 1;
    default:
        return 0;
    }
}
#endif

extern ActorData D_808074DC_chquiz;
ActorData* chquiz_entrypoint_3()
{
    return &D_808074DC_chquiz;
}
void func_80803B54_chquiz(Actor *arg0, s32 arg1, s32 arg2) {
    _subaddiedialog_entrypoint_11(arg0->unk0, arg1, arg2, arg0->position, 0x4D);
}

extern s32 D_8080755C_chquiz[];
extern s32 D_80807564_chquiz[];
s32 _chlightfader_entrypoint_1(s32, f32, s32);

void func_80803B88_chquiz(f32 *arg0) {
    s32 handle;

    handle = func_800C8A98();
    func_800C8CB8(handle, arg0);
    func_800C8F64(handle, 0xF);
    func_800C8D4C(handle, &D_8080755C_chquiz);
    func_800C8E84(handle, &D_80807564_chquiz);
    _chlightfader_entrypoint_1(handle, 2.0f, 1);
}

typedef struct {
    u16 unk0;
    u8 pad2[6];
} ChQuiz528;

typedef struct {
    s32 v[4];
} ChQuizBuf16;

typedef struct {
    s32 v[6];
} ChQuizBuf24;

extern ChQuiz528 D_80807528_chquiz[];
extern ChQuizBuf16 D_80807570_chquiz;
extern ChQuizBuf24 D_80807580_chquiz;
extern ChQuizBuf24 D_80807598_chquiz;
extern u32 D_808075B0_chquiz[];
extern s32 D_808075C0_chquiz[];
extern s32 D_808075EC_chquiz[];
extern u32 D_80807624_chquiz[];
extern u32 D_80807640_chquiz[];
extern u32 D_8080765C_chquiz[];
s32 _subaddieaudioquick_entrypoint_3(Actor *, f32 *, u32 *, f32);
s32 _subaddieaudioquick_entrypoint_4(Actor *, f32 *, u32 *, u32 *);
s32 _subaddieskeleton_entrypoint_0(Actor *, s32, f32 *);
s32 func_80101E4C(Actor *, f32 *);
f32 func_80103EAC(Actor *);
f32 rand_f(void);
int rand_percentChance(f32);
void func_80803B88_chquiz(f32 *);

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/quiz/func_80803BFC_chquiz.s")
#else
// NONMATCHING: sp3C vec and count slots 4 bytes higher than original (0x40/0x4C vs 0x3C/0x48), jump-table/rodata labels
void func_80803BFC_chquiz(Actor *arg0) {
    ChQuizBuf16 sp90;
    ChQuizBuf24 sp78;
    ChQuizBuf24 sp60;
    f32 sp54[3];
    f32 dist;
    s32 count;
    f32 sp3C[3];
    s32 i;

    if (arg0->unk64_16) {
        switch (D_80807528_chquiz[arg0->unk70_10].unk0) {
        case 0x4C4:
            if (func_80101DDC(arg0)) {
                func_80102424(arg0, 1);
            }
            break;
        case 0x4C5:
            sp90 = D_80807570_chquiz;
            _subaddieaudioquick_entrypoint_4(arg0, arg0->position, D_808075B0_chquiz, (u32 *)&sp90);
            if (func_80101DDC(arg0)) {
                func_80102424(arg0, 5);
            }
            break;
        case 0x4C7:
            sp78 = D_80807580_chquiz;
            sp60 = D_80807598_chquiz;
            dist = func_80101F24(arg0);
            _subaddieskeleton_entrypoint_0(arg0, 0x44, sp54);
            _subaddieaudioquick_entrypoint_3(arg0, arg0->position, D_80807640_chquiz, 0.33f);
            _subaddieaudioquick_entrypoint_3(arg0, arg0->position, D_8080765C_chquiz, 0.88f);
            _subaddieaudioquick_entrypoint_3(arg0, arg0->position, D_80807624_chquiz, 0.09f);
            if (func_80101E14(arg0, 0.09f)) {
                func_800C3F48(0x7FFFFE87);
            } else if (func_80101E14(arg0, 0.2f)) {
                func_800C3F48(0x7FFFFE88);
            } else if (func_80101E14(arg0, 0.33f)) {
                func_800C3F48(0x7FFFFE89);
            }
            if (0.09f < dist) {
                if (rand_percentChance(ml_mapNormal_f(dist, 0.5f, 1.0f))) {
                    count = 0;
                    if (dist < 0.33f) {
                        count = rand_percentChance(0.75f);
                    } else if (dist < 0.58f) {
                        count = 2;
                    } else if (dist < 0.88f) {
                        count = 3;
                    }
                    for (i = 0; i < count; i++) {
                        ml_vec3f_getVecFromYaw(sp3C, rand_f() * 360.0f, func_80103EAC(arg0) * 0.7f);
                        ml_vec3f_add(sp3C, sp54);
                        func_800BBCB8(sp3C, sp3C, 1.0f, 1, D_808075C0_chquiz);
                    }
                }
            }
            if ((0.575f < dist && dist < 0.62f) || (0.69f < dist && dist < 0.79f) || (0.82f < dist && dist < 0.86f) || (0.9f < dist && dist < 0.99f)) {
                func_800BBCB8(sp54, sp54, 2.5f, 8, D_808075EC_chquiz);
            }
            if (func_80101E4C(arg0, (f32 *)&sp78)) {
                func_80803B88_chquiz(sp54);
            }
            if (func_80101DDC(arg0)) {
                if (func_800D395C()) {
                    func_80804170_chquiz((ChQuiz34 *)arg0, 0x2C);
                } else {
                    func_80804170_chquiz((ChQuiz34 *)arg0, 0x21);
                }
                func_80102424(arg0, 1);
            }
            break;
        case 0x4C2:
        case 0x4C3:
        case 0x4C6:
            break;
        }
    }
}
#endif

void func_808040D4_chquiz(ChQuiz34 *arg0) {
    func_80804170_chquiz(arg0, (arg0->unk34 == 0xF) ? 0x17 : 0x18);
}

void func_80804110_chquiz(ChQuiz34 *arg0) {
    func_80804170_chquiz(arg0, (arg0->unk34 == 0xF) ? 0x11 : 0x12);
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/quiz/func_8080414C_chquiz.s")
#else
// NONMATCHING: result computed in v1 plus a final move v0,v1 (registers only)
s32 func_8080414C_chquiz(Actor *arg0) {
    s32 v = ((ChQuiz34 *)arg0)->unk34;

    return v == 0xF || v == 0x10;
}
#endif

void _suquiz_entrypoint_18(s32);
f32 _suquiz_entrypoint_8(s32);
void _suquiz_entrypoint_20(s32);
void _suquiz_entrypoint_2(void);
s32 _gcnewoption_entrypoint_47(s32);
void func_8008F8B0(void);
void func_8008F8D8(s32);
void func_8008F990(void *, f32);
void func_8008F904(void *, s32);
s32 func_8010D5DC(s32, s32);
s32 _glglobalsettings_entrypoint_3(void);
void _gcgoto_entrypoint_2(s32, s32, s32);
void func_800FC660(s32);
void func_80801758_chquiz(ChQuiz *, s32);
void func_80801760_chquiz(ChQuiz *, s32, s32);
void func_808016F8_chquiz(ChQuiz *, s32, f32);
void func_80801724_chquiz(ChQuiz *);
void func_80801408_chquiz(void *, ChQuiz5C *, s32, s32);
void func_8080100C_chquiz(s32, s32, u8);
void func_80803B54_chquiz(Actor *, s32, s32);
void func_808008B0_chquiz(Actor *);
void func_8080034C_chquiz(Actor *, s32);
s32 func_80801544_chquiz(s32);
void func_808014F8_chquiz(s32, s32);
s32 func_80801C08_chquiz(ChQuiz *, s32);
extern u8 D_80807678_chquiz[];
f32 rand_fBounded(f32, f32);

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/quiz/func_80804170_chquiz.s")
#else
// NONMATCHING: jump table and 0.3f in .rodata instead of the jtbl_/R_ labels; registers, spill slots and scheduling only
void func_80804170_chquiz(ChQuiz34 *arg0, s32 arg1) {
    Actor *a = (Actor *)arg0;
    ChQuiz *q;
    s32 cnt;
    s32 v;
    s32 sp5C;
    s32 sp50[3];
    s32 sp38[4];
    s32 sp30;
    s32 sp64;

    q = actor_getAdditionalMem(a, 0);
    switch (arg1) {
    case 1:
        func_80801408_chquiz(a, (ChQuiz5C *)q, 9, 0);
        func_80102424(a, 1);
        func_808014F8_chquiz(1, 1);
        break;
    case 2:
        func_80803B54_chquiz(a, 0x1460, 4);
        break;
    case 3:
        func_80803B54_chquiz(a, 0x1461, 4);
        break;
    case 4:
        func_80803B54_chquiz(a, 0x1463, 4);
        func_8080100C_chquiz((s32)a, (s32)q, 0);
        break;
    case 5:
        func_80803B54_chquiz(a, 0x1465, 4);
        func_8080100C_chquiz((s32)a, (s32)q, 1);
        break;
    case 6:
        func_80803B54_chquiz(a, 0x1464, 4);
        func_8080100C_chquiz((s32)a, (s32)q, 2);
        break;
    case 7:
        if (flag_getValue(0x584)) {
            func_80803B54_chquiz(a, 0x146A, 0x46);
        } else {
            flag_setValueTrue(0x584);
            func_80803B54_chquiz(a, 0x1466, 4);
        }
        func_80801724_chquiz(q);
        func_8080100C_chquiz((s32)a, (s32)q, 3);
        func_80102424(a, 1);
        _suquiz_entrypoint_18(1);
        _chintrotext_entrypoint_1(0x1A89, 0, 0, 2);
        break;
    case 8:
        if (flag_getValue(0x585)) {
            func_80803B54_chquiz(a, 0x146B, 0x46);
        } else {
            flag_setValueTrue(0x585);
            func_80803B54_chquiz(a, 0x1467, 4);
        }
        func_80801724_chquiz(q);
        func_80102424(a, 1);
        func_8080100C_chquiz((s32)a, (s32)q, 4);
        _suquiz_entrypoint_18(2);
        _chintrotext_entrypoint_1(0x1A89, 1, 0, 2);
        break;
    case 9:
        func_80102424(a, 1);
        func_80803B54_chquiz(a, 0x1462, 4);
        func_8080100C_chquiz((s32)a, (s32)q, 6);
        _suquiz_entrypoint_18(3);
        break;
    case 10:
        if (flag_getValue(0x586)) {
            func_80803B54_chquiz(a, 0x146C, 0x46);
        } else {
            flag_setValueTrue(0x586);
            func_80803B54_chquiz(a, 0x1468, 4);
        }
        func_80801724_chquiz(q);
        func_80102424(a, 1);
        func_8080100C_chquiz((s32)a, (s32)q, (arg0->unk34 == 9) ? 5 : 6);
        _suquiz_entrypoint_18(3);
        _chintrotext_entrypoint_1(0x1A89, 2, 0, 2);
        break;
    case 11:
        if (func_8080154C_chquiz((s32)q)) {
            if (func_800D3948()) {
                func_80804170_chquiz(arg0, 0x35);
                return;
            }
            func_80804170_chquiz(arg0, 0x1A);
            return;
        }
        func_808008D4_chquiz(a);
        func_80800A70_chquiz(a);
        func_80102424(a, 1);
        switch (func_80800B90_chquiz(func_80800B6C_chquiz(a))) {
        case 0:
            func_80804170_chquiz(arg0, 0xD);
            return;
        case 1:
            func_8080100C_chquiz((s32)a, (s32)q, 8);
            v = rand_iBounded(0x14A1, 0x14A4);
            func_80803B54_chquiz(a, v, 0x46);
            break;
        }
        break;
    case 13:
        if (a->unk70_10 == 0xC) {
            v = 1;
        } else {
            v = 2;
        }
        func_8080100C_chquiz((s32)a, (s32)q, 9);
        func_8080034C_chquiz(a, 1);
        _suquiz_entrypoint_19(v);
        func_808016F8_chquiz(q, 0, _suquiz_entrypoint_8(v));
        event_sendToActorsOfType(0x529, 0x82, 0);
        break;
    case 15:
        sp64 = _suquiz_entrypoint_6();
        func_8080034C_chquiz(a, 2);
        func_80801058_chquiz(a, q, 0x3F000000, 0, func_80801544_chquiz(sp64), 1);
        if (!_suquiz_entrypoint_11(sp64)) {
            *(f32 *)&a->actorData[0] = rand_fBounded(1.0f, 2.0f);
            a->unk64_20 = 0;
            *(f32 *)&a->actorData[1] = 1.0f;
        }
        _suquiz_entrypoint_19(3);
        func_808016F8_chquiz(q, 1, _suquiz_entrypoint_8(3));
        break;
    case 17:
        func_80102424(a, 2);
        func_800FC660(0xF);
        func_8080100C_chquiz((s32)a, (s32)q, 0xD);
        if (_suquiz_entrypoint_4() == 2) {
            v = rand_iBounded(0x1485, 0x148B);
            func_80803B54_chquiz(a, v, 0x46);
            func_8080034C_chquiz(a, 0);
        } else {
            v = rand_iBounded(0x1479, 0x147F);
            func_80803B54_chquiz(a, v, 0x46);
        }
        func_808008B0_chquiz(a);
        func_80801760_chquiz(q, 0x63, _suquiz_entrypoint_6());
        break;
    case 19:
        func_8080100C_chquiz((s32)a, (s32)q, 0xB);
        if (_suquiz_entrypoint_4() == 2) {
            v = rand_iBounded(0x14B0, 0x14B6);
            func_80803B54_chquiz(a, v, 0x46);
        } else {
            v = rand_iBounded(0x14AA, 0x14B0);
            func_80803B54_chquiz(a, v, 0x46);
        }
        func_808008B0_chquiz(a);
        func_80801760_chquiz(q, 0x67, _suquiz_entrypoint_6());
        break;
    case 14:
        func_8080100C_chquiz((s32)a, (s32)q, 0xA);
        event_sendToActorsOfType(0x529, 0x85, _suquiz_entrypoint_6());
        _suquiz_entrypoint_19(4);
        event_sendToActorsOfType(0x529, 0x86, 0);
        func_8080034C_chquiz(a, 3);
        sp30 = _gcnewoption_entrypoint_47(((ChQuizMem *)actor_getAdditionalMem(a, 0))->unk94);
        func_808016F8_chquiz(q, sp30, _suquiz_entrypoint_8(4));
        break;
    case 16:
        sp64 = _suquiz_entrypoint_6();
        func_8080034C_chquiz(a, 4);
        func_80801058_chquiz(a, q, 0x3F000000, 0, func_80801544_chquiz(sp64), 1);
        if (!_suquiz_entrypoint_11(sp64)) {
            *(f32 *)&a->actorData[0] = rand_fBounded(1.0f, 2.0f);
            a->unk64_20 = 0;
            *(f32 *)&a->actorData[1] = 2.0f;
        }
        _suquiz_entrypoint_19(5);
        func_808016F8_chquiz(q, 1, _suquiz_entrypoint_8(5));
        break;
    case 18:
        func_80102424(a, 2);
        func_8080100C_chquiz((s32)a, (s32)q, 0xA);
        func_800FC660(0xF);
        if (_suquiz_entrypoint_4() == 2) {
            v = rand_iBounded(0x14B6, 0x14BC);
            func_80803B54_chquiz(a, v, 0x46);
        } else {
            v = rand_iBounded(0x147F, 0x1485);
            func_80803B54_chquiz(a, v, 0x46);
        }
        func_808008B0_chquiz(a);
        func_8080034C_chquiz(a, 0);
        func_80801760_chquiz(q, 0x64, _suquiz_entrypoint_6());
        break;
    case 20:
        func_8080100C_chquiz((s32)a, (s32)q, 0xB);
        v = rand_iBounded(0x14DA, 0x14E0);
        func_80803B54_chquiz(a, v, 0x46);
        func_808008B0_chquiz(a);
        func_80801760_chquiz(q, 0x68, _suquiz_entrypoint_6());
        func_8080034C_chquiz(a, 0);
        break;
    case 22:
        func_8080100C_chquiz((s32)a, (s32)q, 0xC);
        if (_suquiz_entrypoint_4() == 2) {
            v = rand_iBounded(0x14BC, 0x14C2);
            func_80803B54_chquiz(a, v, 0x46);
        } else {
            v = rand_iBounded(0x146D, 0x1473);
            func_80803B54_chquiz(a, v, 0x46);
        }
        func_8080034C_chquiz(a, 0);
        break;
    case 21:
        func_8080100C_chquiz((s32)a, (s32)q, 0x11);
        v = rand_iBounded(0x149A, 0x14A0);
        func_80803B54_chquiz(a, v, 0x46);
        func_8080034C_chquiz(a, 0);
        break;
    case 23:
        func_80102424(a, 3);
        func_800FC660(0xE);
        func_808008B0_chquiz(a);
        func_8080100C_chquiz((s32)a, (s32)q, 0xF);
        v = rand_iBounded(0x1473, 0x1479);
        func_80803B54_chquiz(a, v, 0x46);
        func_8080034C_chquiz(a, 0);
        func_80801760_chquiz(q, 0x65, _suquiz_entrypoint_6());
        break;
    case 24:
        func_80102424(a, 3);
        func_800FC660(0xE);
        func_808008B0_chquiz(a);
        func_8080100C_chquiz((s32)a, (s32)q, 0x10);
        v = rand_iBounded(0x14A4, 0x14AA);
        func_80803B54_chquiz(a, v, 0x46);
        func_8080034C_chquiz(a, 0);
        func_80801760_chquiz(q, 0x66, _suquiz_entrypoint_6());
        break;
    case 25:
        func_80102424(a, 1);
        event_sendToActorsOfType(0x529, 0x84, _suquiz_entrypoint_6());
        event_sendToActorsOfType(0x52E, 0x8C, _suquiz_entrypoint_6());
        func_80801058_chquiz(a, q, 0x3F800000, 0, func_80801544_chquiz(_suquiz_entrypoint_6()), 0);
        *(f32 *)&a->actorData[0] = 2.0f;
        break;
    case 26:
        sp5C = 0;
        event_sendToActorsOfType(0x529, 0x3B, 0);
        func_8080100C_chquiz((s32)a, (s32)q, 0x12);
        if (_suquiz_entrypoint_4() == 2) {
            func_80804170_chquiz(arg0, 0x1F);
            if (func_80801784_chquiz(q, 2) < 0xF) {
                sp5C = 0x1491;
            } else {
                func_808014F8_chquiz(1, 1);
                sp5C = 0x1492;
            }
            func_80803B54_chquiz(a, sp5C, 0x4E);
            a->unk6C_0 = 2;
            return;
        }
        cnt = func_80801930_chquiz((Actor *)q, sp50);
        if (cnt == 1) {
            a->unk6C_0 = sp50[0];
            switch (a->unk6C_0) {
            case 1:
                if (!_suquiz_entrypoint_4()) {
                    sp5C = 0x148D;
                } else {
                    sp5C = 0x1490;
                }
                break;
            case 0:
                if (!_suquiz_entrypoint_4()) {
                    sp5C = 0x148B;
                } else {
                    sp5C = 0x148E;
                }
                break;
            case 2:
                if (!_suquiz_entrypoint_4()) {
                    sp5C = 0x148C;
                } else {
                    sp5C = 0x148F;
                }
                break;
            }
        } else {
            if (!_suquiz_entrypoint_4()) {
                sp5C = 0x14C7;
            } else {
                sp5C = 0x14C8;
            }
            a->unk6C_0 = sp50[rand_iBounded(0, cnt)];
        }
        func_80803B54_chquiz(a, sp5C, 0x46);
        break;
    case 27:
        func_8080100C_chquiz((s32)a, (s32)q, 0x13);
        break;
    case 28:
        event_sendToActorsOfType(0x529, 0x87, a->unk6C_0);
        _suquiz_entrypoint_20(a->unk6C_0);
        break;
    case 29:
        *(f32 *)&a->actorData[0] = 2.0f;
        break;
    case 30:
        func_8080100C_chquiz((s32)a, (s32)q, 0x14);
        func_80102424(a, 4);
        break;
    case 32:
        func_80102424(a, 6);
        func_8080100C_chquiz((s32)a, (s32)q, 0x19);
        break;
    case 33:
        _suquiz_entrypoint_18(4);
        _suquiz_entrypoint_2();
        event_sendToActorsOfType(0x4CD, 7, 0);
        func_80801408_chquiz(a, actor_getAdditionalMem(a, 0), 0x13, 0x10);
        a->unk64_16 = 0;
        break;
    case 34:
        event_sendToActorsOfType(0x529, 0x8A, 2);
        func_80801058_chquiz(a, q, 0x3FC00000, 0, 9, 1);
        _subaddiedialog_entrypoint_11(a->unk0, 0x14A0, 0xC, a->position, 0xC);
        break;
    case 35:
        func_8008F8B0();
        func_8008F8D8(1);
        func_8008F990(D_80807678_chquiz, 500.0f);
        func_8008F904(func_8010D5DC, (s32)a->unk0);
        func_80801408_chquiz(a, (ChQuiz5C *)q, 0x15, 0x40);
        *(f32 *)&a->actorData[0] = 0.3f;
        break;
    case 36:
        if (_glglobalsettings_entrypoint_3()) {
            sp30 = 2;
        } else {
            sp30 = 0;
        }
        func_80801058_chquiz(a, q, 0x40200000, sp30, 7, 1);
        func_808014F8_chquiz(0, 1);
        break;
    case 37:
        _gcgoto_entrypoint_2(0x19C, 0, 0);
        break;
    case 38:
        _suquiz_entrypoint_18(1);
        func_8080100C_chquiz((s32)a, (s32)q, 0x21);
        func_80803B54_chquiz(a, 0x14CC, 0x46);
        break;
    case 39:
        _suquiz_entrypoint_18(2);
        func_8080100C_chquiz((s32)a, (s32)q, 0x22);
        func_80803B54_chquiz(a, 0x14CD, 0x46);
        break;
    case 40:
        _suquiz_entrypoint_18(3);
        func_8080100C_chquiz((s32)a, (s32)q, 0x23);
        func_80803B54_chquiz(a, 0x14CE, 0x46);
        break;
    case 41:
        func_80801724_chquiz(q);
        func_8080100C_chquiz((s32)a, (s32)q, 3);
        func_80803B54_chquiz(a, 0x14D3, 0x46);
        break;
    case 42:
        func_80801724_chquiz(q);
        func_8080100C_chquiz((s32)a, (s32)q, 3);
        func_80803B54_chquiz(a, 0x14D4, 0x46);
        break;
    case 43:
        func_80801724_chquiz(q);
        func_8080100C_chquiz((s32)a, (s32)q, 3);
        func_80803B54_chquiz(a, 0x14D5, 0x46);
        break;
    case 44:
        func_8080100C_chquiz((s32)a, (s32)q, 0x24);
        func_80803B54_chquiz(a, 0x14CF, 0x46);
        break;
    case 45:
        func_8080100C_chquiz((s32)a, (s32)q, 0x25);
        func_80803B54_chquiz(a, 0x14D0, 0x46);
        break;
    case 46:
        func_8080100C_chquiz((s32)a, (s32)q, 0x1A);
        func_80803B54_chquiz(a, 0x1469, 0x46);
        break;
    case 47:
        func_8080100C_chquiz((s32)a, (s32)q, 0x1B);
        func_80803B54_chquiz(a, 0x14D6, 0x46);
        break;
    case 48:
        func_8080100C_chquiz((s32)a, (s32)q, 0x1C);
        func_80803B54_chquiz(a, 0x14C2, 0x46);
        break;
    case 49:
        func_8080100C_chquiz((s32)a, (s32)q, 0x1D);
        func_80803B54_chquiz(a, 0x14C3, 0x46);
        break;
    case 50:
        func_8080100C_chquiz((s32)a, (s32)q, 0x1E);
        func_80803B54_chquiz(a, 0x14C4, 0x46);
        break;
    case 51:
        func_8080100C_chquiz((s32)a, (s32)q, 0x1F);
        func_80803B54_chquiz(a, 0x14C5, 0x46);
        break;
    case 52:
        func_8080100C_chquiz((s32)a, (s32)q, 0x1B);
        if ((f32)_gcstatusDll_entrypoint_17() == 0.0f) {
            sp30 = 0x14C6;
        } else {
            sp30 = 0x14D9;
        }
        func_80803B54_chquiz(a, sp30, 0x46);
        break;
    case 53:
        func_8080100C_chquiz((s32)a, (s32)q, 0x1A);
        if ((f32)_gcstatusDll_entrypoint_17() != 0.0f) {
            cnt = func_80801A54_chquiz((Actor *)q, sp38);
            if (cnt == 1) {
                a->unk6C_0 = sp38[0];
                v = 0x1493;
            } else {
                v = 0x1495;
                a->unk6C_0 = sp38[rand_iBounded(0, cnt)];
            }
        } else {
            a->unk6C_0 = func_80801C08_chquiz(q, _gcstatusDll_entrypoint_18());
            v = 0x1494;
        }
        func_80801758_chquiz(q, a->unk6C_0);
        func_80803B54_chquiz(a, v, 0x46);
        func_800FC660(0x10);
        break;
    case 54:
        func_8080100C_chquiz((s32)a, (s32)q, 0x13);
        break;
    case 55:
        event_sendToActorsOfType(0x529, 0x87, a->unk6C_0);
        break;
    }
    arg0->unk34 = arg1;
}
#endif

void func_808053BC_chquiz(Actor *arg0) {
    ChQuizMem *mem;

    mem = actor_getAdditionalMem(arg0, 0);
    func_8010A828(arg0, 9);
    mem->unk98 = 0;
    _suquiz_entrypoint_0();
    func_80800C24_chquiz(arg0);
}

s32 _capod_entrypoint_17(f32);
s32 func_80016B54(s32, s32);
s32 _suquiz_entrypoint_11(s32);
void _suquiz_entrypoint_1(void);
void _suquiz_entrypoint_22(f32 *, f32 *);
void _suquiz_entrypoint_24(s32, s32);
s32 func_808013E0_chquiz(Actor *, ChQuiz *);
void func_80803BFC_chquiz(Actor *);

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/quiz/func_80805404_chquiz.s")
#else
// NONMATCHING: arg0 kept on the stack instead of s0 (frame 40 vs 48), jump-table/rodata labels
void func_80805404_chquiz(Actor *arg0) {
    ChQuiz *mem;
    s32 sp24;
    s32 sp28;

    mem = actor_getAdditionalMem(arg0, 0);
    switch (arg0->actorData[7]) {
    case 1:
        if (_capod_entrypoint_17(0.095f)) {
            func_80804170_chquiz((ChQuiz34 *)arg0, 2);
        }
        break;
    case 11:
        func_80801794_chquiz((Actor *)mem);
        break;
    case 12:
        if (func_808013E0_chquiz(arg0, mem)) {
            func_80800CE8_chquiz(arg0, &sp24, &sp28);
            _suquiz_entrypoint_19(0);
            _suquiz_entrypoint_22((f32 *)((u8 *)mem + 0x38), (f32 *)((u8 *)mem + 0x44));
            _suquiz_entrypoint_24(sp24, sp28);
        }
        func_80801794_chquiz((Actor *)mem);
        break;
    case 13:
        if (_suquiz_entrypoint_4() == 2) {
            if (func_80016B54(0, 0)) {
                if (func_8080171C_chquiz(mem)) {
                    func_80804170_chquiz((ChQuiz34 *)arg0, 0x15);
                }
            }
        }
        if (func_80801600_chquiz(mem)) {
            func_80804170_chquiz((ChQuiz34 *)arg0, 0x16);
        }
        func_80801794_chquiz((Actor *)mem);
        break;
    case 14:
        if (func_80801600_chquiz(mem)) {
            func_80804170_chquiz((ChQuiz34 *)arg0, 0x16);
        }
        func_80801794_chquiz((Actor *)mem);
        break;
    case 15:
    case 16:
        if (_suquiz_entrypoint_4() == 2) {
            if (func_80016B54(0, 0)) {
                func_80804170_chquiz((ChQuiz34 *)arg0, 0x15);
            }
        } else if (!_suquiz_entrypoint_11(_suquiz_entrypoint_6())) {
            if (timer_reachedZero_dupe((f32 *)&arg0->actorData[0])) {
                if (!arg0->unk64_20) {
                    func_80800728_chquiz(arg0, _suquiz_entrypoint_6());
                    arg0->unk64_20 = 1;
                } else if (timer_reachedZero_dupe((f32 *)&arg0->actorData[1])) {
                    func_8080085C_chquiz(arg0);
                }
            }
        }
        if (func_80801600_chquiz(mem)) {
            func_80804170_chquiz((ChQuiz34 *)arg0, arg0->actorData[7] == 0x10 ? 0x14 : 0x13);
        }
        func_80801794_chquiz((Actor *)mem);
        break;
    case 17:
    case 18:
    case 19:
    case 20:
    case 21:
    case 22:
        func_80801794_chquiz((Actor *)mem);
        break;
    case 23:
    case 24:
        if (func_80101DDC(arg0)) {
            func_80804170_chquiz((ChQuiz34 *)arg0, 0x19);
        }
        func_80801794_chquiz((Actor *)mem);
        break;
    case 25:
        func_80801794_chquiz((Actor *)mem);
        break;
    case 26:
        func_80801794_chquiz((Actor *)mem);
        break;
    case 27:
        if (func_808013E0_chquiz(arg0, mem)) {
            func_80804170_chquiz((ChQuiz34 *)arg0, 0x1C);
            func_80801794_chquiz((Actor *)mem);
        }
        break;
    case 29:
        if (arg0->unk6C_0 != 2) {
            if (timer_reachedZero_dupe((f32 *)&arg0->actorData[0])) {
                if (func_800D395C()) {
                    func_80804170_chquiz((ChQuiz34 *)arg0, 0x2C);
                } else {
                    switch (_suquiz_entrypoint_4()) {
                    case 0:
                        func_80804170_chquiz((ChQuiz34 *)arg0, 8);
                        break;
                    case 1:
                        func_80804170_chquiz((ChQuiz34 *)arg0, flag_getValue(0x586) ? 0xA : 9);
                        break;
                    case 2:
                        break;
                    }
                }
            }
        }
        break;
    case 30:
        if (func_80101DDC(arg0)) {
            func_80804170_chquiz((ChQuiz34 *)arg0, 0x1F);
        }
        break;
    case 35:
        if (timer_reachedZero_dupe((f32 *)&arg0->actorData[0])) {
            func_80801C7C_chquiz(2);
            *(f32 *)&arg0->actorData[0] = 10000.0f;
        }
        break;
    case 36:
        if (func_808013E0_chquiz(arg0, mem)) {
            func_80804170_chquiz((ChQuiz34 *)arg0, 0x25);
        }
        break;
    case 54:
        if (func_808013E0_chquiz(arg0, mem)) {
            func_80804170_chquiz((ChQuiz34 *)arg0, 0x37);
        }
        break;
    case 2: case 3: case 4: case 5: case 6: case 7: case 8: case 9: case 10:
    case 28:
    case 31: case 32: case 33: case 34:
    case 37: case 38: case 39: case 40: case 41: case 42: case 43: case 44:
    case 45: case 46: case 47: case 48: case 49: case 50: case 51: case 52:
    case 53:
    case 55:
    default:
        break;
    }
    if (func_800D3948()) {
        func_801039E4(arg0->unk0);
    }
    _suquiz_entrypoint_1();
    func_80801170_chquiz((s32 *)arg0, (ChQuiz170 *)mem);
    func_80800298_chquiz(arg0);
    func_80803BFC_chquiz(arg0);
    if (arg0->unk70_3) {
        _suexpression_entrypoint_10(actor_getAdditionalMem(arg0, 1), arg0->unk0, 0);
    }
}
#endif

s32 _suquiz_entrypoint_17();
void _suquiz_entrypoint_2();

void func_80805878_chquiz(Actor *arg0) {
    if (arg0->unk74_21) {
        func_80800FBC_chquiz(arg0);
        func_808008D4_chquiz(arg0);
        if (actor_getAdditionalMem(arg0, 1)) {
            _suexpression_entrypoint_8(arg0, 1);
        }
        if (_suquiz_entrypoint_17() == 0) {
            _suquiz_entrypoint_2();
        }
    }
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/quiz/func_808058F0_chquiz.s")
#else
// NONMATCHING: jump tables in .rodata instead of the jtbl_ labels; stack slots of two locals shifted by 4 and one delay-slot scheduling difference
s32 func_808058F0_chquiz(Actor *arg0, s32 arg1, s32 arg2) {
    ChQuiz *mem;
    s16 *h;
    s32 v;
    s32 i;

    mem = actor_getAdditionalMem(arg0, 0);
    switch (arg1) {
    case 0x95:
        func_80800F34_chquiz((s32 *)arg0, (ChQuiz5CF *)mem);
        switch (_suquiz_entrypoint_3()) {
        case 5:
            if (_suquiz_entrypoint_5()) {
                if (_suquiz_entrypoint_6() == 8) {
                    func_80804170_chquiz((ChQuiz34 *)arg0, 0x15);
                    return 1;
                }
                event_sendToActorsOfType(0x529, 0x89, 0);
                func_808016F8_chquiz(mem, 1, _suquiz_entrypoint_8(1));
                func_80804170_chquiz((ChQuiz34 *)arg0, 0xF);
                return 1;
            }
            func_80804170_chquiz((ChQuiz34 *)arg0, 0xD);
            _suquiz_entrypoint_19(1);
            return 1;
        case 0:
            if (func_800D395C()) {
                switch (func_800D3D04()) {
                default:
                    return 1;
                case 0x74:
                    func_80804170_chquiz((ChQuiz34 *)arg0, 0x26);
                    return 1;
                case 0x75:
                    func_80804170_chquiz((ChQuiz34 *)arg0, 0x27);
                    return 1;
                case 0x76:
                    func_80804170_chquiz((ChQuiz34 *)arg0, 0x28);
                    return 1;
                }
            }
            if (func_800D3948()) {
                func_80804170_chquiz((ChQuiz34 *)arg0, 0x2E);
                return 1;
            }
            func_80804170_chquiz((ChQuiz34 *)arg0, 1);
            return 1;
        case 1:
            func_80804170_chquiz((ChQuiz34 *)arg0, 7);
            return 1;
        case 2:
            func_80804170_chquiz((ChQuiz34 *)arg0, 8);
            return 1;
        case 3:
            func_80804170_chquiz((ChQuiz34 *)arg0, 0xA);
        case 4:
        default:
            return 1;
        }
    case 0x30:
        h = (s16 *)&arg2;
        switch (h[0]) {
        case 0x148B:
        case 0x148C:
        case 0x148D:
            return func_80801B7C_chquiz(mem);
        case 0x14C6:
            return _gcstatusDll_entrypoint_18();
        case 0x14D9:
            return _gcstatusDll_entrypoint_17();
        case 0x1493:
            if (h[1]) {
                return func_80801784_chquiz(mem, arg0->unk6C_0);
            }
            return _gcstatusDll_entrypoint_17();
        case 0x1494:
            return _gcstatusDll_entrypoint_18();
        case 0x148E:
        case 0x148F:
        case 0x1490:
        case 0x1491:
        case 0x1492:
        default:
            return 0;
        }
    case 0x2F:
        h = (s16 *)&arg2;
        switch (h[1]) {
        case 1:
            func_80804170_chquiz((ChQuiz34 *)arg0, 0x1E);
            return 1;
        case 2:
            func_8080100C_chquiz((s32)arg0, (s32)mem, 0x15);
            return 1;
        case 3:
            func_8080100C_chquiz((s32)arg0, (s32)mem, 0x16);
            return 1;
        case 4:
            func_8080100C_chquiz((s32)arg0, (s32)mem, 0x17);
            return 1;
        case 5:
            func_8080100C_chquiz((s32)arg0, (s32)mem, 0x18);
            return 1;
        case 6:
            func_80804170_chquiz((ChQuiz34 *)arg0, 0x20);
            return 1;
        case 7:
            event_sendToActorsOfType(0x52E, 0x8C, 1);
            event_sendToActorsOfType(0x529, 0x8B, 0);
            return 1;
        case 8:
            event_sendToActorsOfType(0x52E, 0x8C, 2);
            event_sendToActorsOfType(0x529, 0x8B, 2);
            return 1;
        case 9:
            event_sendToActorsOfType(0x52E, 0x8C, 1);
            event_sendToActorsOfType(0x529, 0x8B, 1);
            return 1;
        case 10:
            event_sendToActorsOfType(0x52E, 0x8C, 3);
            event_sendToActorsOfType(0x529, 0x8B, 3);
            return 1;
        case 11:
            event_sendToActorsOfType(0x52E, 0x8C, 4);
            event_sendToActorsOfType(0x529, 0x8B, 4);
            return 1;
        case 12:
            event_sendToActorsOfType(0x52E, 0x8C, 5);
            event_sendToActorsOfType(0x529, 0x8B, 5);
            return 1;
        case 13:
            event_sendToActorsOfType(0x52E, 0x8C, 6);
            event_sendToActorsOfType(0x529, 0x8B, 6);
            return 1;
        default:
            return 0;
        }
    case 0x2E:
        h = (s16 *)&arg2;
        switch (h[0]) {
        case 0x1461:
            func_80801470_chquiz((s32)arg0, (ChQuiz5C *)mem);
        case 0x1460:
        case 0x1463:
        case 0x1465:
            func_80804170_chquiz((ChQuiz34 *)arg0, ((ChQuiz34 *)arg0)->unk34 + 1);
            return 1;
        case 0x1464:
            func_808014F8_chquiz(0, 1);
            func_80804170_chquiz((ChQuiz34 *)arg0, 7);
            return 1;
        case 0x1466:
        case 0x146A:
            _suquiz_entrypoint_23();
            func_80804170_chquiz((ChQuiz34 *)arg0, 0xB);
            return 1;
        case 0x1467:
        case 0x146B:
            _suquiz_entrypoint_23();
            func_80804170_chquiz((ChQuiz34 *)arg0, 0xB);
            return 1;
        case 0x1468:
        case 0x146C:
            _suquiz_entrypoint_23();
            func_80804170_chquiz((ChQuiz34 *)arg0, 0xB);
            return 1;
        case 0x1479:
        case 0x147A:
        case 0x147B:
        case 0x147C:
        case 0x147D:
        case 0x147E:
            func_80804170_chquiz((ChQuiz34 *)arg0, 0xE);
            return 1;
        case 0x147F:
        case 0x1480:
        case 0x1481:
        case 0x1482:
        case 0x1483:
        case 0x1484:
            func_80804170_chquiz((ChQuiz34 *)arg0, 0xB);
            return 1;
        case 0x1473:
        case 0x1474:
        case 0x1475:
        case 0x1476:
        case 0x1477:
        case 0x1478:
            func_80804170_chquiz((ChQuiz34 *)arg0, 0xB);
            return 1;
        case 0x14A4:
        case 0x14A5:
        case 0x14A6:
        case 0x14A7:
        case 0x14A8:
        case 0x14A9:
            func_80804170_chquiz((ChQuiz34 *)arg0, 0xB);
            return 1;
        case 0x146D:
        case 0x146E:
        case 0x146F:
        case 0x1470:
        case 0x1471:
        case 0x1472:
            func_80804170_chquiz((ChQuiz34 *)arg0, 0xB);
            return 1;
        case 0x14BC:
        case 0x14BD:
        case 0x14BE:
        case 0x14BF:
        case 0x14C0:
        case 0x14C1:
            func_80804170_chquiz((ChQuiz34 *)arg0, 0xB);
            return 1;
        case 0x14A1:
        case 0x14A2:
        case 0x14A3:
            func_80804170_chquiz((ChQuiz34 *)arg0, 0xC);
            return 1;
        case 0x14AA:
        case 0x14AB:
        case 0x14AC:
        case 0x14AD:
        case 0x14AE:
        case 0x14AF:
            func_80804170_chquiz((ChQuiz34 *)arg0, 0xE);
            return 1;
        case 0x14DA:
        case 0x14DB:
        case 0x14DC:
        case 0x14DD:
        case 0x14DE:
        case 0x14DF:
            func_80804170_chquiz((ChQuiz34 *)arg0, 0xB);
            return 1;
        case 0x14B0:
        case 0x14B1:
        case 0x14B2:
        case 0x14B3:
        case 0x14B4:
        case 0x14B5:
            func_80804170_chquiz((ChQuiz34 *)arg0, 0xB);
            return 1;
        case 0x148B:
        case 0x148C:
        case 0x148D:
        case 0x148E:
        case 0x148F:
        case 0x1490:
        case 0x1491:
            func_80804170_chquiz((ChQuiz34 *)arg0, 0x1B);
            return 1;
        case 0x1462:
            func_80804170_chquiz((ChQuiz34 *)arg0, 0xA);
            return 1;
        case 0x149A:
        case 0x149B:
        case 0x149C:
        case 0x149D:
        case 0x149E:
        case 0x149F:
            func_80804170_chquiz((ChQuiz34 *)arg0, 0xB);
            return 1;
        case 0x1485:
        case 0x1486:
        case 0x1487:
        case 0x1488:
        case 0x1489:
        case 0x148A:
            func_80804170_chquiz((ChQuiz34 *)arg0, 0xB);
            return 1;
        case 0x14C7:
        case 0x14C8:
            switch (arg0->unk6C_0) {
            default:
                return 1;
            case 0:
                func_80803B54_chquiz(arg0, 0x14C9, 0x46);
                return 1;
            case 1:
                func_80803B54_chquiz(arg0, 0x14CA, 0x46);
                return 1;
            case 2:
                func_80803B54_chquiz(arg0, 0x14CB, 0x46);
                return 1;
            }
        case 0x14C9:
        case 0x14CA:
        case 0x14CB:
            func_80804170_chquiz((ChQuiz34 *)arg0, 0x1B);
            return 1;
        case 0x14CC:
            if (h[1]) {
                func_80804170_chquiz((ChQuiz34 *)arg0, 3);
                return 1;
            }
            func_80804170_chquiz((ChQuiz34 *)arg0, 0x29);
            return 1;
        case 0x14CD:
            if (h[1]) {
                func_80803B54_chquiz(arg0, 0x14D1, 0x46);
                return 1;
            }
            func_80804170_chquiz((ChQuiz34 *)arg0, 0x2A);
            return 1;
        case 0x14CE:
            if (h[1]) {
                func_80803B54_chquiz(arg0, 0x14D2, 0x46);
                return 1;
            }
            func_80804170_chquiz((ChQuiz34 *)arg0, 0x2B);
            return 1;
        case 0x14D1:
            func_80804170_chquiz((ChQuiz34 *)arg0, 0x2A);
            return 1;
        case 0x14D2:
            func_80804170_chquiz((ChQuiz34 *)arg0, 0x2B);
            return 1;
        case 0x14D3:
        case 0x14D4:
        case 0x14D5:
            _suquiz_entrypoint_23();
            func_80804170_chquiz((ChQuiz34 *)arg0, 0xB);
            return 1;
        case 0x14CF:
        case 0x14D0:
            if (h[1]) {
                _gcfrontend_entrypoint_11();
                return 1;
            }
            _gcfrontend_entrypoint_10();
            return 1;
        case 0x1469:
            if (h[1]) {
                func_80804170_chquiz((ChQuiz34 *)arg0, 0x2F);
                return 1;
            }
            func_80804170_chquiz((ChQuiz34 *)arg0, 0x34);
            return 1;
        case 0x14C2:
        case 0x14C3:
        case 0x14C4:
        case 0x14C5:
        case 0x14D6:
            func_80804170_chquiz((ChQuiz34 *)arg0, ((ChQuiz34 *)arg0)->unk34 + 1);
            return 1;
        case 0x14C6:
        case 0x14D9:
            _suquiz_entrypoint_23();
            func_80804170_chquiz((ChQuiz34 *)arg0, 0xB);
            return 1;
        case 0x1496:
        case 0x1497:
        case 0x1498:
        case 0x1499:
            func_80804170_chquiz((ChQuiz34 *)arg0, 0x36);
            return 1;
        case 0x1493:
        case 0x1494:
        case 0x1495:
            switch (arg0->unk6C_0) {
            case 3:
                v = 0x1498;
                break;
            case 4:
                v = 0x1497;
                break;
            case 5:
                v = 0x1496;
                break;
            case 6:
                v = 0x1499;
                break;
            }
            func_80803B54_chquiz(arg0, v, 0x46);
            return 1;
        case 0x14A0:
            func_80804170_chquiz((ChQuiz34 *)arg0, 0x23);
            return 1;
        case 0x1492:
        case 0x14B6:
        case 0x14B7:
        case 0x14B8:
        case 0x14B9:
        case 0x14BA:
        case 0x14BB:
        case 0x14D7:
        case 0x14D8:
        default:
            return 1;
        }
    case 0xB:
        func_80801470_chquiz((s32)arg0, (ChQuiz5C *)mem);
        if (arg2 == 0x13) {
            func_80804170_chquiz((ChQuiz34 *)arg0, 0x22);
            return 4;
        }
        if (arg2 == 0x15) {
            func_80804170_chquiz((ChQuiz34 *)arg0, 0x24);
        }
        return 4;
    case 0x20:
        h = (s16 *)&arg2;
        func_808005C0_chquiz(arg0, h[0], h[1]);
        return 1;
    case 0x83:
        if (((ChQuiz34 *)arg0)->unk34 == 0xD || ((ChQuiz34 *)arg0)->unk34 == 0xE) {
            func_80804170_chquiz((ChQuiz34 *)arg0, (((ChQuiz34 *)arg0)->unk34 == 0xD) ? 0xF : 0x10);
            return 1;
        }
        return 0;
    case 0x88:
        if (func_800D395C()) {
            if (arg0->unk6C_0 == 2) {
                func_80804170_chquiz((ChQuiz34 *)arg0, 0x2D);
                return 1;
            }
        }
        if (func_800D3948()) {
            if (((ChQuiz34 *)arg0)->unk34 != 0x38) {
                for (i = 3; i < 7; i++) {
                    func_800AA20C(i - 3, func_80801784_chquiz(mem, i));
                }
                _gcfrontend_entrypoint_10();
                ((ChQuiz34 *)arg0)->unk34 = 0x38;
                return 1;
            }
        } else {
            func_80804170_chquiz((ChQuiz34 *)arg0, 0x1D);
        }
        return 1;
    case 0x6C:
        if (!func_800D3948() && flag_getValue(0x6B6)) {
            func_80801058_chquiz(arg0, mem, 0x3F000000, 0, func_80801544_chquiz(arg0->unk6C_0), 1);
        }
        return 1;
    case 0x1F:
        func_801015D0(arg0);
        switch (D_80807528_chquiz[arg0->unk70_10].unk0) {
        case 0x4C2:
        case 0x4C3:
        case 0x4C4:
            func_800DF744(3, 1);
            return 1;
        case 0x4C5:
        case 0x4C6:
        case 0x4C7:
            func_800DF744(3, 0);
        }
        return 1;
    case 0x29:
        _suexpression_entrypoint_7(arg0, 1, 0x4D);
        return 1;
    case 0x2A:
        _suexpression_entrypoint_8(arg0, 1);
        return 1;
    case 0x32:
        func_800F82D4(character_getActiveIndex(), 2);
        return 1;
    default:
        return 0;
    }
}
#endif

void func_808064F4_chquiz(s32 arg0, s32 arg1) {
    if (!func_800EB854()) {
        func_801018A4(arg0, arg1);
    } else {
        func_808002F0_chquiz(arg0, arg1);
    }
}

extern ActorData D_80807684_chquiz;
ActorData* chquiz_entrypoint_4()
{
    return &D_80807684_chquiz;
}
