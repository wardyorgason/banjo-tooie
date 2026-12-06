#include "types.h"
#include "gfx.h"
#include "core1/1E2C940.h"

extern s32 D_80078F88;
extern s32 D_8007913C;
extern OSMesgQueue D_80079010;

extern s32 D_8003F5D0;
extern OSMesgQueue D_80078FD0;
extern OSMesgQueue D_80079030;
extern volatile s32 D_80079138;

extern void *heap_alloc_sided(s32, s32);
extern s32 D_80078F70[];

/* --- unit ds2: data and helpers --- */
extern OSViMode D_8003F4E0;
extern OSViMode D_8003F530;
extern OSViMode *D_80078F68;
extern OSMesg D_80078FE8[];
extern OSMesg D_80079028[];
extern OSMesg D_80079048[];
extern s32 D_80079700;
extern s32 D_80079704;
extern OSThread D_80079140;
extern __OSThreadOddFpStorage D_800792F0;

void func_800151BC(s32);
void func_8001546C(void *);
void func_8001DCB0(OSThread* t, __OSThreadOddFpStorage* fp_storage, s32 id, void (*entry)(void*), void* arg, void* sp, OSPri p);
void func_80014A54(void);
s32 func_8001E7C0(void);
void func_8001E5DC(s32);
void func_80013500(s32);
void func_80013488(void);
void func_800134C4(void);
s32 func_80013474(void);
s32 func_80081D28(void);
s32 func_80015828(void);
void func_80015860(s32);

typedef struct {
    s32 unk0;
    s16 unk4;
    s16 unk6;
    s16 unk8;
    s16 unkA;
} ViWindow;

typedef struct {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
    s16 unk8;
    s16 unkA;
    s16 unkC;
    s16 unkE;
} TexCoord16;

s32 func_80014E10(s32 arg0, s32 arg1) {
    s32 alloc;
    s32 ret;

    alloc = (s32)heap_alloc_sided(arg1 + 0x40, 1);
    D_80078F70[arg0] = alloc;
    ret = alloc;
    if (alloc & 0x3F) {
        do {
            ret++;
        } while (ret & 0x3F);
    }
    return ret;
}

extern s32 D_80078F80;
extern s32 D_80078F84;

s32 func_80014F38(void);

void func_80014E6C(void) {
    D_80078F80 = func_80014E10(0, 0x21D80);
    D_80078F84 = func_80014E10(1, 0x21D80);
    D_80078F88 = func_80014E10(2, 0x10EC0);
}


// get_framebuffer_size_bytes
u32 func_80014EC8() {
    return FRAMEBUFFER_SIZE_BYTES;
}

s32 func_80014ED4(void) {
    return (&D_80078F80)[func_80014F38()];
}

extern s16 D_80078F62;

s16 func_80014F58(void);

s32 func_80014F00(void) {
    return (&D_80078F80)[func_80014F58() ^ D_80078F62];
}

extern s16 D_80078F60;

s32 func_80014F38(void) {
    return D_80078F60 ^ 1;
}


extern s16 D_80078F64;

s16 func_80014F4C(void) {
    return D_80078F64;
}


extern s16 D_80078F60;

s16 func_80014F58(void) {
    return D_80078F60;
}


typedef struct {
    OSMesgQueue* queue;
    OSMesg mesg;
} ViEventHandler;

extern ViEventHandler D_80078F90[8];

// register_vi_handler
void func_80014F64(OSMesgQueue* queue, OSMesg mesg) {
    s32 i;
    for (i = 0; i < ARRLEN(D_80078F90); i++) {
        if (D_80078F90[i].queue == NULL) {
            D_80078F90[i].queue = queue;
            D_80078F90[i].mesg = mesg;
            return;
        }
    }
}

void func_80015178(s32);

