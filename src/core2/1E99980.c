#include <ultra64.h>
#include "gfx.h"
#include "core2/1E99980.h"

extern s32 D_801288B0;
extern s32 D_80128AF4;
extern void* D_80128AF0;
extern s16 D_80128A12;
extern struct {
    u32 pad0_31 : 18;
    u32 unk0_13 : 1;
    u32 pad0_12 : 1;
    u32 unk0_11 : 1;
    u32 unk0_10 : 1;
    u32 pad0_9 : 10;
} D_80128A0C;

typedef struct {
    /* 0x000 */ u8 pad0[0x118];
    /* 0x118 */ s16 unk118[2];
    /* 0x11C */ u8 unk11C_6 : 2;
    /* 0x11C */ u8 pad11C_0 : 6;
    /* 0x11D */ u8 unk11D_6 : 2;
    /* 0x11D */ u8 pad11D_0 : 6;
    /* 0x11E */ u8 pad11E[0x3E];
    /* 0x15C */ u8 unk15C;
    /* 0x15D */ u8 pad15D;
    /* 0x15E */ u8 unk15E_7 : 1;
    /* 0x15E */ u8 unk15E_6 : 1;
    /* 0x15E */ u8 unk15E_5 : 1;
    /* 0x15E */ u8 unk15E_4 : 1;
    /* 0x15E */ u8 unk15E_3 : 1;
    /* 0x15E */ u8 unk15E_0 : 3;
    /* 0x15F */ u8 pad15F[7];
    /* 0x166 */ s8 unk166;
    /* 0x167 */ u8 pad167;
    /* 0x168 */ Unk80132ED0 *unk168;
    /* 0x16C */ s32 unk16C;
    /* 0x170 */ u8 pad170[0x10];
    /* 0x180 */ u8 unk180;
} Unk801288B0_A;

typedef struct {
    u8 pad0[0x118];
    s16 unk118[2];
    u8 pad11C[0x42];
    u16 unk15E_15 : 1;
    u16 pad15E_0 : 15;
} Unk801288B0_B;

void _gcdialogcamera_entrypoint_10(s32 *, s32, s32);
void *_gcnewpause_entrypoint_0(s32);
void _gcnewpause_entrypoint_1(void *);
void func_800EA34C(s32);
void _gcdialogexec_entrypoint_6(s32 *, s32);
void _gcdialogexec_entrypoint_7(s32 *);
s32 _gcnewpause_entrypoint_2(void *);
void func_800FECB8(u32);
void *func_8001A0A8(void);
s32 func_80014F00();
void func_800C0BC0(Gfx **gfx, void *destination, void *source);
extern s32 D_80128B00;
extern Unk80132ED0 *D_80128A18;

#define D_801288B0_A ((Unk801288B0_A *)&D_801288B0)

typedef struct {
    /* 0x000 */ u8 pad0[0x120];
    /* 0x120 */ void *unk120[2];
    /* 0x128 */ u8 pad128[4];
    /* 0x12C */ void *unk12C;
} Unk801288B0_C;

#define D_801288B0_C ((Unk801288B0_C *)&D_801288B0)

extern u8 D_80128A30;
s32 _gcdialogexec_entrypoint_3(s32 *, s32, s32, s32, s32, s32);
void _gczoombox_entrypoint_2(void *, s32);
void func_800D6E54(s32);
void func_800FFD10(s32);

typedef struct {
    /* 0x000 */ u8 pad0[0x120];
    /* 0x120 */ void *unk120;
    /* 0x124 */ void *unk124;
    /* 0x128 */ s16 unk128;
    /* 0x12A */ s16 unk12A;
    /* 0x12C */ u8 pad12C[0x30];
    /* 0x15C */ u32 pad15C_31 : 19;
    /* 0x15C */ u32 unk15C_12 : 1;
    /* 0x15C */ u32 pad15C_11 : 12;
    /* 0x160 */ u8 pad160[6];
    /* 0x166 */ s8 unk166;
} Unk801288B0_D;

