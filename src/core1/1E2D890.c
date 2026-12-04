#include "threads.h"
#include "types.h"
#include "core1/1E2D890.h"

// .data
extern s32 D_8003F5F0;

// .bss
typedef struct {
    s32 unk0[2];
} unkD_800799C0;

typedef struct {
    s32 unk0[14];
} unkD_800799E0;

typedef struct {
    u16 unk0;
    u16 unk2;
    u16 unk4;
    u16 unk6;
    f32 unk8;
    f32 unkC;
} unkD_80079AF8;
typedef struct {
    u16 unk0;
    u16 unk2;
    u16 unk4;
    u16 unk6;
    s32 unk8;
    s32 unkC;
    s32 unk10;
    s32 unk14;
    s32 unk18;
    s32 unk1C;
    s32 unk20;
    s32 unk24;
    s32 unk28;
    s32 unk2C;
    s32 unk30;
    s32 unk34;
} unkD_80079AC0;
extern unkD_800799C0 D_800799C0[4];
extern unkD_800799E0 D_800799E0[4];
extern unkD_80079AF8 D_80079AF8[4];
extern unkD_80079AC0 D_80079AC0;

// si_mesg
extern OSMesg D_80079B38;
// joy_mesg
extern OSMesg D_80079B3C;
// controllers
extern OSContPad D_80079B40[4];
// another contpad?
extern OSContPad D_80079B58;
// si_mesg_queue
extern OSMesgQueue D_80079B60;
// joy_mesg_queue
extern OSMesgQueue D_80079B78;
// controller_statuses
extern OSContStatus D_80079B90[4];
extern volatile s32 D_80079BA0;
extern OSThread D_80079BA8;

// This should be much larger than 0x10 bytes. Maybe they had a second struct for threads that don't use
// SR_FR, since those will never save or load the odd float register values on context switch.
extern __OSThreadOddFpStorage D_80079D58;

// bitpattern
extern u8 D_80079D68;
extern u8 D_80079D6C[];
// joy_thread_stack
extern u64 D_80079D70[JOY_THREAD_STACK_SIZE / sizeof(u64)];

extern OSMesgQueue D_80079F70;
extern OSMesg D_80079F88[6];

void func_800165F0(void);
void func_80016934(s32 arg0);
void func_80016A48(void);
void func_80016864(void);
void func_800169B4(void);
void func_80016A04(void);

extern s32 D_8007DB54;

f32 func_80015D60(s32 arg0, s32 arg1, s32 arg2)
{
    f32 scale;
    s32 bits;

    bits = 0xE955CCDD - D_8007DB54;
    scale = *(f32 *)&bits;
    if (arg0 > 0) {
        arg0 = (arg2 < arg0) ? arg2 : ((arg0 < arg1) ? arg1 : arg0);
        arg0 = ((arg0 - arg1) * 80) / (arg2 - arg1);
    } else if (arg0 < 0) {
        arg0 = (arg0 < -arg2) ? -arg2 : ((-arg1 < arg0) ? -arg1 : arg0);
        arg0 = ((arg0 + arg1) * 80) / (arg2 - arg1);
    }
    scale *= arg0;
    return scale;
}

void func_80015E80(s32 arg0, s32 *arg1)
{
    arg1[0] = D_800799E0[arg0].unk0[0];
    arg1[1] = D_800799E0[arg0].unk0[1];
    arg1[2] = D_800799E0[arg0].unk0[2];
    arg1[3] = D_800799E0[arg0].unk0[3];
    arg1[4] = D_800799E0[arg0].unk0[4];
    arg1[5] = D_800799E0[arg0].unk0[5];
}

void func_80015ECC(s32 arg0, s32 *arg1)
{
    arg1[0] = ((s32 *)&D_80079AC0)[0];
    arg1[1] = ((s32 *)&D_80079AC0)[1];
    arg1[2] = D_80079AC0.unk8;
    arg1[3] = D_80079AC0.unkC;
    arg1[4] = D_80079AC0.unk10;
    arg1[5] = D_80079AC0.unk14;
}

