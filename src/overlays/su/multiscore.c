#define _fxdialog_entrypoint_4 _fxdialog_entrypoint_4_header_proto
#include "common.h"
#include "ba/deathmatch.h"
#include "core2/1ECE0B0.h"
#undef _fxdialog_entrypoint_4

typedef struct {
    u8 unk0;
    u8 unk1;
    u16 unk2;
    u8 unk4;
    u8 unk5;
    u8 unk6;
    u8 unk7;
    s16 unk8;
    s8 unkA;
    s8 unkB;
    s8 unkC;
    s8 unkD;
    u8 padE[2];
    f32 unk10;
} MsText;

typedef struct {
    u8 unk0;
    u8 unk1;
    s16 unk2;
    u8 unk4;
    u8 unk5;
    u8 unk6;
    u8 unk7;
    s16 unk8;
    u8 padA[6];
    f32 unk10;
    f32 unk14;
    f32 unk18;
    s32 unk1C;
} MsCell; /* 0x20 */

typedef struct {
    s32 unk0;
    s32 unk4[15];
    MsCell cells[7];
    u8 pad120[0x1C];
} MsData; /* 0x13C */

typedef struct {
    u8 pad0[0x28];
    MsCell cells[7];
} MsPlayer; /* 0x120 */

typedef struct {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
    s16 unk8;
} MsScore;

extern s32 D_808014B0_sumultiscore[];
s32 _gcstatusDll_entrypoint_13();
s32 _gcstatusDll_entrypoint_11(void);
s32 func_800D3948();
void func_800AA200(s32);
void func_800AA20C(s32, s32);

typedef struct {
    s32 unk0;
    u8 pad4[0x24];
    s16 f0;
    s16 f1;
    s16 f2;
    s16 f3;
    s16 f4;
    s16 f5;
    s16 f6;
    s16 f7;
    s16 f8;
    s16 f9;
    s16 f10;
    s16 f11;
    u8 pad40[0x4D8];
    s32 count; /* 0x518 */
} MsSetup;

typedef struct {
    s16 q[12];
    MsCell cells[7];
    u8 padF8[0x40];
    s32 slot; /* 0x138 */
} MsRow; /* 0x13C */

typedef struct {
    u8 pad0[0x160];
    s32 slot;         /* 0x160 */
} MsSlot;

typedef struct {
    s32 unk0;
    s32 unk4[15];
} MsHdr;

typedef struct {
    s32 unk0;
    s32 unk4[9];
    MsRow rows[6];
} MsBoard;

void sumultiscore_entrypoint_4(MsSetup *arg0, s32 arg1, s32 arg2, s32 arg3);
void func_80801340_sumultiscore(MsText *arg0, s32 arg1);
void func_800A8A04(s32 arg0, s32 *arg1, s32 *arg2, s32 *arg3, s32 *arg4);
s32 func_800A940C(s32);
int ml_timer_update(f32 *, f32);
f32 time_getDelta(void);
f32 func_80013970(f32);
f32 mlAbsF(f32);
s32 _badeathmatch_entrypoint_9(PlayerState *, s32);
s32 func_8001210C(s32);
void graphics_setTextFont(s32);
void graphics_setTextAlpha(s32);
void func_800B80D0(GraphicsBuffers *);
void func_800B8E28(GraphicsBuffers *, s32, s32, char *);

s32 sumultiscore_entrypoint_2(s32 *arg0, s32 *arg1, s32 *arg2, s32 arg3, s32 arg4);

void sumultiscore_entrypoint_9(MsData *arg0, s32 arg1, s32 arg2, s32 arg3);

void sumultiscore_entrypoint_0(s32 *arg0, s32 *arg1, s32 arg2) {
    s32 i;
    s32 j;
    s32 tmp;

    for (i = 1; i < arg2; i++) {
        for (j = i; j > 0 && arg0[j - 1] < arg0[j]; j--) {
            tmp = arg0[j];
            arg0[j] = arg0[j - 1];
            arg0[j - 1] = tmp;
            tmp = arg1[j];
            arg1[j] = arg1[j - 1];
            arg1[j - 1] = tmp;
        }
    }
}

void sumultiscore_entrypoint_1(s32 *arg0, s32 *arg1, s32 arg2) {
    s32 i;
    s32 j;
    s32 tmp;

    for (i = 1; i < arg2; i++) {
        for (j = i; j > 0 && arg0[j] < arg0[j - 1]; j--) {
            tmp = arg0[j];
            arg0[j] = arg0[j - 1];
            arg0[j - 1] = tmp;
            tmp = arg1[j];
            arg1[j] = arg1[j - 1];
            arg1[j - 1] = tmp;
        }
    }
}

