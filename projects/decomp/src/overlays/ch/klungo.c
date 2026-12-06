#include "common.h"

typedef struct {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
    s16 unk8;
    u8 padA[2];
    f32 unkC;
    s16 unk10;
    u8 unk12;
    u8 pad13;
    f32 unk14;
    s16 unk18;
    s16 unk1A;
    s16 unk1C;
    s16 unk1E;
    u8 pad20[0x22 - 0x20];
    s16 unk22;
    s16 unk24;
    s16 unk26;
    s16 unk28;
    s16 unk2A;
    s16 unk2C;
    u8 pad2E[0x30 - 0x2E];
    f32 unk30[4];
    s16 unk40;
    s16 unk42;
    s16 unk44;
    s16 unk46;
    u8 unk48;
    u8 unk49;
} KlungoMem;

typedef struct {
    u8 pad0[0x24];
    f32 unk24;
    f32 unk28;
    f32 unk2C;
    f32 unk30;
    f32 unk34;
} Klungo24;

typedef struct {
    u32 pad0 : 26;
    u32 bit5 : 1;
    u32 pad1 : 5;
} KlungoBits78;

void *actor_getAdditionalMem(Actor *, u32);
void _subaddieaudioquick_entrypoint_2(Actor *, f32[3], s32 *);
s32 _subaddieaudioquick_entrypoint_3(Actor *, f32 *, u32 *, f32);
s8 _subaddieaudioloop_entrypoint_3(u8);
s32 _subaddiedialog_entrypoint_11(Unk80132ED0 *, u32, u32, f32 *, u32);
void _susubgame_entrypoint_4(Actor *, void *);
void func_80105230(Actor *, void *);
void _susubgame_entrypoint_3(Actor *, void *, s32, s32);
void _susubgame_entrypoint_5(Actor *, void *, s32, s32, s32);
void ml_vec3f_clear(f32 vec[3]);
f32 func_80102D78(Actor *, f32 *);
void func_80102BF8(Actor *, f32, f32, f32);
void func_8010D600(f32 *);
void func_800F4B20(s32);
u32 character_getActiveIndex(void);
void _suexpression_entrypoint_8(Actor *, u32);
void _sudeflect_entrypoint_0(f32 *, f32, f32, s32);
f32 func_8010203C(Actor *, s32);
void func_80101CDC(Actor *, f32);
void func_80802FCC_chklungo(Actor *arg0);
void func_80802558_chklungo(Actor *arg0);
void func_8080299C_chklungo(Actor *arg0);
void func_808030A4_chklungo(Actor *arg0);
void func_80018820(s32, f32, f32);
void func_800DF440(s32);
s32 func_800E15CC(s32, f32, f32);
void ml_vec3f_copy(f32 dst[3], f32 src[3]);
void ml_translateAngleDist(f32 *, f32, f32);
f32 func_800F1DF4(f32[3], f32[3]);
void func_800F4AF4(s32, s32);
s32 func_801017D0(Actor *);
s32 func_80101808(Actor *arg0, s32 (*arg1)(Actor *));
extern s32 D_80803CB8_chklungo[];
extern s32 D_80803CF4_chklungo[];
extern s32 D_80803D28_chklungo[];
extern s16 D_80803C84_chklungo[];
s32 func_80101E14(Actor *, f32);
s32 func_800C0638();
u8 _subaddieaudioquick_entrypoint_1(Actor *, f32 *);
u8 func_800C4350(u8, f32 *, s16 *);
void func_800C3BDC(u8 id);
void func_80803158_chklungo(Actor *arg0, u32 arg1, u32 arg2);
s32 _subaddiefade_entrypoint_0(Actor *);
void _subaddiefade_entrypoint_1(Actor *, s32);
f32 time_getDelta(void);
s32 func_800C6A7C(f32 *, f32 *, f32 *, s32);
void _subaddieaudioquick_entrypoint_4(Actor *, f32 *, u32 *, u32 *);
s32 _plcamera_entrypoint_9(u32, f32[3], f32);
s32 _plcamera_entrypoint_10(s32);
s32 func_800F5EF8(s32);
void *func_80110014(s32);
void func_80116088(void *, f32 *);
void func_80105834(Actor *);
s32 func_80105A5C(Actor *);
s32 func_800D395C();
void _gcfrontend_entrypoint_10();
void _glcutDll_entrypoint_6(u32, u32);
void actor_mark_delete(Actor *);
void _suexpression_entrypoint_10(u32 *, Unk80132ED0 *, u32);
void func_80803208_chklungo(Actor *arg0);
void func_80801910_chklungo(Actor *arg0);
extern u32 D_80803BE0_chklungo[];
extern u32 D_80803C3C_chklungo[];
extern f32 D_80803C54_chklungo[];
extern u32 D_80803C6C_chklungo[];
extern u32 D_80803C74_chklungo[];
s32 func_800CBD84(f32 *);
s32 func_801015D0(Actor *);
void func_800DF5D8(u32, u32, u32, s32);
void func_800DF744(s32, s32);
f32 ml_vec3f_distance_sq(f32 a[3], f32 b[3]);
s32 func_800CC5F4(s32);
f32 *func_800CC63C(s32, s32);
void func_8010D09C(s32, f32 *, f32);
s32 func_800CC338(f32 *, s32, s32);
s32 flag_getValue(s32 index);
s32 flag_getMultipleValue(s32, s32);
void flag_setMultipleValue(s32 startIndex, s32 set, s32 length);
s32 func_800DA980(s32, s32);
s32 rand_iBounded(s32, s32);
f32 rand_fBounded(f32, f32);
s32 func_800B53A4(s32);
void func_800BAB80(s32, s32 *);
s32 func_800BABB8(s32, f32[3], f32[3], f32, s32[]);
void ml_vec3f_getVecFromYaw(f32[3], f32, f32);
void ml_vec3f_add(f32[3], f32[3]);
extern s32 D_80803CC0_chklungo[];
extern u8 D_80803D01_chklungo[][3];
extern u8 D_80803D04_chklungo[][3];
s32 func_80803304_chklungo(Actor *arg0, f32 *arg1);
f32 *func_80803390_chklungo(Actor *arg0, f32 *arg1);
s32 func_80101E4C(Actor *, f32 *);
void _chbaddiesetup_entrypoint_5(void *, s32, s32, s32, s32, s32);
void _chbaddiesetup_entrypoint_10();
extern u32 D_80803BEC_chklungo[];
extern u32 D_80803BFC_chklungo[];
extern u32 D_80803C0C_chklungo[];
extern u32 D_80803C1C_chklungo[];
extern u32 D_80803C2C_chklungo[];

typedef struct {
    s32 unk0;
    s32 unk4;
} KlungoPair;

typedef struct {
    s16 unk0;
    u8 pad2[6];
    KlungoPair unk8[10];
    u8 pad58[0x7E - 0x58];
    s16 unk7E[3];
} KlungoMapEntry;

typedef struct {
    f32 unk0[3];
    s16 unkC;
} KlungoPosRot;

void func_80803464_chklungo(Actor *arg0, KlungoPosRot *arg1, f32 *arg2, f32 *arg3);

void _susubgame_entrypoint_6(Actor *, void *, s32, s32, s32);
extern KlungoMapEntry D_808038A0_chklungo[];
extern s32 D_80803D18_chklungo[];
extern u32 D_80803C98_chklungo[];
extern u32 D_80803CA8_chklungo[];
extern u8 D_80803D38_chklungo[];

extern ActorData D_80803B6C_chklungo;
ActorData* chklungo_entrypoint_0()
{
    return &D_80803B6C_chklungo;
}

