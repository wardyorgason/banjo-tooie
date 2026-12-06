#include "common.h"

typedef struct {
    s32 unk0;
    s32 pad4[3];
    s32 unk10;
    s32 unk14;
    s32 unk18;
} ChTrashCanGameLocal;

#define LOCAL(a) ((ChTrashCanGameLocal *)&(a)->actorData)

s32 func_80800014_chtrashcangame(Actor *arg0, s32 arg1);
void func_80800098_chtrashcangame(Actor *arg0, s32 arg1, s32 arg2);
void _capod_entrypoint_3(u32);
s32 func_800D3948();
s32 _subaddiefind_entrypoint_5(s32, Actor **, s32, Actor *, f32, f32 (*)(f32 *, f32 *));
f32 func_800EFC7C(f32 *, f32 *);
s32 _chdoormake_entrypoint_3(Actor*, f32, f32, f32, s32, s32);
void _chdoormake_entrypoint_5(Actor*, f32);
void _chdoormake_entrypoint_8(Actor*, u32);
f32 func_80103EF4(Actor*);
void _subaddiemulti_entrypoint_3(s32);
s32 _gcstatusDll_entrypoint_11(void);
void *character_getPlayerState(s32 arg0);
void func_800946C4(void *, s32);
u32 character_getActiveIndex(void);
s32 character_includedInTransformMask(s32, s32);
void ml_vec3f_assign_value(f32[3], f32, f32, f32);
void _sudeflect_entrypoint_0(f32*, f32, f32, s32);
f32 func_800C6920(f32[3], f32, f32, s32);
void ml_vec3f_copy(f32 dst[3], f32 src[3]);
void func_80102424(Actor*, s32);
void character_getCoords(s32, f32[3]);
f32 func_800F1DF4(f32[3], f32[3]);
void _capod_entrypoint_2(Unk80132ED0 *, u32, s32);
void _capod_entrypoint_6(Unk80132ED0 *, s32, s32);
void _capod_entrypoint_7(s32, s32);
void _capod_entrypoint_8(s32);
void _gcdialogcamera_entrypoint_6(Unk80132ED0*);
void _gcdialogcamera_entrypoint_8(void);
s32 _subaddiedialog_entrypoint_11(Unk80132ED0*, u32, u32, f32*, u32);

/* ds5 unit prototypes */
void func_808003D0_chtrashcangame(Actor *, s32);
void func_808017F0_chtrashcangame(Actor *, s32, s32);
u32 func_800FDC28(u32);
s32 event_sendToActorsOfType(s32, s32, s32);
s32 func_800D395C(void);
s32 collectable_isSpawned(s32, s32);
s16 func_800D211C(s32);
void func_800FC660(s32);
void _gcfrontend_entrypoint_10();
void _subaddiemulti_entrypoint_0(s32);
void _subaddiemulti_entrypoint_4(s32);
s32 func_808019EC_chtrashcangame(Actor *, s32);
void func_80801EE8_chtrashcangame(Actor *, s32);
void func_800CD08C(s32, f32 *);
s32 func_800BABB8(s32, f32 *, f32 *, f32, s32 *);
void func_800BAB80(s32, s32 *);
void func_800BA22C(s32, s32);
s32 rand_iBounded(s32, s32);
f32 rand_fBounded(f32, f32);
s32 timer_reachedZero_dupe(f32 *);
typedef struct {
    s32 v[4];
} FourWords;
extern FourWords D_80803164_chtrashcangame;
extern s32 D_80803174_chtrashcangame[];
s32 func_800C954C(void);
s32 flag_getValue(s32);
void *func_800CC63C(s32, s32);
void _subaddiemulti_entrypoint_6(void *, s32);
void func_800D2498(s32, s32, s32);
s32 func_800CEAD0(s32);
void func_80108B04(Actor *, u32);
s32 func_800D28A0(s32);
void func_800D2748(s32, s32);
void func_800CE8D8(s32, f32, s32);
void func_800CE88C(s32, s32);
void _subaddiemulti_entrypoint_2(void);
void func_800AA20C(s32, s32);
void func_80101FDC(Actor *, u32);

/* ds5: prototypes for func_80800180_chtrashcangame */
f32 func_80103EAC(Actor *);
void _sudeflect_entrypoint_1(f32[3], f32, f32, f32, s32);
s32 _subaddiedialog_entrypoint_7(Actor *, s32, s32 *);
s32 _subaddiedialog_entrypoint_4(f32 *, s32, s32);
void func_8010CEAC(Actor *);
s32 _subaddiefind_entrypoint_2(s32, s32);
void func_80800BA8_chtrashcangame(Actor *);
void func_808018E4_chtrashcangame(Actor *);
void func_80800728_chtrashcangame(Actor *);
void func_80801740_chtrashcangame(Actor *, s32, s32);
extern s32 D_80803090_chtrashcangame;
extern s16 D_80803096_chtrashcangame;
void func_8080189C_chtrashcangame(Actor *);
void func_808016B4_chtrashcangame(Actor *, Unk80132ED0 *, s32, s32);
void func_800FC6B0(u32);
void _gcfrontend_entrypoint_9(s32);
void collectable_spawnItem(u32, s32, f32 *, u32, Unk80132ED0 *);
void func_800D2054(s32, s32, s32);

/* ds5: prototypes for func_8080223C_chtrashcangame */
s32 func_80101E14(Actor *, f32);
s32 func_80101E4C(Actor *, f32 *);
s32 func_80101DDC(Actor *);
f32 func_80101F24(Actor *);
s32 func_8010C754(Actor *);
s32 func_800DB9B0(void);
f32 func_80013970(f32);
f32 rand_f(void);
Actor *func_80106790(Unk80132ED0 *);
void func_800FFA88(Unk80132ED0 *);
void func_800F4F34(s32, f32 *, f32, f32);
void func_800C4140(u32, f32 *, u32);
s32 func_800BBCB8(f32 *, f32 *, f32, s32, s32 *);
s32 func_800BABB8(s32, f32 *, f32 *, f32, s32 *);
void func_800BA994(s32, s16, s16, s16, s16, s16, s16);
void func_800BA22C(s32, s32);
extern s32 D_8080326C_chtrashcangame[];
extern s32 D_808032C0_chtrashcangame[];
extern f32 D_80803300_chtrashcangame[];

