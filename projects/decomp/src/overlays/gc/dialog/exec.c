#include "common.h"

typedef struct {
    /* 0x000 */ u8 pad0[0x118];
    /* 0x118 */ s16 unk118[2];
    /* 0x11C */ u8 unk11C_6 : 2;
    /* 0x11C */ u8 pad11C_0 : 6;
    /* 0x11D */ u8 unk11D_6 : 2;
    /* 0x11D */ u8 pad11D_0 : 6;
    /* 0x11E */ u8 pad11E[2];
    /* 0x120 */ s32 unk120[2];
    /* 0x128 */ s32 unk128;
    /* 0x12C */ s32 unk12C;
    /* 0x130 */ u8 pad130[0x2A];
    /* 0x15A */ s16 unk15A;
    /* 0x15C */ u8 pad15C;
    /* 0x15D */ u8 unk15D;
    /* 0x15E */ u8 unk15E_7 : 1;
    /* 0x15E */ u8 unk15E_6 : 1;
    /* 0x15E */ u8 unk15E_5 : 1;
    /* 0x15E */ u8 unk15E_4 : 1;
    /* 0x15E */ u8 unk15E_3 : 1;
    /* 0x15E */ u8 unk15E_0 : 3;
    /* 0x15F */ u8 pad15F[3];
    /* 0x162 */ s16 unk162;
    /* 0x164 */ u8 pad164[2];
    /* 0x166 */ s8 unk166;
    /* 0x167 */ u8 unk167;
    /* 0x168 */ Unk80132ED0* unk168;
    /* 0x16C */ s32 unk16C;
    /* 0x170 */ s32 unk170;
    /* 0x174 */ s32 unk174;
    /* 0x178 */ s32 unk178;
} GcDialogExec;

s32 _gczoombox_entrypoint_0(s32);
s32 _gldialog_entrypoint_1();
u32 gcdialogexec_entrypoint_0(s32*, u32, u32, f32*, Unk80132ED0*, s32, s32, s32, s16);
void func_808000A0_gcdialogexec(GcDialogExec*);
void func_8080002C_gcdialogexec(GcDialogExec*);
void _gczoombox_entrypoint_20(s32, f32, s32, s32, f32, s32, s32);
void func_808011A4_gcdialogexec(GcDialogExec*, s32, s32, s32, s32, s32);
s32 _subaddiedialog_entrypoint_13(Unk80132ED0*, s16, s32);
s32 func_80800000_gcdialogexec(Unk80132ED0*, s32);
void _gldialog_entrypoint_5(s32);
void heap_free(void*);
s32 _subaddiedialog_entrypoint_12(Unk80132ED0*, s16, s8);
s32 _gczoombox_entrypoint_33(s32);
s32 func_800A9C98(void);
s32 func_800C0638();
s32 func_800F6438(u32);
void func_800F82D4(s32, s32);
void func_800FECB8(u32);
void func_80800164_gcdialogexec();
s32 func_808002E4_gcdialogexec(u8*);
void string_IToAPrefix(char*, s32, char, s32);
void func_80800350_gcdialogexec(u8*, u8*, u8*, s32, s32);
s32 _subaddiedialog_entrypoint_14(Unk80132ED0*, s16, s32);
void func_80800A50_gcdialogexec();
s32 func_8080064C_gcdialogexec(GcDialogExec*);
void func_808001DC_gcdialogexec(GcDialogExec*);
void func_8080052C_gcdialogexec(GcDialogExec*);
void _gczoombox_entrypoint_10(s32);
void _gczoombox_entrypoint_12(s32);
void _gcdialogcamera_entrypoint_10(GcDialogExec*, s32, s32);
void func_80801268_gcdialogexec(GcDialogExec*, s32, s32, s32, s32, s32, s32, s32);
void func_800FEC60(u32);
int ml_vec3f_is_zero(f32*);
void func_800F8300(s32, s32, f32*);
void* heap_alloc(s32);
u8* _gldialog_entrypoint_4(s32);
u32* _gldbstring_entrypoint_0(u32*, u32);
char* _gldbstring_entrypoint_1(u32*, s16);
void _gldbstring_entrypoint_2(s32);
void string_copy(char*, char*);
void func_800C0890(s32, s32);
s32 _gczoombox_entrypoint_5(s32, s32, s32, s32, void*);
void _gczoombox_entrypoint_26(s32, s32, f32, f32, s32);
void _gczoombox_entrypoint_8(s32, char*);
void _gczoombox_entrypoint_9(s32);
void _gczoombox_entrypoint_11(s32);
extern f32 D_80802EA0_gcdialogexec[];

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/gc/dialog/exec/func_80800000_gcdialogexec.s")
#else
// NONMATCHING: sltiu goes to $t8 with an extra move instead of straight into $v1
s32 func_80800000_gcdialogexec(Unk80132ED0* arg0, s32 arg1)
{
    s32 ret;
    u32 x;

    if (arg1 == -1) {
        ret = 0;
    } else {
        x = (u32)*(u16*)((u8*)arg0 + 0x12) >> 1;
        ret = (arg1 ^ x) < 1;
    }
    return ret;
}
#endif

void func_8080002C_gcdialogexec(GcDialogExec* arg0)
{
    s32 i;

    for (i = 0; i < 2; i++) {
        _gczoombox_entrypoint_0(arg0->unk120[i]);
        arg0->unk120[i] = 0;
    }
    if (arg0->unk12C != 0) {
        _gczoombox_entrypoint_0(arg0->unk12C);
        arg0->unk12C = 0;
    }
}

