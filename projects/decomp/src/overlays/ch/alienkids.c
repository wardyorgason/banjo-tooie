#include "ch/alienkids.h"

extern ActorData D_808020DC_chalienkids;
extern ActorData D_80802124_chalienkids;
extern ActorData D_8080216C_chalienkids;
extern ActorData D_808021B4_chalienkids;

void func_80800FA4_chalienkids(Actor* arg0, s32 arg1, s32 arg2, s32 arg3);
void func_80800D58_chalienkids(Actor* arg0, void* arg1);
s32 _subaddiedialog_entrypoint_8(Actor*, f32[3], s32, s32, s32);
void func_80109F08(Actor*, s32);
void func_800DF744(s32, s32);
void func_80101870(Actor*, void*);
void func_8010A63C(Actor*);
void func_8010A85C(Actor*, s32);
s32 flag_getValue(s32);
s32 _glcutDll_entrypoint_20();
extern s32 D_8080226C_chalienkids;

/* prototypes for this unit */
void* actor_getAdditionalMem(Actor*, u32);
s32 _suexpression_entrypoint_7(Actor*, u32, s16);
void _suexpression_entrypoint_12(void*, f32, f32);
void _suexpression_entrypoint_17(s32, s32);
void _suexpression_entrypoint_8(Actor*, u32);
void _subaddiefade_entrypoint_2(Actor*);
void _subaddieDll_entrypoint_4(Actor*, u32);
void func_8010A3E8(Actor*, f32);
void func_80102424(Actor*, s32);
void func_808014B0_chalienkids(Actor*, s32);
void ml_vec3f_copy(f32*, f32*);
void func_80103014(Actor*);
void func_80104E78(Actor*);
void flag_setValueTrue(s32);
s32 _subaddieDll_entrypoint_6(Actor*, s32);
s32 actor_disableCollision(Actor*);
void _chexploder_entrypoint_3(void*, void*, u32);
void* func_80101080(void);
Actor* func_80106790(Unk80132ED0*);
void _chexploder_entrypoint_9(Actor*, s32, s32);
s32 func_8010114C(Unk80132ED0*, s32, s32);
void _subaddieaudioquick_entrypoint_2(Actor*, f32[3], s32*);
void actor_mark_delete(Actor*);
extern s32 D_80802284_chalienkids;
f32 func_80103EAC(Actor*);
f32 func_8010A40C(Actor*);
u32 func_8010A698(Actor*);
s32 _subaddieskeleton_entrypoint_0(Actor*, s32, f32*);
s32 func_8008FB58(f32[3], f32, f32);
void _chbadshad_entrypoint_2(Actor*, s32, f32, s32);
s32 timer_reachedZero(f32*);
void func_8010A800(Actor*, s32);
s32 actor_enableCollision(Actor*);
extern s32 D_8080227C_chalienkids;
extern f32 func_80800D68_chalienkids[];
s32 func_80101DDC(Actor*);
f32 time_getDelta(void);
extern s32 D_80802260_chalienkids;
s32 _subaddiemarker_entrypoint_1(Actor*, s32, s32, f32*, s32);
void func_80103110(Actor*, u32);
void _subaddiefade_entrypoint_5(Actor*);
void _capod_entrypoint_14(void);
extern s32 D_80802234_chalienkids;
extern s32 D_80801E60_chalienkids;
extern s32 D_80801E80_chalienkids;
extern s32 D_80801EA8_chalienkids;
extern s32 D_80801E98_chalienkids;
extern s32 D_8080223C_chalienkids;
s32 func_800B53A4(s32);
s32 func_800BABB8(s32, f32[3], f32[3], f32, s32[]);
void func_800BA3FC(s32, s32);
f32 func_800F12D4(f32, f32, f32, f32, f32);
void func_800FCAE0(u32, u32, u32);
f32 func_80103EF4(Actor*);
f32 func_80013970(f32);
f32 ml_normalizeAngle_f(f32);
void ml_vec3f_getVecFromYaw(f32[3], f32, f32);
void ml_vec3f_sum(f32[3], f32[3], f32[3]);

ActorData* chalienkids_entrypoint_0(void) {
    return &D_808020DC_chalienkids;
}

ActorData* chalienkids_entrypoint_1(void) {
    return &D_80802124_chalienkids;
}

ActorData* chalienkids_entrypoint_2(void) {
    return &D_8080216C_chalienkids;
}
ActorData* chalienkids_entrypoint_3(void) {
    return &D_808021B4_chalienkids;
}

void func_80800030_chalienkids(Actor* arg0)
{
    func_80800FA4_chalienkids(arg0, 0x32, 0x372, 4);
}