void func_80800000_chtrashcangame(Actor *arg0) {
    LOCAL(arg0)->unk0 = 0;
    LOCAL(arg0)->unk18 = 0;
    LOCAL(arg0)->unk14 = 0;
    LOCAL(arg0)->unk10 = 0;
}

s32 func_80800014_chtrashcangame(Actor *arg0, s32 arg1) {
    if (func_800D3948()) {
        switch (arg1) {
            case 0:
                return LOCAL(arg0)->unk10;
            case 1:
                return LOCAL(arg0)->unk14;
            case 2:
                return LOCAL(arg0)->unk18;
            case 3:
                return LOCAL(arg0)->unk0;
        }
        return 0;
    }
    return LOCAL(arg0)->unk10;
}

void func_80800098_chtrashcangame(Actor *arg0, s32 arg1, s32 arg2) {
    if (func_800D3948()) {
        if ((s32)arg0->unk70_10 == 3) {
            switch (arg1) {
                case 0:
                    LOCAL(arg0)->unk10 = arg2;
                    break;
                case 1:
                    LOCAL(arg0)->unk14 = arg2;
                    break;
                case 2:
                    LOCAL(arg0)->unk18 = arg2;
                    break;
                case 3:
                    LOCAL(arg0)->unk0 = arg2;
                    break;
            }
        }
    } else if (arg0->unk70_10 == 8) {
        LOCAL(arg0)->unk10 = arg2;
    }
}