s32 func_80015F0C(s32 arg0, s32 arg1)
{
    return D_800799C0[arg0].unk0[arg1];
}

void func_80015F28(s32 arg0, s32 *arg1)
{
    arg1[0] = D_800799E0[arg0].unk0[6];
    arg1[1] = D_800799E0[arg0].unk0[7];
    arg1[2] = D_800799E0[arg0].unk0[8];
}

void func_80015F5C(s32 arg0, s32 *arg1)
{
    arg1[0] = D_80079AC0.unk18;
    arg1[1] = D_80079AC0.unk1C;
    arg1[2] = D_80079AC0.unk20;
}

extern unkD_800799E0 D_80079A14[];

s32 func_80015F84(s32 arg0)
{
    return D_80079A14[arg0].unk0[0];
}

extern u8 D_80079D69;
extern u8 D_80079B93;
extern s32 D_80079AF4;

s32 func_80015FA0(s32 arg0)
{
    s32 ret;

    if (D_80079D69 == 0 || D_80079B93 != 0) {
        return 0;
    }
    if (arg0 != 0) {
        ret = D_80079A14[arg0].unk0[0];
    } else {
        ret = D_80079AF4;
    }
    return ret;
}

void func_80015FFC(s32 arg0, s32 *arg1)
{
    arg1[0] = D_800799E0[arg0].unk0[9];
    arg1[1] = D_800799E0[arg0].unk0[10];
    arg1[2] = D_800799E0[arg0].unk0[11];
    arg1[3] = D_800799E0[arg0].unk0[12];
}

void func_80016038(s32 arg0, s32 *arg1)
{
    arg1[0] = D_80079AC0.unk24;
    arg1[1] = D_80079AC0.unk28;
    arg1[2] = D_80079AC0.unk2C;
    arg1[3] = D_80079AC0.unk30;
}

