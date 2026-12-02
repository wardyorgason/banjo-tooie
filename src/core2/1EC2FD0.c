#include "core2/1EC2FD0.h"

typedef struct Unk800E9E88_s {
    struct Unk800E9E88_s **unk0;
    s32 unk4;
    u32 pad8_2 : 30;
    u32 unk8_1 : 1;
    u32 unk8_0 : 1;
} Unk800E9E88;

extern void *D_80132DB0;
extern void *D_80132DB4;

void *func_800BE5C4(s16 *);
void *func_800B42A0(void *, s16 *);
void func_800B4290(s16 *);
s32 _gccubesearch_entrypoint_17(s16 *, s16 **);
void func_800E9B74(s16 *, Prop *);
void func_800B3FD0(void **, s16 *, s32);
void func_800E9CF4(s16 *);
u8 func_800E9DD4(s16 *);
Unk800E9E88 *func_800E9E88(s16 *);

typedef struct {
    u8 pad0[0xB];
    u8 unkB_7 : 1;
    u8 unkB_6 : 1;
    u8 unkB_5 : 1;
    u8 unkB_4 : 1;
    u8 unkB_3 : 1;
    u8 unkB_2 : 1;
    u8 unkB_1 : 1;
    u8 unkB_0 : 1;
} Unk800E9804;

Unk800E9804 *func_800E9804(s16 *);
Unk800E9E88 *func_800E9EB4(s16 *);
Unk800E9804 *func_800B3CDC(void **, s16 *);
void *func_800B42FC(s32, s32);
void func_800B42DC(void *);
void *defrag(void *);
void func_800BE4C4(void);
void func_800EA390(void);
void func_800EB70C(void);
void func_800EA398(void);
void func_800EB750(void);
void func_800B422C(void **, s16 *);

typedef struct {
    u8 pad0[6];
    u16 unk6_7 : 9;
    u16 unk6_1 : 6;
    u16 unk6_0 : 1;
    s16 unk8;
    u8 unkA;
    u8 unkB;
    u32 unkC;
    u16 unk10;
    u8 unk12_2 : 6;
    u8 unk12_1 : 1;
    u8 unk12_0 : 1;
    u8 unk13_7 : 1;
    u8 unk13_6 : 1;
    u8 unk13_5 : 1;
    u8 unk13_4 : 1;
    u8 unk13_2 : 2;
    u8 unk13_0 : 2;
} Unk800E9A24;

Unk800E9A24 *func_800E9898(s16 *);
f32 rand_f(void);

typedef struct {
    u8 pad0[3];
    u8 unk3_2 : 6;
    u8 unk3_1 : 1;
    u8 unk3_0 : 1;
    u8 pad4[6];
    u16 unkA_11 : 5;
    u16 unkA_6 : 5;
    u16 unkA_5 : 1;
    u16 unkA_4 : 1;
    u16 unkA_3 : 1;
    u16 unkA_2 : 1;
    u16 unkA_1 : 1;
    u16 unkA_0 : 1;
} Unk800E98C0;

void func_800E96E0()
{
    func_800EA3A0();
    func_800EBB6C();
}

void func_800E9708()
{
    func_800EA370();
}

void func_800E9728(void) {
    func_800EA390();
    func_800EB70C();
    D_80132DB0 = func_800B42FC(0x14, 10);
    D_80132DB4 = func_800B42FC(0xC, 10);
}

void func_800E9774(void) {
    func_800EA398();
    func_800EB750();
    func_800B42DC(D_80132DB0);
    D_80132DB0 = NULL;
    func_800B42DC(D_80132DB4);
    D_80132DB4 = NULL;
}

void func_800E97C0(void)
{
	if (func_800EA09C() != 1)
	{
		func_800EA45C();
		func_800A5CFC();
		func_800EA51C();
	}
}

Unk800E9804 *func_800E9804(s16 *arg0) {
    Unk800E9804 *ret;
    void *prev;
    s32 count;

    prev = D_80132DB4;
    count = arg0[2];
    ret = func_800B3CDC(&D_80132DB4, arg0 + 2);
    ret->unkB_0 = 0;
    if (prev != D_80132DB4) {
        func_800BE4C4();
    } else if (count != arg0[2]) {
        func_800E9CF4(arg0);
    }
    return ret;
}

Unk800E9A24 *func_800E9898(s16 *arg0) {
    return (Unk800E9A24 *)func_800B3CDC(&D_80132DB0, arg0);
}

Unk800E98C0 *func_800E98C0(s16 *arg0) {
    Unk800E98C0 *p;

    p = (Unk800E98C0 *)func_800E9804(arg0);
    p->unkA_0 = 0;
    p->unkA_1 = 0;
    p->unkA_11 = 0;
    p->unk3_1 = 0;
    p->unkA_6 = rand_f() * 32.0f;
    p->unkA_3 = 0;
    p->unkA_2 = 0;
    p->unkA_4 = 1;
    return p;
}