void func_80014FE8(void) {
    s32 i;

    osCreateViManager(0xFE);
    switch (osTvType) {
    case OS_TV_PAL:
    case OS_TV_NTSC:
        D_80078F68 = &D_8003F4E0;
        break;
    case OS_TV_MPAL:
        D_80078F68 = &D_8003F530;
        break;
    }
    osViSetMode(D_80078F68);
    osViBlack(1);
    D_80079700 = 1;
    osViSetSpecialFeatures(0x40);
    osViSetSpecialFeatures(0x02);
    osViSetSpecialFeatures(0x20);
    osCreateMesgQueue(&D_80078FD0, D_80078FE8, 10);
    osCreateMesgQueue(&D_80079010, D_80079028, 1);
    osCreateMesgQueue(&D_80079030, D_80079048, 0x3C);
    osViSetEvent(&D_80078FD0, NULL, 1);
    D_80078F60 = 0;
    D_80078F64 = 1;
    for (i = 0; i < 8; i++) {
        D_80078F90[i].queue = NULL;
    }
    D_80079138 = 0;
    func_80015178(2);
    func_8001DCB0(&D_80079140, &D_800792F0, 0, func_8001546C, NULL, &D_80079700, 0x50);
    osStartThread(&D_80079140);
}

void func_80015178(s32 arg0) {
    D_8007913C = arg0;
}


s32 func_80015184()
{
    return D_8007913C;
}

