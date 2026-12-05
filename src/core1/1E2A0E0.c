#include "common.h"
#include "core1/1E2A0E0.h"

extern s16 D_8006A1CE;
extern void* D_80076958;
extern s32 D_8003CC70;
extern void* D_80076978;
extern OSMesgQueue D_800769B8;
extern s32 D_8003CC64;
extern s16 D_8006A1CC;
extern s32 D_8003CA40;
extern OSThread D_800459F8;
extern s32 D_80069488;
extern s32 D_80069568;
extern s32 D_80045BB8;
extern s32 D_8007695C;
extern s32 D_80076940;

/* ---- prototypes and data for this unit ---- */
typedef struct {
    void* unk0;
    void* unk4;
    s32 unk8;
    s32 unkC;
} Struct80046A78;

typedef struct {
    u8 unk0;
    u8 pad1[3];
    s32 unk4;
    s32 unk8;
} Struct80069A30;

extern u8 D_80046A88[];
extern s32 osViClock;
extern Struct80046A78 D_80046A78[];
extern Struct80069A30 D_80069A30;
extern u8 D_80069A40[];
extern u8 D_80069580[];
extern s32 D_8006A148;
extern s32 D_8006A14C;
extern s32 D_8006A150;
extern s32 D_80076938;
extern s32 D_8003CC5C;
extern s32 D_8003CC60;
extern u8 D_80045BF0[];
extern void* D_800459E0[];
extern void* D_800769CC[];
extern void* D_800769D0[];

void func_8001268C(void);
void func_80012B74(s32 arg0);
s32 func_800129FC(void*, void*);
void func_80013224();
void func_800132BC(void);
void func_8001334C(void);
void func_80020E74(void*);
void func_80020E40(void*, void*);
s32 func_80021574(void*, s32*, u32, s32);
void func_8001A148(void*, void*, void*, void*);
void func_800E96B0(s32);
void rom_dma_read(void*, u32, s32);
void func_80012D84(void);
void func_80012F0C(s32);
void func_80012F34(s32, s32);
void func_80012EA0(void);
void func_800DC380(void);
void func_80016C00(void);

