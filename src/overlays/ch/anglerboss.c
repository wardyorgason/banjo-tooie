#include "common.h"

extern ActorData D_80802EB4_changlerboss;
ActorData* changlerboss_entrypoint_0()
{
    return &D_80802EB4_changlerboss;
}
extern ActorData D_80802EFC_changlerboss;
ActorData* changlerboss_entrypoint_1()
{
    return &D_80802EFC_changlerboss;
}

extern Actor *func_801084B0(s32, Actor **);
extern void* actor_getAdditionalMem(Actor*, u32);
extern Actor *func_80106790(Unk80132ED0 *);
extern void _subaddieDll_entrypoint_0(Actor *);
extern void func_8010A800(Actor *, s32);
extern s32 actor_disableCollision(Actor *);
extern void func_80102FDC(Actor *, f32);
extern s32 _glcutDll_entrypoint_20();
extern void func_80102424(Actor *, s32);
extern s32 flag_getValue(s32);
extern s16 D_80802F8C_changlerboss[][9];
extern s16 D_80803054_changlerboss[];
extern u32 D_80802FF8_changlerboss[];
extern void func_800DF744(s32, s32);
extern s32 func_801015D0(Actor *);
extern void func_800DF660(s32, s32, s32, s32);
extern s32 func_80100AC4(s32);
extern void func_800DF720(s32);
extern f32 func_800F15F8(f32, f32, f32);
extern f32 time_getDelta(void);
extern s32 func_8010B990(Actor *, s32);
extern f32 ml_vec3f_distance_sq(f32 *, f32 *);
extern void character_getCoords(s32, f32 *);
extern void func_800F18FC(f32 *, f32 *, f32 *);
extern f32 func_800F1FF0(f32, f32, f32, f32, f32);
extern s32 func_80102CF4(Actor *, f32);
extern void func_800FFA88(Unk80132ED0 *);
extern s32 func_8010114C(Unk80132ED0 *, s32, s32);
extern Unk80132ED0 *func_800D10D4(s32, s32, f32 *, s32, Unk80132ED0 *);
extern s32 func_801022E4(Actor *);
extern s32 func_80102320(Actor *, f32, f32);
extern int rand_percentChance(f32);
extern s32 _subaddieaudioquick_entrypoint_3(Actor *, f32 *, u32 *, f32);
extern s32 func_80101E14(Actor *, f32);
extern void func_808015F4_changlerboss(Actor *, s32, s32);
extern void func_80802430_changlerboss(Actor *);
extern void func_808012E0_changlerboss(Actor *, s32);
extern void ml_vec3f_copy(f32 *, f32 *);
extern s32 _subaddiemarker_entrypoint_1(Actor *, s32, s32, f32 *, s32);
extern void func_80109F08(Actor *, s32);
extern void func_8010A85C(Actor *, s32);
extern s32 actor_enableCollision(Actor *);
extern void _chintrotext_entrypoint_2(s32);
extern void func_800F608C(s32, s32);
extern void func_800F8294(s32, f32 *);
extern void func_800F497C(s32);
extern void func_800F49D4(s32, void *, s32);
extern void func_800F4AC0(s32, f32 *, f32);
extern s32 func_8010D5DC(s32, s32);
extern u32 D_80802DA0_changlerboss;
extern Actor *func_80108528(s32, f32 *, s32, Actor **);
extern void ml_getdiff_vec3f(f32 *, f32 *, f32 *);
extern void ml_vec3f_set_length(f32 *, f32);
extern f32 ml_map_f(f32, f32, f32, f32, f32);
extern s32 _subaddieskeleton_entrypoint_2(Unk80132ED0 *, s32, f32 *);
extern f32 rand_fBounded(f32, f32);
extern void ml_translateAngleDist_3D(f32 *, f32, f32, f32);
extern void _subaddiedialog_entrypoint_11(Unk80132ED0 *, s32, s32, f32 *, s32);
extern void func_808021E4_changlerboss(Actor *, s32, s32);
extern u32 character_getActiveIndex(void);
extern void _subaddieaudioquick_entrypoint_2(Actor *, f32 *, s32 *);
extern void func_80802288_changlerboss(Actor *);
extern void func_80109FE8(Actor *, s32);
extern void func_808027F8_changlerboss(Actor *);
extern void func_808018E8_changlerboss(Actor *);
extern s32 func_80801C50_changlerboss(Actor *);
extern u32 D_80802F80_changlerboss;
extern s32 actor_setCollision(Actor *, s32);
extern s32 timer_reachedZero(f32 *);
extern s32 timer_reachedZero_dupe(f32 *);
extern s32 event_sendToActorsOfType(s32, s32, s32);
extern s32 func_800F6438(u32);
extern void func_8010D640(f32 *);
extern f32 func_800F12D4(f32, f32, f32, f32, f32);
extern void func_800EFE50(f32 *, f32 *, f32 *, f32);
extern f32 func_80101F24(Actor *);
extern s32 func_80101DDC(Actor *);
extern Actor *_subaddiefind_entrypoint_2(s32, s32);
extern s32 rand_iBounded(s32, s32);
extern void func_808016A8_changlerboss(Actor *);
extern void func_80801A10_changlerboss(Actor *);
extern s32 func_80801948_changlerboss(Actor *);
extern void func_80801AF0_changlerboss(Actor *);
typedef s32 (*ChAnglerBossFn)(Actor *);
extern void func_80801BC8_changlerboss(Actor *);
extern void func_80801CD8_changlerboss(Actor *);
extern s32 func_808025AC_changlerboss(Actor *);
extern void func_808025EC_changlerboss(Actor *);
extern void func_80802680_changlerboss(Actor *);
extern void func_808022C4_changlerboss(Actor *);
extern void func_80802340_changlerboss(Actor *);
extern void func_800F82D4(s32, s32);
extern u32 D_80802F44_changlerboss;
extern u32 D_80802F50_changlerboss;
extern u32 D_80802F60_changlerboss;
extern void func_80801D0C_changlerboss(Actor *);
extern void func_80801E3C_changlerboss(Actor *);
extern void func_80801F54_changlerboss(Actor *);
extern void func_80802108_changlerboss(Actor *);
extern Actor *func_80801DA0_changlerboss(Actor *);
extern void func_80800F14_changlerboss(Actor *, s32);
extern void func_80801070_changlerboss(Actor *, s32);
extern void func_8080170C_changlerboss(Actor *, s32, s32);
extern void func_80108B04(Actor*, u32);

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/anglerboss/func_80800018_changlerboss.s")
#else
// NONMATCHING: spill slots 4 bytes low (0x30..0x3C vs 0x34..0x40), `addiu a3,s2,NNN` hoisted, temp registers differ
void func_80800018_changlerboss(Actor *arg0)
{
    u8 *mem;
    u8 *pos;
    s32 i;
    s32 active;

    mem = actor_getAdditionalMem(arg0, 0);
    *(u8 *)((u8 *)arg0 + 0x73) |= 1;
    *(u8 *)((u8 *)arg0 + 0x7B) |= 0xC0;
    pos = (u8 *)arg0->position;
    ml_vec3f_copy((f32 *)(mem + 0x11C), (f32 *)pos);
    _subaddiemarker_entrypoint_1(arg0, 0x154, 0x32, (f32 *)(mem + 0xA4), 1);
    _subaddiemarker_entrypoint_1(arg0, 0x154, 0x33, (f32 *)(mem + 0xBC), 1);
    _subaddiemarker_entrypoint_1(arg0, 0x154, 0x34, (f32 *)(mem + 0xD4), 1);
    _subaddiemarker_entrypoint_1(arg0, 0x154, 0x35, (f32 *)(mem + 0xEC), 1);
    _subaddiemarker_entrypoint_1(arg0, 0x154, 0x36, (f32 *)(mem + 0x104), 1);
    *(s16 *)(mem + 0x90) = 1;
    *(s32 *)(mem + 0x9C) = 0;
    *(s32 *)(mem + 0xA0) = 0;
    *(s16 *)(mem + 0x92) = 0;
    *(s16 *)(mem + 0x96) = 6;
    for (i = 0; i < 6; i++) {
        func_808015F4_changlerboss(arg0, i, 1);
    }
    func_80109F08(arg0, 0x40);
    active = character_getActiveIndex();
    if (_glcutDll_entrypoint_20() != 0) {
        ml_vec3f_copy((f32 *)pos, (f32 *)(mem + 0x104));
        func_80102424(arg0, 0x1D);
        func_8010A85C(arg0, 1);
        _subaddieaudioquick_entrypoint_2(arg0, (f32 *)pos, &D_80802DA0_changlerboss);
    } else if (flag_getValue(0x377) != 0) {
        func_8010A85C(arg0, 1);
        actor_enableCollision(arg0);
        func_808012E0_changlerboss(arg0, 0x1A);
        ml_vec3f_copy((f32 *)pos, (f32 *)(mem + 0xEC));
        arg0->rotation[1] = *(f32 *)(mem + 0xFC);
        _chintrotext_entrypoint_2(1);
    } else {
        func_8010A85C(arg0, 2);
        arg0->unk58 = 2.0f;
        if (flag_getValue(0x1AF) != 0) {
            ml_vec3f_copy((f32 *)pos, (f32 *)(mem + 0xD4));
            func_808012E0_changlerboss(arg0, 4);
            func_800F608C(active, 1);
            func_800F8294(active, (f32 *)(mem + 0xD4));
            _subaddiedialog_entrypoint_11(arg0->unk0, 0x1028, 0x106,
                (f32 *)pos, 0xB4);
            func_808021E4_changlerboss(arg0, 0x12, 0x30);
            *(u8 *)(mem + 0x12A) = 1;
        } else {
            func_800F608C(active, 1);
            func_800F497C(active);
            func_800F49D4(active, func_8010D5DC, arg0->unk0);
            func_800F4AC0(active, (f32 *)(mem + 0xD4), 300.0f);
            func_808021E4_changlerboss(arg0, 0x22, 0x20);
            _chintrotext_entrypoint_2(1);
        }
    }
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/anglerboss/func_808002E0_changlerboss.s")
#else
// NONMATCHING: temp registers, stack slots 4 apart (sp40/sp60), case 19/21 --hp reload folded, two calls to func_80801AF0 go through jalr (that function is declared void in this file but returns s32), .rodata vs R_ labels
void func_808002E0_changlerboss(Actor *arg0)
{
    u8 *mem;
    f32 sp48[3];
    f32 *pos;
    u32 reached;
    f32 v;
    s32 hp;
    u8 *pb;

    mem = actor_getAdditionalMem(arg0, 0);
    *(s16 *)(mem + 0x128) = func_808025AC_changlerboss(arg0);
    if (func_800F6438(*(s16 *)(mem + 0x128)) != 0) {
        character_getCoords(*(s16 *)(mem + 0x128), sp48);
    } else {
        func_8010D640(sp48);
    }
    func_808025EC_changlerboss(arg0);
    func_80802680_changlerboss(arg0);
    func_808022C4_changlerboss(arg0);
    func_80802340_changlerboss(arg0);
    if (arg0->unk7C_12 && *(s32 *)(mem + 0xA0) != 0) {
        _subaddieskeleton_entrypoint_2(*(Unk80132ED0 **)arg0, 0xB, (f32 *)((u8 *)func_80106790(*(Unk80132ED0 **)(mem + 0xA0)) + 4));
    }
    switch ((u32)*(u16 *)((u8 *)arg0 + 0x72) >> 10) {
    case 1:
        actor_setCollision(arg0, arg0->unk7C_12);
        if (timer_reachedZero((f32 *)((u8 *)arg0 + 0x58)) != 0) {
            event_sendToActorsOfType(0x46C, 8, 0);
        }
        if (flag_getValue(0x6AD) == 0) {
            if (mem[0x12E] == 0) {
                mem[0x12E] = 1;
                _subaddiedialog_entrypoint_11(*(Unk80132ED0 **)arg0, 0x103E, 0x144, arg0->position, 0xB4);
            }
        }
        if (mem[0x12C] != 0 && mem[0x12D] != 0) {
            func_800F82D4(character_getActiveIndex(), 0);
            func_808012E0_changlerboss(arg0, 2);
        }
        break;
    case 2:
        if (func_80101DDC(arg0) != 0) {
            func_808012E0_changlerboss(arg0, 3);
        }
        break;
    case 3:
        reached = timer_reachedZero((f32 *)((u8 *)arg0 + 0x58));
        pos = arg0->position;
        func_800EFE50(pos, (f32 *)(mem + 0x11C), (f32 *)(mem + 0x104),
                      func_800F12D4(*(f32 *)((u8 *)arg0 + 0x58), 0.0f, 4.0f, 1.0f, 0.0f));
        if (reached != 0) {
            func_808012E0_changlerboss(arg0, 4);
            _subaddiedialog_entrypoint_11(*(Unk80132ED0 **)arg0, 0x1027, 0x106, pos, 0xB4);
            func_808021E4_changlerboss(arg0, 0xA, 0x30);
        }
        break;
    case 4:
        actor_setCollision(arg0, arg0->unk7C_12);
        break;
    case 5:
        func_80801A10_changlerboss(arg0);
        if (timer_reachedZero((f32 *)((u8 *)arg0 + 0x58)) != 0) {
            func_808012E0_changlerboss(arg0, 6);
        }
        break;
    case 6:
        func_80801A10_changlerboss(arg0);
        if (func_80801948_changlerboss(arg0) != 0) {
            func_808012E0_changlerboss(arg0, 7);
        }
        break;
    case 7:
        func_80801948_changlerboss(arg0);
        if (((ChAnglerBossFn)func_80801AF0_changlerboss)(arg0) != 0) {
            func_808012E0_changlerboss(arg0, 8);
        }
        break;
    case 8:
        func_80801AF0_changlerboss(arg0);
        if (func_80101E14(arg0, 0.7f) != 0) {
            func_80108B04(arg0, 1);
        }
        if (func_80101E14(arg0, 0.999f) != 0) {
            if (--*(s16 *)(mem + 0x94) == 0) {
                func_808012E0_changlerboss(arg0, 5);
            }
        }
        break;
    case 9:
        if (func_80101DDC(arg0) != 0) {
            switch (func_80801C50_changlerboss(arg0)) {
            case 0:
                func_808012E0_changlerboss(arg0, 0xB);
                break;
            case 5:
                _subaddiedialog_entrypoint_11(*(Unk80132ED0 **)arg0, 0x102A, 0x106, arg0->position, 0xB4);
                func_808012E0_changlerboss(arg0, 0xA);
                break;
            default:
                func_808016A8_changlerboss(arg0);
                func_808012E0_changlerboss(arg0, 6);
                break;
            }
        }
        break;
    case 11:
        if (timer_reachedZero((f32 *)((u8 *)arg0 + 0x58)) != 0) {
            _subaddieaudioquick_entrypoint_2(arg0, arg0->position, (s32 *)&D_80802F44_changlerboss);
            func_8010A85C(arg0, 1);
            pb = (u8 *)arg0 + 0x7A;
            *pb = (*pb & 0xCF) | 0x10;
            *pb = (*pb & 0xF1) | 6;
            func_808012E0_changlerboss(arg0, 0xC);
        }
        break;
    case 13:
        if (timer_reachedZero((f32 *)((u8 *)arg0 + 0x58)) != 0) {
            func_808012E0_changlerboss(arg0, 0xE);
        }
        break;
    case 14:
        func_80801A10_changlerboss(arg0);
        if (func_80801948_changlerboss(arg0) != 0) {
            func_808012E0_changlerboss(arg0, 0xF);
        }
        break;
    case 15:
        func_80801948_changlerboss(arg0);
        if (((ChAnglerBossFn)func_80801AF0_changlerboss)(arg0) != 0) {
            func_808012E0_changlerboss(arg0, 0x10);
        }
        break;
    case 16:
        v = func_80101F24(arg0);
        pos = arg0->position;
        _subaddieaudioquick_entrypoint_3(arg0, pos, &D_80802F60_changlerboss, 0.4f);
        _subaddieaudioquick_entrypoint_3(arg0, pos, &D_80802F50_changlerboss, 0.75f);
        if (0.0f < v && 0.4f <= v && v <= 0.75f) {
            func_80801CD8_changlerboss(arg0);
        }
        func_80801AF0_changlerboss(arg0);
        if (func_80101DDC(arg0) != 0) {
            func_808012E0_changlerboss(arg0, 0x12);
            *(s16 *)(mem + 0x94) = 2;
        }
        break;
    case 17:
        func_80801AF0_changlerboss(arg0);
        if (*(s16 *)(mem + 0x94) == 0 && _subaddiefind_entrypoint_2(0x460, 0) == 0) {
            func_808012E0_changlerboss(arg0, 0xD);
        }
        if (timer_reachedZero((f32 *)((u8 *)arg0 + 0x58)) != 0) {
            if (*(s16 *)(mem + 0x94) > 0) {
                func_808012E0_changlerboss(arg0, 0x12);
            }
        }
        break;
    case 18:
        func_80801AF0_changlerboss(arg0);
        if (func_80101E14(arg0, 0.7f) != 0) {
            func_80108B04(arg0, 1);
        }
        if (func_80101DDC(arg0) != 0) {
            hp = *(s16 *)(mem + 0x94) - 1;
            *(s16 *)(mem + 0x94) = hp;
            if (hp == 0 && _subaddiefind_entrypoint_2(0x460, 0) == 0) {
                func_808012E0_changlerboss(arg0, 0xD);
            } else {
                func_808012E0_changlerboss(arg0, 0x11);
            }
        }
        break;
    case 19:
        func_80801AF0_changlerboss(arg0);
        if (func_80101E14(arg0, 0.7f) != 0) {
            func_80108B04(arg0, 1);
        }
        if (func_80101E14(arg0, 0.999f) != 0) {
            *(s16 *)(mem + 0x94) = *(s16 *)(mem + 0x94) - 1;
            if (*(s16 *)(mem + 0x94) == 0) {
                func_808012E0_changlerboss(arg0, 0xD);
            }
        }
        break;
    case 20:
        func_80801AF0_changlerboss(arg0);
        if (timer_reachedZero((f32 *)((u8 *)arg0 + 0x58)) != 0) {
            func_808012E0_changlerboss(arg0, 0x15);
        }
        break;
    case 21:
        func_80801AF0_changlerboss(arg0);
        if (func_80101E14(arg0, 0.7f) != 0) {
            func_80108B04(arg0, 1);
        }
        if (func_80101E14(arg0, 0.999f) != 0) {
            *(s16 *)(mem + 0x94) = *(s16 *)(mem + 0x94) - 1;
            if (*(s16 *)(mem + 0x94) == 0) {
                func_808012E0_changlerboss(arg0, 0xD);
            }
        }
        break;
    case 22:
        if (func_80101DDC(arg0) != 0) {
            mem[0x12F] = 1;
            if (*(s16 *)(mem + 0x96) == 5) {
                _subaddiedialog_entrypoint_11(*(Unk80132ED0 **)arg0, 0x1036, 0x106, arg0->position, 0xB4);
                func_808012E0_changlerboss(arg0, 0x17);
            } else {
                func_80109FE8(arg0, 0);
                func_808012E0_changlerboss(arg0, 0x13);
            }
        }
        break;
    case 24:
        if (func_80101DDC(arg0) != 0) {
            func_808012E0_changlerboss(arg0, 0x19);
        }
        break;
    case 25:
        func_80801BC8_changlerboss(arg0);
        break;
    case 26:
        func_80801BC8_changlerboss(arg0);
        if (mem[0x12B] == 0 && timer_reachedZero_dupe((f32 *)((u8 *)arg0 + 0x58)) != 0) {
            pos = arg0->position;
            if (ml_vec3f_distance_sq(pos, sp48) < 1960000.0f) {
                _subaddiedialog_entrypoint_11(*(Unk80132ED0 **)arg0, rand_iBounded(0, 4) + 0x1037, 0x144, pos, 0xB4);
                func_808012E0_changlerboss(arg0, 0x1B);
            }
        }
        break;
    case 29:
        if (func_80101DDC(arg0) != 0) {
            func_80102424(arg0, 0x1E);
        }
        break;
    case 10:
    case 12:
    case 23:
    case 27:
    case 28:
    default:
        break;
    }
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/anglerboss/func_80800B7C_changlerboss.s")
#else
// NONMATCHING: temp register choice (v1 vs a0), delay-slot scheduling, branch-likely vs plain, addu operand order, jump table label
extern f32 B_808030B0_changlerboss[3];

s32 func_80800B7C_changlerboss(Actor *arg0, s32 arg1, s32 arg2)
{
    u8 *mem;
    s32 i;

    mem = actor_getAdditionalMem(arg0, 0);
    switch (arg1) {
    case 61:
        switch (arg2) {
        default:
            return 1;
        case 0:
            func_80801D0C_changlerboss(arg0);
            return 1;
        case 1:
            func_80801E3C_changlerboss(arg0);
            return 1;
        case 2:
            func_80801F54_changlerboss(arg0);
            return 1;
        case 3:
            func_80802108_changlerboss(arg0);
            return 1;
        }
    case 46:
        func_8080170C_changlerboss(arg0, ((s16 *)&arg2)[0], ((s16 *)&arg2)[1]);
        return 1;
    case 11:
        if (arg2 != 0xE) {
            if (arg2 == 0x19) {
                event_sendToActorsOfType(0x46C, 7, 0);
                func_808021E4_changlerboss(arg0, 0xE, 0x10);
                return 4;
            }
        } else {
            mem[0x12B] = 0;
        }
        return 3;
    case 64:
        func_80801070_changlerboss(arg0, *(s32 *)&arg2);
        return 1;
    case 10:
        if (((u32)*(u16 *)((u8 *)arg0 + 0x72) >> 10) == 0x11) {
            func_808012E0_changlerboss(arg0, 0x13);
        }
        return 1;
    case 73:
        if (flag_getValue(0x377) == 0 || _glcutDll_entrypoint_20() != 0) {
            func_80801DA0_changlerboss(arg0);
        }
        return 1;
    case 50:
        mem[0x12C] = 1;
        func_800F82D4(character_getActiveIndex(), 2);
        return 1;
    case 0x95:
        if (flag_getValue(0x377) == 0) {
            func_80108B04(arg0, 0);
        }
        if (mem[0x12A] != 0) {
            func_800FDC28(1);
            mem[0x12A] = 0;
        }
        break;
    case 0x96:
        if (func_800D395C() == 0) {
            return 0;
        }
        _subaddiedialog_entrypoint_11(*(Unk80132ED0 **)arg0, 0xCEB, 0x146, arg0->position, 0xB4);
        return 1;
    case 0x9F:
        func_800FDC28(0);
        func_808012E0_changlerboss(arg0, 0x1C);
        return 1;
    case 0xA2:
        if (!arg0->unk7C_12 || flag_getValue(0x377) != 0) {
            return 0;
        }
        if (*(s16 *)(mem + 0x92) == 0) {
            for (i = 0; i != 6; i++) {
                if (mem[0x1B + i] == 0) {
                    ml_vec3f_copy(B_808030B0_changlerboss, (f32 *)(mem + i * 12 + 0x3C));
                    func_80101074(B_808030B0_changlerboss);
                    return 1;
                }
            }
            return 0;
        }
        ml_vec3f_copy(B_808030B0_changlerboss, (f32 *)(mem + 0x84));
        func_80101074(B_808030B0_changlerboss);
        return 1;
    case 31:
        func_80800F14_changlerboss(arg0, *(s32 *)&arg2);
        return 1;
    case 12:
    case 13:
    case 14:
    case 15:
    case 16:
    case 17:
    case 18:
    case 19:
    case 20:
    case 21:
    case 22:
    case 23:
    case 24:
    case 25:
    case 26:
    case 27:
    case 28:
    case 29:
    case 30:
    case 32:
    case 33:
    case 34:
    case 35:
    case 36:
    case 37:
    case 38:
    case 39:
    case 40:
    case 41:
    case 42:
    case 43:
    case 44:
    case 45:
    case 47:
    case 48:
    case 49:
    case 51:
    case 52:
    case 53:
    case 54:
    case 55:
    case 56:
    case 57:
    case 58:
    case 59:
    case 60:
    case 62:
    case 63:
    case 65:
    case 66:
    case 67:
    case 68:
    case 69:
    case 70:
    case 71:
    case 72:
    default:
        return 0;
    }
    return 1;
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/anglerboss/func_80800F14_changlerboss.s")
#else
// NONMATCHING: only stack slots differ (val at 40(sp) vs 44(sp), mem at 52(sp) vs 48(sp)); same frame and instructions
void func_80800F14_changlerboss(Actor *arg0, s32 arg1)
{
    u8 *mem;
    u8 *p;
    s32 i;
    s32 val;

    mem = actor_getAdditionalMem(arg0, 0);
    val = 0;
    for (i = 1; i < 0x1B; i++) {
        func_800DF744(i, mem[i]);
    }
    func_801015D0(arg0);
    if (*(Unk80132ED0 **)(mem + 0x9C) != 0) {
        p = (u8 *)func_80106790(*(Unk80132ED0 **)(mem + 0x9C));
        if (*(u16 *)(p + 0x64) & 1) {
            val = *(s32 *)(p + 0x54);
        }
    }
    func_800DF660(4, (val & 0xFFFF) | 0x30000, 0, *(u8 *)((u8 *)arg0 + 0x9B));
    func_800DF720(func_80100AC4(*(s16 *)((u8 *)arg0 + 0x60)));
}
#endif

extern void func_80101870(Actor *, void *);
extern void func_801018A4();
extern s32 _subaddieskeleton_entrypoint_2(Unk80132ED0 *, s32, f32 *);

void func_80800FEC_changlerboss(Actor *arg0, void *arg1)
{
    u8 *mem;
    Unk80132ED0 *a;

    mem = actor_getAdditionalMem(arg0, 0);
    if (*(s32 *)(mem + 0xA0) != 0) {
        func_80101870(func_80106790(*(Unk80132ED0 **)(mem + 0xA0)), arg1);
    }
    func_801018A4(arg0, arg1);
    a = *(Unk80132ED0 **)(mem + 0x9C);
    if (a != 0) {
        _subaddieskeleton_entrypoint_2(arg0->unk0, 0xB,
            (f32 *)((u8 *)func_80106790(a) + 4));
    }
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/anglerboss/func_80801070_changlerboss.s")
#else
// NONMATCHING: `addu t3,v1,a3` operand order and `a3` spill slot (44 vs 40)
extern void _subaddiedialog_entrypoint_11(Unk80132ED0 *, s32, s32, f32 *, s32);
extern void func_808012E0_changlerboss(Actor *, s32);
extern void func_808027F8_changlerboss(Actor *);
extern void func_808021E4_changlerboss(Actor *, s32, s32);
extern s32 func_80801C50_changlerboss(Actor *);
extern void func_80109FE8(Actor *, s32);
extern s32 rand_iBounded(s32, s32);
extern s32 D_80802DAC_changlerboss;
extern s32 D_80802F70_changlerboss;

void func_80801070_changlerboss(Actor *arg0, s32 arg1)
{
    u8 *mem;
    s32 idx;
    s32 state;
    s16 tmp;

    mem = actor_getAdditionalMem(arg0, 0);
    idx = (*(u32 *)((u8 *)arg0->unk0 + 0x18) << 11) >> 28;
    if (flag_getValue(0x377) != 0) {
        if (((u32)*(u16 *)((u8 *)arg0 + 0x72) >> 10) == 0x1A) {
            _subaddiedialog_entrypoint_11(arg0->unk0, rand_iBounded(0, 3) + 0x103B, 0x144,
                arg0->position, 0xB4);
            func_808012E0_changlerboss(arg0, 0x1B);
        }
    } else if (*(s16 *)(mem + 0x92) == 0) {
        state = idx - 1;
        if ((state >= 0) && (state < 6) && (mem[state + 0x1B] == 0)) {
            func_808015F4_changlerboss(arg0, state, 2);
            func_808012E0_changlerboss(arg0, 9);
            *(f32 *)(mem + 0x24 + state * 4) = 2.0f;
            ((void (*)(Actor *, f32 *, s32 *, s32))_subaddieaudioquick_entrypoint_2)(arg0, arg0->position, &D_80802DAC_changlerboss, state);
            ((void (*)(Actor *, f32 *, s32 *, s32))_subaddieaudioquick_entrypoint_2)(arg0, (f32 *)(mem + 0x3C + state * 12),
                &D_80802F70_changlerboss, state);
            if (func_80801C50_changlerboss(arg0) == 5) {
                func_80109FE8(arg0, 0);
                func_808027F8_changlerboss(arg0);
                func_808021E4_changlerboss(arg0, 0x1E, 0x30);
            }
        }
    } else if (idx == 8) {
        *(s16 *)(mem + 0x96) = *(s16 *)(mem + 0x96) - 1;
        tmp = *(s16 *)(mem + 0x96);
        if (tmp == 0) {
            func_80109FE8(arg0, 0);
            func_808012E0_changlerboss(arg0, 0x18);
        } else if (tmp == 5) {
            func_80109FE8(arg0, 0);
            func_808027F8_changlerboss(arg0);
            func_808021E4_changlerboss(arg0, 0x1E, 0x30);
            func_808012E0_changlerboss(arg0, 0x16);
            _subaddieaudioquick_entrypoint_2(arg0, arg0->position, &D_80802DAC_changlerboss);
        } else if (tmp == 3) {
            func_808012E0_changlerboss(arg0, 0x14);
            *(s16 *)(mem + 0x94) = 3;
        } else {
            func_808012E0_changlerboss(arg0, 0x16);
            _subaddieaudioquick_entrypoint_2(arg0, arg0->position, &D_80802DAC_changlerboss);
        }
    }
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/anglerboss/func_808012E0_changlerboss.s")
#else
// NONMATCHING: `addu a1,t9,v1` operand order, .rodata vs jump table / R_ labels
void func_808012E0_changlerboss(Actor *arg0, s32 arg1)
{
    u8 *mem;

    mem = actor_getAdditionalMem(arg0, 0);
    func_80102424(arg0, arg1);
    switch (arg1) {
    case 2:
        _subaddieaudioquick_entrypoint_2(arg0, arg0->position, (s32 *)&D_80802DA0_changlerboss);
        func_800FDC28(1);
        func_808021E4_changlerboss(arg0, 0, 0x30);
        func_80102424(func_80106790(*(Unk80132ED0 **)(mem + 0x9C)), 2);
        break;
    case 3:
        _chintrotext_entrypoint_1(0x18B9, 5, 1, 0);
        *(f32 *)((u8 *)arg0 + 0x58) = 4.0f;
        break;
    case 5:
        *(f32 *)((u8 *)arg0 + 0x58) = rand_fBounded(4.0f, 6.0f);
        break;
    case 6:
    case 14:
        if (ml_vec3f_distance_sq(arg0->position, (f32 *)(mem + *(s16 *)(mem + 0x90) * 0x18 + 0xA4)) < 640000.0f) {
            *(s16 *)(mem + 0x90) ^= 1;
        }
        func_80109FE8(arg0, 1);
        func_808018E8_changlerboss(arg0);
        break;
    case 7:
    case 15:
        *(s16 *)(mem + 0x90) ^= 1;
        *(f32 *)(mem + 0x98) = 0.0f;
        break;
    case 13:
        *(f32 *)((u8 *)arg0 + 0x58) = rand_fBounded(2.0f, 3.0f);
        break;
    case 8:
        if (func_80801C50_changlerboss(arg0) < 4) {
            *(s16 *)(mem + 0x94) = 2;
        } else {
            *(s16 *)(mem + 0x94) = 1;
        }
        break;
    case 11:
        *(f32 *)((u8 *)arg0 + 0x58) = 2.0f;
        func_808027F8_changlerboss(arg0);
        func_808021E4_changlerboss(arg0, 0x1C, 0x30);
        func_800D2770(0xFE, 0);
        break;
    case 12:
        _subaddiedialog_entrypoint_11(*(Unk80132ED0 **)arg0, 0x102B, 0x106, arg0->position, 0xB4);
        break;
    case 17:
        *(f32 *)((u8 *)arg0 + 0x58) = 2.0f;
        break;
    case 19:
        *(s16 *)(mem + 0x94) = 1;
        break;
    case 22:
        func_80109FE8(arg0, 0);
        break;
    case 20:
        *(f32 *)((u8 *)arg0 + 0x58) = rand_fBounded(1.5f, 2.5f);
        break;
    case 24:
        func_800FDC28(0);
        _subaddieaudioquick_entrypoint_2(arg0, arg0->position, (s32 *)&D_80802F80_changlerboss);
        func_808027F8_changlerboss(arg0);
        func_808021E4_changlerboss(arg0, 0x16, 0x38);
        break;
    case 25:
        _subaddiedialog_entrypoint_11(*(Unk80132ED0 **)arg0, 0x1029, 0x106, arg0->position, 0xB4);
        break;
    case 26:
        func_80109FE8(arg0, 1);
        *(f32 *)((u8 *)arg0 + 0x58) = rand_fBounded(5.0f, 8.0f);
        break;
    case 27:
    case 28:
        func_80109FE8(arg0, 0);
        break;
    case 4:
    case 9:
    case 10:
    case 16:
    case 18:
    case 21:
    case 23:
        break;
    }
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/anglerboss/func_808015F4_changlerboss.s")
#else
// NONMATCHING: register allocation / pointer-increment scheduling differ
void func_808015F4_changlerboss(Actor *arg0, s32 arg1, s32 arg2)
{
    u8 *mem;
    s16 *row;
    s16 *p;
    s16 *q;
    s32 i;
    s32 j;
    s32 n;

    mem = actor_getAdditionalMem(arg0, 0);
    mem[arg1 + 0x1B] = arg2;
    row = D_80802F8C_changlerboss[arg1];
    p = row;
    for (i = 0; i < 3; i++) {
        j = 0;
        if (i == arg2) {
            n = 1;
        } else {
            n = 0;
        }
        q = p;
        p += 3;
        if (q[0] != -1) {
            q = row + j;
            do {
                mem[*q] = n;
                q++;
            } while (*q != -1);
        }
        row += 3;
    }
}
#endif

extern s32 rand_iBounded(s32, s32);

void func_808016A8_changlerboss(Actor *arg0)
{
    s32 idx;
    u8 *mem;
    u8 *p;

    mem = actor_getAdditionalMem(arg0, 0);
    do {
        idx = rand_iBounded(0, 6);
        p = mem + idx;
    } while (p[0x1B] != 1);
    func_808015F4_changlerboss(arg0, idx, 0);
}
#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/anglerboss/func_8080170C_changlerboss.s")
#else
// NONMATCHING: arg0 kept on the stack instead of in s0 (frame 32 vs 40), jump table not under its own label
void func_8080170C_changlerboss(Actor *arg0, s32 arg1, s32 arg2)
{
    u8 *mem;

    mem = actor_getAdditionalMem(arg0, 0);
    switch (arg1) {
    case 0x1027:
    case 0x1028:
        func_800FDC28(5);
        func_80802288_changlerboss(arg0);
        _plcamera_entrypoint_8(character_getActiveIndex());
        flag_setValueTrue(0x1AF);
        _gcfrontend_entrypoint_9(0x26);
        func_808016A8_changlerboss(arg0);
        func_808012E0_changlerboss(arg0, 6);
        break;
    case 0x1029:
        func_808012E0_changlerboss(arg0, 0x1A);
        if (func_800D395C()) {
            func_80802288_changlerboss(arg0);
            _gcfrontend_entrypoint_10();
        } else {
            func_80108B04(arg0, 3);
            flag_setValueTrue(0x377);
        }
        break;
    case 0x102B:
        func_80802288_changlerboss(arg0);
        *(s16 *)(mem + 0x92) = 1;
        func_808012E0_changlerboss(arg0, 0xE);
        break;
    case 0x102A:
        func_80802288_changlerboss(arg0);
        func_808016A8_changlerboss(arg0);
        func_808012E0_changlerboss(arg0, 6);
        func_80109FE8(arg0, 1);
        break;
    case 0x102C:
    case 0x102D:
    case 0x102E:
    case 0x102F:
    case 0x1030:
    case 0x1031:
    case 0x1032:
    case 0x1033:
    case 0x1034:
    case 0x1035:
        break;
    case 0x1036:
        func_80802288_changlerboss(arg0);
        func_808012E0_changlerboss(arg0, 0x13);
        func_80109FE8(arg0, 1);
        break;
    case 0x1037:
    case 0x1038:
    case 0x1039:
    case 0x103A:
    case 0x103B:
    case 0x103C:
    case 0x103D:
        func_808012E0_changlerboss(arg0, 0x1A);
        break;
    case 0x103E:
        mem[0x12D] = 1;
        break;
    case 0xCEB:
        if (arg2 > 0) {
            _gcfrontend_entrypoint_11();
        } else {
            _gcfrontend_entrypoint_10();
        }
        break;
    }
}
#endif

void func_808018E8_changlerboss(Actor *arg0)
{
    u8 *mem;

    mem = actor_getAdditionalMem(arg0, 0);
    *(f32 *)((u8 *)arg0 + 0x24) = 10.0f;
    if (mem[0x12F] != 0) {
        *(f32 *)(mem + 0x98) = 900.0f;
    } else {
        *(f32 *)(mem + 0x98) = 400.0f;
    }
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/anglerboss/func_80801948_changlerboss.s")
#else
// NONMATCHING: 160000.0f loads from .rodata not R_80802D5C, ret in $v1 not $v0, bc1tl/bc1fl vs bc1f
s32 func_80801948_changlerboss(Actor *arg0)
{
    u8 *mem;
    f32 dist;
    s32 idx;

    mem = actor_getAdditionalMem(arg0, 0);
    *(f32 *)((u8 *)arg0 + 0x24) = func_800F15F8(*(f32 *)((u8 *)arg0 + 0x24),
        *(f32 *)(mem + 0x98), time_getDelta() * 600.0f);
    func_8010B990(arg0, 6);
    idx = *(s16 *)(mem + 0x90);
    dist = ml_vec3f_distance_sq(arg0->position, (f32 *)(mem + 0xA4 + idx * 24));
    if (!(dist < 160000.0f)) {
        return 0;
    }
    if (mem[0x12F] != 0) {
        mem[0x12F] = 0;
        *(f32 *)(mem + 0x98) = 400.0f;
    }
    return 1;
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/anglerboss/func_80801A10_changlerboss.s")
#else
// NONMATCHING: addu operand order
void func_80801A10_changlerboss(Actor *arg0)
{
    u8 *mem;
    f32 vec[2];
    f32 dt;

    mem = actor_getAdditionalMem(arg0, 0);
    dt = time_getDelta();
    func_800F18FC(arg0->position, (f32 *)(mem + 0xA4 + *(s16 *)(mem + 0x90) * 24), vec);
    arg0->unk50 = vec[0];
    arg0->unk54 = vec[1];
    arg0->rotation[1] = func_800F1FF0(arg0->rotation[1], arg0->unk54, 0.1f, dt + dt, dt * 60.0f);
    arg0->rotation[0] = func_800F1FF0(arg0->rotation[0], arg0->unk50, 0.1f, dt + dt, dt * 60.0f);
    func_80102CF4(arg0, 8.0f);
}
#endif

void func_80801AF0_changlerboss(Actor *arg0)
{
    u8 *mem;
    f32 sp44[2];
    f32 dt;
    f32 sp34[3];

    mem = actor_getAdditionalMem(arg0, 0);
    dt = time_getDelta();
    character_getCoords(*(s16 *)(mem + 0x128), sp34);
    func_800F18FC(arg0->position, sp34, sp44);
    arg0->unk50 = sp44[0];
    arg0->unk54 = sp44[1];
    arg0->rotation[1] = func_800F1FF0(arg0->rotation[1], arg0->unk54, 0.1f, dt + dt, dt * 60.0f);
    arg0->rotation[0] = func_800F1FF0(arg0->rotation[0], arg0->unk50, 0.1f, dt + dt, dt * 60.0f);
    func_80102CF4(arg0, 8.0f);
}

void func_80801BC8_changlerboss(Actor *arg0)
{
    u8 *mem;

    mem = actor_getAdditionalMem(arg0, 0);
    if (arg0->position[1] < *(f32 *)(mem + 0xF0)) {
        arg0->position[1] += time_getDelta() * 120.0f;
        if (*(f32 *)(mem + 0xF0) < arg0->position[1]) {
            arg0->position[1] = *(f32 *)(mem + 0xF0);
        }
    }
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/anglerboss/func_80801C50_changlerboss.s")
#else
// NONMATCHING: sequence/register choice only: original `addu a0,v0,a1` in a delay slot + plain beq, ours addiu a0,v0,2 early + beql
s32 func_80801C50_changlerboss(Actor *arg0)
{
    u8 *mem;
    u8 *p;
    s32 count;

    mem = actor_getAdditionalMem(arg0, 0);
    count = 0;
    if (mem[0x1B] != 2) {
        count++;
    }
    p = mem + 2;
    if (mem[0x1C] != 2) {
        count++;
    }
    if (p[0x1B] != 2) {
        count++;
    }
    if (p[0x1C] != 2) {
        count++;
    }
    if (p[0x1D] != 2) {
        count++;
    }
    if (p[0x1E] != 2) {
        count++;
    }
    return count;
}
#endif

extern s32 func_8001210C(s32);
extern void func_80108B04(Actor*, u32);

void func_80801CD8_changlerboss(Actor *arg0)
{
    if (func_8001210C(3) == 0) {
        func_80108B04(arg0, 2);
    }
}
void func_80801D0C_changlerboss(Actor *arg0)
{
    u8 *mem;
    Actor *spawn;

    mem = actor_getAdditionalMem(arg0, 0);
    spawn = func_801084B0(0x298, &arg0);
    spawn->unk3C = arg0->unk0;
    *(Unk80132ED0 **)(mem + 0xA0) = spawn->unk0;
    _subaddieDll_entrypoint_0(spawn);
    func_8010A800(spawn, 2);
    actor_disableCollision(spawn);
    *(u8 *)((u8 *)spawn + 0x65) &= 0xFFFE;
    _subaddieskeleton_entrypoint_2(arg0->unk0, 0xB, (f32 *)((u8 *)spawn + 4));
}

Actor *func_80801DA0_changlerboss(Actor *arg0)
{
    u8 *mem;
    Actor *spawn;

    mem = actor_getAdditionalMem(arg0, 0);
    spawn = func_801084B0(0x45E, &arg0);
    func_80102FDC(spawn, arg0->scale);
    spawn->unk3C = arg0->unk0;
    *(Unk80132ED0 **)(mem + 0x9C) = spawn->unk0;
    if (_glcutDll_entrypoint_20() != 0) {
        func_80102424(spawn, 2);
    } else if (flag_getValue(0x1AF) != 0) {
        func_80102424(spawn, 3);
    }
    return arg0;
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/anglerboss/func_80801E3C_changlerboss.s")
#else
// NONMATCHING: frame 8 smaller (0x50 vs 0x58), locals 12 bytes low, 1500.0f from .rodata not R_80802D60
void func_80801E3C_changlerboss(Actor *arg0)
{
    u8 *mem;
    f32 coords[3];
    f32 vec[3];
    Actor *spawn;
    f32 len;

    mem = actor_getAdditionalMem(arg0, 0);
    character_getCoords(*(s16 *)(mem + 0x128), coords);
    if (_subaddieskeleton_entrypoint_2(arg0->unk0, 0xB, vec) != 0) {
        mem = actor_getAdditionalMem(arg0, 0);
        spawn = func_80108528(0x45F, vec, 0, &arg0);
        ml_getdiff_vec3f((f32 *)((u8 *)spawn + 0x28), coords,
            (f32 *)((u8 *)spawn + 4));
        *(u16 *)((u8 *)spawn + 0x6E) = (*(u16 *)((u8 *)spawn + 0x6E) & 0xFE00)
            | (*(s16 *)(mem + 0x128) & 0x1FF);
        if (*(s16 *)(mem + 0x92) == 0) {
            len = 1000.0f;
        } else {
            len = ml_map_f((f32)*(s16 *)(mem + 0x96), 1.0f, 3.0f, 2000.0f, 1500.0f);
            *(u8 *)((u8 *)spawn + 0x65) |= 0x10;
        }
        ml_vec3f_set_length((f32 *)((u8 *)spawn + 0x28), len);
        spawn->unk3C = arg0->unk0;
    }
}
#endif

void func_80801F54_changlerboss(Actor *arg0)
{
    f32 dst[3];
    f32 src[3];
    s32 i;
    Actor *spawn;

    _subaddieskeleton_entrypoint_2(arg0->unk0, 0xA, src);
    for (i = 0; i < 3; i++) {
        ml_vec3f_copy(dst, src);
        ml_translateAngleDist_3D(dst,
            arg0->rotation[0] + rand_fBounded(-10.0f, 10.0f),
            arg0->rotation[1] + rand_fBounded(-10.0f, 10.0f),
            rand_fBounded(200.0f, 300.0f));
        spawn = func_80108528(0x460, dst, 0, &arg0);
        if (spawn != 0) {
            ml_getdiff_vec3f((f32 *)((u8 *)spawn + 0x28), (f32 *)((u8 *)spawn + 4),
                src);
            ml_vec3f_set_length((f32 *)((u8 *)spawn + 0x28),
                rand_fBounded(1000.0f, 1400.0f));
            spawn->unk3C = arg0->unk0;
            func_80102FDC(spawn, rand_fBounded(0.8f, 1.2f));
        }
    }
}

extern void func_80802210_changlerboss(Actor *, s32, s32, s32);

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/anglerboss/func_80802108_changlerboss.s")
#else
// NONMATCHING: arg0 kept in s0 vs spilled; `li a3,1080` and a trailing `lw a0` scheduled differently

void func_80802108_changlerboss(Actor *arg0)
{
    u8 *mem;
    Actor *a;
    Unk80132ED0 *unk0;
    f32 buf[3];
    f32 *ptr;
    Unk80132ED0 *obj;

    a = arg0;
    mem = actor_getAdditionalMem(a, 0);
    unk0 = a->unk0;
    ptr = NULL;
    func_800FFA88(*(Unk80132ED0 **)(mem + 0xA0));
    *(Unk80132ED0 **)(mem + 0xA0) = NULL;
    func_8010114C(*(Unk80132ED0 **)(mem + 0x9C), 0x2C, 0);
    *(Unk80132ED0 **)(mem + 0x9C) = NULL;
    if (_subaddieskeleton_entrypoint_2(a->unk0, 0xB, buf) != 0) {
        ptr = buf;
    }
    obj = func_800D10D4(0x25, 1, ptr, 0, NULL);
    a = func_80106790(unk0);
    if (obj != NULL) {
        *(u8 *)((u8 *)func_80106790(obj) + 0x73) |= 1;
        func_80802210_changlerboss(a, (s32)obj, 0x19, 0x438);
    }
}
#endif

void func_808021E4_changlerboss(Actor *arg0, s32 arg1, s32 arg2)
{
    func_80802210_changlerboss(arg0, arg0->unk0, arg1, arg2);
}
extern void _capod_entrypoint_13(s32, Unk80132ED0 *, s32, s32);
extern void _capod_entrypoint_14(void);

void func_80802210_changlerboss(Actor *arg0, s32 arg1, s32 arg2, s32 arg3)
{
    u8 *mem;

    mem = actor_getAdditionalMem(arg0, 0);
    if (mem[0x12B] != 0) {
        _capod_entrypoint_14();
        arg3 |= 0x2000;
    }
    _capod_entrypoint_13(arg1, arg0->unk0, arg2, arg3);
    mem[0x12B] = 1;
}


void func_80802288_changlerboss(Actor *arg0)
{
    u8 *temp;

    temp = actor_getAdditionalMem(arg0, 0);
    if (temp[0x12B] != 0) {
        _capod_entrypoint_14();
        temp[0x12B] = 0;
    }
}
extern s32 func_80801C50_changlerboss(Actor *);
extern void func_800D2498(s32, s32, s32);

void func_808022C4_changlerboss(Actor *arg0)
{
    s32 state;
    u8 *mem;
    s32 val;

    state = ((u32)*(u16 *)((u8 *)arg0 + 0x72)) >> 10;
    if (state == 0xB || state == 0xC) {
        return;
    }
    if (state < 5) {
        return;
    }
    if (state >= 0x19) {
        return;
    }
    mem = actor_getAdditionalMem(arg0, 0);
    if (*(s16 *)(mem + 0x92) == 0) {
        val = func_80801C50_changlerboss(arg0);
    } else {
        val = *(s16 *)(mem + 0x96);
    }
    func_800D2498(0xFE, val, 0);
}

void func_80802340_changlerboss(Actor *arg0)
{
    switch (func_801022E4(arg0)) {
    case 0x3EC:
        if (func_80102320(arg0, 0.25f, 0.8f) != 0) {
            if (rand_percentChance(0.15f) != 0) {
                func_80802430_changlerboss(arg0);
            }
        }
        break;
    case 0x330:
        if (func_80102320(arg0, 0.25f, 0.75f) != 0) {
            if (rand_percentChance(0.1f) != 0) {
                func_80802430_changlerboss(arg0);
            }
        }
        _subaddieaudioquick_entrypoint_3(arg0, arg0->position, D_80802FF8_changlerboss, 0.4f);
        break;
    case 0x33F:
        if (func_80101E14(arg0, 0.85f) != 0) {
            func_80802430_changlerboss(arg0);
        }
        break;
    }
}

extern s32 func_800B53A4(s32);
extern void func_800BABB8(s32, f32 *, f32 *, f32, s32 *);
extern void func_800BA568(s32, s16);
extern void func_800BA7C4(s32, f32, f32);
extern void func_800BA7FC(s32, f32, f32);
extern void func_800BA994(s32, s16, s16, s16, s16, s16, s16);
extern void func_800BA22C(s32, s32);
extern s32 rand_iBounded(s32, s32);
extern s32 D_80803008_changlerboss;
extern void func_80103DFC(Actor *, f32 *);
extern s32 D_80803060_changlerboss;

void func_80802430_changlerboss(Actor *arg0)
{
    f32 src[3];
    s32 idx;
    s32 handle;
    f32 f20;

    if (arg0->unk7C_12) {
        _subaddieskeleton_entrypoint_2(arg0->unk0, 0xA, src);
        idx = rand_iBounded(1, 3);
        handle = func_800B53A4(idx);
        f20 = arg0->scale * 1.3f;
        func_800BABB8(handle, src, 0, 1.0f, &D_80803008_changlerboss);
        func_800BA568(handle, (s16)(src[1] + 1000.0f));
        func_800BA7C4(handle, 0.16f * f20, 0.3f * f20);
        func_800BA7FC(handle, 0.45f * f20, 0.6f * f20);
        func_800BA994(handle, -0x4B, (s16)(arg0->rotation[1] - 75.0f), 0x320,
            -0x23, (s16)(arg0->rotation[1] + 75.0f), 0x3E8);
        func_800BA22C(handle, idx);
    }
}

extern s32 func_8010D290(s32);
extern u32 character_getActiveIndex(void);

s32 func_808025AC_changlerboss(Actor *arg0)
{
    s32 ret;

    ret = func_8010D290(0x400);
    if (ret == -1) {
        ret = character_getActiveIndex();
    }
    return ret;
}
#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/anglerboss/func_808025EC_changlerboss.s")
#else
// NONMATCHING: only the spill slot of `mem` differs (52(sp) vs 48(sp)); same frame size and instructions
void func_808025EC_changlerboss(Actor *arg0)
{
    u8 *mem;
    s32 i;

    mem = actor_getAdditionalMem(arg0, 0);
    for (i = 0; i < 6; i++) {
        _subaddieskeleton_entrypoint_2(arg0->unk0, D_80803054_changlerboss[i],
            (f32 *)(mem + 0x3C + i * 12));
    }
    _subaddieskeleton_entrypoint_2(arg0->unk0, 0xC, (f32 *)(mem + 0x84));
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/anglerboss/func_80802680_changlerboss.s")
#else
// NONMATCHING: only the `pos[3]` buffer's stack slot differs (sp+0x8C vs sp+0x94); same frame and instructions
void func_80802680_changlerboss(Actor *arg0)
{
    f32 dt;
    u8 *mem;
    f32 pos[3];
    s32 handle;
    s32 i;
    f32 tmp;

    dt = time_getDelta();
    mem = actor_getAdditionalMem(arg0, 0);
    func_80103DFC(arg0, pos);
    pos[1] -= 600.0f;
    for (i = 0; i < 6; i++) {
        if (*(f32 *)(mem + 0x24 + i * 4) > 0.0f) {
            tmp = ml_map_f(*(f32 *)(mem + 0x24 + i * 4), 0.0f, 2.0f, 0.75f, 1.0f);
            *(f32 *)(mem + 0x24 + i * 4) -= dt;
            handle = func_800B53A4(1);
            func_800BABB8(handle, (f32 *)(mem + 0x3C + i * 12), pos, tmp,
                &D_80803060_changlerboss);
            func_800BA22C(handle, 1);
        }
    }
}
#endif

extern void ml_vec3f_clear(f32 *);
extern f32 func_80102D78(Actor *, f32 *);

void func_808027F8_changlerboss(Actor *arg0)
{
    f32 sp1C[3];
    f32 tmp;

    ml_vec3f_clear(sp1C);
    tmp = func_80102D78(arg0, sp1C);
    arg0->unk54 = tmp;
    arg0->rotation[1] = tmp;
    arg0->unk50 = 0.0f;
    arg0->rotation[0] = 0.0f;
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/anglerboss/func_80802844_changlerboss.s")
#else
// NONMATCHING: 0.4f loads from .rodata instead of late_rodata R_80802D88_changlerboss
extern s32 func_800C8A98(void);

void func_80802844_changlerboss(Actor *arg0)
{
    *(u8 *)((u8 *)arg0 + 0x7A) = (*(u8 *)((u8 *)arg0 + 0x7A) & 0xFF3F) | 0x80;
    arg0->unk58 = 0.4f;
    arg0->unk54s = func_800C8A98();
}
#endif

extern f32 func_800F12D4(f32, f32, f32, f32, f32);
extern s32 timer_reachedZero(f32 *);
extern u32 D_80803098_changlerboss[];
extern void func_800F2F60(s32 *, s32 *, f32);
extern void func_800C8E54(s32, f32, f32);
extern void func_800C8E84(s32, u32 *);
extern void func_800C8CB8(s32, f32 *);
extern void func_80101FDC(Actor *, u32);
extern void _subaddiefade_entrypoint_1(Actor *, s32);

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/anglerboss/func_80802888_changlerboss.s")
#else
// NONMATCHING: stack frame 8 bytes smaller, R_ label vs .rodata
void func_80802888_changlerboss(Actor *arg0)
{
    u32 state;
    f32 tmp1[3];
    f32 scale1;
    f32 tmp2[3];
    s32 reached;
    f32 f;
    f32 scale;

    state = (u32)*(u16 *)((u8 *)arg0 + 0x72) >> 10;
    switch (state) {
    case 1:
        f = 0.3f;
        scale1 = arg0->scale * f;
        *(u8 *)((u8 *)arg0 + 0x65) &= 0xFFFE;
        func_800F2F60((s32 *)tmp1, (s32 *)D_80803098_changlerboss, f);
        func_800C8E54(arg0->unk54s, scale1 * 400.0f, scale1 * 1000.0f);
        func_800C8E84(arg0->unk54s, (u32 *)tmp1);
        break;
    case 2:
        reached = timer_reachedZero(&arg0->unk58);
        f = func_800F12D4(arg0->unk58, 0.0f, 0.4f, 1.0f, 0.3f);
        scale = arg0->scale * f;
        *(u8 *)((u8 *)arg0 + 0x65) |= 1;
        func_800F2F60((s32 *)tmp2, (s32 *)D_80803098_changlerboss, f);
        func_800C8E54(arg0->unk54s, scale * 400.0f, scale * 1000.0f);
        func_800C8E84(arg0->unk54s, (u32 *)tmp2);
        _subaddiefade_entrypoint_1(arg0, (s32)(f * 255.0f));
        if (reached != 0) {
            func_80101FDC(arg0, 3);
        }
        break;
    case 3:
        scale1 = arg0->scale;
        *(u8 *)((u8 *)arg0 + 0x65) |= 1;
        func_800C8E54(arg0->unk54s, scale1 * 400.0f, scale1 * 1000.0f);
        func_800C8E84(arg0->unk54s, D_80803098_changlerboss);
        break;
    }
    if (arg0->unk54s != 0) {
        func_800C8CB8(arg0->unk54s, arg0->position);
    }
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/anglerboss/func_80802A90_changlerboss.s")
#else
// NONMATCHING: only a dead `b` before `move v0,zero` on the false path is missing
extern s32 _chlightfader_entrypoint_1(s32, f32, s32);
extern void _subaddiefade_entrypoint_3(Actor *);
extern void func_80101FDC(Actor *, u32);

s32 func_80802A90_changlerboss(Actor *arg0, s32 arg1, s32 arg2)
{
    if (arg1 == 0x2C) {
        if (arg0->unk54s != 0) {
            arg0->unk54s = _chlightfader_entrypoint_1(arg0->unk54s, 1.0f, 3);
        }
        _subaddiefade_entrypoint_3(arg0);
        func_80101FDC(arg0, 4);
        return 1;
    } else {
        return 0;
    }
}
#endif