#define D_801288B0_D ((Unk801288B0_D *)&D_801288B0)

typedef struct {
    /* 0x000 */ u8 pad0[0x104];
    /* 0x104 */ void *unk104[2];
    /* 0x10C */ u8 pad10C[0x14];
    /* 0x120 */ void *unk120[2];
    /* 0x128 */ u8 pad128[4];
    /* 0x12C */ void *unk12C;
} Unk801288B0_E;

#define D_801288B0_E ((Unk801288B0_E *)&D_801288B0)

/* prototypes for this unit */
void _gcdialogexec_entrypoint_1(s32 *);
void _gcdialogexec_entrypoint_10(s32 *);
void _gczoombox_entrypoint_4(void *);
void _gczoombox_entrypoint_38(void *, s16);
void _gcnewpause_entrypoint_3(Gfx **, void *);
s32 _gcstatusDll_entrypoint_11(void);
s16 func_800A8184();
s16 func_800A8178(void);
s32 func_800A819C();
void func_800C1044(s32);
void func_800C0F8C(Gfx **);
void func_800C0FD8(Gfx **);
void *func_800C7150(void *);
void func_800D58CC(void);
s32 func_800C95D4();
s32 func_800C9510();
s32 func_800D3948();
u32 character_getActiveIndex(void);
s32 func_800F6438(u32);
s32 func_800DB9B0(void);
s32 func_800F6774(u32);
s32 func_80015FA0(s32);
s32 flag_getValue(s32);
extern s32 D_8011A7D0;
extern s8 D_8011A7C0[];
extern u8 D_8012762C;
extern void *D_801289DC;
extern u8 D_80128A11;

s32 func_800C0090(Unk80132ED0 *arg0, s32 arg1) {
    s32 ret;

    if (arg1 == -1) {
        ret = 0;
    } else {
        ret = arg1 == arg0->unk12_1;
    }
    return ret;
}

void func_800C00BC()
{
    _gcdialogDll_entrypoint_0(&D_801288B0);
}

void func_800C00E0(void) {
    if (func_800C0638()) {
        func_800FECB8(0);
    }
    func_800C0658();
    _gcdialogexec_entrypoint_7(&D_801288B0);
    D_801288B0_A->unk15C = 0;
    D_801288B0_A->unk180 = 0;
}

void func_800C0130(s32 arg0) {
    s32 i;

    for (i = 0; i < 2; i++) {
        if (D_801288B0_C->unk120[i] != NULL) {
            _gczoombox_entrypoint_2(D_801288B0_C->unk120[i], arg0);
        }
    }
    if (D_801288B0_C->unk12C != NULL) {
        _gczoombox_entrypoint_2(D_801288B0_C->unk12C, arg0);
    }
}

