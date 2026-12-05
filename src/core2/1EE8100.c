#include "common.h"

typedef struct SpawnSlot {
    /* 0x00 */ s32 unk0;
    /* 0x04 */ s32 unk4;
    /* 0x08 */ s32 unk8;
    /* 0x0C */ s32 unkC;
    /* 0x10 */ s32 unk10;
    /* 0x14 */ s32 unk14;
    /* 0x18 */ s32 unk18[3];
    /* 0x24 */ f32 unk24;
} SpawnSlot;

typedef struct SpawnData {
    /* 0x00 */ s32 unk0;
    /* 0x04 */ s32 unk4;
    /* 0x08 */ s32 unk8;
    /* 0x0C */ s32 unkC;
    /* 0x10 */ u8 unk10;
    /* 0x11 */ u8 unk11;
    /* 0x12 */ u8 pad12[2];
    /* 0x14 */ SpawnSlot *unk14;
    /* 0x18 */ SpawnSlot *unk18;
} SpawnData;

extern SpawnData D_80137080;
extern s32 D_80137084[];
extern SpawnSlot D_8013709C[];

s32 func_800DF8D4(s32);
void func_800C87B8(s32 *);
s32 func_800DF8B4(s32 *);
s32 func_800DF8CC(s32 *);
s32 func_800DF8BC(s32 *);
f32 func_800DF8C4(f32 *);
void func_800B237C(s32, f32 *, f32 *);
void func_80019224(f32 *, f32 *);
void func_800193C4(f32 *, f32 *);
void func_800DF900(s32 *);
s32 func_800C8760(s32, s32);
s32 func_800C878C(s32, s32, s32);
void func_800C8800(s32, f32 *);
void func_800C883C(s32, f32 *);
void func_800C8900(s32, s32 *);
s32 func_800B2344(s32);
void mlMtxPop(void);
f32 sqrtf(f32);

void *func_8010E810(void);
void *func_8010E81C(f32);
void *func_8010E924(s32, f32 *, f32, f32);
void func_8010EACC(s32, s32, s32);
void func_8010EBE4(s32, s32, s32);