extern s32 _glcutDll_entrypoint_20();
extern void func_801032B0(Actor*, s32, s32);
extern void func_80109FE8(Actor*, s32);
extern void _subaddierouteDll_entrypoint_3(Actor*, void*, f32*);
extern void _susubgame_entrypoint_0(Actor*, void*, s32);
extern void _susubgame_entrypoint_1(Actor*, void*, s32);
extern void _susubgame_entrypoint_12(s32, s32*);
extern s16 _glsplinefind_entrypoint_0(u32, f32*);
extern s32 _subaddiemarker_entrypoint_0(void*, s32, f32*, s32);
extern void func_800F608C(s32, s32);
extern void func_800F8294(s32, f32*);
extern void func_800F497C(s32);
extern void _plcamera_entrypoint_8(s32);
extern void _chintrotext_entrypoint_2(s32);
extern s32 D_80803A3C_chklungo;
extern f32 D_80803910_chklungo[][33];
extern s16 D_808038A2_chklungo[][66];
extern s16 D_80803916_chklungo[][66];
void func_80801964_chklungo(Actor *arg0, s32 arg1);
extern s32 event_sendToActorsOfType(s32, ActorEventId, s32);
void func_800FC6B0(u32);
void _gcfrontend_entrypoint_11();
s32 timer_reachedZero(f32 *);
void func_808025CC_chklungo(Actor *arg0, s32 arg1);
s32 func_808023A4_chklungo(Actor *arg0, f32 arg1, f32 arg2);
s32 func_8080231C_chklungo(Actor *arg0, f32 arg1, f32 arg2);
void func_80802F58_chklungo(Actor *arg0);
void func_808020F0_chklungo(Actor *arg0, s32 arg1);
void _gcdialogcamera_entrypoint_3(f32 *, f32);
s32 _suexpression_entrypoint_7(Actor *, u32, s16);
void _suexpression_entrypoint_12(void *, f32, f32);
void _suexpression_entrypoint_17(s32, s32);
void func_80108B04(Actor *, u32);
void _subaddierouteDll_entrypoint_1(Actor *);
u32 func_800FDC28(u32);
extern void func_8010A800(Actor *, s32);
s32 func_80802480_chklungo(Actor *arg0, s32 arg1);
void func_80802B84_chklungo(Actor *arg0, s32 arg1);
void func_80801680_chklungo(Actor *arg0, s32 arg1);
void func_80801744_chklungo(Actor *arg0, s32 arg1, s32 arg2);
void func_80801848_chklungo(Actor *arg0, s32 arg1, s32 arg2);
typedef struct {
    u16 unk0;
    u8 pad2[0x82];
} KlungoRec84;
extern KlungoRec84 D_808038A6_chklungo[];
s32 func_8080242C_chklungo(void);
s32 func_80802DF4_chklungo(Actor *arg0);
void func_808020F0_chklungo(Actor *arg0, s32 arg1);
void func_80802588_chklungo(Actor *arg0, s32 arg1, s32 arg2);
void func_8080322C_chklungo(Actor *arg0, f32 arg1);
void func_80802F30_chklungo(Actor *arg0);
void func_80803000_chklungo(Actor *arg0);
void func_8080305C_chklungo(Actor *arg0);
void func_80102424(Actor *, s32);
s32 actor_disableCollision(Actor *);
void _subaddiefade_entrypoint_3(Actor *);
void func_800F49A8(s32, s32);
void func_800F4A58(s32, s32, f32);
void func_800F49D4(s32, void *, s32);
void func_8010D5DC();
void flag_setValueTrue(GameFlag);
void _chintrotext_entrypoint_1(s32, s32, s32, s32);
extern s32 D_80803BC0_chklungo;
extern s32 D_80803A2C_chklungo;
extern s32 D_80803BD0_chklungo;
void func_80802FCC_chklungo(Actor *arg0);
void func_808018D4_chklungo(Actor *arg0);
void func_80803158_chklungo(Actor *arg0, u32 arg1, u32 arg2);

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/klungo/func_8080000C_chklungo.s")
#else
// NONMATCHING: stack slot offsets, register numbers, branch-likely / inverted branch
void func_8080000C_chklungo(Actor *arg0) {
    KlungoMem *mem = actor_getAdditionalMem(arg0, 0);
    s32 idx;
    u32 charIdx;

    mem->unk8 = func_8080242C_chklungo();
    if (flag_getValue(mem->unk8 + 0x318)) {
        actor_mark_delete(arg0);
        return;
    }
    if (_glcutDll_entrypoint_20()) {
        func_801032B0(arg0, 0x90C, 0);
        func_80801964_chklungo(arg0, 0xA);
        return;
    }
    func_80109FE8(arg0, 0);
    _subaddierouteDll_entrypoint_3(arg0, (u8 *)mem + 0x7C, arg0->position);
    _susubgame_entrypoint_0(arg0, (u8 *)mem + 0x88, 0);
    _susubgame_entrypoint_12((s32)((u8 *)mem + 0x88), &D_80803A3C_chklungo);
    _susubgame_entrypoint_1(arg0, (u8 *)mem + 0x88, 0xC);
    func_808020F0_chklungo(arg0, 0);
    *(f32 *)((u8 *)arg0 + 0x24) = D_80803910_chklungo[mem->unk8][0];
    mem->unk2 = 1;
    mem->unk0 = mem->unk2;
    mem->unk4 = 0;
    mem->unk10 = func_80802DF4_chklungo(arg0);
    if (mem->unk8 != 0) {
        mem->unk22 = 1;
    } else {
        mem->unk22 = 0;
    }
    if (!((KlungoBits78 *)&arg0->unk78)->bit5) {
        return;
    }
    *(u8 *)((u8 *)arg0 + 0x70) |= 1;
    mem->unk2C = _glsplinefind_entrypoint_0(0x3A1, mem->unk30);
    _subaddiemarker_entrypoint_0(arg0, 0x3A1, (f32 *)((u8 *)mem + 0x4C), 1);
    _subaddiemarker_entrypoint_0(arg0, 0x154, (f32 *)((u8 *)mem + 0x64), 1);
    if (flag_getValue(D_808038A2_chklungo[mem->unk8][0])) {
        charIdx = character_getActiveIndex();
        mem->unk2A = 1;
        func_800F608C(charIdx, 1);
        func_800F8294(charIdx, (f32 *)((u8 *)mem + 0x64));
        func_800F497C(charIdx);
        _plcamera_entrypoint_8(charIdx);
        func_80802588_chklungo(arg0, 2, 1);
        func_80803158_chklungo(arg0, D_80803916_chklungo[mem->unk8][0], 0xE);
        func_80801964_chklungo(arg0, 8);
        mem->unk42 = 1;
        return;
    }
    if (func_800D395C()) {
        if (mem->unk8 == 2) {
            func_80803158_chklungo(arg0, 0x1633, 0x44);
            func_80801964_chklungo(arg0, 2);
        }
        func_80801964_chklungo(arg0, 5);
        return;
    }
    _chintrotext_entrypoint_2(1);
    if (mem->unk8 == 2) {
        func_80801964_chklungo(arg0, 2);
    }
}
#endif

