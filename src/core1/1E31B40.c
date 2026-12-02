#include "common.h"
#include "core1/1E31B40.h"

typedef struct {
    s32 unk0;
    s32 unk4;
    s32 unk8;
    s32 unkC;
    s32 unk10;
    s32 unk14;
} Struct8007BCF8;

extern s32 D_8007BCC0;
extern s32 D_8007BCC4;
extern void *D_8007BCD0[2];
extern void *D_8007BCD4;
extern void *D_8007BCD8[2];
extern void *D_8007BCDC;
extern void *D_8007BCE0[2];
extern void *D_8007BCE4;
extern void *D_8007BCE8[2];
extern void *D_8007BCEC;
extern void *D_8007BCF0[2];
extern void *D_8007BCF4;
extern Struct8007BCF8 D_8007BCF8[20];
extern s16 D_8007BED8;
extern s16 D_8007BEDA;
extern OSMesgQueue D_8007BEE0;
extern OSMesg D_8007BEF8;

void func_8001A570(void);

void func_8001A010(void) {
}

s32 func_8001A018(s32 arg0) {
    s32 p;

    p = D_8007BCC0 = (s32)heap_alloc(arg0 + 0x40);
    while (p % 64) {
        p += 2;
    }
    return p;
}

void func_8001A080(void) {
    D_8007BCC4 = func_8001A018(0x21D80);
}

s32 func_8001A0A8()
{
    return D_8007BCC4;
}

s32 func_8001A0B4(void) {
    return 0x21D80;
}

u16 func_8001A0C0(s32 arg0, s32 arg1) {
    return ((u16 *)D_8007BCC4 + arg1 * 0x130)[arg0];
}

void func_8001A0F0(void) {
    osRecvMesg(&D_8007BEE0, NULL, OS_MESG_BLOCK);
}

void func_8001A11C(void) {
    osSendMesg(&D_8007BEE0, NULL, OS_MESG_BLOCK);
}

void func_8001A148(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    Struct8007BCF8 *p;

    func_8001A0F0();
    p = &D_8007BCF8[D_8007BED8];
    D_8007BED8 = (D_8007BED8 + 1) % 20;
    func_8001A11C();
    p->unk0 = 0;
    p->unk8 = arg0;
    p->unkC = arg1;
    p->unk10 = arg2;
    p->unk14 = arg3;
    func_80013D10(p);
}

void func_8001A1E0(s32 arg0, s32 arg1, s32 arg2) {
    Struct8007BCF8 *p;

    func_8001A0F0();
    p = &D_8007BCF8[D_8007BED8];
    D_8007BED8 = (D_8007BED8 + 1) % 20;
    func_8001A11C();
    p->unk0 = 1;
    p->unk4 = arg2;
    p->unk8 = arg0;
    p->unkC = arg1;
    func_80013D10(p);
}

void func_8001A270(s32 arg0, s32 arg1) {
    func_8001A1E0(arg0, arg1, 0x40000000);
}

void func_8001A290()
{
    func_80015190();
}

void func_8001A2B0()
{
    func_80013D10(0x3);
}

void func_8001A2D0(void) {
    D_8007BED8 = 0;
    osCreateMesgQueue(&D_8007BEE0, &D_8007BEF8, 1);
    osSendMesg(&D_8007BEE0, NULL, OS_MESG_BLOCK);
    func_80014C40();
}

void func_8001A324(void) {
    if (D_8007BCD0[0] != NULL) {
        heap_free(D_8007BCD0[0]);
        heap_free(D_8007BCD4);
        heap_free(D_8007BCD8[0]);
        heap_free(D_8007BCDC);
        heap_free(D_8007BCE0[0]);
        heap_free(D_8007BCE4);
        D_8007BCD0[0] = NULL;
    }
    func_8001A63C();
}

void func_8001A3A0(void) {
    if (D_8007BCD0[0] == NULL) {
        D_8007BCD0[0] = heap_alloc(0x76C0);
        D_8007BCD4 = heap_alloc(0x76C0);
        D_8007BCD8[0] = heap_alloc(0x12C00);
        D_8007BCDC = heap_alloc(0x12C00);
        D_8007BCE0[0] = heap_alloc(0x1AE0);
        D_8007BCE4 = heap_alloc(0x1AE0);
        func_8001A570();
    }
    D_8007BEDA = 0;
    func_800A9800();
}

void func_8001A440(s32 arg0) {
    Struct8007BCF8 *p;

    func_8001A0F0();
    func_80015430(arg0);
    p = &D_8007BCF8[D_8007BED8];
    D_8007BED8 = (D_8007BED8 + 1) % 20;
    func_8001A11C();
    p->unk0 = 7;
    func_80013D10(p);
}

void func_8001A4B8(void **arg0) {
    D_8007BEDA = 1 - D_8007BEDA;
    if (D_8007BCE8[0] != NULL) {
        arg0[0] = D_8007BCE8[D_8007BEDA];
    } else {
        arg0[0] = D_8007BCD0[D_8007BEDA];
    }
    if (D_8007BCF0[0] != NULL) {
        arg0[1] = D_8007BCF0[D_8007BEDA];
    } else {
        arg0[1] = D_8007BCD8[D_8007BEDA];
    }
    arg0[2] = D_8007BCE0[D_8007BEDA];
}

void func_8001A570(void) {
}

void func_8001A578(s32 arg0) {
    void *a;
    void *a1;
    void *b;
    void *b1;
    s32 size1;
    s32 size2;

    if (func_800D3948()) {
        if (arg0) {
            size1 = arg0 * 3584;
            size2 = arg0 * 475;
        } else {
            size1 = 0x1388;
            size2 = 0;
        }
        if (size1) {
            a = heap_alloc(size1 * 8);
            a1 = heap_alloc(size1 * 8);
            D_8007BCE8[0] = a;
            D_8007BCE8[1] = a1;
        }
        if (size2) {
            b = heap_alloc(size2 << 6);
            b1 = heap_alloc(size2 << 6);
            D_8007BCF0[0] = b;
            D_8007BCF0[1] = b1;
        }
    }
}

void func_8001A63C(void) {
    void *a;
    void *tmp;

    a = D_8007BCE8[0];
    tmp = D_8007BCF0[0];
    if (a != NULL) {
        heap_free(D_8007BCE8[0]);
        heap_free(D_8007BCEC);
        D_8007BCE8[0] = NULL;
    }
    if (tmp != NULL) {
        heap_free(D_8007BCF0[0]);
        heap_free(D_8007BCF4);
        D_8007BCF0[0] = NULL;
    }
}