void func_800C01A8(s16 arg0, s32 arg1) {
    _gcdialogcamera_entrypoint_10(&D_801288B0, arg0, arg1);
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core2/1E99980/func_800C01D8.s")
#else
// NONMATCHING: only the sw ra,20(sp) scheduling (before vs after lui a0)
void _gcdialogexec_entrypoint_5();
void func_800C01D8(s32 arg0, s32 arg1) {
    _gcdialogexec_entrypoint_5(&D_801288B0, arg0, arg1);
}
#endif

Unk80132ED0 *func_800C0208(void) {
    if (D_801288B0_A->unk168 == NULL) {
        return NULL;
    }
    if (func_800C0090(D_801288B0_A->unk168, D_801288B0_A->unk16C)) {
        return D_80128A18;
    }
    return NULL;
}

s16 func_800C0258(void) {
    Unk801288B0_B *d = (Unk801288B0_B *)&D_801288B0;

    return d->unk118[d->unk15E_15] + 0xC;
}

void func_800C0284(void) {
    s32 i;

    if (*(u8 *)&D_80128A0C != 0) {
        _gcdialogexec_entrypoint_10(&D_801288B0);
    }
    for (i = 0; i < 2; i++) {
        if (D_801288B0_C->unk120[i] != NULL) {
            _gczoombox_entrypoint_4(D_801288B0_C->unk120[i]);
        }
    }
    if (D_801289DC != NULL) {
        _gczoombox_entrypoint_4(D_801289DC);
    }
}

void func_800C0308(void) {
    s32 delta;

    if (D_801288B0_D->unk15C_12) {
        D_801288B0_D->unk166++;
        delta = D_8011A7C0[D_801288B0_D->unk166];
        if (D_801288B0_D->unk120 != NULL) {
            D_801288B0_D->unk128 -= delta;
            _gczoombox_entrypoint_38(D_801288B0_D->unk120, D_801288B0_D->unk128);
        }
        if (D_801288B0_D->unk124 != NULL) {
            D_801288B0_D->unk12A += delta;
            _gczoombox_entrypoint_38(D_801288B0_D->unk124, D_801288B0_D->unk12A);
        }
        if (D_801288B0_D->unk166 == 12) {
            D_801288B0_A->unk15E_5 = 0;
        }
    } else {
        D_801288B0_D->unk166--;
        delta = D_8011A7C0[D_801288B0_D->unk166];
        if (D_801288B0_D->unk120 != NULL) {
            D_801288B0_D->unk128 += delta;
            _gczoombox_entrypoint_38(D_801288B0_D->unk120, D_801288B0_D->unk128);
        }
        if (D_801288B0_D->unk124 != NULL) {
            D_801288B0_D->unk12A -= delta;
            _gczoombox_entrypoint_38(D_801288B0_D->unk124, D_801288B0_D->unk12A);
        }
        if (D_801288B0_D->unk166 == 0) {
            D_801288B0_A->unk15E_5 = 0;
        }
    }
}

typedef struct {
    u8 hi : 4;
    u8 lo : 4;
} Nib8;

void func_800C0438(void) {
    if (D_80128A0C.unk0_13) {
        func_800C0308();
    }
    if (func_800A819C() == 0) {
        return;
    }
    if (D_80128A0C.unk0_13) {
        return;
    }
    if (!func_800C0638() && ((Nib8 *)&D_80128A11)->hi > 0) {
        _gcdialogexec_entrypoint_1(&D_801288B0);
    } else {
        func_800C0284();
    }
}

s32 func_800C04C8(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4) {
    s32 ret;

    if (D_80128A30) {
        ret = _gcdialogexec_entrypoint_3(&D_801288B0, arg0, arg1, arg2, arg3, arg4);
    } else {
        ret = 0;
    }
    return ret;
}

u32 func_800C0534(u32 arg0, u32 arg1, f32 *arg2, Unk80132ED0 *arg3, s32 arg4, s32 arg5, s32 arg6, s32 arg7) {
    s32 ret;

    if (D_80128A30) {
        ret = _gcdialogexec_entrypoint_0(&D_801288B0, arg0, arg1, arg2, arg3, arg4, arg5, arg6, (s16)arg7);
    } else {
        ret = 0;
    }
    return ret;
}

s32 func_800C05B8(s32 arg0, s32 arg1, f32 *arg2, Unk80132ED0 *arg3, s32 arg4, s32 arg5, s32 arg6) {
    s32 ret;

    if (D_80128A30) {
        ret = _gcdialogexec_entrypoint_0(&D_801288B0, arg0, arg1, arg2, arg3, arg4, arg5, 0, (s16)arg6);
    } else {
        ret = 0;
    }
    return ret;
}

s32 func_800C0638(void) {
    return D_80128A12 != -1;
}

s32 func_800C064C(void) {
    return D_80128A12;
}

void func_800C0658()
{
    _gcdialogexec_entrypoint_2(&D_801288B0);
}

s32 func_800C067C(s32 arg0) {
    if (func_800C064C() != arg0) {
        return 0;
    }
    _gcdialogexec_entrypoint_6(&D_801288B0, 6);
    return 1;
}

void func_800C06C4(void) {
    if (func_800C0638()) {
        D_801288B0_A->unk15E_5 = 1;
        D_801288B0_A->unk15E_4 = 0;
        D_801288B0_A->unk166++;
    }
}

void func_800C0710(void) {
    if (func_800C0638()) {
        D_801288B0_A->unk15E_5 = 1;
        D_801288B0_A->unk15E_4 = 1;
        D_801288B0_A->unk166--;
    }
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core2/1E99980/func_800C075C.s")
#else
// NONMATCHING: register/frame/scheduling only (frame 32 vs 40, beqz vs beqzl, 0x12C base reloaded)
void func_800C075C(void) {
    Unk801288B0_E *p = D_801288B0_E;
    s32 i;

    for (i = 0; i < 2; i++) {
        if (p->unk120[i] != NULL) {
            p->unk120[i] = func_800C7150(p->unk120[i]);
        }
        if (p->unk12C != NULL) {
            p->unk12C = func_800C7150(p->unk12C);
        }
        if (p->unk104[i] != NULL) {
            p->unk104[i] = defrag(p->unk104[i]);
        }
    }
}
#endif

s32 func_800C07F4(void) {
    return D_80128A0C.unk0_10;
}

void func_800C0808()
{
    _gcdialogexec_entrypoint_8(&D_801288B0);
}

void func_800C082C(s32 arg0) {
    ((Unk801288B0_A *)&D_801288B0)->unk15E_3 = arg0;
}

void func_800C0850(void) {
    D_801288B0_A->unk11C_6 = 0;
    D_801288B0_A->unk11D_6 = 0;
    _gcdialogexec_entrypoint_6(&D_801288B0, 6);
}

void _gcdialogexec_entrypoint_9(s32*, s32, s32);
void func_800C0890(s32 arg0, s32 arg1) {
    _gcdialogexec_entrypoint_9(&D_801288B0, arg0, arg1);
}

void func_800C08C0(void) {
    if (D_80128AF0 != 0) {
        D_80128AF0 = defrag(D_80128AF0);
    }
}

void func_800C08F8(void) {
    D_80128AF0 = _gcnewpause_entrypoint_0(D_80128AF4);
}

void func_800C0920(void) {
    _gcnewpause_entrypoint_1(D_80128AF0);
    D_80128AF0 = NULL;
}

s32 func_800C0948(void) {
    s32 ret;

    if (D_80128AF0 != NULL) {
        ret = _gcnewpause_entrypoint_2(D_80128AF0);
    } else {
        ret = 0;
    }
    return ret;
}

void func_800C0984(Gfx **arg0) {
    if (func_800A8184() != 4) {
        if (D_8011A7D0 == 0) {
            func_800C1044((s32)arg0);
        }
        D_8011A7D0 = 1;
        return;
    }
    if (func_800A8178() != 0) {
        return;
    }
    if (D_8011A7D0 != 0) {
        func_800D58CC();
        func_800C0F8C(arg0);
        D_8011A7D0 = 0;
    } else {
        func_800C0FD8(arg0);
    }
    if (D_80128AF0 != NULL) {
        _gcnewpause_entrypoint_3(arg0, D_80128AF0);
    }
}

void func_800C0A2C(void) {
}

s32 func_800C0A34(void) {
    s32 var_s1;
    s32 var_s0;
    s32 var_s2;

    var_s1 = D_8012762C && func_800C95D4() && !func_800C9510() && !func_800C0638();
    var_s0 = var_s1;
    if (func_800D3948() == 0) {
        var_s2 = character_getActiveIndex();
        var_s1 = func_800F6438(var_s2) && !func_800DB9B0();
        var_s0 = var_s0 & var_s1;
        if (var_s0 != 0 && func_800F6774(var_s2) != 0 && func_80015FA0(0) == 1) {
            D_80128AF4 = 0;
            return 1;
        }
    } else if (var_s1 != 0) {
        var_s2 = _gcstatusDll_entrypoint_11();
        var_s1 = flag_getValue(0x6B6) && !flag_getValue(0x6E3);
        for (var_s0 = 0; var_s0 < var_s2; var_s0++) {
            if (func_80015FA0(var_s0) == 1) {
                if (var_s1 != 0 || (func_800F6438(var_s0) != 0 && func_800F6774(var_s0) != 0)) {
                    D_80128AF4 = var_s0;
                    return 1;
                }
            }
        }
    }
    return 0;
}

s32 func_800C0BB4()
{
    return D_80128AF4;
}

// Probably a file split here based on bk decomp and bss (D_80128AF4)

extern Gfx D_8011A7E0[];
extern Gfx D_8011A840[];

#define ROUND_UP_DIVIDE(x, y) (((x) + (y) - 1) / (y))

#ifdef NONMATCHING
// NONMATCHING: instruction scheduling only (cur_gfx++ addiu placement, ori/andi interleaving)
// Scratch: https://decomp.me/scratch/iFD8T
// Much higher percent scratch with expanded macros: https://decomp.me/scratch/cyGKA

// copy_framebuffer
void func_800C0BC0(Gfx** gfx, void* destination, void* source) {
    s32 row;
    s32 col;
    Gfx* cur_gfx = *gfx;
    
    gSPDisplayList(cur_gfx++, OS_K0_TO_PHYSICAL(D_8011A7E0));
    gDPSetColorImage(cur_gfx++, G_IM_FMT_RGBA, G_IM_SIZ_16b, SCREEN_WIDTH, OS_K0_TO_PHYSICAL(destination));
    
    for (row = 0; row < ROUND_UP_DIVIDE(SCREEN_HEIGHT, 32); row++) {
        for (col = 0; col < ROUND_UP_DIVIDE(SCREEN_WIDTH, 32); col++) {
            gDPLoadTextureTile(cur_gfx++, osVirtualToPhysical(source), G_IM_FMT_RGBA, G_IM_SIZ_16b, SCREEN_WIDTH, SCREEN_HEIGHT,
                (col * 32), (row * 32), ((col + 1) * 32 - 1), ((row + 1) * 32 - 1), 0,
                G_TX_NOMIRROR | G_TX_CLAMP, G_TX_NOMIRROR | G_TX_CLAMP, G_TX_NOMASK, G_TX_NOMASK, G_TX_NOLOD, G_TX_NOLOD);
            gSPScisTextureRectangle(cur_gfx++,
                (col * 32) * 4, (row * 32) * 4,
                ((col + 1) * 32) * 4, ((row + 1) * 32) * 4,
                0,
                (col * 32) << 5, (row * 32) << 5,
                1 << 10, 1 << 10);
        }
    }
    
    gSPDisplayList(cur_gfx++, OS_K0_TO_PHYSICAL(D_8011A840));
    gDPSetColorImage(cur_gfx++, G_IM_FMT_RGBA, G_IM_SIZ_16b, SCREEN_WIDTH, OS_K0_TO_PHYSICAL(func_80014F00()));
    
    *gfx = cur_gfx;
}
#else
#pragma GLOBAL_ASM("asm/nonmatchings/core2/1E99980/func_800C0BC0.s")
#endif

void func_800C0F8C(Gfx **arg0) {
    func_800EA34C(0);
    D_80128B00 = 2;
    func_800C0BC0(arg0, func_8001A0A8(), (void *)func_80014F00());
}

void func_800C0FD8(Gfx **arg0) {
    if (D_80128B00 == 0) {
        func_800D6E54(2);
        func_800FFD10(2);
    } else {
        D_80128B00--;
    }
    func_800C0BC0(arg0, (void *)func_80014F00(), func_8001A0A8());
}

void func_800C1044(s32 arg0) {
    func_800EA34C(1);
}