void func_808019C8_chalienkids(Actor*);
void func_80801884_chalienkids(Actor*);
s32 func_80801158_chalienkids(Actor*, s32);
s32 func_80101DDC(Actor*);
s32 _subaddieskeleton_entrypoint_2(Unk80132ED0*, s32, f32*);
s32 _subaddiedialog_entrypoint_11(Unk80132ED0*, u32, u32, f32*, u32);
s32 func_8010B990(Actor*, s32);
void func_8080184C_chalienkids(Actor*, s32, s32);
void func_808016D4_chalienkids(Actor*);
void func_8080158C_chalienkids(Actor*);
void func_80801628_chalienkids(Actor*);

void func_80800058_chalienkids(Actor* arg0)
{
    func_808019C8_chalienkids(arg0);
    switch (arg0->unk70_10) {
    case 2:
        func_80801884_chalienkids(arg0);
        break;
    case 3:
        if (func_80801158_chalienkids(arg0, 0x9E5) != 0) {
            func_80102424(arg0, 4);
            _subaddieDll_entrypoint_4(arg0, 0);
        }
        break;
    case 5:
        if (func_80101DDC(arg0) != 0) {
            _subaddieskeleton_entrypoint_2(arg0->unk0, 4, arg0->position);
            func_80102424(arg0, 0xE);
            _subaddiedialog_entrypoint_11(arg0->unk0, 0x1284, 6, arg0->position, 0xB7);
        }
        break;
    case 0xF:
        func_8010B990(arg0, 0x1005);
        break;
    case 0x10:
        func_8080184C_chalienkids(arg0, (s32)&D_80801E60_chalienkids, 4);
        break;
    case 4:
    case 6:
    case 7:
    case 8:
    case 9:
    case 0xA:
    case 0xB:
    case 0xC:
    case 0xD:
    case 0xE:
    default:
        break;
    }
    func_808016D4_chalienkids(arg0);
    func_8080158C_chalienkids(arg0);
    func_80801628_chalienkids(arg0);
}

void func_8080017C_chalienkids(Actor* arg0)
{
    func_80800FA4_chalienkids(arg0, 0x33, 0x373, 6);
    if (flag_getValue(0x373) == 0) {
        if (_glcutDll_entrypoint_20() == 0) {
            func_8010A85C(arg0, 2);
        }
    }
}

s32 func_80101E14(Actor*, f32);

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/alienkids/func_808001D0_chalienkids.s")
#else
// NONMATCHING: jump table rodata offset; case 0xF branch scheduling (a1 load order, branch-likely)
void func_808001D0_chalienkids(Actor* arg0)
{
    s32 sub;

    func_808019C8_chalienkids(arg0);
    switch (arg0->unk70_10) {
    case 2:
        func_80801884_chalienkids(arg0);
        break;
    case 3:
        if (func_80801158_chalienkids(arg0, 0x9E5) != 0) {
            func_80102424(arg0, 6);
            _subaddieDll_entrypoint_4(arg0, 0);
        }
        break;
    case 7:
        if (timer_reachedZero(&arg0->unk58) != 0) {
            func_80102424(arg0, 8);
            *(u8*)((u8*)arg0 + 0x77) &= 0xFFDF;
        }
        break;
    case 8:
        if (func_80101E14(arg0, 0.4f) != 0) {
            func_8010A85C(arg0, 1);
        }
        if (func_80101DDC(arg0) != 0) {
            _subaddieskeleton_entrypoint_2(arg0->unk0, 4, arg0->position);
            _subaddiedialog_entrypoint_11(arg0->unk0, 0x1285, 4, arg0->position, 0xB7);
            func_80102424(arg0, 0xE);
        }
        break;
    case 0xF:
        if (arg0->unk6C_0 != 0) {
            sub = 5;
            arg0->unk6C_0 = arg0->unk6C_0 - 1;
        } else {
            sub = 0x1005;
        }
        func_8010B990(arg0, sub);
        break;
    case 0x10:
        func_8080184C_chalienkids(arg0, (s32)&D_80801E80_chalienkids, 3);
        break;
    case 4:
    case 5:
    case 6:
    case 9:
    case 0xA:
    case 0xB:
    case 0xC:
    case 0xD:
    case 0xE:
    default:
        break;
    }
    func_808016D4_chalienkids(arg0);
    func_8080158C_chalienkids(arg0);
    func_80801628_chalienkids(arg0);
}
#endif

