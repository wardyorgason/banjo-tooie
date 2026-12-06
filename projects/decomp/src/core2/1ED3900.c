/* core2/1ED3900.h declares func_800FA9F4(s32, f32); the original passes the second argument on as raw bits. */
#define __CORE2_1ED3900_H__
#include "common.h"
#include "sc/infobar.h"

void func_800FA240(s32, s32);
void func_800FA6B8(s32, u32, u32);
s32 func_800FA708(u32 amount, s32 positionSlot, s32 icon, u32 style);
s32 func_800FA818(s32, s32);
s32 func_800FA8E8(s32, s32);
int func_800FA934(s32, s32);
void func_800FA9B4(s32, u32);
s32 func_800FAAB4(s32, s32);
void func_800FA130(s32, s32);
void _scinfobar_entrypoint_2(s32);
s32 _scinfobar_entrypoint_21(s32);

typedef struct {
    s16 unk0;
    s16 unk2;
    u8 unk4;
    u8 unk5;
    s16 unk6;
    s16 unk8;
    s8 unkA;
    s8 unkB;
    u8 unkC;
    s8 unkD;
    s8 unkE;
    s8 unkF;
    s8 unk10;
    u8 unk11;
    u8 unk12;
    s8 unk13;
    f32 unk14;
    s32 unk18;
}UNKD_80123880;