void *func_8010E810(void) {
    return &D_80137080;
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EE8100/func_8010E81C.s")
#else
// NONMATCHING: register numbers, instruction scheduling, and the copy loop's base pointer
// (original keeps src = end-1 in $a3 and stores at 4($v0); mine keeps end and stores at 0($v0));
// the addresses, constants, branches and loop trip count are the same
void *func_8010E81C(f32 arg0) {
    SpawnSlot *slot;
    SpawnSlot *end;
    s32 n;
    s32 *dst;
    s32 *src;

    slot = D_8013709C;
    end = D_80137080.unk14;
    while ((u32)slot < (u32)end) {
        if (arg0 < slot->unk24) {
            break;
        }
        slot++;
    }
    if (slot == end) {
        if ((u32)end < (u32)D_80137080.unk18) {
            D_80137080.unk14 = end + 1;
            return slot;
        }
        return NULL;
    }
    if (D_80137080.unk18 == end) {
        end -= 1;
        D_80137080.unk14 = end;
    }
    dst = (s32 *)(end + 1);
    n = ((u8 *)end - (u8 *)slot) / 0x28 * 0x28;
    src = (s32 *)end;
    while (n > 0) {
        *--dst = *--src;
        n -= 4;
    }
    D_80137080.unk14 = end + 1;
    return slot;
}
#endif

void *func_8010E924(s32 arg0, f32 *arg1, f32 arg2, f32 arg3) {
    SpawnSlot *obj;
    f32 dist;
    f32 diff[3];
    f32 pos[3];
    f32 norm[2];

    func_800C8800(arg0, pos);
    func_800C883C(arg0, norm);
    diff[0] = pos[0] - arg1[0];
    diff[1] = pos[1] - arg1[1];
    diff[2] = pos[2] - arg1[2];
    dist = sqrtf(diff[0] * diff[0] + diff[1] * diff[1] + diff[2] * diff[2]);
    if (norm[1] + arg2 <= dist) {
        return NULL;
    }
    obj = func_8010E81C(dist);
    if (obj == NULL) {
        return NULL;
    }
    obj->unk24 = dist;
    func_800193C4(diff, pos);
    obj->unk0 = (s32)diff[0];
    obj->unk4 = (s32)diff[1];
    obj->unk8 = (s32)diff[2];
    norm[0] /= arg3;
    norm[1] /= arg3;
    obj->unkC = (s32)(norm[0] * 256.0f);
    obj->unk10 = (s32)(norm[1] * norm[1]);
    obj->unk14 = (s32)(16384.0f / (norm[1] - norm[0]));
    func_800C8900(arg0, obj->unk18);
    return obj;
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EE8100/func_8010EACC.s")
#else
// NONMATCHING: float locals 4 bytes higher (dist 0x38 vs 0x34), all else identical
void func_8010EACC(s32 arg0, s32 arg1, s32 arg2) {
    f32 dist;
    f32 vec[3];
    f32 scale;
    s32 item;

    D_80137080.unk18 = D_80137080.unk14 + ((arg1 < 0) ? -arg1 : arg1);
    func_800B237C(func_800DF8B4((s32 *)arg0), vec, &dist);
    scale = func_800DF8C4((f32 *)arg0);
    func_80019224(vec, vec);
    dist *= scale;
    func_800DF900((s32 *)arg0);
    item = func_800C8760(0, 1);
    if (item != 0) {
        do {
            func_8010E924(item, vec, dist, scale);
            item = func_800C878C(item, 0, 1);
        } while (item != 0);
    }
    D_80137080.unk11 = ((u8 *)D_80137080.unk14 - ((u8 *)&D_80137080 + 0x1C)) / 0x28;
    mlMtxPop();
}
#endif

typedef struct {
    /* 0x0 */ s16 unk0;
    /* 0x2 */ s16 unk2;
    /* 0x4 */ s16 unk4;
    /* 0x6 */ u16 unk6;
    /* 0x8 */ u8 unk8;
    /* 0x9 */ u8 unk9;
    /* 0xA */ u8 unkA;
    /* 0xB */ u8 unkB;
    /* 0xC */ u8 unkC;
    /* 0xD */ u8 unkD;
    /* 0xE */ u8 unkE;
    /* 0xF */ u8 unkF;
} LightVert;

typedef struct {
    /* 0x0 */ u8 pad0[6];
    /* 0x6 */ u8 unk6;
    /* 0x7 */ u8 unk7;
    /* 0x8 */ u8 unk8;
    /* 0x9 */ u8 unk9;
} LightEntry;

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EE8100/func_8010EBE4.s")
#else
// NONMATCHING: registers (arg0/arg2 in s1/s0 instead of s0/s7), scheduling, and
// D_80137080/D_8013709C bases re-materialised where the original keeps s8/$a1
void func_8010EBE4(s32 arg0, s32 arg1, s32 arg2) {
    LightEntry *light;
    LightEntry *end;
    LightVert *vert;
    SpawnSlot *slot;
    s32 r;
    s32 g;
    s32 b;
    s32 dx;
    s32 dy;
    s32 dz;
    s32 d2;
    s32 d;
    s32 scale;
    s32 c;

    end = (LightEntry *)(arg2 + func_800B2344(arg0) * 10);
    vert = (LightVert *)(arg0 + 0x18);
    if (D_80137080.unk11 != 0) {
        for (light = (LightEntry *)arg2; light < end; light++, vert++) {
            if ((vert->unk6 & 0x1000) == 0) {
                r = D_80137080.unk4;
                g = D_80137080.unk8;
                b = D_80137080.unkC;
                for (slot = D_8013709C; slot < D_80137080.unk14; slot++) {
                    dx = slot->unk0 - vert->unk0;
                    dy = slot->unk4 - vert->unk2;
                    dz = slot->unk8 - vert->unk4;
                    d2 = dx * dx + dy * dy + dz * dz;
                    if (d2 < slot->unk10) {
                        scale = 0x10000;
                        d = (s32)(sqrtf((f32)d2) * 256.0f);
                        if (slot->unkC < d) {
                            scale = ((0x4000 - ((slot->unk14 * (d - slot->unkC)) >> 8)) << 16) >> 14;
                        }
                        r += (s32)(slot->unk18[0] * scale) >> 16;
                        g += (s32)(slot->unk18[1] * scale) >> 16;
                        b += (s32)(slot->unk18[2] * scale) >> 16;
                    }
                }
                c = ((s32)(light->unk6 * r)) >> 8;
                if (c >= 0x100) {
                    c = 0xFF;
                }
                vert->unkC = c;
                c = ((s32)(light->unk7 * g)) >> 8;
                if (c >= 0x100) {
                    c = 0xFF;
                }
                vert->unkD = c;
                c = ((s32)(light->unk8 * b)) >> 8;
                if (c >= 0x100) {
                    c = 0xFF;
                }
                vert->unkE = c;
            }
        }
    } else {
        r = D_80137080.unk4;
        g = D_80137080.unk8;
        b = D_80137080.unkC;
        for (light = (LightEntry *)arg2; light < end; light++, vert++) {
            if ((vert->unk6 & 0x1000) == 0) {
                vert->unkC = ((s32)(light->unk6 * r)) >> 8;
                vert->unkD = ((s32)(light->unk7 * g)) >> 8;
                vert->unkE = ((s32)(light->unk8 * b)) >> 8;
            }
        }
    }
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EE8100/func_8010EECC.s")
#else
// NONMATCHING: frame 0x28 vs 0x30 (one dead local slot), all else identical
void func_8010EECC(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    s32 sp28;
    s32 sp24;

    D_80137080.unk0 = arg0;
    D_80137080.unk10 = func_800DF8D4(arg0);
    D_80137080.unk14 = D_8013709C;
    func_8010EACC(arg0, arg1, arg3);
    func_800C87B8(&D_80137084);
    sp24 = func_800DF8B4((s32 *)arg0);
    sp28 = func_800DF8CC((s32 *)arg0);
    func_8010EBE4(sp24, sp28, func_800DF8BC((s32 *)arg0));
}
#endif