void func_80800140_sumultiscore(s32 *arg0, s32 *arg1, s32 *arg2, s32 arg3) {
    s32 i;
    s32 rank;

    rank = 1;
    for (i = 0; i < arg3; i++) {
        if (rank >= 2 && arg0[i] == arg0[i - 1]) {
            arg2[i] = arg2[i - 1];
            arg1[i] = 1;
            arg1[i - 1] = 1;
        } else {
            arg2[i] = rank;
        }
        rank++;
    }
}

s32 sumultiscore_entrypoint_2(s32 *arg0, s32 *arg1, s32 *arg2, s32 arg3, s32 arg4) {
    s32 order[4];
    s32 rank[4];
    s32 val[4];
    s32 unk[4];
    s32 i;
    s32 n;

    for (i = 0; i < arg4; i++) {
        order[i] = i;
        val[i] = arg0[i];
        unk[i] = 0;
    }
    if (arg3 == 0) {
        sumultiscore_entrypoint_0(val, order, arg4);
        func_800AA200(0);
    } else {
        sumultiscore_entrypoint_1(val, order, arg4);
        func_800AA200(1);
    }
    func_80800140_sumultiscore(val, unk, rank, arg4);
    for (i = 0; i < arg4; i++) {
        arg1[order[i]] = rank[i];
        arg2[order[i]] = unk[i];
    }
    if (func_800D3948()) {
        n = _gcstatusDll_entrypoint_11();
        for (i = 0; i < n; i++) {
            func_800AA20C(i, arg0[i]);
        }
    }
    if (rank[0] == rank[1]) {
        return 0;
    }
    return order[0] + 1;
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/su/multiscore/sumultiscore_entrypoint_3.s")
#else
// NONMATCHING: same ops and offsets; the four s32 locals sit 8 bytes higher in the frame (original has 8 bytes of padding above them); register numbers
void sumultiscore_entrypoint_3(MsSetup *arg0) {
    s32 a;
    s32 b;
    s32 c;
    s32 d;
    s32 i;
    MsRow *row;
    MsRow *cur;

    arg0->count = _gcstatusDll_entrypoint_11();
    row = (MsRow *)((u8 *)arg0 + 0x28);
    for (i = 0; i < arg0->count; i++) {
        cur = row;
        func_800A8A04(func_800A940C(i), &a, &b, &c, &d);
        row++;
        row[-1].q[0] = a + 0x1C;
        row[-1].q[1] = b + 0xE;
        row[-1].q[2] = c / 2 + a;
        row[-1].q[3] = b + 0xE;
        row[-1].q[4] = c + a - 0x1C;
        row[-1].q[5] = b + 0xE;
        row[-1].q[6] = a + 0x1C;
        row[-1].q[7] = d + b - 0xE;
        row[-1].q[8] = c + a - 0x1C;
        cur->q[9] = d + b - 0xE;
        cur->q[10] = c / 2 + a;
        cur->q[11] = d / 2 + b;
    }
    arg0->unk0 = 0;
    sumultiscore_entrypoint_4(arg0, 0, 5, 0);
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/su/multiscore/sumultiscore_entrypoint_4.s")
#else
// NONMATCHING: address mode of cell stores (+0x40 base added after first store), s1/s0 init order, rodata labels
void sumultiscore_entrypoint_4(MsSetup *arg0, s32 arg1, s32 arg2, s32 arg3) {
    s32 i;
    MsData *row;
    MsText *cell;

    row = (MsData *)arg0;
    for (i = 0; i < arg0->count; i++, row++) {
        cell = (MsText *)((u8 *)row + ((MsData *)arg0)->unk0 * 0x20 + 0x40);
        cell->unk0 = arg1;
        cell->unk1 = arg2;
        cell->unk4 = 0;
        cell->unk5 = 0xFF;
        cell->unk8 = 0;
        cell->unkA = 5;
        cell->unkB = 0;
        cell->unkC = -5;
        cell->unkD = 0;
        cell->unk6 = arg3;
        switch (arg1) {
        case 0:
            cell->unk5 = 0;
            break;
        case 1:
            cell->unk2 = 0xB4D;
            cell->unk10 = 0.4f;
            break;
        case 2:
        case 5:
            func_80801340_sumultiscore(cell, i);
            break;
        case 3:
            cell->unk2 = 0xB81;
            cell->unk10 = 0.5f;
            break;
        case 4:
            cell->unk2 = 0xC14;
            cell->unk10 = 0.5f;
            break;
        case 6:
            cell->unk2 = 0xB89;
            cell->unk10 = 0.75f;
            cell->unkA = 10;
            cell->unkC -= 5;
            break;
        case 7:
            cell->unk2 = 0xB8B;
            cell->unk10 = 0.75f;
            cell->unkC -= 5;
            break;
        case 8:
            func_80801340_sumultiscore(cell, i);
            break;
        }
    }
    ((MsData *)arg0)->unk4[arg1] = ((MsData *)arg0)->unk0;
    ((MsData *)arg0)->unk0++;
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/su/multiscore/sumultiscore_entrypoint_5.s")
#else
// NONMATCHING: same operations; addu operands swapped, sw a3 / sb zero store order, v1 spill at sp+24 not sp+28
void sumultiscore_entrypoint_5(MsData *arg0, s32 arg1, s32 arg2, s32 arg3) {
    u8 *row;
    MsRow *p;
    MsCell *old;
    MsCell *dst;
    MsCell *src;

    row = (u8 *)arg0 + arg1 * 0x13C;
    p = (MsRow *)(row + 0x28);
    src = (MsCell *)(row + 0x40 + arg0->unk4[arg2] * 0x20);
    dst = (MsCell *)(row + 0x40 + arg0->unk4[0] * 0x20);
    if (*(s32 *)(row + 0x160) != 0) {
        old = &p->cells[arg0->unk4[p->slot]];
        old->unk6 = dst->unk6;
    }
    p->slot = arg2;
    dst->unk1 = src->unk1;
    dst->unk1C = arg3;
    dst->unk10 = src->unk10;
    dst->unk6 = src->unk6;
    src->unk6 = 0;
    if (arg2 == 3) {
        dst->unk4 = 0;
        dst->unk2 = D_808014B0_sumultiscore[arg3];
        dst->unk8 = _badeathmatch_entrypoint_9(character_getPlayerState(arg1), arg3);
        dst->unk5 = 0;
        dst->unk14 = 1.0f;
    }
}
#endif

typedef struct {
    u8 pad0[5];
    u8 unk5;
    u8 unk6;
    u8 pad7[0xD];
    f32 unk14;
} MsFade;

f32 func_800138D0(f32);
void func_80800BFC_sumultiscore(MsData *arg0, s32 arg1, MsCell *arg2);
void func_80800D24_sumultiscore(s32 arg0, s32 arg1, MsScore *arg2);
void func_80800D54_sumultiscore(s32 arg0, s32 arg1, s32 arg2);
void func_80800D64_sumultiscore(s32 arg0, s32 arg1, MsScore *arg2);
void func_80800DD0_sumultiscore(s32 arg0, s32 arg1, MsFade *arg2);
void func_80800E84_sumultiscore(s32 arg0, s32 arg1, s32 arg2);

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/su/multiscore/sumultiscore_entrypoint_6.s")
#else
// NONMATCHING: inner loop strength-reduced to pointer walk vs original indexed j*0x20; s0 re-materialised; registers; rodata labels
void sumultiscore_entrypoint_6(MsSetup *arg0) {
    s32 i;
    s32 j;
    MsCell *cell;
    MsRow *row;

    for (i = 0; i < arg0->count; i++) {
        row = (MsRow *)((u8 *)arg0 + i * 0x13C + 0x28);
        for (j = 0; j < arg0->unk0; j++) {
            cell = &row->cells[j];
            if (cell->unk18 != 0.0f) {
                ml_timer_update(&cell->unk18, time_getDelta());
                cell->unk5 = (s32)(mlAbsF(func_800138D0((cell->unk18 - (s32)cell->unk18) * 720.0f)) * 255.99f);
            }
            switch (cell->unk0) {
            case 0:
                func_80800BFC_sumultiscore((MsData *)arg0, i, cell);
                break;
            case 1:
                func_80800D24_sumultiscore((s32)arg0, i, (MsScore *)cell);
                break;
            case 2:
                func_80800D54_sumultiscore((s32)arg0, i, (s32)cell);
                break;
            case 3:
                func_80800D64_sumultiscore((s32)arg0, i, (MsScore *)cell);
                break;
            case 4:
                func_80800DD0_sumultiscore((s32)arg0, i, (MsFade *)cell);
                break;
            case 5:
                func_80800E84_sumultiscore((s32)arg0, i, (s32)cell);
                break;
            }
        }
    }
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/su/multiscore/func_80800BFC_sumultiscore.s")
#else
// NONMATCHING: frame 64 vs 56; arg2->unk1C loaded before the call and spilled; register numbers
void func_80800BFC_sumultiscore(MsData *arg0, s32 arg1, MsCell *arg2) {
    MsData *row;
    MsSlot *ply;
    s32 k;

    if (arg2->unk6 != 0) {
        row = &arg0[arg1];
        ply = (MsSlot *)row;
        if (ply->slot == 3) {
            arg2->unk8 = _badeathmatch_entrypoint_9(character_getPlayerState(arg1), arg2->unk1C);
        }
        if (ml_timer_update(&arg2->unk14, time_getDelta())) {
            k = arg0->unk4[ply->slot];
            row->cells[k].unk6 = arg2->unk6;
            ply->slot = 0;
            arg2->unk6 = 0;
        } else {
            arg2->unk5 = (s32)(mlAbsF(func_80013970((arg2->unk14 - (s32)arg2->unk14) * 752.0f)) * 255.99f);
        }
    }
}
#endif

void func_80800D24_sumultiscore(s32 arg0, s32 arg1, MsScore *arg2) {
    arg2->unk8 = character_getCurrentHealth(arg1);
}

void func_80800D54_sumultiscore(s32 arg0, s32 arg1, s32 arg2) {
}
void func_80800D64_sumultiscore(s32 arg0, s32 arg1, MsScore *arg2) {
    s32 idx;

    idx = _badeathmatch_entrypoint_6(character_getPlayerState(arg1));
    arg2->unk2 = D_808014B0_sumultiscore[idx];
    arg2->unk8 = _badeathmatch_entrypoint_9(character_getPlayerState(arg1), idx);
}

void func_80800DD0_sumultiscore(s32 arg0, s32 arg1, MsFade *arg2) {
    if (arg2->unk14 != 0.0f) {
        ml_timer_update(&arg2->unk14, time_getDelta());
        if (arg2->unk6 == 0) {
            arg2->unk6 = 1;
            arg2->unk5 = 0;
        } else {
            arg2->unk5 = ml_min_i(arg2->unk5 + 0x20, 0xFF);
        }
    } else if (arg2->unk6) {
        if (arg2->unk5 > 0x20) {
            arg2->unk5 -= 0x20;
        } else {
            arg2->unk6 = 0;
        }
    }
}

void func_80800E84_sumultiscore(s32 arg0, s32 arg1, s32 arg2) {
}
void sumultiscore_entrypoint_7(MsData *arg0, s32 arg1, s32 arg2, s32 arg3) {
    s32 idx = arg0->unk4[arg2];

    arg3 += arg0[arg1].cells[idx].unk8;
    sumultiscore_entrypoint_9(arg0, arg1, arg2, arg3);
}

s16 sumultiscore_entrypoint_8(MsData *arg0, s32 arg1, s32 arg2) {
    s32 idx = arg0->unk4[arg2];

    return arg0[arg1].cells[idx].unk8;
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/su/multiscore/sumultiscore_entrypoint_9.s")
#else
// NONMATCHING: row+idx*32 sum CSE'd (original recomputes it in the if body); register numbers
void sumultiscore_entrypoint_9(MsData *arg0, s32 arg1, s32 arg2, s32 arg3) {
    s32 idx;
    MsData *row;

    idx = arg0->unk4[arg2];
    row = &arg0[arg1];
    row->cells[idx].unk8 = arg3;
    if (arg2 == 4) {
        row->cells[idx].unk14 = 1.0f;
    }
}
#endif

void sumultiscore_entrypoint_10(MsData *arg0, s32 arg1) {
    s32 idx = arg0->unk4[5];

    arg0[arg1].cells[idx].unk7 = 1;
}

void sumultiscore_entrypoint_11(MsData *arg0, s32 arg1, s32 arg2, f32 arg3) {
    s32 idx = arg0->unk4[arg2];

    arg0[arg1].cells[idx].unk18 = arg3;
}

typedef struct {
    u16 x;
    u16 y;
} MsPos;

void func_80801160_sumultiscore(MsPos *arg0, MsText *arg1, s32 arg2);
void func_808011E0_sumultiscore(MsPos *arg0, MsText *arg1, s32 arg2, GraphicsBuffers *arg3);

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/su/multiscore/sumultiscore_entrypoint_12.s")
#else
// NONMATCHING: s0/s1 swapped (original keeps j in s0 and the cell pointer in s1); IDO strength-reduces
// the &cells[j] argument to addiu 24(pointer) where the original recomputes j*0x20 each time, and it
// fills the bne delay slot (bnel) where the original leaves bne and puts the addiu in the slot. The
// shared header declares graphics_setTextColors(s8,...), so 0xFF folds to li -1 where the original
// has li 255 (same value reaching the s8 parameter; see ch/credits.c for the same near-miss)
void sumultiscore_entrypoint_12(MsSetup *arg0, GraphicsBuffers *arg1, s32 arg2) {
    s32 i;
    s32 j;
    MsRow *row;
    MsCell *cell;

    for (i = 0; i < arg0->count; i++) {
        row = (MsRow *)((u8 *)arg0 + i * 0x13C + 0x28);
        for (j = 0; j < arg0->unk0; j++) {
            cell = &row->cells[j];
            if (cell->unk6 == arg2) {
                func_80801160_sumultiscore((MsPos *)row, (MsText *)cell, (s32)arg1);
            }
        }
    }
    graphics_resetTextParams();
    graphics_setTextFont(3);
    graphics_setTextColors(0xFF, 0xFF, 0xFF);
    func_800B7F14(arg1);
    for (i = 0; i < arg0->count; i++) {
        row = (MsRow *)((u8 *)arg0 + i * 0x13C + 0x28);
        for (j = 0; j < arg0->unk0; j++) {
            cell = &row->cells[j];
            if (cell->unk6 == arg2) {
                func_808011E0_sumultiscore((MsPos *)row, (MsText *)cell, i, arg1);
            }
        }
    }
    func_800B811C(arg1);
}
#endif

void _fxdialog_entrypoint_4(s32, s32, s32, f32, f32, s32, s32);

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/su/multiscore/func_80801160_sumultiscore.s")
#else
// NONMATCHING: register numbers of the unkC/unkD/x/y loads (t8/t9 and t0/t1 swapped)
void func_80801160_sumultiscore(MsPos *arg0, MsText *arg1, s32 arg2) {
    s32 x;
    s32 y;

    x = arg1->unkC + arg0[arg1->unk1].x;
    y = arg1->unkD + arg0[arg1->unk1].y;
    _fxdialog_entrypoint_1(x, y);
    _fxdialog_entrypoint_2(arg1->unk10);
    _fxdialog_entrypoint_4(arg2, arg1->unk2, arg1->unk4, 0.0f, 0.0f, arg1->unk5, 0);
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/su/multiscore/func_808011E0_sumultiscore.s")
#else
// NONMATCHING: register numbers of the unkA/unkB/x/y loads (t8/t9, t1/t2 swapped); halving branch laid out as beqzl/b instead of bnezl; float and "%d" constants at .rodata+offset, not the R_ labels
void func_808011E0_sumultiscore(MsPos *arg0, MsText *arg1, s32 arg2, GraphicsBuffers *arg3) {
    char buf[16];
    s32 x;
    s32 y;
    s32 alpha;

    x = arg1->unkA + arg0[arg1->unk1].x;
    y = arg1->unkB + arg0[arg1->unk1].y;
    if (arg1->unk0 == 5) {
        if (arg1->unk7 == 0 || func_8001210C(8) == 0) {
            alpha = arg1->unk5 >> 1;
        } else {
            alpha = arg1->unk5;
        }
        graphics_setTextFont(0);
        graphics_setTextAlpha(alpha);
        func_800B80D0(arg3);
        sprintf(buf, "PLAYER %d", arg2 + 1);
        func_800B8E28(arg3, x - 0x20, y - 0xC, buf);
    }
    alpha = (s32)((f32)arg1->unk5 * 0.667f);
    graphics_setTextFont(3);
    graphics_setTextAlpha(alpha);
    func_800B80D0(arg3);
    sprintf(buf, "%d", arg1->unk8);
    func_800B8E28(arg3, x, y, buf);
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/su/multiscore/func_80801340_sumultiscore.s")
#else
// NONMATCHING: float constants resolve to .rodata+92/96/100/104 instead of the R_ labels; lui/lwc1 scheduled after addiu/sb
void func_80801340_sumultiscore(MsText *arg0, s32 arg1) {
    switch (_gcstatusDll_entrypoint_13(arg1)) {
        case 2:
            arg0->unk2 = 0xBD9;
            arg0->unkC -= 5;
            arg0->unk10 = 0.6f;
            break;
        case 3:
            arg0->unk2 = 0xBD0;
            arg0->unkC -= 5;
            arg0->unk10 = 0.6f;
            break;
        case 4:
            arg0->unk2 = 0xBAB;
            arg0->unkC -= 7;
            arg0->unk10 = 0.7f;
            break;
        case 5:
            arg0->unk2 = 0xBA2;
            arg0->unkC -= 6;
            arg0->unk10 = 0.6f;
            break;
        default:
            arg0->unk2 = 0xB50;
            arg0->unkA += 10;
            arg0->unk10 = 0.5f;
            break;
    }
}
#endif