void func_800E99E0(s16 *arg0) {
    Unk800E9804 *v;

    v = func_800E9804(arg0);
    v->unkB_0 = 1;
    v->unkB_3 = 0;
    v->unkB_2 = 0;
    v->unkB_4 = 1;
}

void func_800E9A24(s16 *arg0) {
    Unk800E9A24 *p;

    p = func_800E9898(arg0);
    p->unkB = 0;
    p->unk6_7 = 50;
    p->unk6_1 = 0;
    p->unk6_0 = 0;
    p->unkA = 0;
    p->unk8 = 0;
    p->unkC = 0;
    p->unk12_1 = 0;
    p->unk12_0 = 1;
    p->unk13_7 = 0;
    p->unk13_6 = 0;
    p->unk13_5 = 0;
    p->unk13_4 = 0;
    p->unk13_2 = 0;
    p->unk13_0 = 0;
}

s32 func_800E9AC0(s32 arg0, Unk80132ED0_2 *arg1) {
    s32 ret;
    s32 idx;
    void *prev;
    s32 count;

    ret = ((Unk800E9E88 *)arg1)->unk8_1;
    idx = (Unk800E9E88 *)arg1 - func_800E9E88((s16 *)arg0);
    prev = D_80132DB4;
    count = ((s16 *)arg0)[2];
    func_800B3FD0(&D_80132DB4, (s16 *)arg0 + 2, idx);
    if (prev != D_80132DB4) {
        func_800BE4C4();
    } else if (count + 1 != ((s16 *)arg0)[2]) {
        func_800E9CF4((s16 *)arg0);
    }
    return ret;
}

void func_800E9B74(s16 *arg0, Prop *arg1) {
    s32 idx;

    idx = arg1 - func_800E9D68(arg0);
    if (idx < func_800E9DD4(arg0)) {
        (*(u8 *)func_800BE5C4(arg0))--;
    }
    func_800B3FD0(&D_80132DB0, arg0, idx);
}

Prop *func_800E9BF4(s16 *arg0, s32 arg1) {
    if (arg1 < 0 || arg1 >= arg0[1]) {
        return NULL;
    }
    return &func_800E9D68(arg0)[arg1];
}

void func_800E9C44(s16 *arg0) {
    Unk800E9E88 *p;
    Unk800E9E88 *end;

    if (func_800E9E88(arg0)) {
        p = func_800E9E88(arg0);
        end = func_800E9EB4(arg0);
        for (; p < end; p++) {
            if (p->unk8_0) {
                func_800EBE24((Unk80132ED0 *)p->unk0);
            }
        }
        func_800B422C(&D_80132DB4, arg0 + 2);
    }
    func_800B422C(&D_80132DB0, arg0);
    *(u8 *)func_800BE5C4(arg0) = 0;
}

void func_800E9CF4(s16 *arg0) {
    Unk800E9E88 *p;
    Unk800E9E88 *end;

    if (arg0[3]) {
        p = func_800E9E88(arg0);
        end = func_800E9EB4(arg0);
        for (; p < end; p++) {
            if (p->unk8_0 == 1) {
                *p->unk0 = p;
            }
        }
    }
}

Prop *func_800E9D68(s16 *arg0) {
    return func_800B42A0(D_80132DB0, arg0);
}

u32 func_800E9D90(s16 *arg0) {
    return (u32)(arg0[1] + func_800E9D68(arg0));
}

s32 func_800E9DC4(s16 *arg0) {
    return arg0[1];
}

s32 func_800E9DCC(s16 *arg0) {
    return arg0[3];
}

u8 func_800E9DD4(s16 *arg0) {
    return *(u8 *)func_800BE5C4(arg0);
}

void func_800E9DF8(void) {
    void *v;

    D_80132DB0 = defrag(D_80132DB0);
    v = defrag(D_80132DB4);
    if (v != D_80132DB4) {
        D_80132DB4 = v;
        func_800BE4C4();
    }
}

void func_800E9E4C(s16 *arg0, s32 arg1) {
    func_800B4290(arg0 + 2);
    func_800B4290(arg0);
    *(u8 *)func_800BE5C4(arg0) = 0;
}

Unk800E9E88 *func_800E9E88(s16 *arg0) {
    return func_800B42A0(D_80132DB4, arg0 + 2);
}

Unk800E9E88 *func_800E9EB4(s16 *arg0) {
    return arg0[3] + func_800E9E88(arg0);
}

void func_800E9EE8(s16 *arg0) {
    s32 v;
    s16 *sp18;

    v = _gccubesearch_entrypoint_17(arg0, &sp18);
    if (v) {
        func_800E9B74(sp18, (Prop *)v);
    }
}