void func_800125B0(void) {
    bzero(D_80046A88, 0x22A00);
    D_80046A78[0].unk0 = D_80046A88;
    D_80046A78[0].unk8 = 0x22A00;
    D_80046A78[0].unk4 = D_80046A78[0].unk0;
    D_80046A78[0].unkC = 0;
    switch (osTvType) {
    case 0:
    case 1:
        osViClock = 0x02E6D354;
        break;
    case 2:
        osViClock = 0x02E6025C;
        break;
    }
    func_8001268C();
    func_800DC380();
    func_80016C00();
    func_80012F0C(4);
    func_80012F34(0, 4);
    func_80012F34(1, 4);
    func_80012EA0();
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core1/1E2A0E0/func_8001268C.s")
#else
// NONMATCHING: D_8006A1A8 base kept in s3 in the original (lui/at re-materialised here); loop counter/branch-likely and address lui reuse
typedef struct {
    s32 unk0;
    s32 unk4;
    s32 unk8;
    s32 unkC;
    void* unk10;
    void* unk14;
    s32 unk18;
    u8 unk1C;
    u8 pad1D[3];
    void* unk20;
} Struct8006A1A8;

typedef struct {
    u8 pad0[0x10];
    s32 unk10;
} Struct80069A40;

typedef struct struct_8001268C_node {
    void* unk0;
    u8 pad4[4];
    s16 unk8;
    u8 padA[2];
    struct struct_8001268C_node* unkC;
} Struct8001268C_node;

extern Struct8006A1A8 D_8006A1A8;
extern u8 D_80069A54[];
extern u8 D_8006A1D2;
extern u8 D_8006A1D8[];
extern u8 D_80073E18[];
extern s32 D_8003CA44;
extern OSMesg D_800694A0[];
extern u8 D_80045C08[];
extern u8 D_80045BD0[];
extern u8 D_80045BA8[];
extern u8 D_8006A158[];
void func_80020D80(void*, void*);
s32 func_80020EE4(s32, s32, s32, s32, s32);
void func_800128C0(s32);
void (*func_80012D4C(Struct80069A30**))(void);

void func_8001268C(void) {
    Struct8006A1A8* s;
    Struct80069A40* a;
    s32 i;
    u8* p;
    u8* pn;
    u8* d;
    void** q;
    Struct8001268C_node* x;

    osCreateMesgQueue((OSMesgQueue*)&D_80069488, D_800694A0, 0x32);
    osCreateMesgQueue((OSMesgQueue*)D_80045BF0, (OSMesg*)D_80045C08, 8);
    osCreateMesgQueue((OSMesgQueue*)&D_80045BB8, (OSMesg*)D_80045BD0, 8);
    s = &D_8006A1A8;
    D_8006A1D2 = 0;
    s->unk0 = 0x18;
    s->unk4 = 0x18;
    s->unk8 = 0x80;
    s->unkC = 1;
    s->unk10 = (void*)func_80012D4C;
    s->unk1C = 6;
    s->unk20 = &D_8003CA44;
    s->unk14 = D_80046A78;
    s->unk18 = osAiSetFrequency(0x5622);
    func_80020D80(D_8006A158, s);
    ((s32*)D_80069A40)[1] = 0;
    ((s32*)D_80069A40)[0] = 0;
    a = (Struct80069A40*)D_80069A40;
    d = D_80069A54;
    for (i = 0; i < 0x59; i++) {
        func_80020E40(d, a);
        a->unk10 = func_80020EE4(0, 0, (s32)s->unk14, 1, 0x200);
        a++;
        d += 0x14;
    }
    a->unk10 = func_80020EE4(0, 0, (s32)s->unk14, 1, 0x200);
    p = D_8006A1D8;
    q = D_800459E0;
    do {
        *q = p;
        p += 0x4E20;
        q++;
    } while (p < D_80073E18);
    pn = D_80073E18;
    q = D_800459E0;
    do {
        x = (Struct8001268C_node*)func_80020EE4(0, 0, (s32)s->unk14, 1, 0x10);
        q[2] = x;
        x->unk8 = 0;
        ((Struct8001268C_node*)q[2])->unkC = (Struct8001268C_node*)q[2];
        q++;
        ((Struct8001268C_node*)q[1])->unk0 = pn;
        pn += 0xE60;
    } while (pn != (u8*)&D_80076938);
    func_8001DCB0(&D_800459F8, (__OSThreadOddFpStorage*)D_80045BA8, 4, (void (*)(void*))func_800128C0, NULL, D_80046A78, 0x32);
}
#endif

// audio_thread_entry
#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core1/1E2A0E0/func_800128C0.s")
#else
// NONMATCHING: only which callee-saved register holds which global (s4/s5/s6 swap)
void func_800128C0(s32 arg0) {
    s32 first;
    s32 idx;

    first = 1;
    while (1) {
        osRecvMesg((OSMesgQueue*)&D_80045BB8, NULL, 1);
        idx = D_8006A148 % 3;
        if (func_800129FC(D_800459E0[idx + 2], (void*)D_8003CC60) != 0) {
            if (first == 0) {
                osRecvMesg((OSMesgQueue*)&D_80045BF0, (OSMesg*)&D_8003CC5C, 1);
                func_80012B74(*(s32*)((u8*)D_8003CC5C + 4));
                D_8003CC60 = *(s32*)((u8*)D_8003CC5C + 4);
            } else {
                first--;
            }
        }
        func_800E96B0(1);
    }
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core1/1E2A0E0/func_800129FC.s")
#else
// NONMATCHING: stack slots (status sp+0x2C vs 0x24, out sp+0x28 vs 0x2C), registers, and D_80076938 addressed through a base register instead of lui/%lo
s32 func_800129FC(void* arg0, void* arg1) {
    s32 status;
    s32 aiLen;
    s32 out;
    s32 ret;
    s32 phys;

    status = 0;
    phys = osVirtualToPhysical(*(void**)arg0);
    func_80012D84();
    aiLen = osAiGetLength() >> 2;
    if (arg1 != NULL) {
        status = osAiSetNextBuffer(*(void**)arg1, *(s16*)((u8*)arg1 + 4) << 2);
    }
    if (status == -1) {
        return 0;
    }
    if (aiLen < 0x5C) {
        if (D_80076938 == 0) {
            *(s16*)((u8*)arg0 + 4) = 0x398;
            D_80076938 = 2;
            goto after;
        }
    }
    if (aiLen >= 0x115) {
        if (D_80076938 == 0) {
            *(s16*)((u8*)arg0 + 4) = 0x228;
            D_80076938 = 2;
            goto after;
        }
    }
    *(s16*)((u8*)arg0 + 4) = 0x2E0;
    if (D_80076938 != 0) {
        D_80076938--;
    }
after:
    ret = func_80021574(D_800459E0[D_8006A150], &out, phys, *(s16*)((u8*)arg0 + 4));
    if (out == 0) {
        return 0;
    }
    func_8001A148(D_800459E0[D_8006A150], (void*)ret, (void*)D_80045BF0, (u8*)arg0 + 8);
    D_8006A150 ^= 1;
    return 1;
}
#endif

void func_80012B74(s32 arg0) {
    int new_var;
    new_var = 0;
    if (((osAiGetLength() >> 2) == new_var) && (D_8003CC64 == new_var)) {
        D_8003CC64 = new_var;
    }
}

typedef struct dma_node {
    struct dma_node* next;
    struct dma_node* unk4;
    s32 unk8;
    s32 unkC;
    u32 unk10;
} dma_node;

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core1/1E2A0E0/func_80012BB4.s")
#else
// NONMATCHING: ret (arg0&1) spilled to sp+0x34 and t kept in s1, where the original keeps ret in s1 and spills t to sp+0x44; prev spill 0x3C vs 0x30; the original repeats `sw s0,4(t0)` (dead store) in the pool-link path; add.s/addu operand order; jal list identical
u32 func_80012BB4(u32 arg0, s32 arg1, u32 arg2) {
    dma_node* node;
    dma_node* first;
    dma_node* prev;
    u32 t;
    u32 ret;
    s32 idx;

    first = (dma_node*)D_80069A30.unk4;
    prev = NULL;
    node = first;
    if (node != NULL) {
        do {
            if (arg0 < node->unk8) {
                break;
            }
            prev = node;
            if (node->unk8 + 0x200 >= (s32)(arg0 + arg1)) {
                node->unkC = D_8006A148;
                return osVirtualToPhysical((void*)(node->unk10 + arg0 - node->unk8));
            }
            node = node->next;
        } while (node != NULL);
    }
    node = (dma_node*)D_80069A30.unk8;
    if (node == NULL) {
        return osVirtualToPhysical((void*)first);
    }
    D_80069A30.unk8 = (s32)node->next;
    func_80020E74(node);
    if (prev != NULL) {
        func_80020E40(node, prev);
    } else {
        first = (dma_node*)D_80069A30.unk4;
        D_80069A30.unk4 = (s32)node;
        if (first != NULL) {
            node->next = first;
            node->unk4 = NULL;
            first->unk4 = node;
        } else {
            node->next = NULL;
            node->unk4 = NULL;
        }
    }
    ret = arg0 & 1;
    arg0 -= ret;
    node->unk8 = arg0;
    node->unkC = D_8006A148;
    t = node->unk10;
    idx = D_8006A14C;
    D_8006A14C = idx + 1;
    osPiStartDma((OSIoMesg*)&D_80069580[idx * 0x18], 1, 0, arg0, (void*)t, 0x200U, (OSMesgQueue*)&D_80069488);
    return osVirtualToPhysical((void*)t) + ret;
}
#endif

u32 func_80012BB4(u32 arg0, s32 arg1, u32 arg2);

void (*func_80012D4C(Struct80069A30** arg0))(void) {
    if (D_80069A30.unk0 == 0) {
        D_80069A30.unk4 = 0;
        D_80069A30.unk8 = (s32)D_80069A40;
        D_80069A30.unk0 = 1;
    }
    *arg0 = &D_80069A30;
    return (void (*)(void))func_80012BB4;
}

typedef struct struct_80069A30_node {
    struct struct_80069A30_node* next;
    struct struct_80069A30_node* unk4;
    s32 unk8;
    u32 unkC;
    s32 unk10;
} struct_80069A30_node;

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core1/1E2A0E0/func_80012D84.s")
#else
// NONMATCHING: frame 0x48 vs 0x38 (msg slot sp+0x40 vs sp+0x38), registers, and beqzl/bnez vs beqz around the pool link branch
void func_80012D84(void) {
    struct_80069A30_node* node;
    struct_80069A30_node* next;
    s32 i;
    OSMesg msg;

    i = 0;
    msg = NULL;
    while ((u32)i < (u32)D_8006A14C) {
        osRecvMesg((OSMesgQueue*)&D_80069488, &msg, 0);
        i++;
    }
    node = (struct_80069A30_node*)D_80069A30.unk4;
    if (node != NULL) {
        do {
            next = node->next;
            if (node->unkC + 1 < (u32)D_8006A148) {
                if (node == (struct_80069A30_node*)D_80069A30.unk4) {
                    D_80069A30.unk4 = (s32)next;
                }
                func_80020E74(node);
                if (D_80069A30.unk8 == 0) {
                    D_80069A30.unk8 = (s32)node;
                    node->next = NULL;
                    node->unk4 = NULL;
                } else {
                    func_80020E40(node, (void*)D_80069A30.unk8);
                }
            }
            node = next;
        } while (next != NULL);
    }
    D_8006A14C = 0;
    D_8006A148++;
}
#endif

void func_80012EA0(void) {
    if (D_8003CA40 == 0) {
        D_8003CA40 = 1;
        osStartThread(&D_800459F8);
    }
}

s32* func_80012EDC(void) {
    return D_80046A78;
}

s32* func_80012EE8(void) {
    return &D_80069488;
}

s32* func_80012EF4(void) {
    return &D_80069568;
}

s32* func_80012F00(void) {
    return &D_80045BB8;
}

void func_80012F0C(s32 arg0) {
    D_8006A1CC = arg0;
    func_80021A00(arg0 & 0xFF);
}

void func_80012F34(s32 arg0, s32 arg1) {
    *(&D_8006A1CE + arg0) = arg1;
    func_80021AD0();
}

s32* func_80012F60(void) {
    return &D_8007695C;
}

s32* func_80012F6C(void) {
    return &D_80076940;
}


#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core1/1E2A0E0/rom_dma_read.s")
#else
// NONMATCHING: register allocation only (s3/s4, s5/s6 swapped), spill slot order and the in-loop
// rematerialisation of 0x20000 ($at) vs a held register; same instructions otherwise
void rom_dma_read(void* arg0, u32 arg1, s32 arg2) {
    s32 num;
    s32 i;

    osWritebackDCache(arg0, arg2);
    num = arg2 / 0x20000;
    i = 0;
    while (i < num) {
        D_8003CC70++;
        osPiStartDma((OSIoMesg*)&D_80076940, 0, 0, arg1, arg0, 0x20000U, (OSMesgQueue*)&D_8007695C);
        osRecvMesg((OSMesgQueue*)&D_8007695C, NULL, 1);
        D_8003CC70--;
        arg0 = (u8*)arg0 + 0x20000;
        arg1 += 0x20000;
        i++;
    }
    D_8003CC70++;
    osPiStartDma((OSIoMesg*)&D_80076940, 0, 0, arg1, arg0, arg2 % 0x20000, (OSMesgQueue*)&D_8007695C);
    osRecvMesg((OSMesgQueue*)&D_8007695C, NULL, 1);
    D_8003CC70--;
    osInvalDCache(arg0, arg2);
}
#endif

void func_8001311C(void* arg0, u32 arg1) {
    osWritebackDCache(arg0, 0x1800);
    D_8003CC70 += 1;
    osPiStartDma((OSIoMesg* ) &D_80076940, 0, 0, arg1, arg0, 0x1800U, (OSMesgQueue* ) &D_8007695C);
    osRecvMesg((OSMesgQueue* ) &D_8007695C, NULL, 1);
    D_8003CC70 -= 1;
    osInvalDCache(arg0, 0x1800);
}

void func_800131C0(void) {
    osCreateMesgQueue((OSMesgQueue* ) &D_8007695C, &D_80076958, 1);
    osCreateMesgQueue(&D_800769B8, &D_80076978, 0x10);
    osCreatePiManager(0x96, &D_800769B8, &D_80076978, 0x10);
}

void func_80013224(arg0, arg1, arg2) void* arg0; void* arg1; void* arg2; {
    D_8003CC70++;
    D_800769CC[D_8003CC70] = arg1;
    D_800769D0[D_8003CC70] = arg2;
    osWritebackDCache(arg1, (s32)arg2);
    osPiStartDma((OSIoMesg*)&D_80076940, 0, 0, (u32)arg0, arg1, (u32)arg2, (OSMesgQueue*)&D_8007695C);
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core1/1E2A0E0/func_800132BC.s")
#else
// NONMATCHING: registers (v0/v1, t6/t7), load order of the two table entries and delay-slot fill
void func_800132BC(void) {
    s32 idx;

    osRecvMesg((OSMesgQueue*)&D_8007695C, NULL, 1);
    idx = D_8003CC70;
    osInvalDCache(D_800769CC[idx], (u32)D_800769D0[idx]);
    D_8003CC70--;
}
#endif

void func_80013324()
{
    func_80013224();
    func_800132BC();
}

void func_8001334C(void) {
    while (D_8003CC70 > 0) {
        func_800132BC();
    }
}