void func_80800370_chalienkids(Actor* arg0, s32 arg1)
{
    void* mem;
    s32 sp30[3];
    s32 sp24[3];

    mem = actor_getAdditionalMem(arg0, 0);
    if (*(s32*)((u8*)mem + 0x2C) != 0) {
        _subaddiefade_entrypoint_9(arg0, sp24);
        _chlifeforcespell_entrypoint_2(arg0, *(Unk80132ED0**)((u8*)mem + 0x2C), sp30);
        _subaddiefade_entrypoint_11(arg0, sp30);
        func_80800D58_chalienkids(arg0, (void*)arg1);
        _subaddiefade_entrypoint_11(arg0, sp24);
    } else {
        func_80800D58_chalienkids(arg0, (void*)arg1);
    }
}

void func_80800408_chalienkids(Actor* arg0)
{
    func_80800FA4_chalienkids(arg0, 0x34, 0x374, 9);
    if (arg0->unk70_10 == 9) {
        func_8010A63C(arg0);
    }
}

s32 _plsu_entrypoint_3(Unk80132ED0*);
void func_800F7BC8(s32, s32, Unk80132ED0*);
u32 character_getActiveIndex(void);
void func_800F82D4(s32, s32);
void func_8010A624(Actor*);
s32 event_sendToActorsOfType(s32, ActorEventId, s32);
void func_80801520_chalienkids(Actor*, s32);
extern s32 D_808021FC_chalienkids;

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/alienkids/func_80800454_chalienkids.s")
#else
// NONMATCHING: only the jump table rodata label/offset differs
void func_80800454_chalienkids(Actor* arg0)
{
    s32 v;

    func_808019C8_chalienkids(arg0);
    switch (arg0->unk70_10) {
    case 2:
        func_80801884_chalienkids(arg0);
        break;
    case 3:
        if (func_80801158_chalienkids(arg0, 0x9E5) != 0) {
            func_80102424(arg0, 9);
            _subaddieDll_entrypoint_4(arg0, 0);
        }
        break;
    case 9:
        if (_subaddiedialog_entrypoint_8(arg0, arg0->position, (s32)&D_808021FC_chalienkids, (s32)&D_80801E98_chalienkids, 2) == 0) {
            v = _plsu_entrypoint_3(arg0->unk0);
            if (v != -1) {
                if (flag_getValue(0x371) != 0) {
                    func_800F7BC8(v, 0x53, arg0->unk0);
                }
            }
        }
        break;
    case 0xB:
        if (timer_reachedZero(&arg0->unk58) != 0) {
            func_800F82D4(character_getActiveIndex(), 0);
            func_80102424(arg0, 0xE);
            _subaddiedialog_entrypoint_11(arg0->unk0, 0x1286, 6, arg0->position, 0xB7);
            func_8010A624(arg0);
        }
        break;
    case 0xC:
        if (func_80801158_chalienkids(arg0, 0x9E6) != 0) {
            func_80801520_chalienkids(arg0, 0x374);
        }
        break;
    case 0xD:
        if (func_80801158_chalienkids(arg0, 0x9E6) != 0) {
            _capod_entrypoint_14();
            _subaddieDll_entrypoint_4(arg0, 0);
            func_80102424(arg0, 0x10);
            event_sendToActorsOfType(0x45A, 0x31, arg0->unk6C_9);
        }
        break;
    case 0x10:
        func_8080184C_chalienkids(arg0, (s32)&D_80801EA8_chalienkids, 3);
        break;
    case 4:
    case 5:
    case 6:
    case 7:
    case 8:
    case 0xA:
    case 0xE:
    case 0xF:
    default:
        break;
    }
    func_808016D4_chalienkids(arg0);
    func_8080158C_chalienkids(arg0);
}
#endif