void func_80016068(s32 arg0, f32 *arg1)
{
    arg1[0] = D_80079AF8[arg0].unk8;
    arg1[1] = D_80079AF8[arg0].unkC;
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core1/1E2D890/func_8001608C.s")
#else
// NONMATCHING: register allocation and instruction order only, plus the
// D_80079B58 access (original builds lui 0x80080000 + lhu -0x64A8; mine emits
// lui/addiu with an R_MIPS_HI16/LO16 reloc) and frame 96 vs 88.
s32 func_800A9CAC(void);
void func_800A9CDC(void);
void func_800D8FA0(s32);
s32 _glrecord_entrypoint_0(void*, s32*);

#define ACCUM(a, k, m) do { if (buttons & (m)) { (a)[k]++; } else { (a)[k] = 0; } } while (0)

void func_8001608C(void)
{
    OSPri pri;
    s32 sp50;
    s32 i;
    s32 j;
    u16 buttons;
    u16 old;
    OSContPad* pad;
    unkD_80079AF8* st;
    s32* e;
    s32* acc;
    u8* bit;

    pri = osGetThreadPri(&D_80079BA8);
    osSetThreadPri(&D_80079BA8, 0);
    D_80079B58.stick_x = D_80079B40[0].stick_x;
    D_80079B58.stick_y = D_80079B40[0].stick_y;
    D_80079B58.button = D_80079B40[0].button;
    if (func_800A9CAC() != 0) {
        if (_glrecord_entrypoint_0(D_80079B40, &sp50) == 0) {
            func_800A9CDC();
        } else {
            func_800D8FA0(sp50);
        }
    }
    rand_f();
    pad = D_80079B40;
    st = D_80079AF8;
    e = D_800799E0[0].unk0;
    bit = D_80079D6C;
    acc = (s32*)&D_80079AC0;
    for (i = 0; i < 4; i++) {
        if (pad->errno & 8) {
            *bit = 0;
        } else {
            *bit = 1;
        }
        buttons = pad->button;
        if ((buttons & 0x20) && (buttons & 0x10)) {
            if (buttons & 0x4000) {
                D_800799C0[i].unk0[0]++;
            } else {
                D_800799C0[i].unk0[0] = 0;
            }
        } else {
            for (j = 0; j < 2; j++) {
                D_800799C0[i].unk0[j] = 0;
            }
        }
        ACCUM(e, 0, 0x8000);
        ACCUM(e, 1, 0x4000);
        ACCUM(e, 2, 0x0002);
        ACCUM(e, 3, 0x0004);
        ACCUM(e, 4, 0x0008);
        ACCUM(e, 5, 0x0001);
        ACCUM(e, 6, 0x2000);
        ACCUM(e, 7, 0x0020);
        ACCUM(e, 8, 0x0010);
        ACCUM(e, 9, 0x0800);
        ACCUM(e, 10, 0x0400);
        ACCUM(e, 11, 0x0200);
        ACCUM(e, 12, 0x0100);
        ACCUM(e, 13, 0x1000);
        if (i == 0) {
            buttons = D_80079B58.button;
            ACCUM(acc, 0, 0x8000);
            ACCUM(acc, 1, 0x4000);
            ACCUM(acc, 2, 0x0002);
            ACCUM(acc, 3, 0x0004);
            ACCUM(acc, 4, 0x0008);
            ACCUM(acc, 5, 0x0001);
            ACCUM(acc, 6, 0x2000);
            ACCUM(acc, 7, 0x0020);
            ACCUM(acc, 8, 0x0010);
            ACCUM(acc, 9, 0x0800);
            ACCUM(acc, 10, 0x0400);
            ACCUM(acc, 11, 0x0200);
            ACCUM(acc, 12, 0x0100);
            ACCUM(acc, 13, 0x1000);
            if ((buttons & 0x20) && (buttons & 0x10)) {
                if (buttons & 0x4000) {
                    D_800799C0[i].unk0[1]++;
                } else {
                    D_800799C0[i].unk0[1] = 0;
                }
            }
            old = D_80079B58.button;
        }
        buttons = pad->button;
        st->unk0 = buttons;
        st->unk2 = old;
        st->unk4 = buttons & ~old;
        st->unk6 = old & ~buttons;
        st->unk8 = func_80015D60(pad->stick_x, 7, 0x3B);
        st->unkC = func_80015D60(pad->stick_y, 7, 0x3D);
        e += 14;
        pad++;
        st++;
        bit++;
    }
    D_80079D69 = 1;
    osSetThreadPri(&D_80079BA8, pri);
}
#endif

void func_800165F0(void) {
    func_80016934(0);
    if (D_80079B90[0].errno == 0) {
        osContGetReadData(D_80079B40);
    }
}

void func_8001662C(void) {
    while (TRUE) {
        osRecvMesg(&D_80079B60, NULL, OS_MESG_BLOCK);
        if (D_80079BA0 == 1) {
            func_800165F0();
        }
        else {
            osSendMesg(&D_80079B78, NULL, OS_MESG_NOBLOCK);
        }
    }
}

// joy_thread_entry
void func_800166DC(UNUSED void* arg0) {
    s32 eeprom_type = osEepromProbe(&D_80079B60);
    func_80016864();
    func_80014DC4();
    //EEPROM Check that causes the no controller error
    if (eeprom_type < EEPROM_TYPE_16K) {
        D_80079B90[0].errno = 8;
    }
    func_8001662C();
}

// joy_init
void func_80016734(void) {
    osCreateMesgQueue(&D_80079B60, &D_80079B38, 1);
    osCreateMesgQueue(&D_80079B78, &D_80079B3C, 1);
    func_8001DCB0(&D_80079BA8, &D_80079D58, THREAD_ID_JOY, func_800166DC, NULL, &D_80079D70[JOY_THREAD_STACK_SIZE / sizeof(u64)], JOY_THREAD_PRI);
    osSetEventMesg(OS_EVENT_SI, &D_80079B60, &D_80079B38);
    osContInit(&D_80079B60, &D_80079D68, D_80079B90);
    osStartThread(&D_80079BA8);
}

u8 controller_getError(void) {
    return D_80079B90[0].errno;
}

u8 func_80016800(s32 arg0) {
    return D_80079D6C[arg0];
}

void func_80016810(void) {
    if (MQ_GET_COUNT(&D_80079F70) == 1) {
        func_80016934(1);
        osStopThread(&D_80079BA8);
        osContStartReadData(&D_80079B60);
        osStartThread(&D_80079BA8);
    }
}

void func_80016864(void) {
    s32 i;
    s32 j;

    for (i = 0; i < 4; i++) {
        D_80079AF8[i].unk0 = 0;
        D_80079AF8[i].unk2 = 0;
        D_80079AF8[i].unk4 = 0;
        D_80079AF8[i].unk6 = 0;
        D_80079AF8[i].unk8 = 0.0f;
        D_80079AF8[i].unkC = 0.0f;
        
        for (j = 0; j < (s32)ARRLEN(D_800799C0[i].unk0); j++) {
            D_800799C0[i].unk0[j] = 0;
        }
        
        for (j = 0; j < ARRLEN(D_800799E0[i].unk0); j++) {
            D_800799E0[i].unk0[j] = 0;
        }
    }
}

void func_8001690C(s32 arg0, s32 arg1) {
    D_800799E0[arg0].unk0[6] = arg1;
}

OSMesgQueue* func_80016928(void) {
    return &D_80079B78;
}

void func_80016934(s32 arg0) {
    s32 temp_a0;

    if (arg0 == 0) {
        func_80016A48();
    } else {
        func_80016A04();
    }
    temp_a0 = __osDisableInt();
    if (arg0 != 0 || MQ_GET_COUNT(&D_80079F70) == 1) {
        D_80079BA0 = arg0;
    }
    __osRestoreInt(temp_a0);
}

OSContPad* func_800169A8(void) {
    return &D_80079B58;
}

void func_800169B4(void) {
    D_8003F5F0 = 1;
    osCreateMesgQueue(&D_80079F70, D_80079F88, ARRLEN(D_80079F88));
    osSendMesg(&D_80079F70, NULL, OS_MESG_NOBLOCK);
}

void func_80016A04(void) {
    if (D_8003F5F0 == 0) {
        func_800169B4();
    }
    osRecvMesg(&D_80079F70, NULL, OS_MESG_BLOCK);
}

void func_80016A48() {
    osSendMesg(&D_80079F70, NULL, OS_MESG_NOBLOCK);
}

f32 sqrtf(f32);

s32 func_80016A74(s32 arg0, f32 *arg1)
{
    f32 sp20[2];
    f32 mag;
    f32 sp18;

    sp18 = -1.0f;
    func_80016068(arg0, sp20);
    mag = sqrtf(sp20[0] * sp20[0] + sp20[1] * sp20[1]);
    if (mag != 0.0f) {
        sp18 = func_80013B70(sp20[1], sp20[0], mag);
    }
    if (arg1 != NULL) {
        if (1.0f < mag) {
            *arg1 = 1.0f;
        } else {
            *arg1 = mag;
        }
    }
    return sp18;
}

s32 func_80016B30(s32 arg0, s32 arg1)
{
    return D_800799E0[arg0].unk0[arg1];
}

extern unkD_800799E0 D_800799F8[];

s32 func_80016B54(s32 arg0, s32 arg1)
{
    return D_800799F8[arg0].unk0[arg1];
}

extern unkD_800799E0 D_80079A04[];

s32 func_80016B78(s32 arg0, s32 arg1)
{
    return D_80079A04[arg0].unk0[arg1];
}

s32 func_80016B9C(s32 arg0, u16 arg1)
{
    return D_80079AF8[arg0].unk0 & arg1;
}

extern unkD_80079AF8 D_80079AFC[];

s32 func_80016BBC(s32 arg0, u16 arg1)
{
    return D_80079AFC[arg0].unk0 & arg1;
}

void func_80016BDC(s32 arg0)
{
    osContSetCh(arg0);
}