void func_80801888_chklungo(Actor *arg0);
void func_808026CC_chklungo(Actor *arg0);
void func_8080220C_chklungo(Actor *arg0);
void func_80802634_chklungo(Actor *arg0);
void func_80802864_chklungo(Actor *arg0);
void func_80802B10_chklungo(Actor *arg0);
void func_808028E8_chklungo(Actor *arg0);
void func_80802914_chklungo(Actor *arg0);
void func_80802940_chklungo(Actor *arg0);
void func_80802798_chklungo(Actor *arg0);
f32 func_808031E4_chklungo(Klungo24 *arg0);
void func_8080318C_chklungo(Actor *arg0);
s32 func_808034CC_chklungo(Actor *arg0);
s32 func_80101DDC(Actor *);
s32 character_includedInTransformMask(s32, s32);
s32 func_8010CA74(f32 *, u32);
f32 func_800F12D4(f32, f32, f32, f32, f32);
f32 func_80101F24(Actor *);
s32 func_8008FB58(f32[3], f32, f32);
void func_800EFE50(f32 *, f32 *, f32 *, f32);
void _subaddierouteDll_entrypoint_5(Actor *, void *, u16, f32, f32, f32);
void _subaddierouteDll_entrypoint_6(Actor *, void *, u16, u32, f32, s32, s32);
void _subaddierouteDll_entrypoint_7(Actor *, void *, f32, f32, f32, s32);
s32 _subaddieskeleton_entrypoint_0(Actor *, s32, f32 *);
s32 _subaddiefind_entrypoint_9(s32);
void func_801058C4(Actor *, s32, f32, u32);
void func_80105BAC(Actor *);
s32 func_801022E4(Actor *);
void _suexpression_entrypoint_18(s32, s32);
void _gcfrontend_entrypoint_9(s32);
s32 func_8010B990(Actor *, s32);
extern s16 D_8080391C_chklungo[][66];
extern s16 D_80803914_chklungo[][66];
extern s16 D_808038A4_chklungo[][66];
extern u32 D_80803BB4_chklungo[];

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/klungo/func_808002D0_chklungo.s")
#else
// NONMATCHING: frame 96 vs 104 and stack slot offsets, v0/v1 and f0/f2 register choice, add.s operand order, .rodata vs jtbl/R_ labels
void func_808002D0_chklungo(Actor *arg0)
{
    KlungoMem *mem;
    u32 *mem1;
    KlungoMapEntry *entry;
    void *route;
    f32 sp40[3];
    f32 delta;
    f32 f;

    mem = actor_getAdditionalMem(arg0, 0);
    mem1 = actor_getAdditionalMem(arg0, 1);
    timer_reachedZero(&mem->unkC);
    func_8080220C_chklungo(arg0);
    switch (arg0->unk70_10) {
    case 1:
        func_80801888_chklungo(arg0);
        func_80801910_chklungo(arg0);
        func_808026CC_chklungo(arg0);
        if (func_8010CA74(arg0->position, D_8080391C_chklungo[mem->unk8][0])) {
            if (character_includedInTransformMask(character_getActiveIndex(), 1)) {
                func_80801964_chklungo(arg0, 5);
            }
        }
        break;
    case 2:
        func_80801888_chklungo(arg0);
        if (func_8010CA74(arg0->position, D_8080391C_chklungo[mem->unk8][0])) {
            if (character_includedInTransformMask(character_getActiveIndex(), 1)) {
                func_80803158_chklungo(arg0, 0x1633, 0x44);
                func_80801964_chklungo(arg0, 5);
            }
        }
        break;
    case 3:
        delta = time_getDelta();
        ((Klungo24 *)arg0)->unk34 -= delta * 1000.0f;
        arg0->position[1] += delta * ((Klungo24 *)arg0)->unk34;
        if (arg0->position[1] < mem->unk30[3]) {
            arg0->position[1] = mem->unk30[3];
            func_80801964_chklungo(arg0, 4);
            func_80802940_chklungo(arg0);
        }
        break;
    case 4:
        if (func_80101DDC(arg0)) {
            func_80801964_chklungo(arg0, 8);
        }
        break;
    case 5:
        if (mem->unk40 != 0) {
            break;
        }
    case 6:
    case 8:
        func_80801888_chklungo(arg0);
        func_808026CC_chklungo(arg0);
        break;
    case 27:
        func_808026CC_chklungo(arg0);
        break;
    case 7:
        func_80801888_chklungo(arg0);
        func_808026CC_chklungo(arg0);
        if (flag_getValue(0x6AD) != 0) {
            break;
        }
        func_80802588_chklungo(arg0, 3, 1);
        func_80803158_chklungo(arg0, D_80803914_chklungo[mem->unk8][0], 0xE);
        func_80801964_chklungo(arg0, 8);
        break;
    case 9:
        func_80802634_chklungo(arg0);
        if (func_80101DDC(arg0)) {
            func_800FDC28(0xB);
            flag_setValueTrue(D_808038A2_chklungo[mem->unk8][0]);
            _gcfrontend_entrypoint_9(D_808038A4_chklungo[mem->unk8][0]);
            flag_setValueTrue(mem->unk10 + 0xC07);
            switch (mem->unk10) {
            case 1:
                func_80801964_chklungo(arg0, 0xB);
                func_80803158_chklungo(arg0, 0x1624, 4);
                break;
            case 2:
                func_80801964_chklungo(arg0, 0x10);
                func_80803158_chklungo(arg0, 0x1625, 4);
                break;
            case 3:
                func_80801964_chklungo(arg0, 0x14);
                func_80803158_chklungo(arg0, 0x1626, 4);
                break;
            }
        }
        break;
    case 10:
        func_808026CC_chklungo(arg0);
        break;
    case 11:
        f = func_800F12D4(func_80101F24(arg0), 0.0f, 1.0f, 1.0f, 2.5f) * arg0->scale;
        func_8008FB58(arg0->position, f * 80.0f, f * 100.0f);
        func_80802864_chklungo(arg0);
        if (func_80101DDC(arg0)) {
            entry = &D_808038A0_chklungo[mem->unk8];
            mem->unkC = rand_fBounded(*(f32 *)((u8 *)entry + 0x60), *(f32 *)((u8 *)entry + 0x64));
            func_80802558_chklungo(arg0);
            func_80801964_chklungo(arg0, 0xC);
        }
        break;
    case 12:
        func_80801888_chklungo(arg0);
        func_808026CC_chklungo(arg0);
        if (mem->unkC == 0.0f) {
            func_808018D4_chklungo(arg0);
            func_80801964_chklungo(arg0, 0xF);
            if (mem->unk49 == 0) {
                mem->unk49 = 1;
                func_808025CC_chklungo(arg0, 4);
            }
        } else if (timer_reachedZero(&arg0->unk58)) {
            func_80801964_chklungo(arg0, 0xD);
        }
        break;
    case 13:
        f = func_800F12D4(func_80101F24(arg0), 0.0f, 0.5f, 0.0f, 1.0f);
        func_800EFE50(arg0->position, (f32 *)&arg0->actorData[4], (f32 *)arg0->actorData, f);
        func_80802B10_chklungo(arg0);
        if (func_80101DDC(arg0)) {
            if (mem->unkC == 0.0f) {
                func_808018D4_chklungo(arg0);
                func_80801964_chklungo(arg0, 0xF);
                if (mem->unk49 == 0) {
                    mem->unk49 = 1;
                    func_808025CC_chklungo(arg0, 4);
                }
            } else {
                func_80801964_chklungo(arg0, 0xC);
            }
        }
        break;
    case 14:
        if (func_80101DDC(arg0)) {
            func_80801964_chklungo(arg0, 0xF);
        }
        break;
    case 15:
        func_808028E8_chklungo(arg0);
        if (mem->unk12 != 0) {
            func_80801910_chklungo(arg0);
        }
        if (func_80101DDC(arg0)) {
            if (mem->unk12 != 0) {
                func_80801964_chklungo(arg0, 0x1D);
                break;
            }
            if (mem->unk22 != 0) {
                func_80802558_chklungo(arg0);
            }
            func_80801964_chklungo(arg0, 0x1C);
        }
        break;
    case 16:
        func_808026CC_chklungo(arg0);
        if (_subaddiefade_entrypoint_0(arg0)) {
            break;
        }
        func_80802558_chklungo(arg0);
        entry = &D_808038A0_chklungo[mem->unk8];
        mem->unkC = rand_fBounded(*(f32 *)((u8 *)entry + 0x60), *(f32 *)((u8 *)entry + 0x64));
        func_80801964_chklungo(arg0, 0x11);
        break;
    case 17:
        func_8080318C_chklungo(arg0);
        func_80803208_chklungo(arg0);
        if (mem->unkC == 0.0f) {
            func_808020F0_chklungo(arg0, 5);
            func_80801964_chklungo(arg0, 0x1C);
        }
        route = (u8 *)mem + 0x7C;
        _subaddierouteDll_entrypoint_7(arg0, route, arg0->rotation[1], arg0->unk54, func_808031E4_chklungo((Klungo24 *)arg0), 0x4802);
        _subaddierouteDll_entrypoint_6(arg0, route, *(u16 *)((u8 *)mem + 0x82), 0x3F, 0.7f, 0x28, 0x64);
        _subaddierouteDll_entrypoint_5(arg0, route, *(u16 *)((u8 *)mem + 0x82), 0.15f, 4.0f, 120.0f);
        func_8010B990(arg0, 0x1305);
        break;
    case 18:
        if (func_80101DDC(arg0)) {
            if (mem->unk12 != 0) {
                func_80801964_chklungo(arg0, 0x1D);
                break;
            }
            func_80802558_chklungo(arg0);
            func_80801964_chklungo(arg0, 0x1C);
        }
        break;
    case 19:
        ml_vec3f_clear(sp40);
        arg0->unk54 = func_80102D78(arg0, sp40);
        _subaddierouteDll_entrypoint_5(arg0, (u8 *)mem + 0x7C, 0, 0.15f, 4.0f, 120.0f);
        func_8010B990(arg0, 0x1305);
        func_80803208_chklungo(arg0);
        if (func_808034CC_chklungo(arg0)) {
            func_80109FE8(arg0, 1);
            func_80801964_chklungo(arg0, 0x14);
        }
        break;
    case 20:
        func_808026CC_chklungo(arg0);
        break;
    case 21:
    case 22:
        func_80802914_chklungo(arg0);
        if (func_80101DDC(arg0)) {
            route = arg0->position;
            if (!_subaddieskeleton_entrypoint_0(arg0, 3, route) || func_800CBD84(route) == -1) {
                ml_translateAngleDist(route, arg0->rotation[1] + (arg0->unk70_10 == 0x15 ? 90.0f : -90.0f), 150.0f);
            }
            event_sendToActorsOfType(0x41E, 0xA, 0);
            func_80801964_chklungo(arg0, 0x17);
        }
        break;
    case 23:
        func_8080318C_chklungo(arg0);
        func_80803208_chklungo(arg0);
        if (mem->unkC == 0.0f) {
            if (mem->unk1A == 0) {
                event_sendToActorsOfType(0x41E, 0x2C, 0);
            }
        }
        route = (u8 *)mem + 0x7C;
        _subaddierouteDll_entrypoint_7(arg0, route, arg0->rotation[1], arg0->unk54, func_808031E4_chklungo((Klungo24 *)arg0), 0x4802);
        _subaddierouteDll_entrypoint_6(arg0, route, *(u16 *)((u8 *)mem + 0x82), 0x3F, 0.6f, 0x28, 0x3C);
        _subaddierouteDll_entrypoint_5(arg0, route, *(u16 *)((u8 *)mem + 0x82), 0.15f, 4.0f, 120.0f);
        func_8010B990(arg0, 0x1325);
        break;
    case 24:
        if (func_80101DDC(arg0)) {
            func_80801964_chklungo(arg0, mem->unk12 != 0 ? 0x1D : 0x1A);
        }
        break;
    case 26:
        func_80801888_chklungo(arg0);
        func_808026CC_chklungo(arg0);
        if (_subaddiefind_entrypoint_9(0x41E) == 1) {
            func_80109FE8(arg0, 1);
            func_80801964_chklungo(arg0, 0x1C);
        }
        break;
    case 28:
        func_80801888_chklungo(arg0);
        if (func_80101E14(arg0, 0.75f)) {
            func_80108B04(arg0, 0);
        }
        if (mem->unk6 == 1) {
            mem->unk6 = mem->unk6 + 1;
        }
        if (func_80101E14(arg0, 0.999f)) {
            mem->unk2 = mem->unk2 - 1;
            if (mem->unk2 == 0) {
                switch (mem->unk10) {
                case 1:
                    func_80801964_chklungo(arg0, 0xB);
                    break;
                case 2:
                    func_80801964_chklungo(arg0, 0x10);
                    break;
                case 3:
                    func_80801964_chklungo(arg0, func_808034CC_chklungo(arg0) ? 0x14 : 0x13);
                    break;
                }
                event_sendToActorsOfType(0x421, 0x2C, 0);
                mem->unk44 = 0;
            }
            mem->unk6 = 0;
        }
        break;
    case 29:
        func_80801910_chklungo(arg0);
        func_80802798_chklungo(arg0);
        if (func_80101DDC(arg0)) {
            func_80801964_chklungo(arg0, 0x1E);
        }
        break;
    case 25:
    case 30:
        break;
    case 31:
        func_80801910_chklungo(arg0);
        if (timer_reachedZero(&arg0->unk58)) {
            func_80801964_chklungo(arg0, 0x20);
        }
        break;
    case 32:
        func_80801910_chklungo(arg0);
        _subaddieaudioquick_entrypoint_3(arg0, arg0->position, D_80803BB4_chklungo, 0.2f);
        if (func_80101DDC(arg0)) {
            func_80801964_chklungo(arg0, 0x21);
        }
        break;
    case 33:
        func_80801910_chklungo(arg0);
        func_808026CC_chklungo(arg0);
        if (timer_reachedZero(&arg0->unk58)) {
            func_80801964_chklungo(arg0, 0x22);
        }
        break;
    case 34:
        func_808026CC_chklungo(arg0);
        func_80801910_chklungo(arg0);
        break;
    case 35:
        func_80801910_chklungo(arg0);
        *(s16 *)((u8 *)mem + 0x20) += 1;
        if (*(s16 *)((u8 *)mem + 0x20) == 1) {
            f = *(f32 *)((u8 *)mem + 0x5C);
            arg0->unk54 = f;
            arg0->rotation[1] = f;
            ml_vec3f_copy(arg0->position, mem->unk30);
            func_801058C4(arg0, mem->unk2C, 300.0f, 1);
            func_80105BAC(arg0);
        }
        break;
    }
    func_808030A4_chklungo(arg0);
    if (mem1 != NULL) {
        if (func_801022E4(arg0) != 0x264) {
            _suexpression_entrypoint_18((s32)mem1, 1);
        }
        _suexpression_entrypoint_10(mem1, arg0->unk0, 0);
    }
}
#endif