Actor* func_801084B0(s32, Actor**);
Actor* func_80108528(s32, f32[3], s32, Actor**);
Unk80132ED0* _chlifeforcespell_entrypoint_1(Actor**, f32*, s32, f32, s32);
void _gcdialogcamera_entrypoint_3(f32*, f32);
void func_80108B04(Actor*, u32);
void func_800F77E8(u32, f32[3]);
void func_800F8300(s32, s32, f32*);
void ml_translateAngleDist(f32*, f32, f32);
void func_80800DB8_chalienkids(Actor*, s32, s32);
void func_8080193C_chalienkids(Actor*);
extern Vec3f D_8080220C_chalienkids;
extern Vec3f D_80802218_chalienkids;
extern s32 D_80802224_chalienkids;

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/alienkids/func_80800648_chalienkids.s")
#else
// NONMATCHING: unoptimised (-O0) original: frame 112 vs 96, extra dead b/li after returns, bnezl vs bnez+nop, jtbl/R_ rodata labels
s32 func_80800648_chalienkids(Actor* arg0, s32 arg1, s32 arg2)
{
    u8* mem;
    Actor* child;
    f32 sp5C[3];
    Vec3f sp4C;
    Vec3f sp40;
    f32 sp34[3];

    mem = actor_getAdditionalMem(arg0, 0);
    switch (arg1) {
    case 61:
        switch (arg2) {
        case 0:
        case 1:
            child = func_801084B0(0x459, &arg0);
            *(Unk80132ED0**)(mem + 0x30) = child->unk0;
            child->unk3C = arg0->unk0;
            child->rotation[1] = 0.0f;
            if (arg2 == 1) {
                *(s32*)((u8*)child + 0x50) = 0x6B4;
            } else {
                *(s32*)((u8*)child + 0x50) = 0;
            }
            if (flag_getValue(0x376) == 0) {
                actor_disableCollision(child);
                return 1;
            }
            *(u8*)((u8*)child + 0x65) &= 0xFFFE;
            break;
        case 2:
            ml_vec3f_copy(sp5C, arg0->position);
            sp5C[1] -= 120.0f;
            *(Unk80132ED0**)(mem + 0x2C) = _chlifeforcespell_entrypoint_1(&arg0, sp5C, 0x64, 4.0f, 0x12);
            break;
        case 3:
            arg0->unk3C = func_80108528(0x466, arg0->position, 0, &arg0)->unk0;
            break;
        default:
            return 1;
        }
        break;
    case 10:
        if (arg0->unk6C_9 == 0x456) {
            sp4C = D_8080220C_chalienkids;
            func_800F77E8(character_getActiveIndex(), (f32*)&sp4C);
            func_80102424(arg0, 5);
            *(u8*)((u8*)arg0 + 0x77) &= 0xFFDF;
            _capod_entrypoint_13(arg0->unk0, 0, 0x60, 0x30);
        } else if (arg0->unk6C_9 == 0x457) {
            sp40 = D_80802218_chalienkids;
            func_800F77E8(character_getActiveIndex(), (f32*)&sp40);
            _subaddiedialog_entrypoint_11(arg0->unk0, 0x12CE, 6, arg0->position, 0xB7);
            _capod_entrypoint_13(arg0->unk0, 0, 0x5D, 0x30);
        }
        *(s32*)(mem + 0x30) = 0;
        break;
    case 24:
        ml_vec3f_copy(sp34, arg0->position);
        ml_translateAngleDist(sp34, arg0->rotation[1] + 40.0f, 150.0f);
        func_800F77E8(character_getActiveIndex(), sp34);
        func_800F8300(character_getActiveIndex(), 2, arg0->position);
        _capod_entrypoint_13(arg0->unk0, 0, 0x65, 0x30);
        func_80102424(arg0, 0xB);
        arg0->unk58 = 2.0f;
        break;
    case 46:
        func_80800DB8_chalienkids(arg0, ((s16*)&arg2)[0], ((s16*)&arg2)[1]);
        return 1;
    case 11:
        switch (arg2) {
        case 0xC:
            event_sendToActorsOfType(0x457, 0x4A, 0);
            return 4;
        case 0xF:
            event_sendToActorsOfType(0x458, 0x4A, 0);
            return 4;
        case 0x13:
            func_808014B0_chalienkids(arg0, 0x372);
            _subaddieDll_entrypoint_4(arg0, 0);
            func_80102424(arg0, 0x10);
            _capod_entrypoint_14();
            event_sendToActorsOfType(0x45A, 0x31, arg0->unk6C_9);
            return 4;
        case 0x16:
            func_808014B0_chalienkids(arg0, 0x373);
            _subaddieDll_entrypoint_4(arg0, 0);
            func_80102424(arg0, 0x10);
            _capod_entrypoint_14();
            event_sendToActorsOfType(0x45A, 0x31, arg0->unk6C_9);
            return 4;
        }
        return 2;
    case 74:
        func_80102424(arg0, 2);
        func_80103110(arg0, 1);
        _subaddieDll_entrypoint_4(arg0, 1);
        switch (arg0->unk6C_9) {
        case 0x456:
            arg0->unk58 = 4.0f;
            _capod_entrypoint_13(arg0->unk0, 0, 0xC, 0x2030);
            return 1;
        case 0x457:
            arg0->unk58 = 2.5f;
            _capod_entrypoint_14();
            _capod_entrypoint_13(arg0->unk0, 0, 0xF, 0x2030);
            return 1;
        case 0x458:
            arg0->unk58 = 2.0f;
            func_8010A63C(arg0);
            _capod_entrypoint_14();
            _capod_entrypoint_13(arg0->unk0, 0, 0x12, 0x2010);
            return 1;
        default:
            return 1;
        }
    case 75:
        func_80108B04(arg0, 2);
        _capod_entrypoint_13(arg0->unk0, 0, 0x31, 0x30);
        _subaddieDll_entrypoint_4(arg0, 1);
        arg0->unk58 = 6.0f;
        func_80102424(arg0, 7);
        return 1;
    case 76:
        *(s32*)((u8*)actor_getAdditionalMem(arg0, 0) + 0x2C) = 0;
        break;
    case 78:
        if ((u32)(*(u16*)((u8*)arg0 + 0x72)) >> 10 == 0x10) {
            _subaddieDll_entrypoint_4(arg0, 1);
            func_80102424(arg0, 0x12);
            func_80108B04(arg0, 3);
            arg0->unk58 = 1.2f;
            break;
        }
        return 1;
    case 41:
        func_8080193C_chalienkids(arg0);
        return 1;
    case 42:
        func_80801994_chalienkids(arg0);
        return 1;
    case 0x95:
        *(s32*)((u8*)actor_getAdditionalMem(arg0, 0) + 0x30) = 0;
        switch (arg0->unk6C_9) {
        case 0x456:
            if (flag_getValue(0x372) == 0) {
                if (_glcutDll_entrypoint_20() == 0) {
                    func_80108B04(arg0, 0);
                }
            }
            return 1;
        case 0x457:
            if (flag_getValue(0x373) == 0) {
                if (flag_getValue(0x6B4) == 0) {
                    if (_glcutDll_entrypoint_20() == 0) {
                        func_80108B04(arg0, 1);
                    }
                }
            }
            return 1;
        default:
            return 1;
        }
    case 82:
        _gcdialogcamera_entrypoint_3((f32*)&D_80802224_chalienkids, arg0->scale);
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
    case 25:
    case 26:
    case 27:
    case 28:
    case 29:
    case 30:
    case 31:
    case 32:
    case 33:
    case 34:
    case 35:
    case 36:
    case 37:
    case 38:
    case 39:
    case 40:
    case 43:
    case 44:
    case 45:
    case 47:
    case 48:
    case 49:
    case 50:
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
    case 64:
    case 65:
    case 66:
    case 67:
    case 68:
    case 69:
    case 70:
    case 71:
    case 72:
    case 73:
    case 77:
    case 79:
    case 80:
    case 81:
    default:
        return 0;
    }
    return 1;
}
#endif

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/alienkids/func_80800D58_chalienkids.s")