extern UNKD_80123880 D_80123880[];
extern UNKD_80123880 D_80123DC0[];
extern u8 D_801357B0;

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core2/1ED3900/func_800FA010.s")
#else
// NONMATCHING: both loops unrolled (sum 4x, slot loop 2x) where the original emits plain loops;
// D_80123880 re-materialised with lui/addiu for the stores instead of one base register
void func_800FA010(void) {
    UNKD_80123880 *slot;
    s8 *bp;
    f32 sum;
    u32 i;

    slot = D_80123880;
    do {
        slot->unk10 = 0;
        slot++;
    } while (slot < D_80123DC0);

    sum = 0.0f;
    bp = (s8 *)D_80123DC0;
    i = 0;
    do {
        sum += *bp;
        i++;
        bp++;
    } while (i < 10);

    slot = D_80123880;
    do {
        if (slot->unk4 & 1) {
            slot->unkA = 0;
        } else {
            slot->unkA = 1 - slot->unk4;
        }
        if (slot->unk4 & 1) {
            slot->unkB = slot->unk4 - 2;
        } else {
            slot->unkB = 0;
        }
        slot->unk6 = slot->unk0 - slot->unkA * sum;
        slot->unk8 = slot->unk2 - slot->unkB * sum;
        slot->unkC = 0;
        slot->unk11 = 0;
        slot->unk12 = 0;
        slot++;
    } while (slot != D_80123DC0);

    D_801357B0 = 1;
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core2/1ED3900/func_800FA130.s")
#else
// NONMATCHING: frame 8 bytes too big (sp+0x1C vs sp+0x18), two loads reordered
s32 _scinfobar_entrypoint_0(s32, s32, s32);
void _scinfobar_entrypoint_1(s32);
void _scinfobar_entrypoint_6(s32, s32);

void func_800FA130(s32 arg0, s32 arg1) {
    UNKD_80123880 *slot;

    slot = &D_80123880[arg0];
    if (arg1 == slot->unkC) {
        return;
    }
    slot->unkC = arg1;
    switch (arg1) {
    case 1:
        if (slot->unk18 == 0) {
            slot->unk18 = _scinfobar_entrypoint_0(slot->unkE, slot->unk5, slot->unk12);
        }
        break;
    case 2:
        if (slot->unk6 != slot->unk0 || slot->unk8 != slot->unk2) {
            slot->unk6 = slot->unk0;
            slot->unk8 = slot->unk2;
        }
        if (slot->unk11 == 0) {
            _scinfobar_entrypoint_6(slot->unk18, 1);
        }
        break;
    case 3:
        _scinfobar_entrypoint_6(slot->unk18, 0);
        break;
    case 0:
        if (slot->unk18 != 0) {
            _scinfobar_entrypoint_1(slot->unk18);
            slot->unk18 = 0;
        }
        break;
    }
}
#endif

void func_800FA240(s32 arg0, s32 arg1) {
    UNKD_80123880 *slot;

    slot = &D_80123880[arg0];
    slot->unk10 = arg1;
    switch (arg1) {
    case 0:
        if ((u8)slot->unkC != 0) {
            func_800FA130(arg0, 3);
        }
        break;
    case 1:
        if ((u8)slot->unkC != 2) {
            func_800FA130(arg0, 1);
        }
        break;
    }
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core2/1ED3900/func_800FA2C0.s")
#else
// NONMATCHING: register allocation, scheduling and D_80123880 base rematerialisation only
void func_800FA2C0(void)
{
    UNKD_80123880 *slot;
    f32 delta;
    s32 i;
    s32 step;

    delta = time_getDelta();
    slot = D_80123880;
    for (i = 0; i < 0x30; i++, slot++) {
        if (*(u8 *)((u8 *)slot + 0x10) != 1) {
            continue;
        }
        if (!func_800FA874(i, slot->unkE)) {
            continue;
        }
        if (!(0.0f <= slot->unk14)) {
            continue;
        }
        slot->unk14 -= delta;
        if (slot->unk14 < 0.0f) {
            slot->unk14 = 0.0f;
            func_800FA240(i, 0);
        }
    }
    slot = D_80123880;
    for (i = 0; i < 0x30; i++, slot++) {
        if (slot->unk18 != 0) {
            _scinfobar_entrypoint_2(slot->unk18);
        }
        switch (slot->unkC) {
        case 1:
            step = slot->unkD;
            if ((u32)step < 10) {
                slot->unk6 += slot->unkA * ((s8 *)D_80123DC0)[step];
                slot->unk8 += slot->unkB * ((s8 *)D_80123DC0)[step];
                slot->unkD = step + 1;
            }
            if ((u32)slot->unkD >= 10) {
                slot->unkD = 10;
                func_800FA130(i, 2);
            }
            break;
        case 2:
            if (_scinfobar_entrypoint_21(slot->unk18) && !slot->unk11) {
                _scinfobar_entrypoint_6(slot->unk18, 1);
            }
            break;
        case 3:
            if (_scinfobar_entrypoint_21(slot->unk18)) {
                step = slot->unkD;
                if (step > 0) {
                    slot->unkD = step - 1;
                    slot->unk6 -= slot->unkA * ((s8 *)D_80123DC0)[step];
                    slot->unk8 -= slot->unkB * ((s8 *)D_80123DC0)[step];
                }
                if (step <= 0) {
                    slot->unkD = 0;
                    func_800FA130(i, 0);
                }
            }
            break;
        }
    }
}
#endif

extern UNKD_80123880 D_801239B4[];
extern UNKD_80123880 D_80123998[];
extern UNKD_80123880 D_80123D6C[];
extern UNKD_80123880 D_80123DC0[];
extern u8 D_801357B0;
void *defrag(void *);
void _scinfobar_entrypoint_24(s32, s32, s32, s32);

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core2/1ED3900/func_800FA508.s")
#else
// NONMATCHING: register choice and loop-body scheduling only
void func_800FA508(s32 arg0) {
    UNKD_80123880 *slot;
    s32 cond;
    s32 ok;

    if (D_801357B0 == 0) {
        return;
    }
    cond = func_800A9C98() != 0;
    if (!cond) {
        cond = func_800DB9B0() != 0;
    }
    slot = D_80123880;
    do {
        ok = slot != D_801239B4 && slot != D_80123998 && slot != D_80123D6C;
        if (slot->unk18 != 0 && !(ok && cond)) {
            _scinfobar_entrypoint_24(arg0, (s32)slot->unk18, slot->unk6, slot->unk8);
        }
        slot++;
    } while (slot != D_80123DC0);
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core2/1ED3900/func_800FA608.s")
#else
// NONMATCHING: $a0 vs $v0 in the loop load/call, addiu order
void func_800FA608(void) {
    UNKD_80123880 *slot;

    slot = D_80123880;
    do {
        if (slot->unk18 != 0) {
            slot->unk18 = (s32)defrag(slot->unk18);
        }
        slot++;
    } while (slot != D_80123DC0);
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core2/1ED3900/func_800FA660.s")
#else
// NONMATCHING: the two addiu address materialisations are ordered differently
void _scinfobar_entrypoint_1(s32);

void func_800FA660(void) {
    UNKD_80123880 *slot;
    UNKD_80123880 *end;

    slot = D_80123880;
    end = D_80123DC0;
    do {
        if (slot->unk18 != 0) {
            _scinfobar_entrypoint_1(slot->unk18);
            slot->unk18 = 0;
        }
        slot++;
    } while (slot != end);
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core2/1ED3900/func_800FA6B8.s")
#else
// NONMATCHING: the slot pointer is spilled to sp+0x18 instead of sp+0x1C
void _scinfobar_entrypoint_3(s32, u32);
void _scinfobar_entrypoint_8(s32, u32);

void func_800FA6B8(s32 arg0, u32 arg1, u32 arg2) {
    UNKD_80123880 *slot;

    slot = &D_80123880[arg0];
    _scinfobar_entrypoint_3(slot->unk18, arg1);
    _scinfobar_entrypoint_8(slot->unk18, arg2);
}
#endif

s32 func_800FA708(u32 amount, s32 positionSlot, s32 icon, u32 style)
{
    if ((icon != D_80123880[positionSlot].unkE) || (style != D_80123880[positionSlot].unk12))
    {
        if ((D_80123880[positionSlot].unk18 != 0) && (_scinfobar_entrypoint_23(D_80123880[positionSlot].unk18) != 0))
        {
            return 0;
        }
        if ((D_80123880[positionSlot].unk18 != 0) && (_scinfobar_entrypoint_7(D_80123880[positionSlot].unk18, icon) == 0))
        {
            return 0;
        }
    }

    D_80123880[positionSlot].unk11 = 0;
    D_80123880[positionSlot].unkE = icon;
    D_80123880[positionSlot].unk12 = style;

    func_800FA240(positionSlot, 1);
    D_80123880[positionSlot].unk14 = 2.0f;
    if ((_scinfobar_entrypoint_16(D_80123880[positionSlot].unk18) != icon) && (_scinfobar_entrypoint_22(D_80123880[positionSlot].unk18) != 0))
    {
        _scinfobar_entrypoint_6(D_80123880[positionSlot].unk18, 0);
    }
    func_800FA6B8(positionSlot, style, amount);
    return 1;
}

s32 func_800FA818(s32 arg0, s32 arg1) {
    UNKD_80123880 *slot;

    slot = &D_80123880[arg0];
    if (slot->unk18 == 0 || arg1 != slot->unkE) {
        return 0;
    }
    func_800FA240(arg0, 0);
    return 1;
}

int func_800FA874(s32 arg0, s32 arg1) {
    UNKD_80123880 *slot;

    slot = &D_80123880[arg0];
    if (slot->unk18 == 0 || arg1 != slot->unkE) {
        return 0;
    }
    return slot->unkC == 2 && _scinfobar_entrypoint_22(slot->unk18);
}

s32 func_800FA8E8(s32 arg0, s32 arg1) {
    UNKD_80123880 *slot;

    slot = &D_80123880[arg0];
    if (slot->unk18 == 0 || arg1 != slot->unkE) {
        return -1;
    }
    return (u8)slot->unkC != 0;
}

s32 _scinfobar_entrypoint_21(s32);

int func_800FA934(s32 arg0, s32 arg1) {
    UNKD_80123880 *slot;

    slot = &D_80123880[arg0];
    if (slot->unk18 == 0 || arg1 != slot->unkE) {
        return -1;
    }
    return slot->unkC == 2 && _scinfobar_entrypoint_21(slot->unk18);
}

extern u8 D_801357B0;
void func_800FA9A8(s32 arg0) {
    D_801357B0 = arg0;
}

void _scinfobar_entrypoint_9(s32, u32);

void func_800FA9B4(s32 arg0, u32 arg1) {
    if (D_80123880[arg0].unk18 != 0) {
        _scinfobar_entrypoint_9(D_80123880[arg0].unk18, arg1);
    }
}

void _scinfobar_entrypoint_4(s32, s32);

void func_800FA9F4(s32 arg0, s32 arg1) {
    if (D_80123880[arg0].unk18 != 0) {
        _scinfobar_entrypoint_4(D_80123880[arg0].unk18, arg1);
    }
}

void _scinfobar_entrypoint_5(s32, s32);

void func_800FAA34(s32 arg0) {
    if (D_80123880[arg0].unk18 != 0) {
        _scinfobar_entrypoint_5(D_80123880[arg0].unk18, 1);
    }
}

void func_800FAA74(s32 arg0) {
    if (D_80123880[arg0].unk18 != 0) {
        _scinfobar_entrypoint_5(D_80123880[arg0].unk18, 2);
    }
}

void _scinfobar_entrypoint_6(s32, s32);

s32 func_800FAAB4(s32 arg0, s32 arg1) {
    UNKD_80123880 *slot;

    slot = &D_80123880[arg0];
    if (slot->unk18 == 0) {
        return 0;
    }
    slot->unkE = arg1;
    func_800FA240(arg0, 1);
    if (!_scinfobar_entrypoint_7(slot->unk18, arg1)) {
        return 0;
    }
    slot->unk14 = 2.0f;
    _scinfobar_entrypoint_6(slot->unk18, 0);
    slot->unk11 = 1;
    return 1;
}