void func_8080101C_chklungo(Actor *arg0) {
    u32 *sp24 = actor_getAdditionalMem(arg0, 1);

    func_80105834(arg0);
    func_80803208_chklungo(arg0);
    func_80801910_chklungo(arg0);
    if (func_80105A5C(arg0)) {
        func_80802558_chklungo(arg0);
        if (func_800D395C()) {
            _gcfrontend_entrypoint_10();
        } else if (((KlungoMem *)actor_getAdditionalMem(arg0, 0))->unk8 == 2) {
            _glcutDll_entrypoint_6(0x15D, 0x5B);
        }
        actor_mark_delete(arg0);
    }
    if (sp24 != NULL) {
        _suexpression_entrypoint_10(sp24, arg0->unk0, 0);
    }
}

void func_808010E0_chklungo(Actor *arg0, s32 arg1) {
    KlungoMem *mem = actor_getAdditionalMem(arg0, 0);

    func_801015D0(arg0);
    switch (arg0->unk70_10) {
        case 9:
            func_800DF744(3, mem->unk10);
            break;
        case 0x1C:
            func_800DF744(3, (mem->unk6 == 2) ? 0 : 4);
            break;
        default:
            func_800DF744(3, 0);
            break;
    }
    if (mem->unk1A != 0) {
        func_800DF5D8(0xE0, 0xE0, 0xFF, _subaddiefade_entrypoint_0(arg0));
    }
}