void func_80800DB8_chalienkids(Actor* arg0, s32 arg1, s32 arg2)
{
    s32 v1;
    s32 v2;

    switch (arg1) {
    case 0x1284:
        *(f32*)((u8*)arg0 + 0x24) = 200.0f;
        func_80102424(arg0, 0xF);
        _subaddieDll_entrypoint_4(arg0, 1);
        _capod_entrypoint_14();
        _capod_entrypoint_13(arg0->unk0, NULL, 0x13, 0x2010);
        break;
    case 0x1285:
        *(u16*)((u8*)arg0 + 0x6E) = (*(u16*)((u8*)arg0 + 0x6E) & 0xFE00) | 5;
        *(f32*)((u8*)arg0 + 0x24) = 200.0f;
        func_80102424(arg0, 0xF);
        _subaddieDll_entrypoint_4(arg0, 1);
        _capod_entrypoint_14();
        _capod_entrypoint_13(arg0->unk0, NULL, 0x16, 0x2010);
        break;
    case 0x1286:
        _subaddieaudioquick_entrypoint_2(arg0, arg0->position, &D_80802234_chalienkids);
        func_80102424(arg0, 0xC);
        _subaddiefade_entrypoint_5(arg0);
        arg0->unk58 = 2.0f;
        break;
    case 0x12CE:
        _capod_entrypoint_14();
        break;
    default:
        v1 = _subaddiedialog_entrypoint_9(arg0, arg1, (s32)&D_80801E60_chalienkids, 4) != 0;
        v2 = _subaddiedialog_entrypoint_9(arg0, arg1, (s32)&D_80801E80_chalienkids, 3) != 0;
        if (v1 || v2) {
            func_80102424(arg0, 0x10);
        } else if (_subaddiedialog_entrypoint_9(arg0, arg1, (s32)&D_80801EA8_chalienkids, 3)) {
            func_80102424(arg0, 0x10);
        } else if (_subaddiedialog_entrypoint_9(arg0, arg1, (s32)&D_80801E98_chalienkids, 2)) {
            func_80102424(arg0, 9);
        }
        break;
    }
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/alienkids/func_80800FA4_chalienkids.s")
#else
// NONMATCHING: register numbers only (each temp one register lower)
void func_80800FA4_chalienkids(Actor* arg0, s32 arg1, s32 arg2, s32 arg3)
{
    void* mem;
    s32 v;

    mem = actor_getAdditionalMem(arg0, 0);
    v = flag_getValue(0x372) != 0;
    if (v != 0) {
        v = flag_getValue(0x373) != 0;
        if (v != 0) {
            v = flag_getValue(0x374) != 0;
        }
    }
    if (v != 0) {
        if (_glcutDll_entrypoint_20() == 0) {
            actor_mark_delete(arg0);
            return;
        }
    }
    *(u8*)((u8*)arg0 + 0x95) |= 1;
    _subaddiemarker_entrypoint_1(arg0, 0x154, arg1, (f32*)mem, 1);
    if (_glcutDll_entrypoint_20() != 0) {
        func_8010A85C(arg0, 1);
        ml_vec3f_copy(arg0->position, (f32*)mem);
        arg0->rotation[1] = *(f32*)((u8*)mem + 0x10);
        func_80102424(arg0, 0x10);
        func_80103014(arg0);
        return;
    }
    if (flag_getValue(0x376) == 0) {
        *(u8*)((u8*)arg0 + 0x65) &= 0xFFFE;
        func_80103110(arg0, 0);
        return;
    }
    if (flag_getValue(arg2) != 0) {
        func_8010A85C(arg0, 1);
        ml_vec3f_copy(arg0->position, (f32*)mem);
        arg0->rotation[1] = *(f32*)((u8*)mem + 0x10);
        func_80102424(arg0, 0x10);
        func_80103014(arg0);
        return;
    }
    func_80102424(arg0, arg3);
}
#endif

void func_80801138_chalienkids(Actor* arg0)
{
    func_80801994_chalienkids(arg0);
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/alienkids/func_80801158_chalienkids.s")
#else
// NONMATCHING: stack slot offsets/frame layout and one mov.s scheduling only
s32 func_80801158_chalienkids(Actor* arg0, s32 arg1)
{
    void* mem;
    s32 handle;
    s32 v;
    s32 i;
    f32 vec[3];
    f32 pos2[3];
    f32 tmp[3];
    f32 pos[3];
    f32 v0f;
    f32 half;
    f32 yaw;
    f32 base;
    f32 ang;
    f32 delta;

    mem = actor_getAdditionalMem(arg0, 0);
    v = timer_reachedZero(&arg0->unk58);
    if (_subaddieskeleton_entrypoint_0(arg0, 3, vec) == 0) {
        ml_vec3f_copy(vec, arg0->position);
    }
    delta = time_getDelta();
    handle = func_800B53A4(8);
    v0f = func_80103EF4(arg0);
    yaw = func_80103EAC(arg0) * 1.25f;
    ml_vec3f_copy(pos2, vec);
    half = 0.5f * v0f;
    pos2[1] += half;
    base = func_800F12D4(arg0->unk58, 0.0f, 2.0f, v0f, half);
    tmp[0] = func_800F12D4(arg0->unk58, 0.0f, 2.0f, half, v0f);
    yaw = func_800F12D4(arg0->unk58, 0.0f, 2.0f, 0.25f * yaw, yaw);
    func_800BA3FC(handle, arg1);
    ang = 0.0f;
    for (i = 0; i < 4; i++) {
        ml_vec3f_getVecFromYaw(pos, *(f32*)((u8*)mem + 0x1C) + ang, yaw);
        ml_vec3f_sum(tmp, vec, pos);
        tmp[1] += base + 10.0f * func_80013970(*(f32*)((u8*)mem + 0x24) + ang);
        func_800BABB8(handle, tmp, pos2, 1.0f, &D_8080223C_chalienkids);
        ml_vec3f_getVecFromYaw(pos, *(f32*)((u8*)mem + 0x20) + ang, yaw);
        ml_vec3f_sum(tmp, vec, pos);
        tmp[1] += tmp[0] + 10.0f * func_80013970(*(f32*)((u8*)mem + 0x28) + ang);
        func_800BABB8(handle, tmp, pos2, 1.0f, &D_8080223C_chalienkids);
        ang += 90.0f;
    }
    base = delta * 380.0f;
    *(f32*)((u8*)mem + 0x1C) = ml_normalizeAngle_f(*(f32*)((u8*)mem + 0x1C) - base);
    *(f32*)((u8*)mem + 0x20) = ml_normalizeAngle_f(*(f32*)((u8*)mem + 0x20) + base);
    *(f32*)((u8*)mem + 0x24) = *(f32*)((u8*)mem + 0x24) + delta * 100.0f;
    *(f32*)((u8*)mem + 0x28) = *(f32*)((u8*)mem + 0x28) + delta * 150.0f;
    if (v != 0) {
        func_800FCAE0(0x1C, 0, 0x1F4);
    } else {
        func_800FCAE0(0x1C, -1, 0x1F4);
    }
    return v;
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/alienkids/func_808014B0_chalienkids.s")
#else
// NONMATCHING: register numbers only for the lbu/ori/sb on 0x77 (t7/t8 vs t8/t9)
void func_808014B0_chalienkids(Actor* arg0, s32 arg1)
{
    void* mem;

    mem = actor_getAdditionalMem(arg0, 0);
    ml_vec3f_copy(arg0->position, (f32*)mem);
    arg0->rotation[1] = *(f32*)((u8*)mem + 0x10);
    *(u8*)((u8*)arg0 + 0x77) |= 0x20;
    func_80103014(arg0);
    func_80104E78(arg0);
    flag_setValueTrue(arg1);
}
#endif

void func_80801520_chalienkids(Actor* arg0, s32 arg1)
{
    arg0->unk58 = 2.0f;
    _subaddiefade_entrypoint_2(arg0);
    _subaddieDll_entrypoint_4(arg0, 1);
    func_8010A3E8(arg0, 0.6f);
    func_80102424(arg0, 0xD);
    func_808014B0_chalienkids(arg0, arg1);
}

void func_8080158C_chalienkids(Actor* arg0)
{
    f32 sp2C[3];
    f32 sp28;
    f32 sp24;

    sp24 = func_80103EAC(arg0);
    sp28 = func_8010A40C(arg0) * sp24;
    if ((*(u16*)((u8*)arg0 + 0x64) & 1) != 0) {
        if (func_8010A698(arg0) == 0) {
            if (_subaddieskeleton_entrypoint_0(arg0, 3, sp2C) != 0) {
                func_8008FB58(sp2C, 0.5f * sp28, sp28);
            }
        }
    }
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/alienkids/func_80801628_chalienkids.s")
#else
// NONMATCHING: 1.4f literal lands in .rodata instead of the original late_rodata label; one extra b after the func_80106790 call
void func_80801628_chalienkids(Actor* arg0)
{
    void* mem;
    s32 sp20;
    Actor* child;

    if (arg0->unk7C_12) {
        mem = actor_getAdditionalMem(arg0, 0);
        sp20 = 0;
        child = NULL;
        if (*(s32*)((u8*)mem + 0x30) != 0) {
            child = func_80106790(*(Unk80132ED0**)((u8*)mem + 0x30));
        }
        if (child != NULL) {
            sp20 = func_8010A654(child, 0);
        }
        _chbadshad_entrypoint_2(arg0, 3, arg0->scale * 1.4f, 0);
        if (child != NULL) {
            func_8010A654(child, sp20);
        }
    }
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/alienkids/func_808016D4_chalienkids.s")
#else
// NONMATCHING: register numbers, stack slot and load order in case 0x15 only
void func_808016D4_chalienkids(Actor* arg0)
{
    s32 flag;
    f32 delta;

    switch (arg0->unk70_10) {
    case 0x12:
        if (timer_reachedZero(&arg0->unk58)) {
            func_80102424(arg0, 0x13);
        }
        break;
    case 0x13:
        if (func_80101DDC(arg0)) {
            func_80102424(arg0, 0x14);
            arg0->unk58 = func_80800D68_chalienkids[arg0->unk6C_9];
        }
        break;
    case 0x14:
        if (timer_reachedZero(&arg0->unk58)) {
            func_80102424(arg0, 0x15);
            *(f32*)((u8*)arg0 + 0x34) = 50.0f;
            arg0->unk58 = 4.0f;
            *(f32*)((u8*)arg0 + 0x28) = 0.5f;
        }
        break;
    case 0x15:
        flag = timer_reachedZero(&arg0->unk58);
        delta = time_getDelta();
        *(f32*)((u8*)arg0 + 0x34) += delta * 100.0f;
        delta = time_getDelta();
        *(f32*)((u8*)arg0 + 0x8) += delta * *(f32*)((u8*)arg0 + 0x34);
        if (timer_reachedZero((f32*)((u8*)arg0 + 0x28))) {
            _subaddieaudioquick_entrypoint_2(arg0, arg0->position, &D_80802260_chalienkids);
        }
        if (flag != 0) {
            func_8010114C(arg0->unk3C, 0x4F, 0);
            actor_mark_delete(arg0);
        }
        break;
    }
}
#endif

void func_8080184C_chalienkids(Actor* arg0, s32 arg1, s32 arg2)
{
    _subaddiedialog_entrypoint_8(arg0, arg0->position, (s32)&D_8080226C_chalienkids, arg1, arg2);
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/alienkids/func_80801884_chalienkids.s")
#else
// NONMATCHING: register numbers only (byte RMW on 0x65, child pointer)
void func_80801884_chalienkids(Actor* arg0)
{
    void* mem;
    s32 p;
    Actor* child;

    if (timer_reachedZero(&arg0->unk58)) {
        mem = actor_getAdditionalMem(arg0, 0);
        func_80102424(arg0, 3);
        _subaddieaudioquick_entrypoint_2(arg0, arg0->position, &D_8080227C_chalienkids);
        *(u8*)((u8*)arg0 + 0x65) |= 1;
        arg0->unk58 = 2.0f;
        _subaddiefade_entrypoint_2(arg0);
        func_8010A800(arg0, 0);
        p = *(s32*)((u8*)mem + 0x30);
        if (p != 0) {
            child = func_80106790((Unk80132ED0*)p);
            *(u8*)((u8*)child + 0x65) &= 0xFFFE;
            actor_enableCollision(child);
        }
    }
}
#endif

void func_8080193C_chalienkids(Actor* arg0)
{
    s32 temp;

    if (actor_getAdditionalMem(arg0, 1) == 0) {
        temp = _suexpression_entrypoint_7(arg0, 1, 0xB7);
        _suexpression_entrypoint_12((void*)temp, 60.0f, 15.0f);
        _suexpression_entrypoint_17(temp, 1000);
    }
}

void func_80801994_chalienkids(Actor* arg0) 
{
    if (actor_getAdditionalMem(arg0,1) != 0)
    {
        _suexpression_entrypoint_8(arg0, 1);
    }
}
s32 func_801022E4(Actor*);
void _suexpression_entrypoint_10(u32*, Unk80132ED0*, u32);
void _suexpression_entrypoint_18(s32, s32);

void func_808019C8_chalienkids(Actor* arg0)
{
    void* mem;

    if ((*(u16*)((u8*)arg0 + 0x64) & 1) != 0) {
        mem = actor_getAdditionalMem(arg0, 1);
        if (mem != 0) {
            switch (func_801022E4(arg0)) {
            default:
            case 0x327:
            case 0x328:
            case 0x32A:
            case 0x32B:
            case 0x32D:
                _suexpression_entrypoint_18((s32)mem, 1);
            case 0x325:
            case 0x326:
            case 0x329:
            case 0x32C:
            case 0x32E:
                _suexpression_entrypoint_10((u32*)mem, *(Unk80132ED0**)arg0, 0);
                break;
            }
        }
    }
}

void func_80801A50_chalienkids(Actor* arg0)
{
    func_80109F08(arg0, 0x44);
    *(u8 *)((u8 *)arg0 + 0x7A) = (*(u8 *)((u8 *)arg0 + 0x7A) & 0xFF3F) | 0x80;
}

void func_80801A88_chalienkids(Actor* arg0)
{
    f32 sp24[3];

    if (arg0->unk70_10 == 2) {
        if (_subaddieDll_entrypoint_6(arg0, 0xA) != 0) {
            actor_disableCollision(arg0);
            ml_vec3f_copy(sp24, arg0->position);
            sp24[1] -= 100.0f;
            _chexploder_entrypoint_3(arg0, sp24, 0);
        }
    }
}

void func_80801B08_chalienkids(Actor* arg0, void* arg1)
{
    func_800DF744(3, 1);
    func_80101870(arg0, arg1);
}

s32 _subaddieDll_entrypoint_5(Actor*, s32);
void func_80101FDC(Actor*, u32);
void func_80801BC4_chalienkids(Actor*);

s32 func_80801B40_chalienkids(Actor* arg0, s32 arg1, s32 arg2)
{
    switch (arg1) {
    case 0x40:
        if (_subaddieDll_entrypoint_5(arg0, *(s32*)&arg2) != 0) {
            func_80103110(arg0, 1);
            func_80101FDC(arg0, 2);
        }
        break;
    case 0x90:
        func_80801BC4_chalienkids(arg0);
        break;
    default:
        return 0;
    }
    return 0;
}

void func_80801BC4_chalienkids(Actor* arg0)
{
    s32 flag;

    _chexploder_entrypoint_9(func_80106790(func_80101080()), 3, 2);
    func_8010114C(arg0->unk3C, 0xA, 0);
    _subaddieaudioquick_entrypoint_2(arg0, arg0->position, &D_80802284_chalienkids);
    flag = *(s32*)((u8*)arg0 + 0x50);
    if (flag != 0) {
        flag_setValueTrue(flag);
    }
    actor_mark_delete(arg0);
}