void func_80015190(void) 
{
    osSendMesg(&D_80079010, NULL, 0);
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core1/1E2C940/func_800151BC.s")
#else
// NONMATCHING: compiler caches &D_80079704 in s2 (frame 40 vs 32), otherwise identical
void func_800151BC(s32 arg0) {
    void *cur;

    osSetThreadPri(NULL, 0x7F);
    func_80013500(0x23);
    func_80013488();
    if (arg0 != 0) {
        osRecvMesg(&D_80079010, NULL, OS_MESG_BLOCK);
    }
    while (D_80079138 < func_80015184() - D_80079704) {
        osRecvMesg(&D_80079030, NULL, OS_MESG_BLOCK);
    }
    while (D_80079030.validCount != 0) {
        osRecvMesg(&D_80079030, NULL, OS_MESG_NOBLOCK);
    }
    if (D_80078F62 == 0) {
        if (D_80079700 != 0) {
            D_80079700--;
            if (D_80079700 == 0) {
                osViBlack(0);
            }
        }
        D_80078F60 = func_80014F38();
        osViSwapBuffer((&D_80078F80)[D_80078F60]);
        D_80079704 = 0;
        if (!(osDpGetStatus() & 2)) {
            cur = osViGetCurrentFramebuffer();
            while (osViGetNextFramebuffer() != cur) {
                osRecvMesg(&D_80079030, NULL, OS_MESG_BLOCK);
                D_80079704++;
                if (osDpGetStatus() & 2) {
                    break;
                }
                cur = osViGetCurrentFramebuffer();
            }
        }
    } else {
        D_80078F62 = 0;
    }
    D_80078F64 = D_80079138;
    D_80079138 = 0;
    func_800134C4();
    osSetThreadPri(NULL, 0x14);
    while (func_80013474() == 0 && func_80081D28() != 0) {
        osYieldThread();
    }
    func_80013500(0x0A);
}
#endif

void func_80015410()
{
    func_800151BC(0x1);
}

void func_80015430(s32 arg0) {
    D_80078F60 = arg0;
    osViSwapBuffer((&D_80078F80)[D_80078F60]);
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core1/1E2C940/func_8001546C.s")
#else
// NONMATCHING: registers/frame size/instruction order only (s1 vs s4 base, 80 vs 88 frame)
void func_8001546C(void *arg0) {
    OSMesg msg;
    ViEventHandler *p;
    ViEventHandler *end;
    s32 lim;

    end = (ViEventHandler *)&D_80078FD0;
    lim = 0x258;
    for (;;) {
        osRecvMesg(&D_80078FD0, &msg, OS_MESG_BLOCK);
        func_80014A54();
        D_80079138++;
        if ((u32)(D_80079138 ^ lim) < 1) {
            if ((u32)func_8001E7C0() < 1) {
                if (D_8003F5D0 != 0) {
                    func_8001E5DC(2);
                    D_8003F5D0 = 0;
                }
            }
        }
        osSendMesg(&D_80079030, NULL, OS_MESG_NOBLOCK);
        p = D_80078F90;
        do {
            if (p->queue != NULL) {
                osSendMesg(p->queue, p->mesg, OS_MESG_NOBLOCK);
            }
            p++;
        } while (p != end);
    }
}
#endif

void func_8001559C(s32 arg0) {
    osViBlack(arg0);
}

void func_800155BC(void) {
    void *p;

    p = (void *)D_80078F80;
    if (p) {
        aligned8_memset(p, 0x10001, 0x21D80);
        osWritebackDCache((void *)D_80078F80, 0x21D80);
    }
    p = (void *)D_80078F84;
    if (p) {
        aligned8_memset(p, 0x10001, 0x21D80);
        osWritebackDCache((void *)D_80078F84, 0x21D80);
    }
    p = (void *)D_80078F88;
    if (p) {
        aligned8_memset(p, 0x10001, 0x10EC0);
        osWritebackDCache((void *)D_80078F88, 0x10EC0);
    }
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core1/1E2C940/func_80015670.s")
#else
// NONMATCHING: frame 40 vs 48, pointer registers spilled vs re-materialised, lui/ori mask split
typedef struct {
    u8 pad0[0x1C];
    s16 unk1C;
    s16 unk1E;
    u8 pad20[0x10];
    s16 unk30;
    s16 unk32;
    u8 pad34[0x10];
    s32 unk44;
} UnkGfx156;

extern u32 osSetIntMask(u32);

void func_80015670(s32 arg0, s32 arg1) {
    UnkGfx156 *p;
    s32 x;
    s32 y;
    u32 mask;

    p = (UnkGfx156 *)D_80078F68;
    x = arg0;
    if (x < -0x20) {
        x = -0x20;
    } else if (x >= 0x21) {
        x = 0x20;
    }
    y = arg1;
    if (y < -0x28) {
        y = -0x28;
    } else if (y >= 0x19) {
        y = 0x18;
    }
    mask = osSetIntMask(0x80401);
    p->unk1C = x + 0x80;
    p->unk1E = x + 0x2E0;
    p->unk30 = y + 0x30;
    p->unk32 = y + 0x1F4;
    p->unk44 = *(s32 *)&p->unk30;
    osSetIntMask(mask);
}
#endif

s32 func_8001575C()
{
    return D_80078F88;
}

extern s16 D_80078F62;

void func_80015768(void) {
    D_80078F62 = 1;
}

void wait_one_frame(void) {
    while (osViGetCurrentLine() < 5) {
    }
    while (osViGetCurrentLine() > 5) { 
    }
}

void set_widescreen(s32 enabled) {
    widescreen_enabled = enabled;
}

typedef struct {
    u32 w0;
    u32 w1;
    u32 w2;
    u32 w3;
} Unk16;

extern Unk16 D_800797B8[];

void func_800157EC(s32 *arg0, Gfx **arg1) {
    Gfx *gfx;

    gfx = *arg1;
    (*arg1)++;
    gfx->words.w0 = 0xDC080008;
    gfx->words.w1 = 0x80000000 + (s32)(&D_800797B8[*arg0]);
}

extern s16 D_80079778[];

s32 func_80015828(void) {
    s32 i;

    for (i = 0; i < 0x20; i++) {
        if (D_80079778[i] == 0) {
            break;
        }
    }
    D_80079778[i] = -1;
    return i;
}

extern s16 D_80079778[];

void func_80015860(s32 arg0) {
    D_80079778[arg0] = 1;
}

extern s16 D_8003F5E0;

void func_80015878(void) {
    s32 i;

    for (i = 0; i < 0x20; i++) {
        if (D_80079778[i] > 0) {
            D_80079778[i] = 0;
        }
    }
    D_8003F5E0 = -1;
}

typedef struct {
    s32 unk0;
    s32 unk4;
    s32 unk8;
} Unk12;

extern Unk12 D_80079718[];

extern s8 D_80079710[];

void func_800158E4(Unk12 *arg0) {
    func_80015860(arg0->unk0);
    D_80079710[arg0 - D_80079718] = 0;
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core1/1E2C940/func_8001592C.s")
#else
// NONMATCHING: frame 48 vs 40 (slots) and store scheduling only
s32 func_8001592C(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    s32 i;
    s32 idx;
    TexCoord16 *coords;
    ViWindow *entry;
    u8 *p;

    p = (u8 *)D_80079710;
    for (i = 0; i < 8; i++, p++) {
        if (*p == 0) {
            break;
        }
    }
    *p = 1;
    idx = func_80015828();
    entry = (ViWindow *)&D_80079718[i];
    entry->unk0 = idx;
    entry->unk4 = arg0;
    entry->unk6 = arg1;
    entry->unk8 = arg2;
    entry->unkA = arg3;
    coords = (TexCoord16 *)&D_800797B8[idx];
    coords->unk0 = arg2 * 2;
    coords->unk2 = arg3 * 2;
    coords->unk4 = 0x1FF;
    coords->unk6 = 0;
    coords->unk8 = (s32)(((f32)arg0 + (f32)arg2 * 0.5f) * 4.0f);
    coords->unkA = (s32)(((f32)arg1 + (f32)arg3 * 0.5f) * 4.0f);
    coords->unkC = 0x1FF;
    coords->unkE = 0;
    osWritebackDCache(coords, 0x200);
    return (s32)entry;
}
#endif

void func_80015A70(s32 *arg0, f32 arg1, f32 arg2, f32 arg3, f32 arg4) {
    s32 idx;
    TexCoord16 *coords;

    func_80015860(*arg0);
    idx = func_80015828();
    *arg0 = idx;
    coords = (TexCoord16 *)&D_800797B8[idx];
    coords->unk0 = (s32)(arg1 * 4.0f);
    coords->unk2 = (s32)(arg2 * 4.0f);
    coords->unk4 = 0x1FF;
    coords->unk6 = 0;
    coords->unk8 = (s32)(arg3 * 4.0f);
    coords->unkA = (s32)(arg4 * 4.0f);
    coords->unkC = 0x1FF;
    coords->unkE = 0;
    osWritebackDCache(coords, 0x200);
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core1/1E2C940/func_80015B34.s")
#else
// NONMATCHING: register numbers and store scheduling (original recomputes writeback address instead of reusing coords)
void func_80015B34(ViWindow *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4) {
    s32 idx;
    s32 x1;
    s32 y1;
    TexCoord16 *coords;

    func_80015860(arg0->unk0);
    idx = func_80015828();
    arg0->unk0 = idx;
    x1 = arg1 + arg3;
    y1 = arg2 + arg4;
    if (arg1 < 0) {
        arg1 = 0;
    } else if (arg1 >= 0x131) {
        arg1 = 0x130;
    }
    if (arg2 < 0) {
        arg2 = 0;
    } else if (arg2 >= 0xE5) {
        arg2 = 0xE4;
    }
    if (x1 < 0) {
        x1 = 0;
    } else if (x1 >= 0x131) {
        x1 = 0x130;
    }
    if (y1 < 0) {
        y1 = 0;
    } else if (y1 >= 0xE5) {
        y1 = 0xE4;
    }
    arg0->unk8 = x1 - arg1;
    arg0->unkA = y1 - arg2;
    arg0->unk4 = arg1;
    arg0->unk6 = arg2;
    coords = (TexCoord16 *)&D_800797B8[idx];
    coords->unk0 = (x1 - arg1) * 2;
    coords->unk2 = (y1 - arg2) * 2;
    coords->unk4 = 0x1FF;
    coords->unk6 = 0;
    coords->unk8 = (s32)(((f32)arg1 + (f32)(x1 - arg1) * 0.5f) * 4.0f);
    coords->unkA = (s32)(((f32)arg2 + (f32)(y1 - arg2) * 0.5f) * 4.0f);
    coords->unkC = 0x1FF;
    coords->unkE = 0;
    osWritebackDCache(coords, 0x200);
}
#endif

void func_80015CC0(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4) {
    *(s32 *)arg1 = *(s16 *)(arg0 + 4);
    *(s32 *)arg2 = *(s16 *)(arg0 + 6);
    *(s32 *)arg3 = *(s16 *)(arg0 + 8);
    *(s32 *)arg4 = *(s16 *)(arg0 + 0xA);
}

extern void func_800CA510(void *, f32);

void func_80015CE8(s32 arg0, s32 arg1) {
    func_800CA510((void *)arg1, func_80015D14(arg0));
}

extern f32 D_80041710;

f32 func_80015D14(s32 arg0) {
    f32 r = *(s16 *)(arg0 + 8) / (f32)*(s16 *)(arg0 + 0xA);

    if (widescreen_enabled) {
        r *= D_80041710;
    }
    return r;
}