void func_808011B4_chklungo(Actor *arg0, s32 arg1) {
    if (arg0->unk70_10 == 0xD || arg0->unk70_10 == 0x15 || arg0->unk70_10 == 0x16) {
        func_800DF440(0);
    } else {
        func_800DF440(1);
    }
    func_80101808(arg0, func_801017D0);
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/klungo/func_80801220_chklungo.s")
#else
// NONMATCHING: branch-likely vs plain branch with nop, case 44 branch inverted, delay slot fill, original keeps a dead trailing li v0,1; jump table label
s32 func_80801220_chklungo(Actor *arg0, s32 arg1, s32 arg2) {
    KlungoMem *mem = actor_getAdditionalMem(arg0, 0);
    s32 h;

    switch (arg1) {
        case 46:
            func_80801744_chklungo(arg0, ((s16 *)&arg2)[0], ((s16 *)&arg2)[1]);
            return 1;
        case 11:
            switch (func_80802480_chklungo(arg0, arg2)) {
                case 2:
                    func_80801964_chklungo(arg0, 9);
                    return 4;
                case 6:
                    func_80801964_chklungo(arg0, 0x1F);
                    return 4;
                default:
                    return 3;
            }
        case 64:
            func_80801680_chklungo(arg0, *(s32 *)&arg2);
            return 1;
        case 61:
            func_80802B84_chklungo(arg0, arg2);
            return 1;
        case 44:
            if (mem->unk1A != 0) {
                func_80801964_chklungo(arg0, 0x19);
                return 1;
            }
            func_8010A800(arg0, 0);
            if (arg2 != 0) {
                return 1;
            }
            if (mem->unk28 == 0) {
                mem->unk28 = 1;
                func_80803158_chklungo(arg0, 0x1631, 0x44);
            }
            func_80801964_chklungo(arg0, 0x1A);
            return 1;
        case 10:
            if (mem->unk1A != 0) {
                return 0;
            }
            if (mem->unk1C == 0) {
                func_80802558_chklungo(arg0);
                func_80801964_chklungo(arg0, 0x17);
                func_8010A800(arg0, 0);
                return 0;
            }
            mem->unk1C--;
            func_80108B04(arg0, 2);
            return 1;
        case 82:
            _gcdialogcamera_entrypoint_3((f32 *)&D_80803A3C_chklungo, arg0->scale);
            return 1;
        case 50:
            if (mem->unk40 == 0) {
                func_80801964_chklungo(arg0, 7);
            }
            return 1;
        case 87:
            func_80801848_chklungo(arg0, arg2 & 0xFFFF, (arg2 & 0xFFFF0000) >> 16);
            break;
        case 0x95:
            func_801032B0(arg0, D_808038A6_chklungo[mem->unk8].unk0, 0);
            if (mem->unk2A != 0) {
                func_800FDC28(1);
                mem->unk2A = 0;
            }
            _subaddierouteDll_entrypoint_1(arg0);
            return 1;
        case 41:
            if (mem->unk1A == 0) {
                h = _suexpression_entrypoint_7(arg0, 1, 0xAB);
                _suexpression_entrypoint_12((void *)h, 70.0f, 30.0f);
                _suexpression_entrypoint_17(h, 0x3E8);
            }
            return 1;
        case 42:
            if (mem->unk1A == 0) {
                _suexpression_entrypoint_8(arg0, 1);
            }
            return 1;
        case 31:
            func_808010E0_chklungo(arg0, *(s32 *)&arg2);
            return 1;
        case 0x96:
            if (mem->unk1A != 0 || func_800D395C() == 0) {
                return 0;
            }
            func_80803158_chklungo(arg0, 0xCEB, 0x4E);
            return 1;
        case 0x9F:
            if (mem->unk1A != 0) {
                func_80801964_chklungo(arg0, 0x19);
                return 0;
            }
            func_800FDC28(0);
            func_80801964_chklungo(arg0, 8);
            return 1;
        default:
            return 0;
    }
}
#endif

void func_8080162C_chklungo(Actor *arg0) {
    KlungoMem *mem = actor_getAdditionalMem(arg0, 0);

    func_80802FCC_chklungo(arg0);
    func_80802558_chklungo(arg0);
    if (mem->unk1A == 0) {
        _suexpression_entrypoint_8(arg0, 1);
    }
}

void func_80801680_chklungo(Actor *arg0, s32 arg1) {
    KlungoMem *mem = actor_getAdditionalMem(arg0, 0);

    switch (arg0->unk70_10) {
        case 12:
        case 13:
            func_80801964_chklungo(arg0, 0xE);
            break;
        case 16:
        case 17:
            func_80801964_chklungo(arg0, 0x12);
            break;
        case 23:
            if (mem->unk1A == 0) {
                func_80801964_chklungo(arg0, 0x18);
                func_800FC6B0(0xE);
                event_sendToActorsOfType(0x41E, 0x2C, 1);
            } else {
                func_800FC6B0(0xF);
                event_sendToActorsOfType(0x41E, 0x2C, 0);
            }
            break;
        case 14:
        case 15:
        case 18:
        case 19:
        case 20:
        case 21:
        case 22:
            break;
    }
}

void func_80801744_chklungo(Actor *arg0, s32 arg1, s32 arg2) {
    switch (arg1) {
        case 0x1622:
        case 0x1623:
        case 0x1628:
        case 0x1629:
        case 0x162B:
        case 0x162C:
            func_80801964_chklungo(arg0, 6);
            break;
        case 0x1627:
        case 0x162A:
        case 0x162D:
            func_80801964_chklungo(arg0, 0x23);
            break;
        case 0x162F:
            func_80802558_chklungo(arg0);
            func_80801964_chklungo(arg0, 0x1C);
            break;
        case 0x1633:
            func_80803158_chklungo(arg0, 0x1634, 0x4E);
            func_808025CC_chklungo(arg0, 1);
            func_80801964_chklungo(arg0, 3);
            break;
        case 0x1634:
            func_80801964_chklungo(arg0, 7);
            break;
        case 0x1624:
        case 0x1625:
        case 0x1626:
        case 0x1630:
        case 0x1631:
        case 0x1632:
        case 0x1635:
        case 0x1636:
        case 0x1637:
            break;
        case 0xCEB:
            if (arg2 > 0) {
                _gcfrontend_entrypoint_11();
            } else {
                _gcfrontend_entrypoint_10();
            }
            break;
        default:
            func_80801964_chklungo(arg0, 1);
            break;
    }
}

void func_80801848_chklungo(Actor *arg0, s32 arg1, s32 arg2) {
    _susubgame_entrypoint_3(arg0, (u8 *)actor_getAdditionalMem(arg0, 0) + 0x88, arg1, arg2);
}

void func_80801888_chklungo(Actor *arg0) {
    f32 sp1C[3];

    func_8010D600(sp1C);
    arg0->unk54 = func_80102D78(arg0, sp1C);
    func_80102BF8(arg0, 0.15f, 4.0f, 200.0f);
}

void func_808018D4_chklungo(Actor *arg0) {
    f32 sp1C[3];

    ml_vec3f_clear(sp1C);
    arg0->rotation[1] = arg0->unk54 = func_80102D78(arg0, sp1C);
}

void func_80801910_chklungo(Actor *arg0) {
    _sudeflect_entrypoint_0(arg0->position, arg0->scale * 100.0f, arg0->scale * 130.0f, 2);
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/klungo/func_80801964_chklungo.s")
#else
// NONMATCHING: frame 72 vs 64 and stack slot offsets, register numbers/scheduling, branch-likely vs plain branch in case 5, .rodata vs R_/jtbl labels
void func_80801964_chklungo(Actor *arg0, s32 arg1) {
    s32 state;
    s32 flag1;
    s32 flag2;
    KlungoMem *mem;
    s32 ch;
    f32 f;
    f32 *pos;
    u8 *r;
    s32 v;

    flag1 = 0;
    state = arg0->unk70_10;
    flag2 = 0;
    mem = actor_getAdditionalMem(arg0, 0);
    func_80102424(arg0, arg1);
    func_8080305C_chklungo(arg0);
    switch (arg1) {
        case 2:
            mem->unk30[3] = arg0->position[1];
            mem->unk40 = 1;
            arg0->position[1] = arg0->position[1] + 2500.0f;
            break;
        case 5:
            ch = character_getActiveIndex();
            func_808025CC_chklungo(arg0, 0);
            func_800F497C(ch);
            func_800F49A8(ch, 1);
            func_800F49D4(ch, func_8010D5DC, (s32)arg0->unk0);
            v = 0x12C;
            if (mem->unk40 != 0) {
                v = 0xDC;
            }
            func_800F4A58(ch, (s32)((u8 *)mem + 0x64), (f32)v);
            func_800FDC28(1);
            break;
        case 6:
            if (mem->unk42 != 0) {
                func_80801964_chklungo(arg0, 9);
            } else {
                func_808025CC_chklungo(arg0, 2);
            }
            event_sendToActorsOfType(0x41F, 8, 0);
            break;
        case 7:
            _chintrotext_entrypoint_1(0x18B9, mem->unk8 + 0xB, 1, 0);
            break;
        case 9:
            func_808025CC_chklungo(arg0, 3);
            break;
        case 12:
            r = (u8 *)&D_808038A0_chklungo[mem->unk8];
            arg0->unk58 = rand_fBounded(*(f32 *)(r + 0x68), *(f32 *)(r + 0x6C));
            if (state == 0xB) {
                arg0->unk58 = 1.0f;
            }
            flag1 = 1;
            break;
        case 13:
            f = 0.0f;
            pos = arg0->position;
            switch (mem->unk8) {
                case 0:
                    f = -1.0f;
                    break;
                case 1:
                    break;
                case 2:
                    f = 1.0f;
                    break;
            }
            _subaddieaudioquick_entrypoint_2(arg0, pos, &D_80803BC0_chklungo);
            func_8080322C_chklungo(arg0, f);
            ml_vec3f_copy((f32 *)((u8 *)arg0 + 0x28), pos);
            flag1 = 1;
            break;
        case 14:
            mem->unk4++;
            if (mem->unk4 == 3) {
                mem->unk12 = 1;
            }
            if (mem->unk49 == 0 || mem->unk12 != 0) {
                mem->unk49 = 1;
                func_808018D4_chklungo(arg0);
                func_808025CC_chklungo(arg0, 4);
            }
            func_80802FCC_chklungo(arg0);
            _subaddieaudioquick_entrypoint_2(arg0, arg0->position, &D_80803A2C_chklungo);
            goto done;
        case 15:
            if (state != 0xE) {
                if (mem->unk26 == 0) {
                    func_80803158_chklungo(arg0, 0x1632, 0x44);
                    mem->unk26 = 1;
                }
            }
            goto done;
        case 16:
            func_80802F30_chklungo(arg0);
            func_808020F0_chklungo(arg0, 1);
            goto done;
        case 17:
            arg0->unk54 = arg0->rotation[1];
            *(f32 *)((u8 *)arg0 + 0x24) = D_80803910_chklungo[mem->unk8][0];
            flag1 = 1;
            break;
        case 18:
            mem->unk4++;
            if (mem->unk4 == 3) {
                mem->unk12 = 1;
            }
            func_80802FCC_chklungo(arg0);
            _subaddieaudioquick_entrypoint_2(arg0, arg0->position, &D_80803A2C_chklungo);
            func_808020F0_chklungo(arg0, 5);
            goto done;
        case 19:
        case 26:
            func_80109FE8(arg0, 0);
            goto done;
        case 20:
            switch (mem->unk4) {
                case 0:
                    mem->unk1C = 1;
                    break;
                case 1:
                    mem->unk1C = 2;
                    break;
                case 2:
                    mem->unk1C = 3;
                    break;
            }
            mem->unk1C--;
            func_80108B04(arg0, 2);
            func_8010A800(arg0, 2);
            goto done;
        case 23:
            r = (u8 *)&D_808038A0_chklungo[mem->unk8];
            mem->unkC = rand_fBounded(*(f32 *)(r + 0x60), *(f32 *)(r + 0x64));
            flag1 = 1;
            break;
        case 24:
            mem->unk4++;
            if (mem->unk4 == 3) {
                mem->unk12 = 1;
            }
            func_80802FCC_chklungo(arg0);
            _subaddieaudioquick_entrypoint_2(arg0, arg0->position, &D_80803A2C_chklungo);
            goto done;
        case 25:
            actor_disableCollision(arg0);
            _subaddiefade_entrypoint_3(arg0);
            func_8010A800(arg0, 2);
            goto done;
        case 28:
            if (mem->unk22 == 0) {
                func_80801964_chklungo(arg0, 0x1B);
                func_808025CC_chklungo(arg0, 9);
                func_80803158_chklungo(arg0, 0x162F, 0xE);
                func_80108B04(arg0, 1);
                mem->unk22 = 1;
                break;
            }
            flag2 = 1;
            if (flag_getValue(0x685) == 0) {
                switch (mem->unk4) {
                    case 0:
                        mem->unk2 = 3;
                        mem->unk0 = mem->unk2;
                        break;
                    case 1:
                        mem->unk2 = 5;
                        mem->unk0 = mem->unk2;
                        break;
                    case 2:
                        mem->unk2 = 7;
                        mem->unk0 = mem->unk2;
                        break;
                }
            } else {
                mem->unk2 = 0x2710;
                mem->unk0 = mem->unk2;
            }
            mem->unk6 = 0;
            if (mem->unk44 == 0) {
                func_80108B04(arg0, 1);
            }
            goto done;
        case 29:
            func_800FDC28(0);
            func_80802FCC_chklungo(arg0);
            _subaddieaudioquick_entrypoint_2(arg0, arg0->position, &D_80803BD0_chklungo);
            func_808018D4_chklungo(arg0);
            func_808025CC_chklungo(arg0, 5);
            actor_disableCollision(arg0);
            event_sendToActorsOfType(0x423, 0x4F, 0);
            flag_setValueTrue(mem->unk8 + 0x318);
            goto done;
        case 30:
            func_808025CC_chklungo(arg0, 6);
            event_sendToActorsOfType(0x41F, 7, 0);
            event_sendToActorsOfType(0x420, 7, 0);
            goto done;
        case 31:
            func_808025CC_chklungo(arg0, 7);
            arg0->unk58 = 1.4f;
            break;
        case 33:
            arg0->unk58 = 3.0f;
            break;
        case 34:
            func_80802588_chklungo(arg0, 3, 1);
            func_80803158_chklungo(arg0, D_80803916_chklungo[mem->unk8][1], 0xE);
            goto done;
        case 35:
            func_808025CC_chklungo(arg0, 8);
            func_80803158_chklungo(arg0, D_80803916_chklungo[mem->unk8][2], 0x44);
            break;
        case 3:
        case 4:
        case 8:
        case 10:
        case 11:
        case 21:
        case 22:
        case 27:
        case 32:
            break;
    }
done:
    func_80109FE8(arg0, flag1);
    if (flag2 != 0) {
        func_80803000_chklungo(arg0);
    }
}
#endif

void func_808020F0_chklungo(Actor *arg0, s32 arg1) {
    KlungoMem *mem = actor_getAdditionalMem(arg0, 0);

    mem->unk18 = arg1;
    switch (arg1) {
        case 0:
            _subaddiefade_entrypoint_1(arg0, 0xFF);
            break;
        case 2:
            switch (mem->unk8) {
                case 0:
                    mem->unk14 = rand_fBounded(1.0f, 2.0f);
                    break;
                case 1:
                    mem->unk14 = rand_fBounded(2.0f, 3.0f);
                    break;
                case 2:
                    mem->unk14 = rand_fBounded(3.0f, 4.0f);
                    break;
            }
            break;
        case 4:
            mem->unk14 = rand_fBounded(1.5f, 2.0f);
            break;
    }
}

void func_8080220C_chklungo(Actor *arg0) {
    KlungoMem *mem = actor_getAdditionalMem(arg0, 0);

    switch (*(u16 *)&mem->unk18) {
        case 1:
            if (func_8080231C_chklungo(arg0, 0.0f, 150.0f) != 0) {
                func_808020F0_chklungo(arg0, 2);
            }
            break;
        case 2:
            if (timer_reachedZero(&mem->unk14) != 0) {
                func_80802F58_chklungo(arg0);
                func_808020F0_chklungo(arg0, 3);
            }
            break;
        case 3:
            if (func_808023A4_chklungo(arg0, 48.0f, 150.0f) != 0) {
                func_808020F0_chklungo(arg0, 4);
            }
            break;
        case 4:
            if (timer_reachedZero(&mem->unk14) != 0) {
                func_808020F0_chklungo(arg0, 1);
            }
            break;
        case 5:
            if (func_808023A4_chklungo(arg0, 255.0f, 150.0f) != 0) {
                func_808020F0_chklungo(arg0, 0);
            }
            break;
        case 0:
            break;
    }
}

s32 func_8080231C_chklungo(Actor *arg0, f32 arg1, f32 arg2) {
    s32 ret = 0;
    f32 v = _subaddiefade_entrypoint_0(arg0);

    v -= time_getDelta() * arg2;
    if (v < arg1) {
        v = arg1;
        ret = 1;
    }
    _subaddiefade_entrypoint_1(arg0, v);
    return ret;
}

s32 func_808023A4_chklungo(Actor *arg0, f32 arg1, f32 arg2) {
    s32 ret = 0;
    f32 v = _subaddiefade_entrypoint_0(arg0);

    v += time_getDelta() * arg2;
    if (arg1 < v) {
        v = arg1;
        ret = 1;
    }
    _subaddiefade_entrypoint_1(arg0, v);
    return ret;
}

s32 func_8080242C_chklungo(void) {
    s32 map = map_getCurrent();
    s32 i;

    for (i = 0; i < 3; i++) {
        if (map == D_808038A0_chklungo[i].unk0) {
            return i;
        }
    }
    return -1;
}

s32 func_80802480_chklungo(Actor *arg0, s32 arg1) {
    KlungoMem *mem = actor_getAdditionalMem(arg0, 0);
    s32 i;

    for (i = 0; i < 10; i++) {
        if (arg1 == D_808038A0_chklungo[mem->unk8].unk8[i].unk0) {
            return i;
        }
    }
    return -1;
}

void func_80802558_chklungo(Actor *arg0) {
    _susubgame_entrypoint_4(arg0, (u8 *)actor_getAdditionalMem(arg0, 0) + 0x88);
}

void func_80802588_chklungo(Actor *arg0, s32 arg1, s32 arg2) {
    _susubgame_entrypoint_5(arg0, (u8 *)actor_getAdditionalMem(arg0, 0) + 0x88, arg1, arg2, 0);
}

void func_808025CC_chklungo(Actor *arg0, s32 arg1) {
    KlungoMem *mem = actor_getAdditionalMem(arg0, 0);
    s32 b = D_808038A0_chklungo[mem->unk8].unk8[arg1].unk4;

    _susubgame_entrypoint_6(arg0, (u8 *)mem + 0x88, D_808038A0_chklungo[mem->unk8].unk8[arg1].unk0, b, 0);
}

void func_80802634_chklungo(Actor *arg0) {
    _subaddieaudioquick_entrypoint_3(arg0, arg0->position, D_80803BE0_chklungo, 0.2f);
    _subaddieaudioquick_entrypoint_3(arg0, arg0->position, D_80803BEC_chklungo, 0.78f);
    _subaddieaudioquick_entrypoint_4(arg0, arg0->position, D_80803C0C_chklungo, D_80803C2C_chklungo);
    _subaddieaudioquick_entrypoint_4(arg0, arg0->position, D_80803BFC_chklungo, D_80803C1C_chklungo);
}

void func_808026CC_chklungo(Actor *arg0) {
    if (func_80101E4C(arg0, D_80803C54_chklungo)) {
        func_80018820(0, 0.8f, 0.3f);
        func_800E15CC(0, 5.0f, 0.7f);
        _subaddieaudioquick_entrypoint_2(arg0, arg0->position, D_80803C3C_chklungo);
    } else if (func_80101E14(arg0, 0.7f)) {
        func_80018820(0, 1.0f, 0.4f);
        func_800E15CC(0, 10.0f, 0.8f);
        _subaddieaudioquick_entrypoint_2(arg0, arg0->position, D_80803C3C_chklungo);
    }
}

void func_80802798_chklungo(Actor *arg0) {
    f32 sp24[3];

    _subaddieaudioquick_entrypoint_3(arg0, arg0->position, D_80803C74_chklungo, 0.7f);
    if (_subaddieaudioquick_entrypoint_3(arg0, arg0->position, D_80803C6C_chklungo, 0.8f)) {
        ml_vec3f_copy(sp24, arg0->position);
        sp24[1] += 80.0f;
        _chbaddiesetup_entrypoint_5(_chbaddiesetup_entrypoint_10, 5, *(s32 *)&sp24[0], *(s32 *)&sp24[1], *(s32 *)&sp24[2], *(s32 *)&arg0->rotation[1]);
        func_80018820(0, 1.0f, 0.4f);
        func_800E15CC(0, 10.0f, 0.8f);
    }
}

void func_80802864_chklungo(Actor *arg0) {
    KlungoMem *mem;

    if (func_80101E14(arg0, 0.0f)) {
        mem = actor_getAdditionalMem(arg0, 0);
        if (mem->unk48 == 0) {
            mem->unk48 = _subaddieaudioquick_entrypoint_1(arg0, arg0->position);
        }
        func_800C4350(mem->unk48, arg0->position, D_80803C84_chklungo);
        func_800C3BDC(mem->unk48);
    }
}

void func_808028E8_chklungo(Actor *arg0) {
    _subaddieaudioquick_entrypoint_3(arg0, arg0->position, D_80803C98_chklungo, 0.0f);
}

void func_80802914_chklungo(Actor *arg0) {
    _subaddieaudioquick_entrypoint_3(arg0, arg0->position, D_80803CA8_chklungo, 0.0f);
}

void func_80802940_chklungo(Actor *arg0) {
    func_8080299C_chklungo(arg0);
    func_80018820(0, 1.0f, 0.4f);
    func_800E15CC(0, 10.0f, 0.8f);
    _subaddieaudioquick_entrypoint_2(arg0, arg0->position, D_80803CB8_chklungo);
}

void func_8080299C_chklungo(Actor *arg0) {
    KlungoMem *mem;
    s32 handle;
    f32 sp74[3];
    s32 i;

    mem = actor_getAdditionalMem(arg0, 0);
    handle = func_800B53A4(8);

    func_800BAB80(handle, (s32 *)D_808038A0_chklungo[mem->unk8].unk7E);
    for (i = 0; i < 8; i++) {
        ml_vec3f_getVecFromYaw(sp74, i * 45.0f, rand_fBounded(120.0f, 160.0f));
        ml_vec3f_add(sp74, arg0->position);
        sp74[1] += rand_fBounded(10.0f, 50.0f);
        func_800BABB8(handle, sp74, arg0->position, 1.0f, D_80803CC0_chklungo);
    }
}

void func_80802B10_chklungo(Actor *arg0) {
    if (func_80101E14(arg0, 0.8f)) {
        func_8080299C_chklungo(arg0);
        func_800E15CC(0, 30.0f, 0.9f);
        func_80018820(0, 1.5f, 0.6f);
        _subaddieaudioquick_entrypoint_2(arg0, arg0->position, D_80803CF4_chklungo);
    }
}

extern Actor* func_801084B0(s32, Actor**);
extern Actor* func_80108528(s32, f32*, s32, Actor**);
extern void func_80102FDC(Actor*, f32);
extern void func_80103DFC(Actor*, f32*);
extern void func_8010A800(Actor*, s32);
extern void func_80100120(Actor*);
extern s32 _subaddieskeleton_entrypoint_2(Unk80132ED0*, s32, f32*);
extern s32 event_sendToActorsOfType(s32, ActorEventId, s32);
extern f32 D_808038F8_chklungo[];
extern f32 D_808038FC_chklungo[];

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/klungo/func_80802B84_chklungo.s")
#else
// NONMATCHING: stack slot offsets, register numbers, branch-likely, .rodata vs R_ label
void func_80802B84_chklungo(Actor *arg0, s32 arg1) {
    KlungoMem *mem = actor_getAdditionalMem(arg0, 0);
    f32 sp34[3];
    f32 sp24[3];
    Actor *spawn;
    Actor *other;
    s32 a1;

    switch (arg1) {
        case 0:
            if (_subaddieskeleton_entrypoint_2(arg0->unk0, 4, sp34) == 0) {
                func_80103DFC(arg0, sp34);
            }
            spawn = func_80108528(0x422, sp34, (s32)arg0->rotation[1], &arg0);
            spawn->rotation[0] = 180.0f;
            if (flag_getValue(0x683)) {
                *(f32 *)((u8 *)spawn + 0x24) = D_808038F8_chklungo[mem->unk8 * 33];
            } else {
                *(f32 *)((u8 *)spawn + 0x24) = 0.3f;
            }
            if (flag_getValue(0x684) == 0) {
                spawn->unk58 = D_808038FC_chklungo[mem->unk8 * 33];
            } else {
                spawn->unk58 = 0.2f;
            }
            func_80102FDC(spawn, arg0->scale);
            mem->unk6 = 1;
            break;
        case 1:
            func_80103DFC(arg0, sp24);
            func_80102FDC(func_80108528(0x421, sp24, 0, &arg0), arg0->scale * 1.4f);
            mem->unk44 = 1;
            break;
        case 2:
            if (arg0->unk70_10 != 0x14) {
                func_8010A800(arg0, 0);
                break;
            }
            other = func_801084B0(0x41E, &arg0);
            if (other->unk70_25 == 0) {
                actor_mark_delete(other);
                event_sendToActorsOfType(0x41E, 0xA, 0);
                break;
            }
            mem->unk1E = mem->unk1E ^ 1;
            *(s16 *)((u8 *)actor_getAdditionalMem(other, 0) + 0x1A) = 1;
            func_80100120(other);
            func_80102FDC(other, arg0->scale);
            a1 = 0x15;
            if (mem->unk1E == 0) {
                a1 = 0x16;
            }
            func_80801964_chklungo(other, a1);
            break;
    }
}
#endif

s32 func_80802DF4_chklungo(Actor *arg0) {
    s32 idx = ((KlungoMem *)actor_getAdditionalMem(arg0, 0))->unk8;
    s32 val = flag_getMultipleValue(0x315, 3);
    s32 i;
    s32 j;
    s32 r;
    s32 k;

    if (val == 0) {
        if (func_800D395C()) {
            r = rand_iBounded(0, func_800DA980(0xC08, 3));
            for (i = 0, j = 0; i < 3; i++) {
                if (flag_getValue(i + 0xC08)) {
                    if (j == r) {
                        break;
                    }
                    j++;
                }
            }
            k = i + 1;
            for (i = 0; i < 6; i++) {
                if (k == D_80803D04_chklungo[i][idx]) {
                    val = i + 1;
                    break;
                }
            }
            flag_setMultipleValue(0x315, val, 3);
        } else {
            val = rand_iBounded(0, 6) + 1;
            flag_setMultipleValue(0x315, val, 3);
        }
    }
    k = D_80803D01_chklungo[val][idx];
    return k;
}

void func_80802F30_chklungo(Actor *arg0) {
    _subaddieaudioquick_entrypoint_2(arg0, arg0->position, D_80803D18_chklungo);
}

void func_80802F58_chklungo(Actor *arg0) {
    KlungoMem *mem = actor_getAdditionalMem(arg0, 0);

    _subaddieaudioquick_entrypoint_2(arg0, arg0->position, D_80803D28_chklungo);
    if (mem->unk24 == 0) {
        if (!func_800C0638()) {
            func_80803158_chklungo(arg0, 0x1630, 0x44);
            mem->unk24 = 1;
        }
    }
}

void func_80802FCC_chklungo(Actor *arg0) {
    KlungoMem *mem = actor_getAdditionalMem(arg0, 0);
    mem->unk48 = _subaddieaudioloop_entrypoint_3(mem->unk48);
}

void func_80803000_chklungo(Actor *arg0) {
    KlungoMem *mem = actor_getAdditionalMem(arg0, 0);

    if (mem->unk46 == 0) {
        func_800F4AF4(character_getActiveIndex(), 0x14);
        mem->unk46 = 1;
    }
    func_808030A4_chklungo(arg0);
}

void func_8080305C_chklungo(Actor *arg0) {
    KlungoMem *mem = actor_getAdditionalMem(arg0, 0);

    if (mem->unk46 != 0) {
        func_800F4B20(character_getActiveIndex());
        mem->unk46 = 0;
    }
}

void func_808030A4_chklungo(Actor *arg0) {
    KlungoMem *mem = actor_getAdditionalMem(arg0, 0);
    f32 sp28[3];

    if (mem->unk46 != 0) {
        if (_plcamera_entrypoint_10(character_getActiveIndex()) != 0x14) {
            mem->unk46 = 0;
        } else {
            ml_vec3f_copy(sp28, arg0->position);
            sp28[1] += 400.0f;
            _plcamera_entrypoint_9(character_getActiveIndex(), sp28, 0);
            func_80116088(func_80110014(func_800F5EF8(character_getActiveIndex())), sp28);
        }
    }
}

void func_80803158_chklungo(Actor *arg0, u32 arg1, u32 arg2) {
    _subaddiedialog_entrypoint_11(arg0->unk0, arg1, arg2, arg0->position, 0xAB);
}

void func_8080318C_chklungo(Actor *arg0) {
    f32 t = 300.0f / ((Klungo24 *)arg0)->unk24;

    func_80101CDC(arg0, func_8010203C(arg0, arg0->unk70_10) * t);
}

f32 func_808031E4_chklungo(Klungo24 *arg0) {
    f32 t = arg0->unk24 / 300.0f;
    return 400.0f * t;
}

void func_80803208_chklungo(Actor *arg0) {
    func_80105230(arg0, D_80803D38_chklungo);
}

void func_8080322C_chklungo(Actor *arg0, f32 arg1) {
    f32 sp2C[3];
    f32 *dst;

    func_8010D09C(character_getActiveIndex(), sp2C, arg1);
    if (func_80803304_chklungo(arg0, sp2C) && func_800CC338(sp2C, arg0->unk70_25 - 1, arg0->unk70_4 - 1) != -1) {
        ml_vec3f_copy((f32 *)arg0->actorData, sp2C);
        return;
    }
    dst = (f32 *)arg0->actorData;
    func_80803464_chklungo(arg0, (KlungoPosRot *)func_80803390_chklungo(arg0, sp2C), sp2C, dst);
    if (!func_80803304_chklungo(arg0, dst)) {
        ml_vec3f_copy(dst, arg0->position);
    }
}

s32 func_80803304_chklungo(Actor *arg0, f32 *arg1) {
    f32 sp34[3];
    f32 sp28[3];
    f32 sp1C[3];

    ml_vec3f_copy(sp34, arg1);
    ml_vec3f_copy(sp28, arg1);
    sp34[1] = arg0->position[1] + 500.0f;
    sp28[1] = arg0->position[1] - 500.0f;
    if (!func_800C6A7C(sp34, sp28, sp1C, 0x20020)) {
        return 0;
    }
    arg1[1] = sp28[1];
    return 1;
}

f32 *func_80803390_chklungo(Actor *arg0, f32 *arg1) {
    f32 *best;
    f32 *p;
    s32 i;
    s32 n = func_800CC5F4(arg0->unk70_25 - 1);

    best = NULL;
    for (i = 0; i < n; i++) {
        p = func_800CC63C(arg0->unk70_25 - 1, i);
        if (best == NULL || ml_vec3f_distance_sq(p, arg1) < ml_vec3f_distance_sq(best, arg1)) {
            best = p;
        }
    }
    return best;
}

void func_80803464_chklungo(Actor *arg0, KlungoPosRot *arg1, f32 *arg2, f32 *arg3) {
    f32 dist = func_800F1DF4(arg1->unk0, arg2);

    ml_vec3f_copy(arg3, arg1->unk0);
    ml_translateAngleDist(arg3, dist, arg1->unkC);
}

s32 func_808034CC_chklungo(Actor *arg0) {
    f32 sp2C[3];
    f32 sp20[3];
    f32 *pos = arg0->position;

    ml_vec3f_copy(sp2C, pos);
    ml_translateAngleDist(sp2C, arg0->rotation[1] + 90.0f, 150.0f);
    if (func_800CBD84(sp2C) == -1) {
        return 0;
    }
    ml_vec3f_copy(sp20, pos);
    ml_translateAngleDist(sp20, arg0->rotation[1] - 90.0f, 150.0f);
    if (func_800CBD84(sp20) == -1) {
        return 0;
    }
    return 1;
}
