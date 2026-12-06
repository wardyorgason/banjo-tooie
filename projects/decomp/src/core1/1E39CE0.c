#include "common.h"

typedef struct Unk80024A5CNode {
    /* 0x0 */ struct Unk80024A5CNode *unk0;
    /* 0x4 */ struct Unk80024A5CNode *unk4;
    /* 0x8 */ s32 unk8;
    /* 0xC */ s16 unkC;
} Unk80024A5CNode;

void func_800221B0(void *, void *);
void func_80022E20(void *, u8);
void func_80022ECC(void *, u8);
void func_80024D90(void *, f32);
void func_80024DD8(void *);
void func_80022D1C(void *);
void func_80024A5C(void *, u8 *);
void func_80024C9C(void *, Unk80024A5CNode *);
void func_80025084(void *, void *, s32);
void func_80026500(void *, void *, s32, s32);
s32 func_8002ABE0(void *, s32 *);
s16 func_80029D54(void *, void *);
s32 func_80029F5C(void *, s32);
void func_80026BE0(void *, s16, void *);
void func_8002A890(void *, s32);
void func_8002A7E0(void *, f32);
f32 func_80028B74(s32);
void func_80020E40(void *, void *);
void func_80020E74(void *);
extern u32 osSetIntMask(u32);

typedef struct {
    /* 0x00 */ s16 unk0;
    /* 0x02 */ u8 unk2;
    /* 0x03 */ u8 unk3;
    /* 0x04 */ u8 unk4;
    /* 0x05 */ u8 unk5;
    /* 0x06 */ u8 unk6;
    /* 0x07 */ u8 unk7;
    /* 0x08 */ u8 unk8;
    /* 0x09 */ u8 unk9;
    /* 0x0A */ u8 unkA;
    /* 0x0B */ u8 unkB;
    /* 0x0C */ f32 unkC;
    /* 0x10 */ u8 unk10;
    /* 0x11 */ u8 unk11;
    /* 0x12 */ u8 unk12;
    /* 0x13 */ u8 unk13;
    /* 0x14 */ f32 unk14;
    /* 0x18 */ s32 unk18;
    /* 0x1C */ s32 unk1C;
    /* 0x20 */ s32 unk20;
    /* 0x24 */ u8 unk24;
    /* 0x25 */ u8 unk25;
    /* 0x26 */ u8 unk26;
    /* 0x27 */ s8 unk27;
    /* 0x28 */ u8 unk28;
    /* 0x29 */ u8 unk29;
    /* 0x2A */ u8 unk2A;
    /* 0x2B */ u8 unk2B;
    /* 0x2C */ u8 unk2C;
    /* 0x2D */ u8 unk2D;
    /* 0x2E */ u8 unk2E;
    /* 0x2F */ u8 unk2F;
    /* 0x30 */ u8 unk30;
    /* 0x31 */ u8 unk31;
    /* 0x32 */ u8 unk32;
    /* 0x33 */ u8 unk33;
    /* 0x34 */ u8 unk34;
    /* 0x35 */ u8 pad35[3];
} Unk80023008Chan; // size 0x38

typedef struct {
    /* 0x00 */ s32 unk0;
    /* 0x04 */ s32 unk4;
    /* 0x08 */ s32 unk8;
    /* 0x0C */ u8 unkC;
    /* 0x0D */ u8 unkD;
    /* 0x0E */ u8 padE[6];
    /* 0x14 */ u8 unk14;
    /* 0x15 */ s8 unk15;
    /* 0x16 */ u8 pad16[2];
    /* 0x18 */ u8 unk18[4];
} Unk80023008Sound;

typedef struct Unk80023008Voice_s {
    /* 0x00 */ struct Unk80023008Voice_s *unk0;
    /* 0x04 */ u8 unk4[0x1C];
    /* 0x20 */ Unk80023008Sound *unk20;
    /* 0x24 */ s16 unk24;
    /* 0x26 */ s16 unk26;
    /* 0x28 */ s32 unk28;
    /* 0x2C */ f32 unk2C;
    /* 0x30 */ f32 unk30;
    /* 0x34 */ u8 unk34;
    /* 0x35 */ u8 unk35;
    /* 0x36 */ u8 unk36;
    /* 0x37 */ u8 unk37;
    /* 0x38 */ u8 unk38;
    /* 0x39 */ u8 unk39;
    /* 0x3A */ u8 unk3A;
    /* 0x3B */ u8 unk3B;
    /* 0x3C */ s32 unk3C;
    /* 0x40 */ s32 unk40;
} Unk80023008Voice;

typedef struct {
    /* 0x00 */ u8 pad0[4];
    /* 0x04 */ u8 unk4;
    /* 0x05 */ u8 unk5;
    /* 0x06 */ u8 unk6;
    /* 0x07 */ u8 unk7;
    /* 0x08 */ u8 unk8;
    /* 0x09 */ u8 unk9;
    /* 0x0A */ u8 unkA;
    /* 0x0B */ u8 unkB;
} Unk80023008Env;

typedef struct {
    /* 0x00 */ u8 pad0[8];
    /* 0x08 */ f32 unk8;
} Unk80023008Tempo;

typedef struct {
    /* 0x00 */ u8 pad0[0x10];
    /* 0x10 */ s32 unk10;
    /* 0x14 */ u8 pad14[4];
    /* 0x18 */ Unk80023008Tempo *unk18;
    /* 0x1C */ s32 unk1C;
    /* 0x20 */ u8 pad20[4];
    /* 0x24 */ s32 unk24;
    /* 0x28 */ u8 pad28[4];
    /* 0x2C */ s32 unk2C;
    /* 0x30 */ s32 unk30;
    /* 0x34 */ u8 pad34[0x14];
    /* 0x48 */ u8 unk48[0x18];
    /* 0x60 */ Unk80023008Chan *unk60;
    /* 0x64 */ Unk80023008Voice *unk64;
    /* 0x68 */ u8 pad68[8];
    /* 0x70 */ s32 (*unk70)(s32 *, f32 *, u8, u8, u8, u8, u8);
    /* 0x74 */ u8 pad74[0x10];
    /* 0x84 */ OSMesgQueue *unk84;
} Unk80023008Seqp;