void func_80800144_chtrashcangame(Actor *arg0, s32 arg1, s32 arg2) {
    func_80800098_chtrashcangame(arg0, arg1, func_80800014_chtrashcangame(arg0, arg1) + arg2);
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/trashcangame/func_80800180_chtrashcangame.s")
#else
// NONMATCHING: f32 temp at 52(sp) vs 48(sp), jtbl/R_ labels vs .rodata (entrypoint_0 of this overlay still owns .late_rodata)
void func_80800180_chtrashcangame(Actor *arg0) {
    f32 sp30;

    sp30 = func_80103EF4(arg0);
    _sudeflect_entrypoint_1((f32 *)((u8 *)arg0 + 4), sp30, 0.0f, func_80103EAC(arg0), 0x1E);
    switch (arg0->unk70_10) {
    case 1:
        if (timer_reachedZero_dupe(&arg0->unk58)) {
            func_808003D0_chtrashcangame(arg0, 2);
        }
        break;
    case 3:
        if (collectable_isSpawned(0x4E, 1)) {
            D_80803096_chtrashcangame = 0x13F0;
        }
        if (_subaddiedialog_entrypoint_7(arg0, (s32)((u8 *)arg0 + 4), &D_80803090_chtrashcangame)) {
            func_80801740_chtrashcangame(arg0, 2, 0);
        }
        break;
    case 8:
        if (timer_reachedZero_dupe(&arg0->unk58)) {
            arg0->unk58 = 0.299987793f;
            func_80108B04(arg0, 0);
        }
        if (_subaddiedialog_entrypoint_4((f32 *)((u8 *)arg0 + 4), 0x190, 0)) {
            if (collectable_isSpawned(0x4E, 1)) {
                _subaddiedialog_entrypoint_11(arg0->unk0, rand_iBounded(0x1403, 0x1405), 7,
                    (f32 *)((u8 *)arg0 + 4), 0x6A);
            } else {
                _subaddiedialog_entrypoint_11(arg0->unk0, rand_iBounded(0x1401, 0x1405), 7,
                    (f32 *)((u8 *)arg0 + 4), 0x6A);
            }
        }
        if (func_800CEAD0(0) != 0) {
            func_80800728_chtrashcangame(arg0);
        }
        func_800D2498(0xF8, func_80800014_chtrashcangame(arg0, 0), 0);
        break;
    case 9:
    case 11:
        func_8010CEAC(arg0);
        func_800D2498(0xF8, func_80800014_chtrashcangame(arg0, 0), 0);
        break;
    case 13:
        if (_subaddiefind_entrypoint_2(0x21F, 0) == 0) {
            func_808003D0_chtrashcangame(arg0, 0xE);
        }
        break;
    case 14:
        if (timer_reachedZero_dupe(&arg0->unk58)) {
            func_808003D0_chtrashcangame(arg0, 0xF);
        }
        break;
    case 15:
        func_8010CEAC(arg0);
        break;
    }
    func_80800BA8_chtrashcangame(arg0);
    func_808018E4_chtrashcangame(arg0);
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/trashcangame/func_808003D0_chtrashcangame.s")
#else
// NONMATCHING: register allocation (t1..t5 vs t3..t5, t4 vs t6, t5/t6 vs t7/t8, t7 vs t9) and jtbl/R_ labels vs .rodata
void func_808003D0_chtrashcangame(Actor *arg0, s32 arg1) {
    s32 id;

    switch (arg1) {
    case 1:
        arg0->unk58 = rand_fBounded(15.0f, 25.0f);
        break;
    case 2:
        _subaddiedialog_entrypoint_11(arg0->unk0, rand_iBounded(0x13FE, 0x1401), 4,
            (f32 *)((u8 *)arg0 + 4), 0x6A);
        break;
    case 3:
        *(s32 *)((u8 *)arg0 + 0x50) = 0;
        *(s32 *)((u8 *)arg0 + 0x34) = 0xA;
        func_8080189C_chtrashcangame(arg0);
        break;
    case 4:
        *(u8 *)((u8 *)arg0 + 0x79) =
            (*(u8 *)((u8 *)arg0 + 0x79) & 0xFF0F) | (rand_iBounded(1, 4) << 4);
        func_808017F0_chtrashcangame(arg0, 0x13F1, 0x4E);
        break;
    case 5:
        func_808017F0_chtrashcangame(arg0, 0x13F2, 0x4E);
        break;
    case 6:
        func_808017F0_chtrashcangame(arg0, collectable_isSpawned(0x4E, 1) ? 0x13FD : 0x13F3, 0xF);
        break;
    case 7:
        *(s32 *)((u8 *)arg0 + 0x50) = 0;
        if (func_800D395C()) {
            id = 0x1444;
            func_800946C4(character_getPlayerState(character_getActiveIndex()), 1);
        } else if (collectable_isSpawned(0x4E, 1)) {
            id = 0x13F5;
        } else {
            id = 0x13F4;
        }
        func_808017F0_chtrashcangame(arg0, id, 0xF);
        func_80800000_chtrashcangame(arg0);
        _gcfrontend_entrypoint_9(0x72);
        event_sendToActorsOfType(0x533, 8, 0);
        break;
    case 8:
        func_8080189C_chtrashcangame(arg0);
        func_800CE8D8(0, 60.0f, 0x3C);
        func_800CE88C(0, 1);
        arg0->unk58 = 0.299987793f;
        func_80800098_chtrashcangame(arg0, 0, 0);
        *(s32 *)((u8 *)arg0 + 0x50) = 0;
        func_800FDC28(0xC);
        break;
    case 9:
        func_800FC6B0(0x17);
        break;
    case 10:
        func_808017F0_chtrashcangame(arg0, collectable_isSpawned(0x4E, 1) ? 0x13FC : 0x13FB, 0x4E);
        func_800D2054(0, 0x86, func_80800014_chtrashcangame(arg0, 0));
        break;
    case 11:
        func_800FC6B0(0x16);
        break;
    case 12:
        collectable_spawnItem(0x4E, 1, (f32 *)((u8 *)arg0 + 4), 6, 0);
        func_808016B4_chtrashcangame(arg0, arg0->unk0, 6, 0x10);
        break;
    case 13:
        func_8080189C_chtrashcangame(arg0);
        break;
    case 14:
        arg0->unk58 = 0.5f;
        break;
    case 15:
        func_808017F0_chtrashcangame(arg0, 0x13FC, 0x4E);
        func_800D2054(0, 0x86, func_80800014_chtrashcangame(arg0, 0));
        break;
    case 16:
        *(s32 *)((u8 *)arg0 + 0x50) = 0;
        *(s32 *)((u8 *)arg0 + 0x34) = 0xA;
        func_8080189C_chtrashcangame(arg0);
        func_808017F0_chtrashcangame(arg0, 0x1443, 0x4E);
        break;
    case 17:
        func_808017F0_chtrashcangame(arg0, 0x1451, 0xF);
        break;
    }
    func_80102424(arg0, arg1);
}
#endif

void func_80800728_chtrashcangame(Actor *arg0) {
    s32 v;

    func_800FDC28(0);
    event_sendToActorsOfType(0x533, 7, 0);
    if (func_800D395C()) {
        v = func_80800014_chtrashcangame(arg0, 0);
        if (func_800D211C(0x86) == v) {
            func_800FC660(0x17);
            func_808017F0_chtrashcangame(arg0, 0x1446, 0xF);
        } else {
            v = func_80800014_chtrashcangame(arg0, 0);
            if (v < func_800D211C(0x86)) {
                func_800FC660(0x17);
                func_808017F0_chtrashcangame(arg0, 0x1445, 0xF);
            } else {
                func_800FC660(0x16);
                func_808017F0_chtrashcangame(arg0, 0x1447, 0xF);
            }
        }
        func_808003D0_chtrashcangame(arg0, 0x12);
    } else if (collectable_isSpawned(0x4E, 1)) {
        v = func_80800014_chtrashcangame(arg0, 0);
        if (func_800D211C(0x86) == v) {
            func_808017F0_chtrashcangame(arg0, 0x13F9, 0xF);
            func_808003D0_chtrashcangame(arg0, 9);
        } else {
            v = func_80800014_chtrashcangame(arg0, 0);
            if (v < func_800D211C(0x86)) {
                func_808017F0_chtrashcangame(arg0, 0x13F8, 0xF);
                func_808003D0_chtrashcangame(arg0, 9);
            } else {
                func_808017F0_chtrashcangame(arg0, 0x13FA, 0xF);
                func_808003D0_chtrashcangame(arg0, 0xB);
            }
        }
    } else {
        if (func_80800014_chtrashcangame(arg0, 0) < 0x32) {
            func_808017F0_chtrashcangame(arg0, 0x13F6, 0xF);
            func_808003D0_chtrashcangame(arg0, 9);
        } else {
            func_808017F0_chtrashcangame(arg0, 0x13F7, 0xF);
            func_808003D0_chtrashcangame(arg0, 0xB);
        }
    }
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/trashcangame/func_8080093C_chtrashcangame.s")
#else
// NONMATCHING: temp register numbers (t8/t9/t0) and jump table reloc symbol differ
s32 _gcdialogcamera_entrypoint_0(s32, s32);
void _gcdialogcamera_entrypoint_3(void *, s32);
void _gcdialogcamera_entrypoint_4(f32 *);
s32 _glcutDll_entrypoint_20();
void func_800BF744(s32, s32);
void func_80801740_chtrashcangame(Actor *, s32, s32);
extern u8 D_808030AC_chtrashcangame[];
void func_8080134C_chtrashcangame(Actor *, s32, s32);
s32 func_80801558_chtrashcangame(Actor *, s32, s32);

s32 func_8080093C_chtrashcangame(Actor *arg0, s32 arg1, s32 arg2) {
    s32 lo;
    s32 hi;

    switch (arg1) {
        case 0x2E:
            func_8080134C_chtrashcangame(arg0, ((s16 *)&arg2)[0], ((s16 *)&arg2)[1]);
            return 1;
        case 0x2F:
            func_80108B04(arg0, ((s16 *)&arg2)[1]);
            return 1;
        case 0x30:
            return func_80801558_chtrashcangame(arg0, ((s16 *)&arg2)[0], ((s16 *)&arg2)[1]);
        case 0x3D:
            func_808019EC_chtrashcangame(arg0, arg2);
            return 1;
        case 0xB:
            if (arg2 == 6) {
                func_808003D0_chtrashcangame(arg0, 0xD);
            }
            return 4;
        case 0x52:
            _gcdialogcamera_entrypoint_4(arg0->position);
            _gcdialogcamera_entrypoint_3(D_808030AC_chtrashcangame, *(s32 *)&arg0->scale);
            return 3;
        case 0x57:
            hi = (u32)(arg2 & 0xFFFF0000) >> 16;
            lo = arg2 & 0xFFFF;
            if (_gcdialogcamera_entrypoint_0(lo, hi)) {
                func_80801740_chtrashcangame(arg0, lo, hi);
                return 2;
            }
            return 1;
        case 0x95:
            arg0->unk74_7 = 0;
            *(f32 *)((u8 *)arg0 + 0x24) = 0.0f;
            if (_glcutDll_entrypoint_20()) {
                func_808003D0_chtrashcangame(arg0, 0x13);
            } else if (func_800D395C()) {
                func_808003D0_chtrashcangame(arg0, 0x10);
            } else if (!character_includedInTransformMask(character_getActiveIndex(), 0x400)) {
                func_808003D0_chtrashcangame(arg0, 1);
            } else {
                func_808003D0_chtrashcangame(arg0, 3);
            }
            func_800BF744(1, 1);
            return 1;
        case 0x31: case 0x32: case 0x33: case 0x34: case 0x35: case 0x36: case 0x37:
        case 0x38: case 0x39: case 0x3A: case 0x3B: case 0x3C: case 0x3E: case 0x3F:
        case 0x40: case 0x41: case 0x42: case 0x43: case 0x44: case 0x45: case 0x46:
        case 0x47: case 0x48: case 0x49: case 0x4A: case 0x4B: case 0x4C: case 0x4D:
        case 0x4E: case 0x4F: case 0x50: case 0x51: case 0x53: case 0x54: case 0x55:
        case 0x56:
        default:
            return 0;
    }
}
#endif

s32 func_80800B64_chtrashcangame(Actor *arg0) {
    Actor *sp28[50];
    s32 pad;

    return _subaddiefind_entrypoint_5(0x476, sp28, 0x32, arg0, 300.0f, func_800EFC7C);
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/trashcangame/func_80800BA8_chtrashcangame.s")
#else
// NONMATCHING: register numbers throughout; one extra `move` (the u32 conversion result copied before sll) in cases 0x369/0x36B effect 1; .rodata vs R_ float labels
typedef struct {
    u16 id;
    u16 pad[3];
} TrashSel;
typedef struct {
    s32 w[4];
} TrashV4;
typedef struct {
    s32 w[7];
} TrashV7;
extern TrashSel D_80802FF4_chtrashcangame[];
extern TrashV4 D_808030BC_chtrashcangame;
extern TrashV4 D_808030CC_chtrashcangame;
extern TrashV4 D_808030DC_chtrashcangame;
extern TrashV4 D_808030EC_chtrashcangame;
extern TrashV4 D_808030FC_chtrashcangame;
extern TrashV4 D_8080310C_chtrashcangame;
extern TrashV4 D_8080311C_chtrashcangame;
extern TrashV7 D_8080312C_chtrashcangame;
extern TrashV7 D_80803148_chtrashcangame;

void func_80800BA8_chtrashcangame(Actor *arg0) {
    TrashV4 a1;
    TrashV4 a2;
    TrashV4 a3;
    s32 s1;
    TrashV4 b1;
    TrashV4 b2;
    TrashV4 b3;
    s32 s2;
    TrashV4 c1;
    TrashV7 c2;
    TrashV7 c3;
    s32 s3;

    switch (D_80802FF4_chtrashcangame[arg0->unk70_10].id) {
        case 0x369:
            a1 = D_808030BC_chtrashcangame;
            a2 = D_808030CC_chtrashcangame;
            a3 = D_808030DC_chtrashcangame;
            s1 = 0;
            if (func_80101E14(arg0, 0.157f)) {
                s1 = 0x55F0;
            } else if (func_80101E4C(arg0, (f32 *)&a1)) {
                s1 = 0x2710;
            } else if (func_80101E4C(arg0, (f32 *)&a2)) {
                s1 = 0x1388;
            }
            if (func_80101E4C(arg0, (f32 *)&a3)) {
                func_800C4140(((u32)(rand_fBounded(0.95f, 1.05f) * 1023.0f) << 21) + 0x157C04,
                              arg0->position, 0x4B000FA);
            }
            if (s1 != 0) {
                func_800C4140(((u32)(rand_fBounded(1.05f, 1.15f) * 1023.0f) << 21) +
                                  (((s1 >> 5) & 0x3FF) << 11) + 0x4C1,
                              arg0->position, 0x4B000FA);
            }
            break;
        case 0x36A:
            b1 = D_808030EC_chtrashcangame;
            b2 = D_808030FC_chtrashcangame;
            b3 = D_8080310C_chtrashcangame;
            s2 = 0;
            if (func_80101E14(arg0, 0.126f)) {
                s2 = 0x55F0;
            } else if (func_80101E14(arg0, 0.156f) || func_80101E14(arg0, 0.888f)) {
                s2 = 0x2710;
            } else if (func_80101E14(arg0, 0.918f)) {
                s2 = 0x1388;
            }
            if (s2 != 0) {
                func_800C4140(((u32)(rand_fBounded(1.05f, 1.15f) * 1023.0f) << 21) +
                                  (((s2 >> 5) & 0x3FF) << 11) + 0x4C1,
                              arg0->position, 0x4B000FA);
            }
            break;
        case 0x36B:
            c1 = D_8080311C_chtrashcangame;
            c2 = D_8080312C_chtrashcangame;
            c3 = D_80803148_chtrashcangame;
            s3 = 0;
            if (func_80101E4C(arg0, (f32 *)&c1)) {
                s3 = 0x55F0;
            } else if (func_80101E4C(arg0, (f32 *)&c2)) {
                s3 = 0x2710;
            } else if (func_80101E14(arg0, 0.44f) || func_80101E14(arg0, 0.994f)) {
                s3 = 0x1388;
            }
            if (func_80101E4C(arg0, (f32 *)&c3)) {
                func_800C4140(((u32)(rand_fBounded(0.95f, 1.05f) * 1023.0f) << 21) + 0x157C04,
                              arg0->position, 0x4B000FA);
            }
            if (s3 != 0) {
                func_800C4140(((u32)(rand_fBounded(1.05f, 1.15f) * 1023.0f) << 21) +
                                  (((s3 >> 5) & 0x3FF) << 11) + 0x4C1,
                              arg0->position, 0x4B000FA);
            }
            break;
    }
}
#endif

void func_800D2054(s32, s32, s32);
void func_800C0850();

void func_8080134C_chtrashcangame(Actor *arg0, s32 arg1, s32 arg2) {
    switch (arg1) {
        case 0x13EE:
            if (arg2 != 0) {
                func_808003D0_chtrashcangame(arg0, 4);
            } else {
                func_808003D0_chtrashcangame(arg0, 5);
            }
            break;
        case 0x13EF:
        case 0x13F0:
        case 0x13F1:
        case 0x13F2:
            if (arg2 != 0) {
                func_808003D0_chtrashcangame(arg0, 7);
            } else {
                func_808003D0_chtrashcangame(arg0, 6);
            }
            break;
        case 0x13F3:
            func_808003D0_chtrashcangame(arg0, 3);
            break;
        case 0x13F4:
        case 0x13F5:
        case 0x1444:
            func_808003D0_chtrashcangame(arg0, 8);
            break;
        case 0x13F6:
        case 0x13F8:
        case 0x13F9:
            func_808003D0_chtrashcangame(arg0, 0xA);
            break;
        case 0x13FA:
            func_808003D0_chtrashcangame(arg0, 0xF);
            break;
        case 0x13F7:
            func_808003D0_chtrashcangame(arg0, 0xC);
            break;
        case 0x13FD:
            func_808003D0_chtrashcangame(arg0, 3);
            break;
        case 0x13FC:
            if (arg2 != 0) {
                func_808003D0_chtrashcangame(arg0, 7);
            } else {
                func_808003D0_chtrashcangame(arg0, 6);
            }
            break;
        case 0x13FB:
            if (arg2 != 0) {
                func_808003D0_chtrashcangame(arg0, 7);
            } else {
                func_808003D0_chtrashcangame(arg0, 6);
            }
            break;
        case 0x13FE:
        case 0x13FF:
        case 0x1400:
            func_808003D0_chtrashcangame(arg0, 1);
            break;
        case 0x1443:
            if (arg2 != 0) {
                func_808003D0_chtrashcangame(arg0, 0x11);
            } else {
                func_808003D0_chtrashcangame(arg0, 7);
            }
            break;
        case 0x1451:
            func_808003D0_chtrashcangame(arg0, 7);
            break;
        case 0x1445:
        case 0x1446:
        case 0x1447:
            func_808017F0_chtrashcangame(arg0, 0x1448, 0x4E);
            func_800D2054(0, 0x86, func_80800014_chtrashcangame(arg0, 0));
            break;
        case 0x1448:
            if (arg2 != 0) {
                func_808003D0_chtrashcangame(arg0, 7);
            } else {
                func_800C0850();
                _gcfrontend_entrypoint_10();
            }
            break;
        case 0x1449:
        case 0x144A:
        case 0x144B:
        case 0x144C:
        case 0x144D:
        case 0x144E:
        case 0x144F:
        case 0x1450:
        default:
            break;
    }
}

s32 func_80801558_chtrashcangame(Actor *arg0, s32 arg1, s32 arg2) {
    switch (arg1) {
        case 0x13EF:
        case 0x13F1:
        case 0x13F2:
            return 0x32;
        case 0x13F0:
            return func_800D211C(0x86);
        case 0x13F4:
            if (arg2 != 0) {
                return 0x32;
            }
            return 0x3C;
        case 0x13F5:
            if (arg2 != 0) {
                return func_800D211C(0x86);
            }
            return 0x3C;
        case 0x13F8:
            if (arg2 != 0) {
                return func_800D211C(0x86);
            }
            return func_80800014_chtrashcangame(arg0, 0);
        case 0x13FA:
            return func_80800014_chtrashcangame(arg0, 0);
        case 0x13F6:
        case 0x13F7:
        case 0x13F9:
            return func_80800014_chtrashcangame(arg0, 0);
        case 0x1443:
            return 0x3C;
        case 0x1444:
            if (arg2 != 0) {
                return func_800D211C(0x86);
            }
            return 0x3C;
        case 0x1445:
        case 0x1446:
        case 0x1447:
            if (arg2 != 0) {
                return func_800D211C(0x86);
            }
            return func_80800014_chtrashcangame(arg0, 0);
        case 0x1451:
            return 0x3C;
        case 0x13F3:
        case 0x1448:
        case 0x1449:
        case 0x144A:
        case 0x144B:
        case 0x144C:
        case 0x144D:
        case 0x144E:
        case 0x144F:
        case 0x1450:
        default:
            return 0;
    }
}

void func_808016B4_chtrashcangame(Actor *arg0, Unk80132ED0 *arg1, s32 arg2, s32 arg3) {
    switch (arg0->unk74_7) {
        case 0:
            _capod_entrypoint_2(arg0->unk0, 0x2A, 0x10);
        case 1:
            arg0->unk74_7 = 2;
        case 2:
            _capod_entrypoint_6(arg1, arg2, arg3);
            break;
    }
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/trashcangame/func_80801740_chtrashcangame.s")
#else
// NONMATCHING: beql delay slot fills with lw a0,28(sp) instead of li a0,1
void func_80801740_chtrashcangame(Actor *arg0, s32 arg1, s32 arg2) {
    switch (arg0->unk74_7) {
        case 0:
            _capod_entrypoint_2(arg0->unk0, 0x2A, 0x10);
        case 1:
            _capod_entrypoint_8(1);
            arg0->unk74_7 = 1;
            arg1 = 2;
            arg2 = 1;
            _gcdialogcamera_entrypoint_6(arg0->unk0);
            _gcdialogcamera_entrypoint_8();
        case 2:
            _capod_entrypoint_7(arg1, arg2);
            break;
    }
}
#endif

void func_808017F0_chtrashcangame(Actor *arg0, s32 arg1, s32 arg2) {
    switch (arg0->unk74_7) {
        case 0:
            _capod_entrypoint_2(arg0->unk0, 0x2A, 0x10);
        case 2:
            _capod_entrypoint_8(1);
            arg0->unk74_7 = 1;
            _gcdialogcamera_entrypoint_6(arg0->unk0);
            _gcdialogcamera_entrypoint_8();
            _capod_entrypoint_7(2, 1);
    }
    _subaddiedialog_entrypoint_11(arg0->unk0, arg1, arg2, arg0->position, 0x6A);
}

void func_8080189C_chtrashcangame(Actor *arg0) {
    if (arg0->unk74_7) {
        _capod_entrypoint_3(0);
        arg0->unk74_7 = 0;
    }
}

void func_808018E4_chtrashcangame(Actor *arg0) {
    f32 sp3C[3];
    s32 handle;
    FourWords sp28;

    if (arg0->unk70_10 == 8) {
        return;
    }
    if (!timer_reachedZero_dupe((f32 *)((u8 *)arg0 + 0x24))) {
        return;
    }
    sp28 = D_80803164_chtrashcangame;
    func_800CD08C(arg0->unk70_25 - 1, sp3C);
    sp3C[1] = func_800C6920(sp3C, 1000.0f, -1000.0f, 0);
    handle = func_800BABB8(0, sp3C, sp3C, 1.0f, D_80803174_chtrashcangame);
    func_800BAB80(handle, &sp28.v[rand_iBounded(0, 4)]);
    func_800BA22C(handle, 1);
    *(f32 *)((u8 *)arg0 + 0x24) = rand_fBounded(1.0f, 2.0f);
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/trashcangame/func_808019EC_chtrashcangame.s")
#else
// NONMATCHING: register allocation (t-num+1), branch-from-sp30 placed after the sw in the case-0 path, unsigned srl kept by cast, .rodata vs R_ labels
s32 func_80103140(Actor *, u16, u16);
Actor *func_80108528(s32, f32 *, s32, Actor **);

s32 func_808019EC_chtrashcangame(Actor *arg0, s32 arg1) {
    f32 sp3C[3];
    Actor *sp38;
    s32 sp34;
    s32 sp30;
    f32 r;

    sp30 = -1;
    if (*(s32 *)&arg0->unk50 >= (s32)arg0->actorData[7]) {
        return 0;
    }
    *(s32 *)&arg0->unk50 = *(s32 *)&arg0->unk50 + 1;
    switch (arg1) {
        case 0:
            r = rand_f();
            func_800CD08C(arg0->unk70_25 - 1, sp3C);
            while (func_80800B64_chtrashcangame((Actor *)sp3C)) {
                func_800CD08C(arg0->unk70_25 - 1, sp3C);
            }
            if (r < 0.5f) {
                sp34 = func_800D3948() ? 0x99D : 0x805;
            } else if (r < 0.799987793f) {
                sp34 = func_800D3948() ? 0x99E : 0x804;
            } else {
                sp34 = func_800D3948() ? 0x99F : 0x806;
            }
            break;
        case 1:
            sp34 = 0x805;
            ml_vec3f_assign_value(sp3C, -716.0f, 0.0f, -1173.0f);
            sp30 = 0;
            break;
        case 2:
            sp34 = 0x804;
            ml_vec3f_assign_value(sp3C, 1203.0f, 0.0f, -810.0f);
            sp30 = 2;
            break;
        case 3:
            sp34 = 0x806;
            ml_vec3f_assign_value(sp3C, 1050.0f, 0.0f, 500.0f);
            sp30 = 4;
            break;
    }
    sp38 = func_80108528(0x476, sp3C, 0, &arg0);
    sp38->scale = 0.5f;
    func_80103140(sp38, sp34, sp38->unk0->unk16);
    func_80102424(sp38, (u32)*(u16 *)((u8 *)sp38 + 0x72) >> 10);
    sp38->unk3C = arg0->unk0;
    if (sp30 != -1) {
        func_808016B4_chtrashcangame(arg0, arg0->unk0, sp30, 0x10);
    }
    if (arg1 != 0) {
        sp38->unk64_20 = (u32)(arg1 ^ ((u32)*(u8 *)((u8 *)arg0 + 0x79) >> 4)) < 1;
    } else {
        sp38->unk64_20 = rand_f() < 0.3f;
    }
    return 0;
}
#endif

extern ActorData D_808031B4_chtrashcangame;
ActorData* chtrashcangame_entrypoint_0()
{
    return &D_808031B4_chtrashcangame;
}
void func_80801CF0_chtrashcangame(Actor *arg0) {
    s32 i;

    _subaddiemulti_entrypoint_3(1);
    for (i = 0; i < _gcstatusDll_entrypoint_11(); i++) {
        func_800946C4(character_getPlayerState(i), 1);
    }
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/trashcangame/func_80801D54_chtrashcangame.s")
#else
// NONMATCHING: float constant uses .rodata+616 instead of R_80802F98 (earlier float fns unmatched)
void func_80801D54_chtrashcangame(Actor *arg0) {
    void *p;
    s32 i;

    switch (arg0->unk70_10) {
        case 1:
            if (func_800C954C()) {
                break;
            }
            if (flag_getValue(0x6AD) == 0) {
                func_80801EE8_chtrashcangame(arg0, 2);
            }
            break;
        case 2:
            break;
        case 3:
            p = func_800CC63C(arg0->unk70_25 - 1, arg0->unk70_4 - 1);
            _subaddiemulti_entrypoint_6(p, ((s32 *)p)[4]);
            for (i = 0; i < _gcstatusDll_entrypoint_11(); i++) {
                func_800D2498(i + 0xC3, func_80800014_chtrashcangame(arg0, i), 0);
            }
            if (timer_reachedZero_dupe(&arg0->unk58)) {
                arg0->unk58 = 0.299987793f;
                func_80108B04(arg0, 0);
            }
            if (func_800CEAD0(0)) {
                func_80801EE8_chtrashcangame(arg0, 4);
            }
            break;
        case 4:
            for (i = 0; i < _gcstatusDll_entrypoint_11(); i++) {
                if (arg0->actorData[2] == i) {
                    func_800D28A0(i + 0xC3);
                }
                func_800D2498(i + 0xC3, func_80800014_chtrashcangame(arg0, i), 0);
            }
            break;
    }
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/trashcangame/func_80801EE8_chtrashcangame.s")
#else
// NONMATCHING: 0.3f load scheduled after the two stores; .rodata vs R_80802F9C label
void func_80801EE8_chtrashcangame(Actor *arg0, s32 arg1) {
    s32 i;
    s32 tie;
    s32 v;

    switch (arg1) {
        case 2:
            _subaddiedialog_entrypoint_11(arg0->unk0, 0x13ED, 0xF, NULL, 0x6A);
            func_80800000_chtrashcangame(arg0);
            break;
        case 3:
            *(s32 *)&arg0->unk50 = 0;
            arg0->actorData[7] = 10;
            arg0->unk58 = 0.299987793f;
            for (i = 0; i < _gcstatusDll_entrypoint_11(); i++) {
                func_80800098_chtrashcangame(arg0, i, 0);
                func_800D2748(i + 0xC3, i + 0x5F);
            }
            func_800CE8D8(0, 60.0f, 0x3C);
            func_800CE88C(0, 1);
            _subaddiemulti_entrypoint_2();
            func_800FDC28(0xC);
            break;
        case 4:
            tie = 0;
            arg0->actorData[1] = func_80800014_chtrashcangame(arg0, 0);
            arg0->actorData[2] = 0;
            func_800AA20C(0, arg0->actorData[1]);
            func_800FC660(0x10);
            for (i = 1; i < _gcstatusDll_entrypoint_11(); i++) {
                v = func_80800014_chtrashcangame(arg0, i);
                if ((s32)arg0->actorData[1] < v) {
                    arg0->actorData[1] = v;
                    arg0->actorData[2] = i;
                } else if (v == (s32)arg0->actorData[1]) {
                    tie = 1;
                }
                func_800AA20C(i, v);
            }
            if (tie) {
                _subaddiedialog_entrypoint_11(arg0->unk0, 0x13DF, 7, NULL, 0x6A);
            } else {
                _subaddiedialog_entrypoint_11(arg0->unk0, 0x13DE, 7, NULL, 0x6A);
            }
            _subaddiemulti_entrypoint_0(1);
            break;
    }
    func_80101FDC(arg0, arg1);
}
#endif

s32 func_808020D8_chtrashcangame(Actor *arg0, s32 arg1, s32 arg2) {
    s16 v;

    switch (arg1) {
        case 0x2E:
            v = ((s16 *)&arg2)[0];
            if (v != 0x13DE && v != 0x13DF) {
                if (v == 0x13ED) {
                    func_80801EE8_chtrashcangame(arg0, 3);
                    return 1;
                }
            } else {
                _gcfrontend_entrypoint_10();
                return 1;
            }
            return 1;
        case 0x30:
            if (((s16 *)&arg2)[1] != 0) {
                return arg0->actorData[1];
            }
            return arg0->actorData[2] + 1;
        case 0x95:
            _subaddiemulti_entrypoint_0(0);
            _subaddiemulti_entrypoint_4(0);
            return 1;
        case 0x3D:
            func_808019EC_chtrashcangame(arg0, arg2);
            return 1;
    }
    return 0;
}

extern ActorData D_808031FC_chtrashcangame;
ActorData* chtrashcangame_entrypoint_1()
{
    return &D_808031FC_chtrashcangame;
}
void func_808021BC_chtrashcangame(Actor *arg0) {
    f32 sp2C[3];

    arg0->position[1] = func_800C6920(arg0->position, 1000.0f, -1000.0f, 0);
    ml_vec3f_copy((f32 *)arg0->actorData, arg0->position);
    func_80102424(arg0, 1);
    arg0->unk58 = 0.0f;
    character_getCoords(character_getActiveIndex(), sp2C);
    arg0->rotation[1] = func_800F1DF4(arg0->position, sp2C);
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/trashcangame/func_8080223C_chtrashcangame.s")
#else
// NONMATCHING: frame 0x58 vs 0x48 (sp3C/pos/idx/handle slots 8-16 bytes higher), register allocation, .rodata vs R_ labels, one commutative add.s operand order
void func_8080223C_chtrashcangame(Actor *arg0) {
    f32 sp3C;
    f32 f2;
    f32 *pos;
    s32 idx;
    s32 handle;
    Actor *obj;

    switch (arg0->unk70_10) {
    case 1:
        if (func_80101E14(arg0, 0.01f) &&
            (func_8010C754(arg0) < 0x5DC || func_800DB9B0() != 0)) {
            if (!func_800D3948()) {
                func_800BBCB8(arg0->position, arg0->position, 1.0f, 5,
                    D_8080326C_chtrashcangame);
            }
            pos = arg0->position;
            func_800C4140((((u16)(rand_fBounded(0.45f, 0.65f) * 1023.0f)) << 21) + 0x1FFCB7,
                pos, 0x5DC0190);
        }
        pos = arg0->position;
        sp3C = func_80013970(func_80101F24(arg0) * 135.0f);
        arg0->position[1] =
            func_80103EF4(arg0) * 1.25f * (sp3C - 0.707f) + *(f32 *)((u8 *)arg0 + 0x1C);
        arg0->scale = func_80101F24(arg0) * 0.8f + 0.2f;
        if (func_80101DDC(arg0)) {
            if (arg0->unk64_20) {
                func_80102424(arg0, 3);
            } else {
                arg0->unk58 = rand_fBounded(2.0f, 3.0f);
                func_80102424(arg0, 2);
            }
        }
        break;
    case 3:
        if (func_80101E14(arg0, 0.1f) && func_8010C754(arg0) < 0x5DC) {
            func_800C4140((((u16)(rand_fBounded(0.75f, 0.85f) * 1023.0f)) << 21) + 0x157C9D,
                arg0->position, 0x5DC0190);
        }
        pos = arg0->position;
        if (!func_800D3948() && func_80101E4C(arg0, D_80803300_chtrashcangame)) {
            handle = func_800BABB8(0, pos, pos, 1.0f, D_808032C0_chtrashcangame);
            if (rand_f() < 0.5f) {
                func_800BA994(handle, -0x14, (s16)((s32)arg0->rotation[1] - 0x4B), 0x12C,
                    -0x2D, (s16)((s32)arg0->rotation[1] - 0x4B), 0x1F4);
            } else {
                func_800BA994(handle, -0x14, (s16)((s32)arg0->rotation[1] + 0x4B), 0x12C,
                    -0x2D, (s16)((s32)arg0->rotation[1] + 0x4B), 0x1F4);
            }
            func_800BA22C(handle, 1);
        }
        if (func_80101DDC(arg0)) {
            func_80102424(arg0, 4);
        }
        break;
    case 2:
        if (timer_reachedZero_dupe(&arg0->unk58)) {
            func_80102424(arg0, 4);
        }
        pos = arg0->position;
        break;
    case 4:
        if (func_80101E14(arg0, 0.05f) && func_8010C754(arg0) < 0x5DC) {
            if (!func_800D3948()) {
                func_800BBCB8(arg0->position, arg0->position, 1.0f, 5,
                    D_8080326C_chtrashcangame);
            }
            pos = arg0->position;
            func_800C4140((((u16)(rand_fBounded(0.45f, 0.65f) * 1023.0f)) << 21) + 0x1FFC01,
                pos, 0x5DC0190);
        }
        pos = arg0->position;
        if (func_80101DDC(arg0)) {
            obj = func_80106790(arg0->unk3C);
            *(s32 *)((u8 *)obj + 0x50) -= 1;
            func_800FFA88(arg0->unk0);
        }
        sp3C = func_80013970(func_80101F24(arg0) * 135.0f);
        arg0->position[1] =
            func_80103EF4(arg0) * 1.25f * (sp3C - 0.707f) + *(f32 *)((u8 *)arg0 + 0x1C);
        arg0->scale = func_80101F24(arg0) * 0.8f + 0.2f;
        break;
    default:
        pos = arg0->position;
        break;
    }
    if (0.5f < arg0->scale) {
        arg0->scale = 0.5f;
    }
    idx = character_getActiveIndex();
    f2 = func_80103EAC(arg0);
    func_800F4F34(idx, pos, f2 + f2, func_80103EAC(arg0) * 0.4f);
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/trashcangame/func_8080292C_chtrashcangame.s")
#else
// NONMATCHING: last func_800D3948 test is beqzl+lw in the original vs bnez here; .rodata vs R_80802FDC label; sp38 slot 8 high
extern s32 D_80803324_chtrashcangame[];
extern s32 D_80803364_chtrashcangame[];
extern s32 D_80803394_chtrashcangame[];
extern s32 D_80803398_chtrashcangame[];
extern s32 D_8080339C_chtrashcangame[];
s32 func_800B53A4(s32);
void func_800BA670(s32, s16);
s32 _subaddiemulti_entrypoint_5(Actor *);
void _chscorepoints_entrypoint_2(s32, s32, f32 *, s32);

s32 func_8080292C_chtrashcangame(Actor *arg0, s32 arg1, s32 arg2) {
    s32 sp40;
    s32 sp38;
    u8 *sp34;
    s32 sp30;
    s32 sp2C;
    f32 *sp20;

    if (arg1 != 0x40) {
        return 0;
    }
    sp40 = func_800B53A4(func_800D3948() ? 2 : 6);
    sp34 = (u8 *)func_80106790(arg0->unk3C);
    sp2C = 0;
    sp20 = (f32 *)((u8 *)arg0 + 4);
    func_800BABB8(sp40, sp20, sp20, 1.0f, D_80803324_chtrashcangame);
    if (!func_800D3948()) {
        sp38 = func_800BABB8(0, sp20, sp20, 1.0f, D_80803364_chtrashcangame);
    } else {
        sp2C = _subaddiemulti_entrypoint_5((Actor *)arg2);
    }
    sp30 = 0;
    switch (arg0->unk0->unk14) {
        case 0x805:
        case 0x99D:
            if (!func_800D3948()) {
                func_800BAB80(sp38, D_80803394_chtrashcangame);
            }
            func_800BA670(sp40, 0x920);
            sp30 = 1;
            break;
        case 0x804:
        case 0x99E:
            if (!func_800D3948()) {
                func_800BAB80(sp38, D_80803398_chtrashcangame);
            }
            func_800BA670(sp40, 0x921);
            sp30 = 2;
            break;
        case 0x806:
        case 0x99F:
            if (!func_800D3948()) {
                func_800BAB80(sp38, D_8080339C_chtrashcangame);
            }
            func_800BA670(sp40, 0x922);
            sp30 = 3;
            break;
    }
    func_80800144_chtrashcangame(func_80106790(arg0->unk3C), sp2C, sp30);
    func_800BA22C(sp40, func_800D3948() ? 2 : 6);
    if (!func_800D3948()) {
        func_800BA22C(sp38, 6);
    }
    *(s32 *)(sp34 + 0x50) = *(s32 *)(sp34 + 0x50) - 1;
    _chscorepoints_entrypoint_2(sp30, sp2C, sp20, 1);
    func_800FFA88(arg0->unk0);
    func_800C4140(((u32)(rand_fBounded(0.45f, 0.65f) * 1023.0f) << 21) + 0x1FFC1F,
        sp20, 0x5DC0190);
    return 1;
}
#endif

extern ActorData D_808033A0_chtrashcangame;
ActorData* chtrashcangame_entrypoint_2()
{
    return &D_808033A0_chtrashcangame;
}
void func_80802C40_chtrashcangame(Actor *arg0) {
    f32 sp1C[3];

    if (character_includedInTransformMask(character_getActiveIndex(), 0x400)) {
        ml_vec3f_assign_value(sp1C, arg0->position[0], 1300.0f, arg0->position[2]);
        sp1C[1] += 150.0f;
        _sudeflect_entrypoint_0(sp1C, 0.0f, 200.0f, 2);
    }
}

extern ActorData D_808033E8_chtrashcangame;
ActorData* chtrashcangame_entrypoint_3()
{
    return &D_808033E8_chtrashcangame;
}
void func_80802CC0_chtrashcangame(Actor *arg0) {
    _chdoormake_entrypoint_3(arg0, arg0->rotation[1], 90.0f, func_80103EF4(arg0), 0x802, 0);
    _chdoormake_entrypoint_8(arg0, 2);
    _chdoormake_entrypoint_5(arg0, 2.0f);
}

extern ActorData D_80803430_chtrashcangame;
ActorData* chtrashcangame_entrypoint_4()
{
    return &D_80803430_chtrashcangame;
}