void func_808000A0_gcdialogexec(arg0) GcDialogExec* arg0;
{
    s32 i;
    s32 j;

    for (i = 0; i < 2; i++) {
        for (j = 0; j < *(u8*)((u8*)arg0 + 0x114 + i); j++) {
            *(s32*)(*(s32*)((u8*)arg0 + 0x104 + i * 4) + j * 8 + 4) = 0;
        }
        *(u8*)((u8*)arg0 + 0x114 + i) = 0;
        heap_free(*(void**)((u8*)arg0 + 0x104 + i * 4));
        *(s32*)((u8*)arg0 + 0x104 + i * 4) = 0;
    }
    if (arg0->unk162 != -1) {
        _gldialog_entrypoint_5(arg0->unk162);
    }
    *(s32*)((u8*)arg0 + 0x100) = 0;
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/gc/dialog/exec/func_80800164_gcdialogexec.s")
#else
// NONMATCHING: original computes the 0 stored to unk15A with a redundant andi $t1,$zero,0xff; yours stores $zero
void func_80800164_gcdialogexec(arg0) GcDialogExec* arg0;
{
    u8 z;

    func_808000A0_gcdialogexec(arg0);
    if (((u32) * (u8*)((u8*)arg0 + 0x11C) >> 6) == 0 && ((u32) * (u8*)((u8*)arg0 + 0x11D) >> 6) == 0) {
        func_8080002C_gcdialogexec(arg0);
    }
    z = 0;
    arg0->unk162 = -1;
    arg0->unk15A = z;
    arg0->unk15D = 0;
    arg0->unk168 = NULL;
    arg0->unk167 = 0;
    arg0->unk170 = 0;
    arg0->unk174 = 0;
    arg0->unk178 = 0;
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/gc/dialog/exec/func_808001DC_gcdialogexec.s")
#else
// NONMATCHING: bit test result goes to $t2 instead of $t3
void func_808001DC_gcdialogexec(GcDialogExec* arg0)
{
    *(s16*)((u8*)arg0 + 0x164) = arg0->unk162;
    if (arg0->unk170 != 0) {
        if (arg0->unk168 == NULL) {
            ((void (*)(Unk80132ED0*, s16, s8))arg0->unk170)(arg0->unk168, arg0->unk162, *(s8*)((u8*)arg0 + 0x160));
        } else if (func_80800000_gcdialogexec(arg0->unk168, arg0->unk16C) != 0) {
            ((void (*)(Unk80132ED0*, s16, s8))arg0->unk170)(arg0->unk168, arg0->unk162, *(s8*)((u8*)arg0 + 0x160));
        }
    }
    if (arg0->unk168 != NULL && func_80800000_gcdialogexec(arg0->unk168, arg0->unk16C) != 0) {
        if (*(u16*)((u8*)arg0->unk168 + 0x18) & 1) {
            _subaddiedialog_entrypoint_12(arg0->unk168, arg0->unk162, *(s8*)((u8*)arg0 + 0x160));
        }
    }
    if (*(u16*)((u8*)arg0 + 0x15A) & 8) {
        if (func_800A9C98() == 0 || (s32)(*(u32*)((u8*)arg0 + 0x15C) << 20) >= 0) {
            if (func_800F6438(*(u32*)((u8*)arg0 + 0x17C)) != 0) {
                func_800F82D4(*(s32*)((u8*)arg0 + 0x17C), 0);
            }
        }
    }
    func_800FECB8(0);
    func_80800164_gcdialogexec(arg0);
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/gc/dialog/exec/func_808002E4_gcdialogexec.s")
#else
// NONMATCHING: registers (a3 vs a1) and stack slot of count (0x18 vs 0x1C), store order around the call
s32 func_808002E4_gcdialogexec(u8* arg0)
{
    s32 count = 0;
    u8* p;
    s32 v = _gldialog_entrypoint_1(arg0);

    p = arg0;
    if (*arg0 != 0) {
        do {
            if (*p == ((v != 0) ? 0xAE : 0x7E)) {
                count++;
            }
            p++;
        } while (*p != 0);
    }
    return count;
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/gc/dialog/exec/func_80800350_gcdialogexec.s")
#else
// NONMATCHING: register allocation (t/s roles) and instruction scheduling only
void func_80800350_gcdialogexec(u8* arg0, u8* arg1, u8* arg2, s32 arg3, s32 arg4)
{
    s32 si;
    s32 di;
    u8* p;

    si = 0;
    di = 0;
    for (; *arg1 != 0; arg1++) {
        if (*arg1 == (arg3 ? 0xAE : 0x7E)) {
            p = arg2 + si;
            if (arg4 != 0) {
                arg0[di++] = 0xFD;
                arg0[di++] = 0x68;
            }
            while (*p != 0) {
                arg0[di++] = *p;
                if (arg4 != 0 && arg3 == 0 && *p == 0x20) {
                    arg0[di++] = 0xFD;
                    arg0[di++] = 0x68;
                }
                si++;
                p++;
            }
            si++;
            if (arg4 != 0) {
                arg0[di++] = 0xFD;
                arg0[di++] = 0x6C;
            }
        } else {
            arg0[di++] = *arg1;
        }
    }
    arg0[di] = 0;
}
#endif

void func_80800478_gcdialogexec(arg0, arg1) GcDialogExec* arg0; s32 arg1;
{
    if (arg0->unk174 != 0) {
        if (arg0->unk168 == NULL) {
            ((s32 (*)(Unk80132ED0*, s16, s32))arg0->unk174)(arg0->unk168, arg0->unk162, arg1);
        } else if (func_80800000_gcdialogexec(arg0->unk168, arg0->unk16C) != 0) {
            ((s32 (*)(Unk80132ED0*, s16, s32))arg0->unk174)(arg0->unk168, arg0->unk162, arg1);
        }
    }
    if (arg0->unk168 != NULL && func_80800000_gcdialogexec(arg0->unk168, arg0->unk16C) != 0) {
        if (*(u16*)((u8*)arg0->unk168 + 0x18) & 1) {
            _subaddiedialog_entrypoint_13(arg0->unk168, arg0->unk162, arg1);
        }
    }
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/gc/dialog/exec/func_8080052C_gcdialogexec.s")
#else
// NONMATCHING: frame 72 vs 64 and spill slot 0x34 vs 0x30; late_rodata reloc
void func_8080052C_gcdialogexec(GcDialogExec* arg0)
{
    char* sp30;
    f32 f0;

    if (*(s8*)((u8*)arg0 + 0x158) >= 0) {
        sp30 = (char*)arg0 + 0x130;
        string_copy(sp30, _gldbstring_entrypoint_1(_gldbstring_entrypoint_0(0, 0x1865), *(s8*)((u8*)arg0 + 0x158)));
        _gldbstring_entrypoint_2(0x1865);
        arg0->unk12C = _gczoombox_entrypoint_5(0x72, 0x44, 2, 0, (void*)func_800C0890);
        f0 = D_80802EA0_gcdialogexec[*(s8*)((u8*)arg0 + 0x158)];
        _gczoombox_entrypoint_26(arg0->unk12C, (s32)((304.0f - f0 * 216.0f) * 0.5f), 1.0f, f0, 0);
        _gczoombox_entrypoint_20(arg0->unk12C, 100.0f, 0, 2, 0.1f, 0, 0);
        _gczoombox_entrypoint_8(arg0->unk12C, sp30);
        _gczoombox_entrypoint_9(arg0->unk12C);
        _gczoombox_entrypoint_11(arg0->unk12C);
    }
}
#endif

typedef struct {
    u8 pad0[0x15E];
    u16 flip : 1;
    u16 rest : 15;
} GcDialogBitsFlip;

typedef struct {
    u8 hi : 2;
    u8 mid : 2;
    u8 lo : 4;
} GcDialogByte11C;

s32 _gczoombox_entrypoint_39(s32);

#define GD_B116(i) (*(u8*)((u8*)arg0 + 0x116 + (i)))
#define GD_S118(i) (*(s16*)((u8*)arg0 + 0x118 + (i)*2))
#define GD_P104(i) (*(u8**)((u8*)arg0 + 0x104 + (i)*4))
#define GD_P10C(i) (*(u8**)((u8*)arg0 + 0x10C + (i)*4))
#define GD_B11C(i) (*(u8*)((u8*)arg0 + 0x11C + (i)))
#define GD_IDX() ((u32) * (u16*)((u8*)arg0 + 0x15E) >> 15)
#define GD_FLIP() (((GcDialogBitsFlip*)arg0)->flip = ((GcDialogBitsFlip*)arg0)->flip ^ 1)

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/gc/dialog/exec/func_8080064C_gcdialogexec.s")
#else
// NONMATCHING: registers/scheduling, byte at 0x11C reloaded per case instead of kept in a register, pointer walk in the -7 loop, jump table label
s32 func_8080064C_gcdialogexec(GcDialogExec* arg0)
{
    s32 idx;
    s32 v;
    s32 t;

    idx = GD_IDX();
    GD_S118(idx) = *(s16*)(GD_P104(idx) + GD_B116(idx) * 8);
    idx = GD_IDX();
    GD_P10C(idx) = *(u8**)(GD_P104(idx) + GD_B116(idx) * 8 + 4);
    idx = GD_IDX();
    v = GD_S118(idx);
    switch (v) {
    case -8:
        func_80800478_gcdialogexec(arg0, *GD_P10C(idx));
        GD_B116(GD_IDX())++;
        return 1;
    case -9:
        GD_B116(idx)++;
        return *GD_P10C(GD_IDX()) + 1;
    case -2:
        *(u8*)((u8*)arg0 + 0x158) = *GD_P10C(idx);
        GD_B116(idx)++;
        return 1;
    case -1:
        return 1;
    default:
        break;
    }
    if (arg0->unk120[idx] == 0 || _gczoombox_entrypoint_39(arg0->unk120[idx]) != 0 ||
        ((GcDialogByte11C*)&GD_B11C(GD_IDX()))->mid != 0) {
        GD_FLIP();
        return 0;
    }
    idx = GD_IDX();
    switch (GD_S118(idx)) {
    case -11:
    case -10:
        do {
            GD_B116(idx)++;
            idx = GD_IDX();
            GD_S118(idx) = *(s16*)(GD_P104(idx) + GD_B116(idx) * 8);
            idx = GD_IDX();
        } while (GD_S118(idx) == -10 || GD_S118(idx) == -11);
        return 1;
    case -4:
        GD_B11C(idx) = (GD_B11C(idx) & 0xFF3F) | 0x40;
        GD_B11C(GD_IDX()) = (GD_B11C(GD_IDX()) & 0xFFCF) | 0x10;
        *(u8*)((u8*)arg0 + 0x15E) |= 0x40;
        GD_FLIP();
        return 0;
    case -5:
        GD_B11C(idx) = GD_B11C(idx) & 0xFF3F;
        GD_B11C(GD_IDX()) = (GD_B11C(GD_IDX()) & 0xFFCF) | 0x10;
        *(u8*)((u8*)arg0 + 0x15E) |= 0x40;
        GD_FLIP();
        return 0;
    case -7:
        t = GD_B116(idx) * 8;
        while (*(s16*)(GD_P104(idx) + t) < -5) {
            t += 8;
        }
        GD_B11C(idx) = GD_B11C(idx) & 0xFF3F;
        GD_B116(GD_IDX())++;
        GD_FLIP();
        return 1;
    case -6:
        GD_B11C(idx) = GD_B11C(idx) & 0xFF3F;
        GD_B116(GD_IDX())++;
        GD_FLIP();
        *(u8*)((u8*)arg0 + 0x15E) |= 0x40;
        return 1;
    case -9:
    case -8:
    default:
        GD_B116(idx)++;
        return 1;
    }
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/gc/dialog/exec/func_80800A50_gcdialogexec.s")
#else
// NONMATCHING: frame size 72 vs 64 (stack slots), temp registers, jump table label
void func_80800A50_gcdialogexec(arg0, arg1) GcDialogExec* arg0;
s32 arg1;
{
    s32 i;
    s32 s0;
    s32 v;

    if (*(u8*)((u8*)arg0 + 0x15C) == 6 && arg1 == 6) {
        return;
    }
    switch (arg1) {
    case 1:
        for (i = 0; i < 2; i++) {
            if (arg0->unk120[i] != 0) {
                if (((u32) * (u8*)((u8*)arg0 + 0x11C + i) >> 6) == 0) {
                    _gczoombox_entrypoint_9(arg0->unk120[i]);
                }
                *(u8*)((u8*)arg0 + 0x11C + i) = *(u8*)((u8*)arg0 + 0x11C + i) & 0xFF3F;
            }
        }
        *(s8*)((u8*)arg0 + 0x158) = -1;
        break;
    case 5:
        for (i = 0; i < 2; i++) {
            if (arg0->unk120[i] != 0) {
                if (((u32) * (u8*)((u8*)arg0 + 0x11C + i) >> 6) == 0) {
                    _gczoombox_entrypoint_12(arg0->unk120[i]);
                    _gczoombox_entrypoint_10(arg0->unk120[i]);
                }
            }
        }
        if (arg0->unk12C != 0) {
            _gczoombox_entrypoint_12(arg0->unk12C);
            _gczoombox_entrypoint_10(arg0->unk12C);
        }
        break;
    case 6:
        *(u8*)((u8*)arg0 + 0x15E) |= 4;
        s0 = -1;
        while ((v = func_8080064C_gcdialogexec(arg0)) != 0) {
            if (v >= 2) {
                s0 = v - 1;
            }
        }
        while ((v = func_8080064C_gcdialogexec(arg0)) != 0) {
            if (v >= 2) {
                s0 = v - 1;
            }
        }
        if (s0 != -1) {
            if ((*(u16*)((u8*)arg0 + 0x15A) & 0x200) == 0) {
                _gcdialogcamera_entrypoint_10(arg0, s0, 0);
            }
        }
        *(u8*)((u8*)arg0 + 0x15F) = *(u8*)((u8*)arg0 + 0x15F) & 0xFFFC;
        for (i = 0; i < 2; i++) {
            *(u8*)((u8*)arg0 + 0x11C + i) = *(u8*)((u8*)arg0 + 0x11C + i) & 0xFF3F;
            if (arg0->unk120[i] != 0) {
                v = _gczoombox_entrypoint_33(arg0->unk120[i]);
                *(u8*)((u8*)arg0 + 0x15F) = ((*(s32*)((u8*)arg0 + 0x15C) + v) & 3) | (*(u8*)((u8*)arg0 + 0x15F) & 0xFFFC);
            }
        }
        *(u8*)((u8*)arg0 + 0x15E) = *(u8*)((u8*)arg0 + 0x15E) & 0xFFFB;
        break;
    case 7:
        func_808001DC_gcdialogexec(arg0);
        arg1 = 0;
        break;
    case 8:
        for (i = 0; i < 2; i++) {
            if (((u32) * (u8*)((u8*)arg0 + 0x11C + i) >> 6) == 0) {
                _gczoombox_entrypoint_0(arg0->unk120[i]);
                arg0->unk120[i] = 0;
            }
        }
        func_808001DC_gcdialogexec(arg0);
        break;
    case 10:
        if (arg0->unk12C != 0) {
            _gczoombox_entrypoint_12(arg0->unk12C);
            _gczoombox_entrypoint_10(arg0->unk12C);
        }
        break;
    case 11:
        func_8080052C_gcdialogexec(arg0);
    case 2:
    case 3:
    case 4:
    case 9:
    default:
        break;
    }
    *(u8*)((u8*)arg0 + 0x15C) = arg1;
}
#endif

typedef struct {
    u8 pad0[0x15C];
    u32 pad15C : 8;
    u32 pad15D : 8;
    u32 pad15E : 8;
    u32 unk15F_6 : 2;
    u32 unk15F_4 : 2;
    u32 unk15F_2 : 2;
    u32 unk15F_0 : 2;
} GcDialogBits32;

typedef struct {
    u8 pad0[0x15F];
    u8 unk15F_6 : 2;
    u8 pad15F : 6;
} GcDialogBits15F;

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/gc/dialog/exec/func_80800D30_gcdialogexec.s")
#else
// NONMATCHING: register numbering only (temps, v0/v1/a1 roles of the two flag locals)
void func_80800D30_gcdialogexec(arg0, arg1, arg2) GcDialogExec* arg0; s32 arg1; s32 arg2;
{
    GcDialogBits32* b;
    s32 x;
    s32 y;

    b = (GcDialogBits32*)arg0;
    switch (arg2) {
    case 1:
        ((GcDialogBits15F*)arg0)->unk15F_6 = ((GcDialogBits15F*)arg0)->unk15F_6 + 1;
        break;
    case 3:
        func_80800A50_gcdialogexec(arg0, 2);
        break;
    case 4:
        if (*(u8*)((u8*)arg0 + 0x15C) == 6) {
            b->unk15F_0 = b->unk15F_0 - 1;
            if (b->unk15F_0 == 0) {
                y = ((u32)*(u8*)((u8*)arg0 + 0x11C) >> 6) ? 1 : 0;
                x = ((u32)*(u8*)((u8*)arg0 + 0x11D) >> 6) ? 1 : 0;
                func_80800A50_gcdialogexec(arg0, (x + y) ? 8 : 5);
            }
        } else {
            x = ((u32)*(u8*)((u8*)arg0 + 0x11C) >> 6) ? 1 : 0;
            y = ((u32)*(u8*)((u8*)arg0 + 0x11D) >> 6) ? 1 : 0;
            if (b->unk15F_4 < y + x) {
                b->unk15F_4 = b->unk15F_4 + 1;
                if (arg0->unk15D == b->unk15F_4 + b->unk15F_2) {
                    func_80800A50_gcdialogexec(arg0, 8);
                }
            }
        }
        break;
    case 6:
        b->unk15F_2 = b->unk15F_2 + 1;
        if (arg0->unk15D == b->unk15F_2) {
            func_80800A50_gcdialogexec(arg0, 7);
        }
        if (arg0->unk15D == b->unk15F_4 + b->unk15F_2) {
            func_80800A50_gcdialogexec(arg0, 8);
        }
        break;
    }
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/gc/dialog/exec/func_80800F60_gcdialogexec.s")
#else
// NONMATCHING: register allocation and order of the 2/8 default versus the shift chain
void func_80800F60_gcdialogexec(arg0, arg1, arg2) GcDialogExec* arg0; s32 arg1; s32 arg2;
{
    s32 vals;
    u16 v;

    switch (arg2) {
    case 3:
        if (*(u8*)((u8*)arg0 + 0x15C) == 0xB) {
            func_80800A50_gcdialogexec(arg0, 4);
            return;
        }
        break;
    case 1:
    case 4:
        return;
    case 6:
        if (*(u8*)((u8*)arg0 + 0x15C) == 0xA) {
            vals = 2;
            v = *(u16*)((u8*)arg0 + 0x15E);
            if ((u32)*(u8*)((u8*)arg0 + 0x11C + ((u32)v >> 15)) >> 6) {
                vals = 8;
            }
            func_80800A50_gcdialogexec(arg0, vals);
        }
        return;
    }
}
#endif

s32 func_80801008_gcdialogexec(s32 arg0)
{
    return arg0 ? 0x1C : 0xC8;
}

s32 func_80801020_gcdialogexec(s32 arg0)
{
    return arg0 ? 1 : 0;
}

typedef struct {
    s16 unk0;
    s16 pad2;
    u8* unk4;
} GcDialogEntry;

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/gc/dialog/exec/func_80801038_gcdialogexec.s")
#else
// NONMATCHING: register allocation (c in v0 vs v1) and block layout of the value-select tail; same flow
void func_80801038_gcdialogexec(GcDialogExec* arg0, s32 arg1)
{
    u8* p;
    s32 i;
    s32 j;
    s32 c;
    s32 v;

    p = _gldialog_entrypoint_4(arg1);
    *(u8**)((u8*)arg0 + 0x100) = p;
    for (i = 0; i < 2; i++) {
        c = *p++;
        *((u8*)arg0 + 0x114 + i) = c;
        (*(GcDialogEntry**)((u8*)arg0 + 0x104 + i * 4)) = heap_alloc(c << 3);
        for (j = 0; j < *((u8*)arg0 + 0x114 + i); j++) {
            c = *p++;
            if (c > 0 && c < 0x20) {
                if (c == 3) {
                    v = *p++ + 0x75;
                } else {
                    v = -c;
                }
            } else if (c < 0x80) {
                v = c;
            } else {
                v = c - 0x80;
            }
            if (v == 0x51 || v == 0x79) {
                v = arg0->unk167 - 12;
            }
            p++;
            (*(GcDialogEntry**)((u8*)arg0 + 0x104 + i * 4))[j].unk0 = v;
            (*(GcDialogEntry**)((u8*)arg0 + 0x104 + i * 4))[j].unk4 = p;
            p += p[-1];
        }
    }
}
#endif

void func_808011A4_gcdialogexec(GcDialogExec* arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5)
{
    s32 i;

    for (i = 0; i < 2; i++) {
        if (arg0->unk120[i] != 0) {
            _gczoombox_entrypoint_20(arg0->unk120[i], (f32)arg3, arg1, arg2, 0.4f, arg4, arg5);
        }
    }
}

void func_80801038_gcdialogexec(GcDialogExec*, s32);
void func_800C01D8(s32);
#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/gc/dialog/exec/func_80801268_gcdialogexec.s")
#else
// NONMATCHING: frame size/spills, registers, type+0xC compared as folded constants (0x1D/0x78 vs 0x29/0x84), pointer-walk vs indexed access
void _gczoombox_entrypoint_24(s32, s32);
void _gczoombox_entrypoint_25(s32, s32);
void _gczoombox_entrypoint_35(s32, Unk80132ED0*, s32, s32);

void func_80801268_gcdialogexec(GcDialogExec* arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6, s32 arg7)
{
    s32 i;
    s32 idx;
    s32 cnt;
    s32 v;
    s32 type;
    s32 fl100;
    s32 fl400;
    s32 shifted;
    u8* rec;
    u8* b11C;

    *(u8*)((u8*)arg0 + 0x167) = *(s16*)((u8*)&arg7 + 2);
    func_80801038_gcdialogexec(arg0, arg1);
    ((GcDialogBits32*)arg0)->unk15F_4 = 0;
    v = ((GcDialogBits32*)arg0)->unk15F_4;
    ((GcDialogBits32*)arg0)->unk15F_0 = v;
    ((GcDialogBits32*)arg0)->unk15F_6 = v;
    ((GcDialogBits32*)arg0)->unk15F_2 = v;
    ((GcDialogBits32*)arg0)->pad15D = v;
    arg0->unk168 = (Unk80132ED0*)arg3;
    arg0->unk170 = arg4;
    arg0->unk174 = arg5;
    arg0->unk178 = arg6;
    if (arg3 != 0) {
        v = ((Unk80132ED0*)arg3)->unk12_1;
        if (v == 0) {
            v = -1;
        }
        arg0->unk16C = v;
    } else {
        arg0->unk16C = -1;
    }
    *(u8*)((u8*)arg0 + 0x15E) = *(u8*)((u8*)arg0 + 0x15E) & 0xFFFC;
    for (i = 0; i < 2; i++) {
        rec = *(u8**)((u8*)arg0 + 0x104 + i * 4);
        cnt = *(u8*)((u8*)arg0 + 0x114 + i);
        type = *(s16*)rec;
        idx = 0;
        if (type < -5) {
            for (; idx < cnt && *(s16*)(rec + idx * 8) < -5; idx++) {
            }
        }
        *(s16*)((u8*)arg0 + 0x118 + i * 2) = type;
        *(s32*)((u8*)arg0 + 0x10C + i * 4) = *(s32*)(*(u8**)((u8*)arg0 + 0x104 + i * 4) + 4);
        *(u8*)((u8*)arg0 + 0x116 + i) = 0;
        *(s16*)((u8*)arg0 + 0x128 + i * 2) = func_80801008_gcdialogexec(i);
        b11C = (u8*)arg0 + 0x11C + i;
        *b11C = *b11C & 0xFFCF;
        rec = *(u8**)((u8*)arg0 + 0x104 + i * 4) + idx * 8;
        type = *(s16*)rec;
        if (type >= 0) {
            if ((*b11C >> 6) == 0) {
                fl100 = arg2 & 0x100;
                fl400 = arg2 & 0x400;
                v = func_80801020_gcdialogexec(i);
                shifted = type + 0xC;
                if (shifted == 0x29 || shifted == 0x84) {
                    v = 1 - v;
                }
                arg0->unk120[i] = _gczoombox_entrypoint_5(*(s16*)((u8*)arg0 + 0x128 + i * 2), *(s16*)rec + 0xC, 0, v, (void*)func_800C01D8);
                if (fl100 != 0) {
                    _gczoombox_entrypoint_24(arg0->unk120[i], 0);
                }
                if (fl400 != 0) {
                    _gczoombox_entrypoint_25(arg0->unk120[i], 1);
                }
                *(u8*)((u8*)arg0 + 0x15D) = *(u8*)((u8*)arg0 + 0x15D) + 1;
            } else {
                if (func_80800000_gcdialogexec(arg0->unk168, arg0->unk16C) != 0) {
                    _gczoombox_entrypoint_35(arg0->unk120[i], arg0->unk168, *(u8*)((u8*)arg0 + 0x167), arg0->unk16C);
                }
                ((GcDialogBits32*)arg0)->unk15F_6 = ((GcDialogBits32*)arg0)->unk15F_6 + 1;
                *(u8*)((u8*)arg0 + 0x15D) = *(u8*)((u8*)arg0 + 0x15D) + 1;
            }
        } else if (type < -4) {
            if ((*b11C >> 6) == 0) {
                arg0->unk120[i] = 0;
            } else {
                _gczoombox_entrypoint_10(arg0->unk120[i]);
                *(u8*)((u8*)arg0 + 0x15D) = *(u8*)((u8*)arg0 + 0x15D) + 1;
            }
            *b11C = *b11C & 0xFF3F;
        } else if ((*b11C >> 6) != 0) {
            ((GcDialogBits32*)arg0)->unk15F_6 = ((GcDialogBits32*)arg0)->unk15F_6 + 1;
            *(u8*)((u8*)arg0 + 0x15D) = *(u8*)((u8*)arg0 + 0x15D) + 1;
        }
    }
    *(s16*)((u8*)arg0 + 0x162) = arg1;
    *(s16*)((u8*)arg0 + 0x15A) = arg2;
    if (*(s16*)((u8*)arg0 + 0x118) >= 0) {
        *(u8*)((u8*)arg0 + 0x15E) = *(u8*)((u8*)arg0 + 0x15E) | 0x80;
    } else {
        *(u8*)((u8*)arg0 + 0x15E) = *(u8*)((u8*)arg0 + 0x15E) & 0xFF7F;
    }
    *(u8*)((u8*)arg0 + 0x15E) = *(u8*)((u8*)arg0 + 0x15E) | 0x40;
    if (func_800A9C98() != 0 && (s32)(*(u32*)((u8*)arg0 + 0x15C) << 20) < 0) {
        *(s8*)((u8*)arg0 + 0x160) = 1;
    } else {
        *(s8*)((u8*)arg0 + 0x160) = -1;
    }
    v = 1;
    if (func_800A9C98() != 0 && (s32)(*(u32*)((u8*)arg0 + 0x15C) << 20) < 0) {
        v = 6;
    }
    func_80800A50_gcdialogexec(arg0, v);
    func_808011A4_gcdialogexec(arg0, 5, 2, 0xF, arg2 & 2, arg2 & 0x80);
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/gc/dialog/exec/gcdialogexec_entrypoint_0.s")
#else
// NONMATCHING: frame 72 vs 64, arg2 kept in a2 not v1, unk18 stored in both arms instead of merged, final return 0 laid out inline
typedef struct {
    /* 0x00 */ s16 unk0;
    /* 0x02 */ u16 unk2;
    /* 0x04 */ f32 unk4[3];
    /* 0x10 */ s32 unk10;
    /* 0x14 */ s16 unk14;
    /* 0x16 */ s16 pad16;
    /* 0x18 */ s32 unk18;
    /* 0x1C */ s32 unk1C;
    /* 0x20 */ s32 unk20;
    /* 0x24 */ s32 unk24;
    /* 0x28 */ s32 unk28;
} GcDEnt;

typedef struct {
    u8 pad0[0x184];
    GcDEnt ent[4];
} GcDEnts;

typedef struct {
    u8 pad0[0x160];
    u16 pad160 : 8;
    u16 pad161_4 : 4;
    u16 unk161_0 : 4;
} GcDBits16;

typedef struct {
    u8 pad0[0x161];
    u8 unk161_4 : 4;
    u8 pad161_0 : 4;
} GcDBits8;

u32 gcdialogexec_entrypoint_0(s32* arg0_, u32 arg1, u32 arg2, f32* arg3, Unk80132ED0* arg4, s32 arg5, s32 arg6, s32 arg7, s16 arg8)
{
    GcDialogExec* arg0;
    s32 idx;
    s32 t;

    arg0 = (GcDialogExec*)arg0_;
    if (func_800C0638() == 0) {
        *(u32*)((u8*)arg0 + 0x17C) = character_getActiveIndex();
        func_80801268_gcdialogexec(arg0, arg1, arg2, (s32)arg4, arg5, arg6, arg7, arg8);
        if ((arg2 & 8) != 0) {
            if (func_800A9C98() == 0 || (s32)(*(u32*)((u8*)arg0 + 0x15C) << 20) >= 0) {
                if (arg3 != NULL) {
                    func_800F8300(*(s32*)((u8*)arg0 + 0x17C), (arg0->unk118[1] < 0) ? 1 : 3, arg3);
                } else {
                    func_800F82D4(*(s32*)((u8*)arg0 + 0x17C), (arg0->unk118[1] < 0) ? 1 : 3);
                }
            }
        }
        func_800FEC60(0);
        return 1;
    }
    if ((arg2 & 0x20) != 0) {
        if ((*(u16*)((u8*)arg0 + 0x15A) & 0x40) == 0) {
            func_800C0658();
        } else {
            ((GcDBits8*)arg0)->unk161_4 = 0;
            ((GcDBits16*)arg0)->unk161_0 = 0;
        }
    }
    if ((arg2 & 4) != 0 || (arg2 & 0x20) != 0) {
    idx = ((GcDBits16*)arg0)->unk161_0 + ((GcDBits8*)arg0)->unk161_4;
    if (idx >= 4) {
        idx -= 4;
    }
    ((GcDEnts*)arg0)->ent[idx].unk0 = arg1;
    ((GcDEnts*)arg0)->ent[idx].unk2 = arg2;
    if (arg3 != NULL) {
        ml_vec3f_copy(((GcDEnts*)arg0)->ent[idx].unk4, arg3);
    } else {
        ml_vec3f_clear(((GcDEnts*)arg0)->ent[idx].unk4);
    }
    ((GcDEnts*)arg0)->ent[idx].unk10 = (s32)arg4;
    ((GcDEnts*)arg0)->ent[idx].unk14 = arg8;
    if (arg4 != NULL) {
        t = (u32) * (u16*)((u8*)arg4 + 0x12) >> 1;
        ((GcDEnts*)arg0)->ent[idx].unk18 = (t != 0) ? t : -1;
    } else {
        ((GcDEnts*)arg0)->ent[idx].unk18 = -1;
    }
    ((GcDEnts*)arg0)->ent[idx].unk1C = arg5;
    ((GcDEnts*)arg0)->ent[idx].unk20 = arg6;
    ((GcDEnts*)arg0)->ent[idx].unk24 = arg7;
    ((GcDEnts*)arg0)->ent[idx].unk28 = character_getActiveIndex();
    ((GcDBits8*)arg0)->unk161_4 = ((GcDBits8*)arg0)->unk161_4 + 1;
    if ((arg2 & 8) != 0) {
        if (func_800A9C98() == 0 || (s32)(*(u32*)((u8*)arg0 + 0x15C) << 20) >= 0) {
            if (func_800F5B0C(((GcDEnts*)arg0)->ent[idx].unk28) == 0) {
                if (arg3 != NULL) {
                    func_800F8300(((GcDEnts*)arg0)->ent[idx].unk28, 2, arg3);
                } else {
                    func_800F82D4(((GcDEnts*)arg0)->ent[idx].unk28, 2);
                }
            } else {
                func_800F82D4(((GcDEnts*)arg0)->ent[idx].unk28, func_800F5B0C(((GcDEnts*)arg0)->ent[idx].unk28));
            }
        }
    }
    return 1;
    }
    return 0;
}
#endif

typedef struct {
    /* 0x00 */ s16 unk0;
    /* 0x02 */ u16 unk2;
    /* 0x04 */ f32 unk4[3];
    /* 0x10 */ s32 unk10;
    /* 0x14 */ s16 unk14;
    /* 0x16 */ s16 pad16;
    /* 0x18 */ s32 unk18;
    /* 0x1C */ s32 unk1C;
    /* 0x20 */ s32 unk20;
    /* 0x24 */ s32 unk24;
    /* 0x28 */ s32 unk28;
} GcDialogEnt;

typedef struct {
    u8 pad0[0x160];
    u16 pad160 : 8;
    u16 pad161_4 : 4;
    u16 unk161_0 : 4;
} GcDialogBits16;

typedef struct {
    u8 pad0[0x161];
    u8 unk161_4 : 4;
    u8 pad161_0 : 4;
} GcDialogBits8;

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/gc/dialog/exec/gcdialogexec_entrypoint_1.s")
#else
// NONMATCHING: temp register numbers (t2/t3, t8/t9) and spill slot 0x30 vs 0x34 for the vec pointer only
void gcdialogexec_entrypoint_1(GcDialogExec* arg0)
{
    GcDialogEnt* p;
    f32* vec;

    p = (GcDialogEnt*)((u8*)arg0 + 0x184) + ((GcDialogBits16*)arg0)->unk161_0;
    func_80801268_gcdialogexec(arg0, p->unk0, p->unk2, p->unk10, p->unk1C, p->unk20, p->unk24, p->unk14);
    arg0->unk16C = p->unk18;
    *(s32*)((u8*)arg0 + 0x17C) = p->unk28;
    func_800FEC60(0);
    if (p->unk2 & 8) {
        if (func_800A9C98() == 0 || (s32)(*(u32*)((u8*)arg0 + 0x15C) << 20) >= 0) {
            if (func_800F6438(*(u32*)((u8*)arg0 + 0x17C)) != 0) {
                func_800F82D4(*(s32*)((u8*)arg0 + 0x17C), 0);
            }
            vec = p->unk4;
            if (ml_vec3f_is_zero(vec) != 0) {
                if (func_800F6438(*(u32*)((u8*)arg0 + 0x17C)) != 0) {
                    func_800F82D4(*(s32*)((u8*)arg0 + 0x17C), (arg0->unk118[1] < 0) ? 1 : 3);
                }
            } else {
                if (func_800F6438(*(u32*)((u8*)arg0 + 0x17C)) != 0) {
                    func_800F8300(*(s32*)((u8*)arg0 + 0x17C), (arg0->unk118[1] < 0) ? 1 : 3, vec);
                }
            }
        }
    }
    ((GcDialogBits16*)arg0)->unk161_0 = ((GcDialogBits16*)arg0)->unk161_0 + 1;
    if (((GcDialogBits16*)arg0)->unk161_0 >= 4) {
        ((GcDialogBits16*)arg0)->unk161_0 = ((GcDialogBits16*)arg0)->unk161_0 - 4;
    }
    ((GcDialogBits8*)arg0)->unk161_4 = ((GcDialogBits8*)arg0)->unk161_4 - 1;
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/gc/dialog/exec/gcdialogexec_entrypoint_2.s")
#else
// NONMATCHING: $s1/$s2 roles swapped (counter vs pointer)
void gcdialogexec_entrypoint_2(GcDialogExec* arg0)
{
    u8* pb;
    s32 off;
    u8* pw;
    s32 r;
    s32 v;
    u8 t;

    *(u8*)((u8*)arg0 + 0x11C) &= 0xFF3F;
    *(u8*)((u8*)arg0 + 0x11D) &= 0xFF3F;
    if (func_800C0638() != 0) {
        func_80800A50_gcdialogexec(arg0, 6);
    } else {
        if (*(u8*)((u8*)arg0 + 0x15C) != 6) {
            *(u8*)((u8*)arg0 + 0x15F) &= 0xFFFC;
            pb = (u8*)arg0;
            pw = (u8*)arg0;
            for (off = 0; off < 8; off += 4) {
                *(u8*)(pb + 0x11C) &= 0xFF3F;
                if (*(s32*)(pw + 0x120) != 0) {
                    r = _gczoombox_entrypoint_33(*(s32*)(pw + 0x120));
                    v = *(s32*)((u8*)arg0 + 0x15C);
                    t = *(u8*)((u8*)arg0 + 0x15F);
                    *(u8*)((u8*)arg0 + 0x15F) = (t & 0xFFFC) | ((v + r) & 3);
                }
                pb++;
                pw += 4;
            }
            if (*(s32*)((u8*)arg0 + 0x15C) & 3) {
                *(u8*)((u8*)arg0 + 0x15C) = 6;
            }
        }
    }
    *(u8*)((u8*)arg0 + 0x161) &= 0xFF0F;
    *(u8*)((u8*)arg0 + 0x161) &= 0xF0;
}
#endif

s32 gcdialogexec_entrypoint_3(GcDialogExec* arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5)
{
    gcdialogexec_entrypoint_0((s32*)arg0, arg1 + 0xE06, 0x44, NULL, NULL, 0, 0, arg5, 0);
    func_808011A4_gcdialogexec(arg0, arg3, arg4, arg2, 0, 0);
    return 1;
}

void gcdialogexec_entrypoint_4(GcDialogExec* arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5)
{
    func_808011A4_gcdialogexec(arg0, arg1, arg2, arg3, arg4, arg5);
}

void gcdialogexec_entrypoint_5()
{
    func_80800D30_gcdialogexec();
}

void gcdialogexec_entrypoint_6()
{
    func_80800A50_gcdialogexec();
}

void gcdialogexec_entrypoint_7()
{
    func_80800164_gcdialogexec();
}

void gcdialogexec_entrypoint_8(s32 arg0)
{
    func_80800A50_gcdialogexec(arg0,0x2);
}

void gcdialogexec_entrypoint_9()
{
    func_80800F60_gcdialogexec();
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/gc/dialog/exec/func_80801DB4_gcdialogexec.s")
#else
// NONMATCHING: register numbers, commutative addu operand order, branch-likely vs bne+nop, and the -1 fallbacks emitted as explicit blocks instead of delay-slot copies
s32 func_80801DB4_gcdialogexec(GcDialogExec* arg0)
{
    s32 ret;
    s32 flag;
    s32 bit;
    s32 v;
    GcDialogEntry* e;

    ret = -1;
    if (arg0->unk178 != 0) {
        flag = 1;
        if (arg0->unk168 == NULL) {
            ret = ((s32 (*)(Unk80132ED0*, s16, s32))arg0->unk178)(arg0->unk168, arg0->unk162, *((u8*)arg0 + 0x116 + ((u32)*(u16*)((u8*)arg0 + 0x15E) >> 15)));
        } else if (func_80800000_gcdialogexec(arg0->unk168, arg0->unk16C) != 0) {
            ret = ((s32 (*)(Unk80132ED0*, s16, s32))arg0->unk178)(arg0->unk168, arg0->unk162, *((u8*)arg0 + 0x116 + ((u32)*(u16*)((u8*)arg0 + 0x15E) >> 15)));
        }
        if (ret < 0) {
            ret = -1 - ret;
            flag = 0;
        }
        if (ret >= 0) {
            bit = (u32)*(u16*)((u8*)arg0 + 0x15E) >> 15;
            e = &(*(GcDialogEntry**)((u8*)arg0 + 0x104 + bit * 4))[*((u8*)arg0 + 0x116 + bit)];
            if (e[ret + 1].unk0 == -10) {
                v = _gldialog_entrypoint_1(e->unk4);
                func_80800350_gcdialogexec((u8*)arg0, (&(*(GcDialogEntry**)((u8*)arg0 + 0x104 + ((u32)*(u16*)((u8*)arg0 + 0x15E) >> 15) * 4))[*((u8*)arg0 + 0x116 + ((u32)*(u16*)((u8*)arg0 + 0x15E) >> 15))])->unk4, (&(*(GcDialogEntry**)((u8*)arg0 + 0x104 + ((u32)*(u16*)((u8*)arg0 + 0x15E) >> 15) * 4))[*((u8*)arg0 + 0x116 + ((u32)*(u16*)((u8*)arg0 + 0x15E) >> 15))])[ret + 1].unk4, v, flag);
            } else {
                ret = -1;
            }
        } else {
            ret = -1;
        }
    }
    if (arg0->unk168 != NULL) {
        if (func_80800000_gcdialogexec(arg0->unk168, arg0->unk16C) != 0) {
            if ((*(u16*)((u8*)arg0->unk168 + 0x18) & 1) != 0) {
                flag = 1;
                ret = _subaddiedialog_entrypoint_14(arg0->unk168, arg0->unk162, *((u8*)arg0 + 0x116 + ((u32)*(u16*)((u8*)arg0 + 0x15E) >> 15)));
                if (ret < 0) {
                    ret = -1 - ret;
                    flag = 0;
                }
                if (ret >= 0) {
                    bit = (u32)*(u16*)((u8*)arg0 + 0x15E) >> 15;
                    e = &(*(GcDialogEntry**)((u8*)arg0 + 0x104 + bit * 4))[*((u8*)arg0 + 0x116 + bit)];
                    if (e[ret + 1].unk0 == -10) {
                        v = _gldialog_entrypoint_1(e->unk4);
                func_80800350_gcdialogexec((u8*)arg0, (&(*(GcDialogEntry**)((u8*)arg0 + 0x104 + ((u32)*(u16*)((u8*)arg0 + 0x15E) >> 15) * 4))[*((u8*)arg0 + 0x116 + ((u32)*(u16*)((u8*)arg0 + 0x15E) >> 15))])->unk4, (&(*(GcDialogEntry**)((u8*)arg0 + 0x104 + ((u32)*(u16*)((u8*)arg0 + 0x15E) >> 15) * 4))[*((u8*)arg0 + 0x116 + ((u32)*(u16*)((u8*)arg0 + 0x15E) >> 15))])[ret + 1].unk4, v, flag);
                    } else {
                        ret = -1;
                    }
                } else {
                    ret = -1;
                }
            }
        }
    }
    return ret;
}
#endif

typedef struct {
    u8 pad0[0x15E];
    u8 unk15E_2 : 6;
    u8 unk15E_0 : 2;
} GcDialogBits15E;

#define GCD_ENT(a) (&(*(GcDialogEntry**)((u8*)(a) + 0x104 + ((u32)*(u16*)((u8*)(a) + 0x15E) >> 15) * 4))[*((u8*)(a) + 0x116 + ((u32)*(u16*)((u8*)(a) + 0x15E) >> 15))])

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/gc/dialog/exec/func_80802020_gcdialogexec.s")
#else
// NONMATCHING: register numbers (s3/s4 val vs counter), commutative addu operand order, scheduling of li -1 and the buffer pointer
s32 func_80802020_gcdialogexec(GcDialogExec* arg0)
{
    char buf[28];
    char* p;
    s32 off;
    s32 i;
    s32 n;
    s32 flag;
    s32 val;

    n = func_808002E4_gcdialogexec(GCD_ENT(arg0)->unk4);
    flag = _gldialog_entrypoint_1(GCD_ENT(arg0)->unk4);
    buf[0] = 0;
    off = 0;
    val = -1;
    if (arg0->unk178 != 0) {
        if (n > 0) {
            i = 0;
            p = buf;
            do {
                if (arg0->unk168 == NULL) {
                    val = ((s32 (*)(Unk80132ED0*, s16, s32))arg0->unk178)(arg0->unk168, arg0->unk162, ((GcDialogBits15E*)arg0)->unk15E_0++);
                } else if (func_80800000_gcdialogexec(arg0->unk168, arg0->unk16C) != 0) {
                    val = ((s32 (*)(Unk80132ED0*, s16, s32))arg0->unk178)(arg0->unk168, arg0->unk162, ((GcDialogBits15E*)arg0)->unk15E_0++);
                }
                string_IToAPrefix(buf + off, val, 0, flag);
                i++;
                while (*p != 0) {
                    off++;
                    p++;
                }
                off++;
                p++;
                *p = 0;
            } while (i != n);
        }
    }
    if (arg0->unk168 != NULL) {
        if (func_80800000_gcdialogexec(arg0->unk168, arg0->unk16C) != 0) {
            off = 0;
            i = 0;
            if ((*(u16*)((u8*)arg0->unk168 + 0x18) & 1) != 0) {
                buf[0] = 0;
                if (n > 0) {
                    p = buf;
                    do {
                        val = _subaddiedialog_entrypoint_14(arg0->unk168, arg0->unk162, ((GcDialogBits15E*)arg0)->unk15E_0++);
                        string_IToAPrefix(buf + off, val, 0, flag);
                        i++;
                        while (*p != 0) {
                            off++;
                            p++;
                        }
                        off++;
                        p++;
                        *p = 0;
                    } while (i != n);
                }
            }
        }
    }
    flag = _gldialog_entrypoint_1(GCD_ENT(arg0)->unk4);
    func_80800350_gcdialogexec((u8*)arg0, GCD_ENT(arg0)->unk4, (u8*)buf, flag, 0);
    return 0;
}
#endif

void func_80015E80(s32, s32*);
void func_80015ECC(s32, s32*);
void func_80015F28(s32, s32*);
void func_80015F5C(s32, s32*);
s32 func_80015F0C(s32, s32);
u32 _gcaudiolist_entrypoint_0(u32);
s32 func_80801DB4_gcdialogexec(GcDialogExec*);
s32 func_80802020_gcdialogexec(GcDialogExec*);
s32 _gczoombox_entrypoint_1(s32);
void _gczoombox_entrypoint_7(s32, s32, s32*);
void _gczoombox_entrypoint_18(s32);
void _gczoombox_entrypoint_32(s32);
s32 _gczoombox_entrypoint_37(s32, s16);
s32 _subaddiedialog_entrypoint_15(Unk80132ED0*, s16, s32);

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/gc/dialog/exec/gcdialogexec_entrypoint_10.s")
#else
// NONMATCHING: frame 160 vs 152 (loop-count spill and vals[] slot placement), register allocation, scheduling, xori vs li/bne on the func_80015F0C result, jump table labels
void gcdialogexec_entrypoint_10(GcDialogExec* arg0)
{
    s32 ret;
    s32 btnA[6];
    s32 btnB[3];
    s32 vals[8];
    s32 idx;
    s32 done;
    s32 cnt;
    s32 t;
    s32 v;
    s32 flags;
    s32 i;
    u8* e;

    ret = -1;
    if (*(u16*)((u8*)arg0 + 0x15A) & 0x80) {
        func_80015ECC(0, btnA);
        func_80015F5C(0, btnB);
    } else {
        func_80015E80(0, btnA);
        func_80015F28(0, btnB);
    }
    switch (*(u8*)((u8*)arg0 + 0x15C)) {
    case 1:
        cnt = 0;
        for (i = 0; i < 2; i++) {
            if (arg0->unk120[i] == 0) {
                cnt++;
            }
        }
        if (cnt == 2) {
            func_80800A50_gcdialogexec(arg0, 7);
            return;
        }
        if (arg0->unk15D == ((u32) * (u8*)((u8*)arg0 + 0x15F) >> 6)) {
            *(u8*)((u8*)arg0 + 0x15F) = *(u8*)((u8*)arg0 + 0x15F) & 0xFF3F;
            func_80800A50_gcdialogexec(arg0, 2);
        }
        break;
    case 2:
        idx = GD_IDX();
        GD_S118(idx) = *(s16*)(GD_P104(idx) + GD_B116(idx) * 8);
        idx = GD_IDX();
        GD_P10C(idx) = *(u8**)(GD_P104(idx) + GD_B116(idx) * 8 + 4);
        idx = GD_IDX();
        done = 0;
        switch (GD_S118(idx)) {
        case -8:
            func_80800478_gcdialogexec(arg0, *GD_P10C(idx));
            done = 1;
            GD_B116(GD_IDX())++;
            break;
        case -9:
            if ((*(u16*)((u8*)arg0 + 0x15A) & 0x200) == 0) {
                _gcdialogcamera_entrypoint_10(arg0, *GD_P10C(idx), 0);
            }
            GD_B116(GD_IDX())++;
            done = 1;
            break;
        case -2:
            *(u8*)((u8*)arg0 + 0x158) = *GD_P10C(idx);
            GD_B116(idx)++;
            func_80800A50_gcdialogexec(arg0, 0xB);
            done = 1;
            break;
        case -1:
            if (_subaddiedialog_entrypoint_15(arg0->unk168, arg0->unk162, GD_B116(idx)) == 1) {
                func_80800A50_gcdialogexec(arg0, 9);
            }
            done = 1;
            GD_B116(GD_IDX())++;
            break;
        default:
            break;
        }
        if (done != 0) {
            return;
        }
        if (arg0->unk120[GD_IDX()] == 0 || _gczoombox_entrypoint_39(arg0->unk120[GD_IDX()]) != 0 ||
            ((GcDialogByte11C*)&GD_B11C(GD_IDX()))->mid != 0) {
            GD_FLIP();
            return;
        }
        idx = GD_IDX();
        switch (GD_S118(idx)) {
        case -11:
        case -10:
            do {
                GD_B116(idx)++;
                idx = GD_IDX();
                GD_S118(idx) = *(s16*)(GD_P104(idx) + GD_B116(idx) * 8);
                idx = GD_IDX();
            } while (GD_S118(idx) == -10 || GD_S118(idx) == -11);
            return;
        case -4:
            if (GD_B116(idx) == 0) {
                ((GcDialogBits32*)arg0)->unk15F_4 = ((GcDialogBits32*)arg0)->unk15F_4 + 1;
            }
            _gczoombox_entrypoint_12(arg0->unk120[GD_IDX()]);
            GD_B11C(GD_IDX()) = (GD_B11C(GD_IDX()) & 0xFF3F) | 0x40;
            GD_B11C(GD_IDX()) = (GD_B11C(GD_IDX()) & 0xFFCF) | 0x10;
            GD_FLIP();
            *(u8*)((u8*)arg0 + 0x15E) |= 0x40;
            return;
        case -5:
            _gczoombox_entrypoint_12(arg0->unk120[idx]);
            _gczoombox_entrypoint_10(arg0->unk120[GD_IDX()]);
            GD_B11C(GD_IDX()) = GD_B11C(GD_IDX()) & 0xFF3F;
            GD_B11C(GD_IDX()) = (GD_B11C(GD_IDX()) & 0xFFCF) | 0x10;
            GD_FLIP();
            *(u8*)((u8*)arg0 + 0x15E) |= 0x40;
            return;
        case -7:
            t = GD_B116(idx) * 8;
            v = *(s16*)(GD_P104(idx) + t);
            while (v < -5) {
                t += 8;
                v = *(s16*)(GD_P104(idx) + t);
            }
            if (v >= 0) {
                _gczoombox_entrypoint_37(arg0->unk120[idx], (s16)(v + 0xC));
                idx = GD_IDX();
            }
            if (GD_B116(idx) != 0) {
                _gczoombox_entrypoint_12(arg0->unk120[idx]);
                idx = GD_IDX();
            }
            if (GD_B116(idx) == 0 && ((u32)GD_B11C(idx) >> 6) == 2) {
                _gczoombox_entrypoint_12(arg0->unk120[idx]);
                idx = GD_IDX();
            }
            GD_B11C(idx) = GD_B11C(idx) & 0xFF3F;
            GD_B116(GD_IDX())++;
            GD_FLIP();
            *(u8*)((u8*)arg0 + 0x15E) |= 0x40;
            return;
        case -6:
            _gczoombox_entrypoint_12(arg0->unk120[idx]);
            GD_B11C(GD_IDX()) = GD_B11C(GD_IDX()) & 0xFF3F;
            GD_B116(GD_IDX())++;
            GD_FLIP();
            *(u8*)((u8*)arg0 + 0x15E) |= 0x40;
            return;
        case -9:
        case -8:
        default:
            e = GD_P104(idx) + GD_B116(idx) * 8;
            v = *(s16*)(e + 8);
            if (v == -10) {
                ret = func_80801DB4_gcdialogexec(arg0);
                idx = GD_IDX();
                e = GD_P104(idx) + GD_B116(idx) * 8;
            } else if (v == -11) {
                ret = func_80802020_gcdialogexec(arg0);
                idx = GD_IDX();
                e = GD_P104(idx) + GD_B116(idx) * 8;
            }
            if (_gczoombox_entrypoint_1(*(s32*)(e + 4)) == 0) {
                GD_B116(GD_IDX())++;
                return;
            }
            if (func_80800000_gcdialogexec(arg0->unk168, arg0->unk16C) != 0) {
                _gczoombox_entrypoint_35(arg0->unk120[GD_IDX()], arg0->unk168, *(u8*)((u8*)arg0 + 0x167), arg0->unk16C);
            }
            if (ret == -1) {
                idx = GD_IDX();
                if (_gczoombox_entrypoint_37(arg0->unk120[idx], (s16)(GD_S118(idx) + 0xC)) != 0) {
                    _gczoombox_entrypoint_12(arg0->unk120[GD_IDX()]);
                    *(u8*)((u8*)arg0 + 0x15E) |= 0x40;
                } else {
                    _gczoombox_entrypoint_18(arg0->unk120[GD_IDX()]);
                }
            }
            if ((s32)(*(u32*)((u8*)arg0 + 0x15C) << 17) < 0) {
                _gczoombox_entrypoint_11(arg0->unk120[GD_IDX()]);
                *(u8*)((u8*)arg0 + 0x15E) &= 0xFFBF;
            }
            if (ret == -1) {
                idx = GD_IDX();
                cnt = GD_B116(idx);
                e = GD_P104(idx) + cnt * 8;
                while (*(s16*)e == GD_S118(idx) && (cnt - GD_B116(idx)) < 8 && *(s16*)(e + 8) != -11 && *(s16*)(e + 8) != -10) {
                    vals[cnt - GD_B116(idx)] = *(s32*)(e + 4);
                    cnt++;
                    idx = GD_IDX();
                    e = GD_P104(idx) + cnt * 8;
                }
                _gczoombox_entrypoint_32(arg0->unk120[idx]);
                idx = GD_IDX();
                _gczoombox_entrypoint_7(arg0->unk120[idx], cnt - GD_B116(idx), vals);
                GD_B116(GD_IDX()) = cnt;
            } else {
                _gczoombox_entrypoint_32(arg0->unk120[GD_IDX()]);
                _gczoombox_entrypoint_8(arg0->unk120[GD_IDX()], (char*)arg0);
                GD_B116(GD_IDX())++;
            }
            func_80800A50_gcdialogexec(arg0, 3);
            return;
        }
        break;
    case 3:
        flags = *(u16*)((u8*)arg0 + 0x15A);
        if ((flags & 1) && btnA[1] == 1) {
            func_80800A50_gcdialogexec(arg0, 6);
            return;
        }
        if ((flags & 0x40) == 0) {
            if (flags & 0x80) {
                v = func_80015F0C(0, 1);
            } else {
                v = func_80015F0C(0, 0);
            }
            if (v == 1) {
                func_80800A50_gcdialogexec(arg0, 6);
                return;
            }
        }
        break;
    case 4:
        if (btnA[0] == 1) {
            *(u8*)((u8*)arg0 + 0x160) = 1;
            _gcaudiolist_entrypoint_0(6);
        } else if (btnA[1] == 1) {
            *(u8*)((u8*)arg0 + 0x160) = 0;
            _gcaudiolist_entrypoint_0(7);
        }
        if (*(s8*)((u8*)arg0 + 0x160) != -1) {
            func_80800A50_gcdialogexec(arg0, 0xA);
        }
        break;
    case 5:
    case 6:
        break;
    case 7:
        func_80800A50_gcdialogexec(arg0, 0);
        break;
    default:
        break;
    }
}
#endif