void func_80023008(Unk80023008Seqp *, u8 *);

typedef struct {
    /* 0x00 */ s32 unk0;
    /* 0x04 */ u8 status;
    /* 0x05 */ u8 chan;
    /* 0x06 */ u8 byte1;
    /* 0x07 */ u8 byte2;
    /* 0x08 */ u32 duration;
} Unk80023008Midi;

typedef struct {
    /* 0x00 */ s16 type;
    /* 0x04 */ void *unk4;
    /* 0x08 */ union {
        s32 w;
        u8 b[4];
    } unk8;
    /* 0x0C */ u8 unkC;
} Unk80023008Evt;

typedef struct {
    /* 0x00 */ s16 unk0;
    /* 0x02 */ s16 unk2;
    /* 0x04 */ u8 unk4;
} Unk80023008Config;

extern u8 D_8007EA50[0x80];
extern struct { u8 pad0[0x3C]; s32 unk3C; } *D_800411F4;

void func_80026500(void *, void *, s32, s32);
void func_800268D0(void *, void *);
void func_80026BE0(void *, s16, void *);
void func_80026CB0(void *, void *, f32, s16, u8, u8, u8, f32, u8, s32);
void func_80026DE0(void *, u8);
void func_80026E90(void *, f32);
void func_80026F40(void *, u8);
f32 func_80027170(s32);
f32 func_80028B74(s32);
void func_8002976C(void *, void *, s32);
Unk80023008Voice *func_80029A04(void *, u8, u8, u8, Unk80023008Sound *);
Unk80023008Voice *func_80029B18(void *, u8, u8);
Unk80023008Sound *func_80029BA0(void *, u8, u8, u8);
s16 func_80029D54(void *, void *);
u8 func_80029E64(void *, void *);
s32 func_80029F5C(void *, s32);
u8 func_80029FA0(void *, void *);
void func_8002A318(void *, s32, s32);
void func_8002A7E0(void *, f32);
void func_8002AB30(void *, u8);
s32 func_800E9048(void);
Unk80023008Env *func_800E93AC(s32);

typedef struct {
    /* 0x00 */ s32 unk0;
    /* 0x04 */ s32 unk4;
    /* 0x08 */ u8 unk8;
    /* 0x09 */ u8 unk9;
    /* 0x0A */ u8 padA[2];
    /* 0x0C */ s32 unkC;
    /* 0x10 */ s32 unk10;
    /* 0x14 */ s32 unk14;
    /* 0x18 */ s32 unk18;
} Unk800221B0Cfg;

/* 16-byte event at seq+0x38 and also built as a local event. */
typedef struct {
    /* 0x00 */ u16 type;
    /* 0x02 */ u8 pad2[2];
    /* 0x04 */ void *unk4;
    /* 0x08 */ void *unk8;
    /* 0x0C */ u8 unkC;
    /* 0x0D */ u8 padD[3];
} Unk1E39CE0Evt; /* size 0x10 */

/* voice-controller object held at seq+0x3C by the second state machine */
typedef struct {
    /* 0x00 */ u8 pad0[0x10];
    /* 0x10 */ Unk80023008Voice *unk10;
    /* 0x14 */ u8 pad14[0x0C];
    /* 0x20 */ Unk80023008Sound *unk20;
    /* 0x24 */ u8 pad24[8];
    /* 0x2C */ f32 unk2C;
    /* 0x30 */ f32 unk30;
    /* 0x34 */ u8 pad34[2];
    /* 0x36 */ u8 unk36;
    /* 0x37 */ u8 pad37[3];
    /* 0x3A */ u8 unk3A;
} Unk1E39CE0Ctl;

typedef s32 (*Unk1E39CE0Fn)(void *, f32 *);

typedef struct {
    /* 0x00 */ s32 unk0;
    /* 0x04 */ void *unk4;
    /* 0x08 */ void *unk8;
    /* 0x0C */ u8 padC[8];
    /* 0x14 */ void *unk14;
    /* 0x18 */ s32 unk18;
    /* 0x1C */ s32 unk1C;
    /* 0x20 */ s32 unk20;
    /* 0x24 */ s32 unk24;
    /* 0x28 */ s32 unk28;
    /* 0x2C */ s32 unk2C;
    /* 0x30 */ s32 unk30;
    /* 0x34 */ s16 unk34;
    /* 0x36 */ u8 unk36;
    /* 0x37 */ u8 unk37;
    /* 0x38 */ Unk1E39CE0Evt evt;
    /* 0x48 */ u8 unk48[0x14];
    /* 0x5C */ s32 unk5C;
    /* 0x60 */ Unk80023008Chan *unk60;
    /* 0x64 */ Unk80023008Voice *unk64;
    /* 0x68 */ Unk80023008Voice *unk68;
    /* 0x6C */ Unk80023008Voice *unk6C;
    /* 0x70 */ void *unk70;
    /* 0x74 */ s32 (*unk74)(s32, f32 *);
    /* 0x78 */ void *unk78;
    /* 0x7C */ f32 unk7C;
    /* 0x80 */ f32 unk80;
    /* 0x84 */ s32 unk84;
    /* 0x88 */ u8 unk88;
    /* 0x89 */ u8 unk89;
} Unk800221B0Seq;

s32 func_80020EE4(s32, s32, s32, s32, s32);
void func_80026100(void *);
void func_800263C0(void *, void *, s32);
void func_80026860(void *);
s32 func_8002241C(void *);
s32 func_8002645C(void *, void *);
void func_800266B0(void *, s16);
void func_80026FF0(void *);
void func_80027090(void *);
void func_80029670(void *, void *);
void func_8002A024(void *, s32);
void func_8002A6A4(void *, void *);
void *func_8002A940(s16);
void *func_8002A9B8(s16);
void func_8002AA30(void *, s16, void *);
void func_8002AA74(void *, s16, s32 *);
s32 func_800298E4(void *, void *, s32);
void func_8002A0CC(void *);

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core1/1E39CE0/func_800221B0.s")
#else
// NONMATCHING: -O0 original stores every argument and local to the frame and reloads it at each use, unfilled
// delay slots and a dead `b; nop` tail; this keeps them in s-registers (114 lines vs 165). Same 7 calls in the
// same order, every store at the same offset and width, same constants (0x1E8, 0x7FFF, 0x3E80, 9, 0x38/0x44/0x1C
// sizes) and the same loop over cfg->unk0.
void func_800221B0(void *arg0, void *arg1) {
    Unk800221B0Seq *seq;
    Unk800221B0Cfg *cfg;
    Unk80023008Voice *node;
    void *base;
    void *list;
    s32 pool;
    s32 i;

    cfg = arg1;
    seq = arg0;
    pool = cfg->unkC;
    seq->unk20 = 0;
    seq->unk18 = 0;
    seq->unk14 = D_800411F4;
    func_80026100(seq);
    seq->unk24 = 0x1E8;
    seq->unk28 = 0;
    seq->unk2C = 0;
    seq->unk34 = 0x7FFF;
    seq->unk37 = cfg->unk9;
    seq->unk5C = 0x3E80;
    seq->unk1C = 0;
    seq->unk70 = cfg->unk10;
    seq->unk74 = cfg->unk14;
    seq->unk78 = cfg->unk18;
    seq->unk7C = 0.0f;
    seq->unk80 = 1.0f;
    seq->unk84 = 0;
    seq->unk89 = 0;
    seq->unk88 = cfg->unk0;
    seq->evt.type = 9;
    seq->unk36 = cfg->unk8;
    seq->unk60 = (Unk80023008Chan *)func_80020EE4(0, 0, pool, cfg->unk8, 0x38);
    func_8002A0CC(seq);
    list = (void *)func_80020EE4(0, 0, pool, cfg->unk0, 0x44);
    seq->unk6C = NULL;
    for (i = 0; i < cfg->unk0; i++) {
        node = &((Unk80023008Voice *)list)[i];
        node->unk0 = seq->unk6C;
        seq->unk6C = node;
    }
    seq->unk64 = NULL;
    seq->unk68 = NULL;
    base = (void *)func_80020EE4(0, 0, pool, cfg->unk4, 0x1C);
    func_800263C0(seq->unk48, base, cfg->unk4);
    seq->unk0 = 0;
    seq->unk8 = (void *)func_8002241C;
    seq->unk4 = seq;
    func_80026860(seq);
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core1/1E39CE0/func_8002241C.s")
#else
// NONMATCHING: core1 jump-table function (jtbl_800419A0 stays in asm/data); -O0 original homes arg0 to sp+0x74
// and reloads it at every use, keeps every temp in a frame slot (sp+0x48..sp+0x6C), uses no s-registers for
// state and leaves every delay slot empty. Same 26-entry table (indices 0..25 to the same bodies, 8/11/18/19/20
// and the default all empty), same calls in the same order, same offsets, widths and constants
// (9, 0x16, 0x17, 0x10, 0xC350, 0x7FFFFFFF, 0x1E8-free), 440.0f from 0x43DC0000.
s32 func_8002241C(void *arg0) {
    Unk800221B0Seq *seq;
    u8 *cmd;
    u8 *voice;
    s32 arg;
    s32 ret;
    f32 fv;
    s32 off;
    s16 vol;
    u8 chan;
    u8 i;
    u8 v;
    Unk1E39CE0Evt evt;

    seq = arg0;
    for (;;) {
        switch (seq->evt.type) {
        case 0:
            func_80022D1C(seq);
            break;
        case 9:
            evt.type = 9;
            func_80026500((u8 *)seq + 0x48, &evt, seq->unk5C, 1);
            break;
        case 5:
            cmd = (u8 *)seq->evt.unk4;
            func_80026FF0(cmd);
            func_80027090(cmd);
            voice = *(u8 **)(cmd + 0x10);
            if (*(u8 *)(voice + 0x3B) != 0) {
                func_8002A6A4(seq, voice);
            }
            func_80029670(seq, cmd);
            break;
        case 6:
            cmd = (u8 *)seq->evt.unk4;
            voice = *(u8 **)(cmd + 0x10);
            if (*(u8 *)(voice + 0x38) == 0) {
                *(u8 *)(voice + 0x38) = 1;
            }
            arg = (s32)seq->evt.unk8;
            *(s32 *)(voice + 0x28) = seq->unk1C + arg;
            *(u8 *)(voice + 0x34) = *(u8 *)((u8 *)seq + 0x44);
            vol = func_80029D54(voice, seq);
            func_80026BE0(cmd, vol, (void *)arg);
            break;
        case 22:
            voice = (u8 *)seq->evt.unk4;
            arg = (s32)seq->evt.unk8;
            ret = seq->unk74(arg, &fv);
            *(u8 *)(voice + 0x3A) = (u8)(u32)fv;
            vol = func_80029D54(voice, seq);
            off = func_80029F5C(voice, seq->unk1C);
            func_80026BE0(voice + 4, vol, (void *)off);
            evt.type = 0x16;
            evt.unk4 = voice;
            evt.unk8 = (void *)arg;
            func_80026500((u8 *)seq + 0x48, &evt, ret, 0);
            break;
        case 23:
            voice = (u8 *)seq->evt.unk4;
            arg = (s32)seq->evt.unk8;
            chan = *(u8 *)((u8 *)seq + 0x44);
            ret = seq->unk74(arg, &fv);
            *(f32 *)(voice + 0x30) = fv;
            fv = *(f32 *)(voice + 0x2C) * *(f32 *)(voice + 0x30);
            func_80026E90(voice + 4, seq->unk60[chan].unk14 * fv);
            if (seq->unk60[chan].unk11 != 0) {
                off = seq->unk60[chan].unk12
                    + (*(u8 *)(voice + 0x36) - *(u8 *)(*(u8 **)(voice + 0x20) + 0x14)) - 0x40;
                fv = 440.0f * func_80028B74(off);
                fv = seq->unk60[chan].unk14 * fv;
                func_8002A7E0(voice + 4, fv * *(f32 *)(voice + 0x30));
            }
            evt.type = 0x17;
            evt.unk4 = voice;
            evt.unk8 = (void *)arg;
            evt.unkC = chan;
            func_80026500((u8 *)seq + 0x48, &evt, ret, 0);
            break;
        case 2:
        case 21:
            func_80023008((Unk80023008Seqp *)seq, (u8 *)&seq->evt);
            break;
        case 7:
            func_80024A5C(seq, (u8 *)&seq->evt);
            break;
        case 10:
            *(s16 *)((u8 *)seq + 0x34) = *(s16 *)((u8 *)seq + 0x3C);
            for (voice = (u8 *)seq->unk64; voice != NULL; voice = *(u8 **)voice) {
                vol = func_80029D54(voice, seq);
                off = func_80029F5C(voice, seq->unk1C);
                func_80026BE0(voice + 4, vol, (void *)off);
            }
            break;
        case 24:
            seq->unk7C = *(f32 *)((u8 *)seq + 0x3C);
            seq->unk80 = *(f32 *)((u8 *)seq + 0x40);
            for (voice = (u8 *)seq->unk64; voice != NULL; voice = *(u8 **)voice) {
                if (*(u8 *)(voice + 0x38) != 3) {
                    v = func_80029E64(voice, seq);
                    func_80026F40(voice + 4, v);
                }
            }
            break;
        case 25:
            if (*(u8 *)((u8 *)seq + 0x3D) < 8) {
                cmd = func_8002A940((s16)*(u8 *)((u8 *)seq + 0x3C));
                if (cmd != NULL) {
                    func_8002AA30(cmd,
                        (s16)((*(u8 *)((u8 *)seq + 0x3E) << 3) | (*(u8 *)((u8 *)seq + 0x3D) & 7)),
                        (u8 *)seq + 0x40);
                }
            } else {
                cmd = func_8002A9B8((s16)*(u8 *)((u8 *)seq + 0x3C));
                if (cmd != NULL) {
                    func_8002AA74(cmd, (s16)*(u8 *)((u8 *)seq + 0x3D), (s32 *)((u8 *)seq + 0x40));
                }
            }
            break;
        case 15:
            if (seq->unk2C != 1) {
                seq->unk2C = 1;
                func_80024DD8(seq);
            }
            break;
        case 16:
            if (seq->unk2C == 2) {
                while (seq->unk64 != NULL) {
                    voice = (u8 *)seq->unk64;
                    func_80026FF0(voice + 4);
                    func_80027090(voice + 4);
                    if (*(u8 *)(voice + 0x3B) != 0) {
                        func_8002A6A4(seq, voice);
                    }
                    func_80029670(seq, voice + 4);
                }
                seq->unk2C = 0;
            }
            break;
        case 17:
            if (seq->unk2C == 1) {
                func_800266B0((u8 *)seq + 0x48, 0);
                func_800266B0((u8 *)seq + 0x48, 0x15);
                func_800266B0((u8 *)seq + 0x48, 2);
                for (voice = (u8 *)seq->unk64; voice != NULL; voice = *(u8 **)voice) {
                    if (func_800298E4(seq, voice + 4, 0xC350) != 0) {
                        func_8002976C(seq, voice + 4, 0xC350);
                    }
                }
                i = 0;
                for (; i < 0x20; i++) {
                    seq->unk60[i].unk9 = seq->unk60[i].unkA;
                    if (seq->unk60[i].unk9 == 0) {
                        seq->unk30 &= ~(1 << i);
                    } else {
                        seq->unk30 |= (1 << i);
                    }
                }
                seq->unk2C = 2;
                evt.type = 0x10;
                func_80026500((u8 *)seq + 0x48, &evt, 0x7FFFFFFF, 0);
            }
            break;
        case 12:
            i = *(u8 *)((u8 *)seq + 0x3C);
            seq->unk60[i].unk4 = *(u8 *)((u8 *)seq + 0x3D);
            break;
        case 13:
            seq->unk18 = *(s32 *)((u8 *)seq + 0x3C);
            seq->unk30 = -1;
            func_8002A024(seq, seq->unk20);
            break;
        default:
            break;
        }
        seq->unk28 = func_8002645C((u8 *)seq + 0x48, &seq->evt);
        if (seq->unk28 == 0) {
            continue;
        }
        seq->unk1C = seq->unk1C + seq->unk28;
        return seq->unk28;
    }
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core1/1E39CE0/func_80022D1C.s")
#else
// NONMATCHING: core1 jump-table function; -O0 original spills its arg and reloads it, dead b/nop tails, table stays in asm/data;
// the 16-byte event the reader fills lives at sp+0x18 there
void func_80022D1C(void *arg0) {
    Unk1E39CE0Evt evt;

    if (*(void **)((u8 *)arg0 + 0x18) == NULL) {
        return;
    }
    func_80025084(*(void **)((u8 *)arg0 + 0x18), &evt, 1);
    switch ((s16)evt.type) {
    case 1:
        func_80023008(arg0, (u8 *)&evt);
        func_80024DD8(arg0);
        break;
    case 3:
        func_80024A5C(arg0, (u8 *)&evt);
        func_80024DD8(arg0);
        break;
    case 4:
        *(s32 *)((u8 *)arg0 + 0x2C) = 2;
        evt.type = 0x10;
        func_80026500((u8 *)arg0 + 0x48, &evt, 0x7FFFFFFF, 0);
        break;
    case 18:
    case 19:
    case 20:
        func_80024DD8(arg0);
        break;
    }
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core1/1E39CE0/func_80022E20.s")
#else
// NONMATCHING: -O0 original spills its args and reloads them, unfilled delay slots, dead b/nop tail; build keeps them in s-registers
void func_80022E20(void *arg0, u8 arg1) {
    u8 *p;

    p = *(u8 **)((u8 *)arg0 + 0x64);
    while (p != NULL) {
        if ((p[0x35] == arg1) && (p[0x38] != 3)) {
            s16 v = func_80029D54(p, arg0);
            s32 w = func_80029F5C(p, *(s32 *)((u8 *)arg0 + 0x1C));
            func_80026BE0(p + 4, v, (void *)w);
        }
        p = *(u8 **)p;
    }
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core1/1E39CE0/func_80022ECC.s")
#else
// NONMATCHING: -O0 original spills its args/locals and reloads them, unfilled delay slots, dead b/nop tail; build keeps them in s-registers
void func_80022ECC(void *arg0, u8 arg1) {
    u8 *tbl;
    u8 *p;
    s8 v;
    f32 f;
    s16 idx;

    tbl = *(u8 **)((u8 *)arg0 + 0x60);
    v = *(s8 *)(tbl + arg1 * 56 + 0x12) - 0x40;
    f = *(f32 *)(tbl + arg1 * 56 + 0x14);
    p = *(u8 **)((u8 *)arg0 + 0x64);
    while (p != NULL) {
        if (p[0x35] == arg1) {
            idx = *(u8 *)(tbl + arg1 * 56 + 0x11);
            func_8002A890(p + 4, idx);
            if (idx != 0) {
                s32 a = p[0x36] - *(u8 *)(*(u8 **)(p + 0x20) + 0x14) + v;
                f32 r = func_80028B74(a);
                func_8002A7E0(p + 4, r * 440.0f * f);
            }
        }
        p = *(u8 **)p;
    }
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core1/1E39CE0/func_80023008.s")
#else
// NONMATCHING: -O0 original (stack homes, nop delay slots, dead b tails, own jump tables in asm/data);
// controller 0x40 reads chan/voice (cs, vs) that this path never sets, exactly like the original's stale stack slots
void func_80023008(Unk80023008Seqp *seqp, u8 *event) {
    Unk80023008Midi *midi;
    s32 status;
    u8 chan;
    u8 key;
    u8 vel;
    u8 byte1;
    u8 byte2;
    Unk80023008Chan *cs;
    Unk80023008Sound *sound;
    Unk80023008Voice *vs;
    Unk80023008Voice *iter;
    Unk80023008Env *env;
    Unk80023008Config config;
    Unk80023008Evt evt;
    s32 delta;
    s32 tmp;
    s32 fxref;
    f32 fval;
    f32 pitch;
    f32 f80;
    s16 cents;
    s16 vol;
    u8 pan;
    u8 fxmix;
    u8 cs11;
    void *voice;
    f32 fdiff;
    u8 cur;
    u8 tgt;
    f32 rate;
    s32 diff;
    s32 step;
    f32 scale;
    s32 tempo;
    s32 bend;
    s32 bcents;
    f32 ratio;

    midi = (Unk80023008Midi *)(event + 4);
    status = midi->status & 0xF0;
    chan = midi->chan;
    byte1 = key = midi->byte1;
    byte2 = vel = midi->byte2;

    switch (status) {
        case 0x90:
            if (vel != 0) {
                fxref = 0;
                if (seqp->unk2C != 1 || !(seqp->unk30 & (1 << chan))) {
                    if (midi->duration != 0) {
                        evt.type = 0x15;
                        evt.unk8.b[0] = 0x80;
                        evt.unk8.b[1] = chan;
                        evt.unk8.b[2] = key;
                        evt.unk8.b[3] = 0;
                        delta = seqp->unk24 * midi->duration;
                        ((s32 *)D_8007EA50)[chan] = delta;
                        func_80026500(seqp->unk48, &evt, delta, 0);
                    }
                    break;
                }
                cs = &seqp->unk60[chan];
                sound = func_80029BA0(seqp, key, vel, chan);
                if (sound == NULL) {
                    return;
                }
                config.unk0 = cs->unk4;
                config.unk2 = cs->unk7;
                config.unk4 = 0;
                vs = func_80029A04(seqp, key, vel, chan, sound);
                if (vs == NULL) {
                    return;
                }
                voice = vs->unk4;
                func_800268D0(voice, &config);
                vs->unk26 = seqp->unk60[chan].unk33;
                vs->unk24 = seqp->unk60[chan].unk34;
                vs->unk20 = sound;
                vs->unk38 = 0;
                if (cs->unk8 < 0x40) {
                    vs->unk39 = 0;
                } else {
                    vs->unk39 = 2;
                }
                cents = (key - sound->unk14) * 100 + sound->unk15;
                if (cs->unk24) {
                    cents += cs->unk27;
                }
                vs->unk2C = func_80027170(cents);
                if (cs->unk24) {
                    vs->unk34 = cs->unk25;
                    vs->unk28 = seqp->unk1C + cs->unk18;
                } else {
                    vs->unk34 = sound->unkC;
                    vs->unk28 = seqp->unk1C + sound->unk0;
                }
                vs->unk3B = 0;
                if (cs->unk24) {
                    tmp = cs->unk28;
                } else {
                    env = func_800E93AC(seqp->unk60[chan].unk33);
                    tmp = env->unk4;
                }
                fval = 127.0f;
                if (tmp != 0 && seqp->unk70 != NULL) {
                    if (cs->unk24) {
                        delta = seqp->unk70(&fxref, &fval, cs->unk28, cs->unk29, cs->unk2A, cs->unk2B, cs->unk31);
                    } else {
                        delta = seqp->unk70(&fxref, &fval, env->unk4, env->unk5, env->unk6, env->unk7, cs->unk31);
                    }
                    if (delta != 0) {
                        evt.type = 0x16;
                        evt.unk4 = vs;
                        evt.unk8.w = fxref;
                        func_80026500(seqp->unk48, &evt, delta, 0);
                        vs->unk3B |= 1;
                        vs->unk3C = fxref;
                    }
                }
                vs->unk3A = fval;
                fval = 1.0f;
                if (cs->unk24) {
                    tmp = cs->unk2C;
                } else {
                    tmp = env->unk8;
                }
                if (tmp != 0 && seqp->unk70 != NULL) {
                    if (cs->unk24) {
                        delta = seqp->unk70(&fxref, &fval, cs->unk2C, cs->unk2D, cs->unk2E, cs->unk2F, cs->unk31);
                    } else {
                        delta = seqp->unk70(&fxref, &fval, env->unk8, env->unk9, env->unkA, env->unkB, cs->unk31);
                    }
                    if (delta != 0) {
                        evt.type = 0x17;
                        evt.unk4 = vs;
                        evt.unk8.w = fxref;
                        evt.unkC = chan;
                        func_80026500(seqp->unk48, &evt, delta, 0);
                        vs->unk3B |= 2;
                        vs->unk40 = fxref;
                    }
                }
                vs->unk30 = fval;
                pitch = vs->unk2C * cs->unk14 * vs->unk30;
                fxmix = func_80029E64(vs, seqp);
                cs11 = cs->unk11;
                if (cs11) {
                    f80 = func_80028B74(cents / 100 + cs->unk12 - 0x40) * 440.0f * cs->unk14;
                } else {
                    f80 = 127.0f;
                }
                pan = func_80029FA0(vs, seqp);
                vol = func_80029D54(vs, seqp);
                if (cs->unk24) {
                    delta = cs->unk18;
                } else {
                    delta = sound->unk0;
                }
                func_80026CB0(voice, sound->unk18, pitch, vol, pan, fxmix, cs11, f80, cs->unk13, delta);
                evt.type = 6;
                evt.unk4 = voice;
                if (cs->unk24) {
                    evt.unkC = cs->unk26;
                    evt.unk8.w = cs->unk1C;
                } else {
                    evt.unkC = sound->unkD;
                    evt.unk8.w = sound->unk4;
                }
                func_80026500(seqp->unk48, &evt, delta, 0);
                if (midi->duration != 0) {
                    evt.type = 0x15;
                    evt.unk8.b[0] = 0x80;
                    evt.unk8.b[1] = chan;
                    evt.unk8.b[2] = key;
                    evt.unk8.b[3] = 0;
                    delta = seqp->unk24 * midi->duration;
                    ((s32 *)D_8007EA50)[chan] = delta;
                    func_80026500(seqp->unk48, &evt, delta, 0);
                }
                if ((cs->unk10 & 1) && seqp->unk84 != NULL) {
                    osSendMesg(seqp->unk84, (OSMesg)((((s32 *)D_8007EA50)[chan] & ~0xFF) | (cs->unk10 >> 2)), 0);
                }
                break;
            }
            // fallthrough: note on with zero velocity is a note off
        case 0x80:
            vs = func_80029B18(seqp, key, chan);
            if (vs == NULL) {
                return;
            }
            cs = &seqp->unk60[chan];
            if (vs->unk39 == 2) {
                vs->unk39 = 4;
            } else {
                vs->unk39 = 3;
                if (cs->unk24) {
                    func_8002976C(seqp, vs->unk4, cs->unk20);
                } else {
                    func_8002976C(seqp, vs->unk4, vs->unk20->unk8);
                }
            }
            if ((cs->unk10 & 2) && seqp->unk84 != NULL) {
                osSendMesg(seqp->unk84, (OSMesg)(((key << 16) | 8) | (cs->unk10 >> 2)), 0);
            }
            break;

        case 0xA0:
            vs = func_80029B18(seqp, key, chan);
            if (vs == NULL) {
                return;
            }
            vs->unk37 = byte2;
            vol = func_80029D54(vs, seqp);
            func_80026BE0(vs->unk4, vol, (void *)func_80029F5C(vs, seqp->unk1C));
            break;

        case 0xD0:
            for (iter = seqp->unk64; iter != NULL; iter = iter->unk0) {
                if (iter->unk35 == chan) {
                    iter->unk37 = byte1;
                    vol = func_80029D54(iter, seqp);
                    func_80026BE0(iter->unk4, vol, (void *)func_80029F5C(iter, seqp->unk1C));
                }
            }
            break;

        case 0xB0:
            switch (byte1) {
                case 0xA:
                    seqp->unk60[chan].unk3 = byte2;
                    for (iter = seqp->unk64; iter != NULL; iter = iter->unk0) {
                        if (iter->unk35 == chan) {
                            pan = func_80029FA0(iter, seqp);
                            func_80026DE0(iter->unk4, pan);
                        }
                    }
                    break;

                case 0xFD:
                    seqp->unk60[chan].unkB = byte2;
                    break;

                case 0xFF:
                    if (seqp->unk60[chan].unkB == 0) {
                        seqp->unk60[chan].unkB = 0x88;
                    }
                    if (seqp->unk60[chan].unkA == byte2) {
                        break;
                    }
                    fdiff = byte2 - seqp->unk60[chan].unk9;
                    fdiff = fdiff / (seqp->unk60[chan].unkB & 0x7F);
                    if (fdiff < 0.0f) {
                        fdiff = -fdiff;
                    }
                    seqp->unk60[chan].unkC = fdiff;
                    if (seqp->unk60[chan].unk9 != seqp->unk60[chan].unkA) {
                        seqp->unk60[chan].unkA = byte2;
                        break;
                    }
                    seqp->unk60[chan].unkA = byte2;
                    midi->byte1 = 0xFE;
                    // fallthrough
                case 0xFE:
                    cur = seqp->unk60[chan].unk9;
                    tgt = seqp->unk60[chan].unkA;
                    rate = seqp->unk60[chan].unkC;
                    vel = seqp->unk60[chan].unkB;
                    diff = tgt - cur;
                    if (diff > 0) {
                        if (seqp->unk60[chan].unkB & 0x80) {
                            rate *= 2.0f;
                        }
                        step = rate;
                        if (step == 0) {
                            step = 1;
                            scale = 1.0f / rate;
                        } else {
                            scale = step / rate;
                        }
                        if (step < diff) {
                            diff = step;
                        }
                    } else {
                        step = rate;
                        if (step == 0) {
                            step = 1;
                            scale = rate;
                        } else {
                            scale = step / rate;
                        }
                        step = -step;
                        if (diff < step) {
                            diff = step;
                        }
                    }
                    cur += diff;
                    seqp->unk60[chan].unk9 = cur;
                    if (cur != tgt) {
                        func_80026500(seqp->unk48, event, (f32)(seqp->unk24 * 100) * scale, 0);
                    }
                    if (cur != 0) {
                        seqp->unk30 |= (1 << chan);
                    } else {
                        seqp->unk30 &= ~(1 << chan);
                    }
                    func_80022E20(seqp, chan);
                    break;

                case 0xFC:
                    seqp->unk60[chan].unk9 = byte2;
                    seqp->unk60[chan].unkA = byte2;
                    if (byte2 == 0) {
                        seqp->unk30 &= ~(1 << chan);
                    } else {
                        seqp->unk30 |= (1 << chan);
                    }
                    func_80022E20(seqp, chan);
                    break;

                case 0x21:
                    seqp->unk60[chan].unk11 = byte2;
                    func_80022ECC(seqp, chan);
                    break;

                case 0x22:
                    seqp->unk60[chan].unk12 = byte2;
                    func_80022ECC(seqp, chan);
                    break;

                case 0x23:
                    seqp->unk60[chan].unk13 = byte2;
                    for (iter = seqp->unk64; iter != NULL; iter = iter->unk0) {
                        if (iter->unk35 == chan) {
                            func_8002AB30(iter->unk4, byte2);
                        }
                    }
                    break;

                case 0x1E:
                    if (seqp->unk84 != NULL) {
                        osSendMesg(seqp->unk84, (OSMesg)(((byte2 & 7) | 0x10) | ((seqp->unk10 << 5) & ~0xFF)), 0);
                    }
                    break;

                case 0x7:
                    seqp->unk60[chan].unk5 = byte2;
                    for (iter = seqp->unk64; iter != NULL; iter = iter->unk0) {
                        if (iter->unk35 == chan && iter->unk38 != 3) {
                            vol = func_80029D54(iter, seqp);
                            func_80026BE0(iter->unk4, vol, (void *)func_80029F5C(iter, seqp->unk1C));
                        }
                    }
                    break;

                case 0x10:
                    seqp->unk60[chan].unk4 = byte2;
                    break;

                case 0x40:
                    seqp->unk60[chan].unk8 = byte2;
                    for (iter = seqp->unk64; iter != NULL; iter = iter->unk0) {
                        if (iter->unk35 == chan && iter->unk39 != 3) {
                            if (byte2 >= 0x40) {
                                if (iter->unk39 == 0) {
                                    iter->unk39 = 2;
                                }
                            } else if (iter->unk39 == 2) {
                                iter->unk39 = 0;
                            } else if (iter->unk39 == 4) {
                                iter->unk39 = 3;
                                // cs and vs are never set on this path (same in the original)
                                if (cs->unk24) {
                                    tmp = (seqp->unk60[chan].unk20 < 16000) ? 16000 : seqp->unk60[chan].unk20;
                                    func_8002976C(seqp, iter->unk4, tmp);
                                } else {
                                    tmp = (vs->unk20->unk8 < 16000) ? 16000 : vs->unk20->unk8;
                                    func_8002976C(seqp, iter->unk4, tmp);
                                }
                            }
                        }
                    }
                    break;

                case 0x5B:
                    seqp->unk60[chan].unk6 = (seqp->unk60[chan].unk6 & 0x80) | byte2;
                    byte2 = seqp->unk60[chan].unk6 >> 7;
                    // fallthrough
                case 0x41:
                    seqp->unk60[chan].unk6 = (seqp->unk60[chan].unk6 & 0x7F) | (byte2 << 7);
                    for (iter = seqp->unk64; iter != NULL; iter = iter->unk0) {
                        if (iter->unk35 == chan && iter->unk38 != 3) {
                            func_80026F40(iter->unk4, seqp->unk60[chan].unk6);
                        }
                    }
                    break;

                case 0x5C:
                    if (byte2 < D_800411F4->unk3C) {
                        seqp->unk60[chan].unk7 = byte2;
                    }
                    break;

                case 0x1A:
                    break;

                case 0x20:
                    seqp->unk60[chan].unk32 = byte2;
                    break;

                case 0x29:
                    tempo = seqp->unk24 / seqp->unk18->unk8;
                    tempo = 60000000 / tempo;
                    tempo = tempo + byte2 - 0x40;
                    func_80024D90(seqp, 60000000 / tempo);
                    break;

                default:
                    break;
            }
            break;

        case 0xC0:
            tmp = (seqp->unk60[chan].unk32 << 7) + key;
            if (tmp < func_800E9048()) {
                func_8002A318(seqp, tmp, chan);
            }
            break;

        case 0xE0:
            bend = (byte2 << 7) + byte1 - 0x2000;
            bcents = (seqp->unk60[chan].unk0 * bend) / 8192;
            ratio = func_80027170(bcents);
            seqp->unk60[chan].unk14 = ratio;
            for (iter = seqp->unk64; iter != NULL; iter = iter->unk0) {
                if (iter->unk35 == chan) {
                    func_80026E90(iter->unk4, iter->unk2C * ratio * iter->unk30);
                    if (seqp->unk60[chan].unk11) {
                        f80 = func_80028B74(seqp->unk60[chan].unk12 + (iter->unk36 - iter->unk20->unk14) - 0x40);
                        func_8002A7E0(iter->unk4, f80 * 440.0f * ratio * iter->unk30);
                    }
                }
            }
            break;

        default:
            break;
    }
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core1/1E39CE0/func_80024A5C.s")
#else
// NONMATCHING: -O0 original spills args/locals and reloads them, unfilled delay slots, dead b/nop tails; build keeps them in s-registers
void func_80024A5C(void *arg0, u8 *arg1) {
    u8 *b;
    s32 v;
    s32 saved;
    Unk80024A5CNode *node;
    Unk80024A5CNode *next;
    Unk80024A5CNode *tail;
    s32 sum;
    s32 tmp;

    b = arg1 + 4;
    sum = 0;
    tail = NULL;
    if ((*(u8 *)(arg1 + 8) == 0xFF) && (*(u8 *)(arg1 + 9) == 0x51)) {
        saved = *(s32 *)((u8 *)arg0 + 0x24);
        v = (*(u8 *)(b + 7) << 16) | (*(u8 *)(b + 8) << 8) | *(u8 *)(b + 9);
        func_80024D90(arg0, (f32)v);
        node = *(Unk80024A5CNode **)((u8 *)arg0 + 0x50);
        if (node != NULL) {
            do {
                sum += node->unk8;
                next = node->unk0;
                if (node->unkC == 0x15) {
                    func_80020E74(node);
                    if (tail != NULL) {
                        func_80020E40(node, tail);
                    } else {
                        node->unk0 = NULL;
                        node->unk4 = NULL;
                        tail = node;
                    }
                    tmp = sum;
                    if (next != NULL) {
                        sum -= node->unk8;
                        next->unk8 += node->unk8;
                    }
                    node->unk8 = tmp;
                }
                node = next;
            } while (node != NULL);
        }
        node = tail;
        if (node != NULL) {
            do {
                next = node->unk0;
                node->unk8 = *(s32 *)((u8 *)arg0 + 0x24) * (node->unk8 / saved);
                func_80024C9C((u8 *)arg0 + 0x48, (u8 *)node);
                node = next;
            } while (node != NULL);
        }
    }
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core1/1E39CE0/func_80024C9C.s")
#else
// NONMATCHING: -O0 original spills args/locals and reloads them, unfilled delay slots, dead b/nop tails; build keeps them in registers
void func_80024C9C(void *arg0, Unk80024A5CNode *arg1) {
    Unk80024A5CNode **p;
    Unk80024A5CNode *n;
    u32 mask;

    mask = osSetIntMask(1);
    p = (Unk80024A5CNode **)((u8 *)arg0 + 8);
    for (;;) {
        n = *p;
        if (n == NULL) {
            func_80020E40(arg1, p);
            break;
        }
        if (arg1->unk8 < n->unk8) {
            n->unk8 = n->unk8 - arg1->unk8;
            func_80020E40(arg1, p);
            break;
        }
        arg1->unk8 = arg1->unk8 - n->unk8;
        p = &n->unk0;
    }
    osSetIntMask(mask);
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core1/1E39CE0/func_80024D90.s")
#else
// NONMATCHING: -O0 original spills its arg and reloads it, unfilled delay slots, dead b/nop tail; build uses f12 and branch-likely
void func_80024D90(void *arg0, f32 arg1) {
    if (*(void **)((u8 *)arg0 + 0x18) != NULL) {
        *(s32 *)((u8 *)arg0 + 0x24) = (s32)(arg1 * *(f32 *)(*(u8 **)((u8 *)arg0 + 0x18) + 0x8));
    } else {
        *(s32 *)((u8 *)arg0 + 0x24) = 0x1E8;
    }
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core1/1E39CE0/func_80024DD8.s")
#else
// NONMATCHING: -O0 original spills its arg and reloads it, unfilled delay slots, dead b/nop tails, 48-byte frame; build uses a 40-byte frame
void func_80024DD8(void *arg0) {
    s32 sp1C;
    s16 sp20;

    if ((*(s32 *)((u8 *)arg0 + 0x2C) == 1) && (*(void **)((u8 *)arg0 + 0x18) != NULL)) {
        if (!func_8002ABE0(*(void **)((u8 *)arg0 + 0x18), &sp1C)) {
            return;
        }
        sp20 = 0;
        func_80026500((u8 *)arg0 + 0x48, &sp20, *(s32 *)((u8 *)arg0 + 0x24) * sp1C, 0);
    }
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core1/1E39CE0/func_80024E70.s")
#else
// NONMATCHING: -O0 original masks its arg with andi 0xff, stores and reloads it, unfilled delay slot; build spills it and stores after jr
void func_80024E70(void *arg0, u32 arg1) {
    *(u8 *)((u8 *)arg0 + 0x88) = arg1;
}
#endif

void func_80024E80(void) {
}
