#include "common.h"
#include "ca/pod.h"
#include "su/baddielink.h"
#include "su/baddieaudioloop.h"
#include "su/baddieaudioquick.h"
#include "su/baddiedialog.h"

void func_80018820(s32, f32, f32);

void func_808041C4_chweldarboss(Actor*, s32);
void _subaddielink_entrypoint_3(void*);
s32 func_800C8A98(void);
void func_800C8FE0(s32, s32);

typedef struct {
    /* 0x00 */ u8 pad0[0x8];
    /* 0x08 */ f32 unk8;
    /* 0x0C */ s32 unkC;
    /* 0x10 */ u8 pad10[0x20];
    /* 0x30 */ s32 unk30;
    /* 0x34 */ u8 pad34[0x2C];
    /* 0x60 */ u8 unk60;
    /* 0x61 */ u8 unk61;
    /* 0x62 */ u8 unk62;
    /* 0x63 */ u8 unk63;
    /* 0x64 */ u8 unk64;
    /* 0x65 */ u8 unk65;
    /* 0x66 */ u8 unk66;
    /* 0x67 */ u8 unk67;
    /* 0x68 */ u8 pad68[0x6];
    /* 0x6E */ u8 unk6E;
    /* 0x6F */ u8 unk6F;
    /* 0x70 */ u8 unk70;
    /* 0x71 */ u8 pad71;
    /* 0x72 */ s16 unk72;
    /* 0x74 */ s16 unk74;
    /* 0x76 */ s16 unk76;
    /* 0x78 */ s16 unk78;
    /* 0x7A */ u8 unk7A;
    /* 0x7B */ u8 unk7B;
    /* 0x7C */ u8 pad7C[0x1];
    /* 0x7D */ u8 unk7D;
    /* 0x7E */ u8 unk7E;
    /* 0x7F */ u8 unk7F;
    /* 0x80 */ f32 unk80;
    /* 0x84 */ s32 unk84;
    /* 0x88 */ u8 unk88;
    /* 0x89 */ u8 pad89[0x1F];
    /* 0xA8 */ f32 unkA8;
    /* 0xAC */ s16 unkAC;
    /* 0xAE */ u8 padAE[0x1];
    /* 0xAF */ u8 unkAF;
    /* 0xB0 */ u8 unkB0;
    /* 0xB1 */ u8 unkB1;
    /* 0xB2 */ u8 unkB2;
    /* 0xB3 */ u8 padB3;
    /* 0xB4 */ f32 unkB4;
} WeldarbossMem;

void* actor_getAdditionalMem(Actor*, u32);
void func_800F4B20(s32);
s32 func_8010D290(s32);
u32 character_getActiveIndex(void);
void func_800D2498(s32, s32, s32);

/* prototypes needed by this file's decompiled functions */
void _chbadshad_entrypoint_1(Actor*, f32*, f32);
void func_80102B2C(Actor*, f32);
void func_800F4EC8(s32, f32*, f32, f32, f32);
s32 func_800F682C(s32);
s32 func_800F6AA4(s32);
void _sudeflect_entrypoint_1(f32*, f32, f32, f32, s32);
void _mlwave_entrypoint_0(void*, f32, f32);
void _mlwave_entrypoint_7(void*, f32);
s32 func_80803B48_chweldarboss(s32);
void func_80802F14_chweldarboss(Actor*, s32);
void func_80802E80_chweldarboss(Actor*);
void func_80801AA0_chweldarboss(Actor*, s32);
void func_80803CF0_chweldarboss(Actor*, s32, u32);
extern s32 D_80804A4C_chweldarboss[];
extern s32 D_80804A64_chweldarboss[];
extern s32 D_80804A7C_chweldarboss[];
void func_800F8294(s32, f32*);
s32 func_80101E14(Actor*, f32);
void func_800F7CF4(s32, s32, f32*);
void func_800F8150(s32, s32);
extern s32 D_80804AA4_chweldarboss;
void ml_vec3f_getVecFromYaw(f32[3], f32, f32);
s32 func_800BBCB8(f32[3], f32[3], f32, s32, s32*);
s32 _subaddieaudioloop_entrypoint_7(s32, f32*, s32, s32*, s32);
extern s32 D_808049B4_chweldarboss;
extern s32 D_808049DC_chweldarboss;
s32 func_800F6590(s32);
f32 ml_vec3f_distance(f32*, f32*);
void character_getCoords(s32, f32[3]);
void func_800F5D9C(s32, f32*);
f32 func_800F1DF4(f32[3], f32[3]);
void func_800F8418(s32, f32*);
s32 func_80803DD8_chweldarboss(Actor*);
s32 func_800F0008(f32*, f32, f32*, f32);
u8 func_800D731C(u16);
void func_800DBE60(u8, s32, s32);
void func_800DF744(s32, s32);
void _subaddieDll_entrypoint_7(Actor*, s32);
s32 _subaddieskeleton_entrypoint_2(Unk80132ED0*, s32, f32*);
void func_800F18FC(f32*, f32*, f32*);
extern s32 D_808049FC_chweldarboss;
extern s32 D_80804A10_chweldarboss;
extern s32 D_80804A94_chweldarboss;

s32 _glcutDll_entrypoint_19(u32);
s32 _glcutDll_entrypoint_20(void);
void actor_mark_delete(Actor*);
void _chintrotext_entrypoint_2(s32);
s32 _subaddiemarker_entrypoint_1(Actor*, s32, s32, f32*, s32);
f32 func_80102D78(Actor*, f32*);
void func_80108B04(Actor*, u32);
void func_80109EEC(Actor*, s32);
void _plcamera_entrypoint_8(s32);
s32 func_800D395C(void);
void func_80802214_chweldarboss(Actor*, s32, s32);
void func_80803D64_chweldarboss(Actor*);
void func_808036C8_chweldarboss(Actor*);
s32 func_808033D8_chweldarboss(Actor*);
Actor* _subaddiefind_entrypoint_2(s32, s32*);
Actor* _subaddiefind_entrypoint_3(s32, s32*);
void _gcfrontend_entrypoint_9(s32);
void _gcfrontend_entrypoint_10();
void _gcfrontend_entrypoint_11();
u32 func_800FDC28(u32);
void func_800BF744(s32, s32);
void flag_setValueTrue(GameFlag);
void func_80801F30_chweldarboss(Actor*, s32, s32);
s32 func_80802100_chweldarboss(Actor*, s32);
void func_80803080_chweldarboss(Actor*, s32);
s32 func_80803184_chweldarboss(Actor*, s32);
s32 func_8080227C_chweldarboss(Actor*, s32);
void func_8080373C_chweldarboss(Actor*);
void func_80803378_chweldarboss(Actor*);
void func_8080340C_chweldarboss(Actor*);
void func_80803460_chweldarboss(Actor*);
void func_80102424(Actor*, s32);
void _chintrotext_entrypoint_1(s32, s32, s32, s32);
void func_800F82D4(s32, s32);
void func_800F4FC4(void);
void _subaddieaudioquick_entrypoint_2(Actor*, f32*, s32*);
extern s32 D_808048F8_chweldarboss;
s32 _sueggmisc_entrypoint_0(void*);
void _chexploder_entrypoint_8(Actor*, f32, f32);
typedef struct {
    f32 v[3];
} Weldar3f;
extern Weldar3f D_808048EC_chweldarboss;
void func_80802ABC_chweldarboss(Actor*, f32);
extern s32 D_80804928_chweldarboss;
extern u32 D_80804980_chweldarboss;
extern u32 D_80804970_chweldarboss;
extern u32 D_80804990_chweldarboss;
extern u32 D_80804918_chweldarboss;
extern u32 D_808049A4_chweldarboss;
s32 func_801022E4(Actor*);
s32 func_80102320(Actor*, f32, f32);
s32 func_8001210C(s32);
void func_800187B4(s32, f32, f32, f32);
void func_800E1378(s32);
void func_800E13F0(s32, f32);
void func_800E1410(s32, f32, f32);
s32 func_800E1540(s32);
void _chexploder_entrypoint_5(Actor*, s32, f32*, f32, f32, s32);
s32 _subaddieaudioquick_entrypoint_3(Actor*, f32*, u32*, f32);

extern ActorData D_808047C4_chweldarboss;
ActorData* chweldarboss_entrypoint_0()
{
    return &D_808047C4_chweldarboss;
}
extern ActorData D_8080480C_chweldarboss;
ActorData* chweldarboss_entrypoint_1()
{
    return &D_8080480C_chweldarboss;
}
#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/weldarboss/func_80800018_chweldarboss.s")
#else
// NONMATCHING: frame 56 vs 64 (idx at sp+48 vs sp+56); the six byte stores at mem+0x68..0x6D use a base register and a different store order
void func_80800018_chweldarboss(Actor* arg0)
{
    WeldarbossMem* mem;
    s32 idx;

    mem = actor_getAdditionalMem(arg0, 0);
    if (_glcutDll_entrypoint_19(0x8A) != 0) {
        actor_mark_delete(arg0);
        return;
    }
    if (_glcutDll_entrypoint_20() == 0) {
        if (flag_getValue(0x18C) != 0) {
            _chintrotext_entrypoint_2(1);
            actor_mark_delete(arg0);
            return;
        }
        if (flag_getValue(0x174) != 0) {
            idx = character_getActiveIndex();
            if (func_800F6438(idx) != 0) {
                if (character_includedInTransformMask(idx, 1) == 0) {
                    actor_mark_delete(arg0);
                    return;
                }
            }
        }
    }
    _subaddiemarker_entrypoint_1(arg0, 0x154, 0x32, (f32*)mem, 1);
    _subaddiemarker_entrypoint_1(arg0, 0x154, 0x33, (f32*)((u8*)mem + 0x18), 1);
    arg0->rotation[1] = func_80102D78(arg0, (f32*)mem);
    ml_vec3f_copy((f32*)((u8*)mem + 0x38), arg0->position);
    _subaddielink_entrypoint_0((s32*)((u8*)mem + 0x30));
    func_80108B04(arg0, 0);
    func_80109EEC(arg0, 0x40);
    *(s16*)((u8*)mem + 0xAC) = 1;
    func_800BF744(3, 0);
    *(u8*)((u8*)mem + 0x68) = 1;
    *(u8*)((u8*)mem + 0x69) = 1;
    *(u8*)((u8*)mem + 0x6B) = 1;
    *(u8*)((u8*)mem + 0x6C) = 1;
    *(u8*)((u8*)mem + 0x6D) = 1;
    *(u8*)((u8*)mem + 0x6A) = 1;
    *(u8*)((u8*)mem + 0x6F) = 6;
    *(s16*)((u8*)mem + 0x76) = -1;
    *(s16*)((u8*)mem + 0x78) = -1;
    *(f32*)((u8*)mem + 0xB4) = 0.25f;
    idx = character_getActiveIndex();
    if (_glcutDll_entrypoint_20() != 0) {
        ml_vec3f_copy(arg0->position, (f32*)mem);
        func_80102424(arg0, 0x33);
        *(u8*)((u8*)arg0 + 0x7B) = (*(u8*)((u8*)arg0 + 0x7B) & 0xFF3F) | 0x40;
        return;
    }
    if (flag_getValue(0x174) != 0) {
        ml_vec3f_copy(arg0->position, (f32*)mem);
        func_800F608C(idx, 1);
        func_800F8294(idx, (f32*)((u8*)mem + 0x18));
        func_800F497C(idx);
        _plcamera_entrypoint_8(idx);
        func_80801AA0_chweldarboss(arg0, 6);
        func_80802214_chweldarboss(arg0, 0x1356, 0xF);
        func_80803CF0_chweldarboss(arg0, 0x11, 0x30);
        *(u8*)((u8*)mem + 0x61) = 1;
        *(u8*)((u8*)arg0 + 0x7B) = (*(u8*)((u8*)arg0 + 0x7B) & 0xFF3F) | 0x40;
        return;
    }
    if (func_800D395C() != 0) {
        func_80801AA0_chweldarboss(arg0, 2);
        return;
    }
    _chintrotext_entrypoint_2(1);
    *(u8*)((u8*)arg0 + 0x65) &= ~1;
}
#endif

void func_808002BC_chweldarboss(Actor* arg0)
{
    WeldarbossMem* mem;

    mem = actor_getAdditionalMem(arg0, 0);
    mem->unkB0 = _subaddieaudioloop_entrypoint_3(mem->unkB0);
    mem->unkB1 = _subaddieaudioloop_entrypoint_3(mem->unkB1);
    mem->unkB2 = _subaddieaudioloop_entrypoint_3(mem->unkB2);
}

s32 func_80102CF4(Actor*, f32);
f32 ml_vec2f_magnitude_sq(f32*);
f32 func_80802C9C_chweldarboss(Actor*, s32);
void func_80802D2C_chweldarboss(Actor*, s32, s32);
void func_80802FE4_chweldarboss(Actor*, s32);
void func_80803624_chweldarboss(Actor*);
void func_80803528_chweldarboss(Actor*, s32);
void func_808035D0_chweldarboss(Actor*);
void func_80802B1C_chweldarboss(Actor*);
void func_808032A8_chweldarboss(Actor*);
void func_808023F8_chweldarboss(Actor*);
void func_8080247C_chweldarboss(Actor*);
void func_808026BC_chweldarboss(Actor*);
void func_80803770_chweldarboss(Actor*);
void func_80803C18_chweldarboss(Actor*);
void func_808034A0_chweldarboss(Actor*);
void func_8080367C_chweldarboss(Actor*);
u32 func_80803D98_chweldarboss(Actor*);
s32 _subaddiefind_entrypoint_9(s32);
void _chbaddiesetup_entrypoint_5(s32, s32, s32, s32, s32, s32);
void _chbaddiesetup_entrypoint_10(void);
extern f32 B_80804AE0_chweldarboss[3];
extern s32 D_80804854_chweldarboss;
extern s32 D_80804864_chweldarboss;
extern s32 D_80804874_chweldarboss;
extern s32 D_80804880_chweldarboss;
extern s32 D_808048B4_chweldarboss;
extern u32 D_808047B8_chweldarboss;

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/weldarboss/func_8080030C_chweldarboss.s")
#else
// NONMATCHING: stack slots of spilled locals, instruction scheduling and delay-slot fill, .rodata vs R_ float labels, jump-table label
void func_8080030C_chweldarboss(Actor* actor)
{
    WeldarbossMem* mem;
    s32 flag;
    f32 sp84[3];
    f32* pos;
    f32 sp40[3];

    mem = actor_getAdditionalMem(actor, 0);
    flag = 0;
    mem->unk78 = func_80803D98_chweldarboss(actor);
    func_8080367C_chweldarboss(actor);
    character_getCoords(mem->unk78, sp84);
    pos = actor->position;
    switch (actor->unk70_10) {
        case 1:
            if (func_8010CA74(pos, 0x1B58) != 0) {
                if (func_80803B48_chweldarboss(character_getActiveIndex()) != 0) {
                    if (character_includedInTransformMask(character_getActiveIndex(), 1) != 0) {
                        func_80801AA0_chweldarboss(actor, 2);
                    }
                }
            }
            break;
        case 2:
            if (mem->unk70 == 0) {
                mem->unk70 = 1;
                event_sendToActorsOfType(0x431, 8, 0);
            }
            break;
        case 3: {
            f32 t;
            t = func_80802C9C_chweldarboss(actor, 0) * 500.0f;
            ml_translateAngleDist(pos, actor->rotation[1], time_getDelta() * t);
            if (timer_reachedZero(&mem->unkB4) != 0) {
                func_80802214_chweldarboss(actor, 0x1366, 0x44);
            }
            if (func_800F0064(pos, 200.0f, (f32*)mem) != 0) {
                func_80801AA0_chweldarboss(actor, 4);
            }
            break;
        }
        case 4:
            if (func_80101DDC(actor) != 0) {
                func_80801AA0_chweldarboss(actor, 5);
            }
            break;
        case 5:
            if (flag_getValue(0x6AD) == 0) {
                func_80802214_chweldarboss(actor, 0x1355, 6);
                func_80801AA0_chweldarboss(actor, 6);
            }
            break;
        case 7: {
            s32 hit;
            f32 dt;
            f32 spd;
            f32 turn;
            hit = func_800F0064(pos, 200.0f, B_80804AE0_chweldarboss);
            func_80802F14_chweldarboss(actor, 0);
            if (hit == 0) {
                dt = time_getDelta();
                spd = func_80802C9C_chweldarboss(actor, 1) * 700.0f;
                turn = func_80802C9C_chweldarboss(actor, 2) * 100.0f;
                actor->unk54 = func_80102D78(actor, B_80804AE0_chweldarboss);
                func_80102B2C(actor, turn * dt);
                ml_translateAngleDist(pos, actor->rotation[1], spd * dt);
            } else if (func_80101E14(actor, 0.999f) != 0) {
                func_80801AA0_chweldarboss(actor, 8);
                mem->unk63 = func_808033D8_chweldarboss(actor);
            }
            break;
        }
        case 8: {
            f32 dt;
            f32 turn;
            dt = time_getDelta();
            turn = func_80802C9C_chweldarboss(actor, 2) * 100.0f;
            actor->unk54 = func_8010CD50(actor, mem->unk78);
            func_80102B2C(actor, turn * dt);
            func_80802F14_chweldarboss(actor, 0);
            if (func_80102CF4(actor, 10.0f) != 0) {
                if (func_80101E14(actor, 0.999f) != 0) {
                    func_80801AA0_chweldarboss(actor, 9);
                }
            }
            break;
        }
        case 9:
            func_80802F14_chweldarboss(actor, 0);
            if (func_80101E14(actor, 0.3f) != 0) {
                func_80108B04(actor, 1);
            }
            if (func_80101DDC(actor) != 0) {
                mem->unk63 = mem->unk63 - 1;
                if (mem->unk63 == 0) {
                    func_80801AA0_chweldarboss(actor, 0xA);
                } else {
                    func_80801AA0_chweldarboss(actor, 8);
                }
            }
            break;
        case 10:
            func_80802E80_chweldarboss(actor);
            if (func_80101DDC(actor) != 0) {
                func_80801AA0_chweldarboss(actor, 0xB);
            }
            break;
        case 11:
            func_80802D2C_chweldarboss(actor, 0x10, 0xC);
            break;
        case 12:
            func_80802FE4_chweldarboss(actor, 0xD);
            break;
        case 13:
            func_80802F14_chweldarboss(actor, 0);
            if (func_80101DDC(actor) != 0) {
                func_80801AA0_chweldarboss(actor, 8);
                mem->unk63 = func_808033D8_chweldarboss(actor);
            }
            break;
        case 14:
            if (func_80101DDC(actor) != 0) {
                if (*((u8*)mem + 0x7C) == 0) {
                    *((u8*)mem + 0x7C) = 1;
                    func_80803CF0_chweldarboss(actor, 0x22, 0x30);
                    func_80802214_chweldarboss(actor, 0x1359, 6);
                    func_80801AA0_chweldarboss(actor, 0xF);
                } else {
                    func_80803D64_chweldarboss(actor);
                    func_80801AA0_chweldarboss(actor, 0x12);
                    mem->unk63 = 3;
                }
            }
            break;
        case 16:
            func_808032A8_chweldarboss(actor);
            if (func_80101DDC(actor) != 0) {
                func_80801AA0_chweldarboss(actor, 0x11);
            }
            break;
        case 17:
            if (timer_reachedZero(&actor->unk58) != 0) {
                func_800F82D4(mem->unk76, 0);
                func_80803D64_chweldarboss(actor);
                func_80801AA0_chweldarboss(actor, 8);
                mem->unk63 = func_808033D8_chweldarboss(actor);
                mem->unk76 = -1;
            }
            break;
        case 18: {
            f32 dt;
            f32 turn;
            dt = time_getDelta();
            turn = func_80802C9C_chweldarboss(actor, 2) * 100.0f;
            actor->unk54 = func_8010CD50(actor, mem->unk78);
            func_80102B2C(actor, turn * dt);
            func_80802F14_chweldarboss(actor, 0);
            if (func_80102CF4(actor, 10.0f) != 0) {
                if (func_80101E14(actor, 0.999f) != 0) {
                    func_80801AA0_chweldarboss(actor, 0x13);
                }
            }
            break;
        }
        case 19:
            if (func_80101E14(actor, 0.3f) != 0) {
                _subaddieaudioquick_entrypoint_2(actor, (f32*)((u8*)mem + 0x44), &D_80804854_chweldarboss);
                func_80108B04(actor, 2);
                mem->unk63 = mem->unk63 - 1;
            }
            func_80802F14_chweldarboss(actor, 0);
            if (func_80101DDC(actor) != 0) {
                if (mem->unk63 == 0) {
                    func_80801AA0_chweldarboss(actor, 0x14);
                } else {
                    func_80801AA0_chweldarboss(actor, 0x12);
                }
            }
            break;
        case 20: {
            s32 a;
            s32 b;
            s32 sum;
            a = _subaddiefind_entrypoint_9(0x43F);
            b = _subaddiefind_entrypoint_9(0x43E);
            sum = _subaddiefind_entrypoint_9(0x440) + b + a;
            func_80802F14_chweldarboss(actor, 0);
            if (sum == 0) {
                func_80801AA0_chweldarboss(actor, 0x15);
            }
            break;
        }
        case 21:
            func_80802E80_chweldarboss(actor);
            if (func_80101DDC(actor) != 0) {
                func_80801AA0_chweldarboss(actor, 0x16);
            }
            break;
        case 22:
            func_80802D2C_chweldarboss(actor, 0x1A, 0x17);
            break;
        case 23:
            func_80802FE4_chweldarboss(actor, 0x18);
            break;
        case 24:
            func_80802F14_chweldarboss(actor, 0);
            if (func_80101DDC(actor) != 0) {
                func_80801AA0_chweldarboss(actor, 0x12);
                mem->unk63 = 3;
            }
            break;
        case 25:
            if (func_80101DDC(actor) != 0) {
                func_80801AA0_chweldarboss(actor, 0x1C);
            }
            break;
        case 26:
            func_808032A8_chweldarboss(actor);
            if (func_80101DDC(actor) != 0) {
                func_80801AA0_chweldarboss(actor, 0x1B);
            }
            break;
        case 27:
            if (timer_reachedZero(&actor->unk58) != 0) {
                func_800F82D4(mem->unk76, 0);
                func_80803D64_chweldarboss(actor);
                func_80801AA0_chweldarboss(actor, 0x12);
                mem->unk63 = 3;
                mem->unk76 = -1;
            }
            break;
        case 28:
            func_80802F14_chweldarboss(actor, 0);
            _subaddieaudioquick_entrypoint_3(actor, pos, &D_808047B8_chweldarboss, 0.15f);
            if (func_80101E14(actor, 0.85f) != 0) {
                func_80801AA0_chweldarboss(actor, 0x1D);
                *(f32*)((u8*)mem + 0x5C) = 3000.0f;
            }
            break;
        case 29: {
            f32 ang;
            *(f32*)((u8*)mem + 0x5C) = *(f32*)((u8*)mem + 0x5C) - (time_getDelta() * 1000.0f);
            actor->position[1] = actor->position[1] + (time_getDelta() * *(f32*)((u8*)mem + 0x5C));
            if ((mem->unk74 == 0) && (2750.0f < actor->position[1])) {
                if (360000.0f < ml_vec2f_magnitude_sq(sp84)) {
                    ang = func_800F1DF4(sp84, B_80804AE0_chweldarboss);
                    actor->position[0] = sp84[0];
                    actor->position[2] = sp84[2];
                    ml_translateAngleDist(pos, ang, 600.0f);
                }
                mem->unk74 = 1;
                func_80803D64_chweldarboss(actor);
            }
            if (mem->unk74 != 0) {
                if (2500.0f < func_800EFC7C(sp84, pos)) {
                    ang = func_80102D78(actor, sp84);
                    ml_translateAngleDist(pos, ang, time_getDelta() * 600.0f);
                }
            }
            if (*(f32*)((u8*)mem + 0x5C) < 0.0f) {
                func_80801AA0_chweldarboss(actor, 0x1E);
                actor_disableCollision(actor);
            }
            break;
        }
        case 30: {
            f32 ang;
            *(f32*)((u8*)mem + 0x5C) = *(f32*)((u8*)mem + 0x5C) - (time_getDelta() * 1000.0f);
            actor->position[1] = actor->position[1] + (time_getDelta() * *(f32*)((u8*)mem + 0x5C));
            if (1500.0f < actor->position[1]) {
                if (2500.0f < func_800EFC7C(sp84, pos)) {
                    ang = func_80102D78(actor, sp84);
                    ml_translateAngleDist(pos, ang, time_getDelta() * 600.0f);
                }
            }
            func_80803528_chweldarboss(actor, (s32)sp84);
            if (actor->position[1] < 0.0f) {
                actor->position[1] = 0.0f;
                func_80802B1C_chweldarboss(actor);
                func_808035D0_chweldarboss(actor);
                func_80801AA0_chweldarboss(actor, 0x1F);
                actor_enableCollision(actor);
            }
            break;
        }
        case 31:
            if (func_80101DDC(actor) != 0) {
                func_80801AA0_chweldarboss(actor, 0x20);
                actor->unk58 = 10.0f;
            }
            break;
        case 32: {
            f32 dt;
            f32 spd;
            f32 turn;
            dt = time_getDelta();
            spd = func_80802C9C_chweldarboss(actor, 1) * 1400.0f;
            turn = func_80802C9C_chweldarboss(actor, 2) * 160.0f;
            actor->unk54 = func_8010CD50(actor, mem->unk78);
            func_80102B2C(actor, turn * dt);
            ml_translateAngleDist(pos, actor->rotation[1], spd * dt);
            actor->position[0] = ml_clamp_f(actor->position[0], -2000.0f, 2000.0f);
            actor->position[2] = ml_clamp_f(actor->position[2], -2000.0f, 2000.0f);
            flag = 1;
            func_80802F14_chweldarboss(actor, 0);
            if (timer_reachedZero_dupe(&actor->unk58) != 0) {
                func_80801AA0_chweldarboss(actor, 0x21);
            }
            break;
        }
        case 33:
            _subaddieaudioquick_entrypoint_3(actor, pos, &D_808047B8_chweldarboss, 0.15f);
            func_80802F14_chweldarboss(actor, 0);
            if (func_80101E14(actor, 0.85f) != 0) {
                func_80801AA0_chweldarboss(actor, 0x22);
                *(f32*)((u8*)mem + 0x5C) = 3000.0f;
            }
            break;
        case 34: {
            f32 ang;
            *(f32*)((u8*)mem + 0x5C) = *(f32*)((u8*)mem + 0x5C) - (time_getDelta() * 1000.0f);
            actor->position[1] = actor->position[1] + (time_getDelta() * *(f32*)((u8*)mem + 0x5C));
            if (2500.0f < func_800EFC7C(B_80804AE0_chweldarboss, pos)) {
                ang = func_80102D78(actor, B_80804AE0_chweldarboss);
                ml_translateAngleDist(pos, ang, time_getDelta() * 600.0f);
            }
            if (*(f32*)((u8*)mem + 0x5C) < 0.0f) {
                func_80801AA0_chweldarboss(actor, 0x23);
                actor_disableCollision(actor);
            }
            break;
        }
        case 35: {
            f32 ang;
            *(f32*)((u8*)mem + 0x5C) = *(f32*)((u8*)mem + 0x5C) - (time_getDelta() * 1000.0f);
            actor->position[1] = actor->position[1] + (time_getDelta() * *(f32*)((u8*)mem + 0x5C));
            if ((mem->unk74 == 0) && (actor->position[1] < 3000.0f)) {
                _subaddieaudioquick_entrypoint_2(actor, (f32*)((u8*)mem + 0x44), &D_80804864_chweldarboss);
                mem->unk74 = 1;
                func_80803CF0_chweldarboss(actor, 0x3C, 0x30);
            }
            if (1500.0f < actor->position[1]) {
                if (2500.0f < func_800EFC7C(B_80804AE0_chweldarboss, pos)) {
                    ang = func_80102D78(actor, B_80804AE0_chweldarboss);
                    ml_translateAngleDist(pos, ang, time_getDelta() * 600.0f);
                }
            }
            func_80803528_chweldarboss(actor, (s32)sp84);
            if (actor->position[1] < 0.0f) {
                actor->position[1] = 0.0f;
                func_80802B1C_chweldarboss(actor);
                func_808035D0_chweldarboss(actor);
                func_80801AA0_chweldarboss(actor, 0x24);
                actor_enableCollision(actor);
            }
            break;
        }
        case 36:
            if (func_80101DDC(actor) != 0) {
                func_80803D64_chweldarboss(actor);
                func_80801AA0_chweldarboss(actor, 0x25);
            }
            break;
        case 37:
            func_80802E80_chweldarboss(actor);
            if (func_80101DDC(actor) != 0) {
                func_80801AA0_chweldarboss(actor, 0x26);
            }
            break;
        case 38:
            func_80802D2C_chweldarboss(actor, 0x2A, 0x27);
            break;
        case 39:
            func_80802FE4_chweldarboss(actor, 0x28);
            break;
        case 40:
            func_80802F14_chweldarboss(actor, 0);
            if (func_80101DDC(actor) != 0) {
                func_80801AA0_chweldarboss(actor, 0x1C);
            }
            break;
        case 41:
            if (func_80101DDC(actor) != 0) {
                if (mem->unk62 == 0) {
                    func_80801AA0_chweldarboss(actor, 0x2C);
                } else {
                    mem->unk67 = 1;
                    func_80801AA0_chweldarboss(actor, 0x2D);
                }
            }
            break;
        case 42:
            func_808032A8_chweldarboss(actor);
            if (func_80101DDC(actor) != 0) {
                func_80801AA0_chweldarboss(actor, 0x2B);
            }
            break;
        case 43:
            if (timer_reachedZero(&actor->unk58) != 0) {
                func_800F82D4(mem->unk76, 0);
                func_80801AA0_chweldarboss(actor, 0x1C);
                mem->unk76 = -1;
            }
            break;
        case 45:
            func_80803624_chweldarboss(actor);
            break;
        case 46:
            if (timer_reachedZero(&actor->unk58) != 0) {
                ml_vec3f_copy(sp40, pos);
                sp40[1] = sp40[1] + 300.0f;
                mem->unk6E = 0;
                _chbaddiesetup_entrypoint_5((s32)_chbaddiesetup_entrypoint_10, 5, *(s32*)&sp40[0], *(s32*)&sp40[1], *(s32*)&sp40[2], *(s32*)&actor->rotation[1]);
                func_800BBCB8(sp40, sp40, 3.0f, 1, &D_80804880_chweldarboss);
                func_800BBCB8(sp40, sp40, 1.0f, 6, &D_808048B4_chweldarboss);
                _chexploder_entrypoint_5(actor, 0x86F, pos, actor->rotation[1], actor->scale, 3);
                _subaddieaudioquick_entrypoint_2(actor, pos, &D_80804874_chweldarboss);
            }
            func_80803624_chweldarboss(actor);
            break;
        case 47:
            if (timer_reachedZero(&actor->unk58) != 0) {
                flag_setValueTrue(0x18C);
                event_sendToActorsOfType(0x345, 5, 0);
            }
            break;
        case 48:
            if (timer_reachedZero(&actor->unk58) != 0) {
                func_80801AA0_chweldarboss(actor, 0x31);
            }
            break;
        case 6:
        case 15:
        case 44:
            break;
    }
    func_808023F8_chweldarboss(actor);
    func_8080247C_chweldarboss(actor);
    func_808026BC_chweldarboss(actor);
    func_80803770_chweldarboss(actor);
    func_80803C18_chweldarboss(actor);
    func_808034A0_chweldarboss(actor);
    if (flag != 0) {
        _sudeflect_entrypoint_1(pos, 600.0f, 0.0f, 600.0f, 4);
    }
}
#endif

void _chexploder_entrypoint_6(Actor*, f32, f32);
void _chexploder_entrypoint_9(Actor*, s32, s32);
void _chexploder_entrypoint_13(s32, u32);
void _chexploder_entrypoint_15(s32, u32, f32);
void ml_translateAngleDist_3D(f32[3], f32, f32, f32);
void func_80101010(f32*);

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/weldarboss/func_808014CC_chweldarboss.s")
#else
// NONMATCHING: frame 96 vs 104; original hoists &arg2 into v1 and reads arg2 through it, registers/branch order of the arg1 dispatch, .rodata vs jtbl_/R_ labels
s32 func_808014CC_chweldarboss(Actor* arg0, s32 arg1, s32 arg2)
{
    WeldarbossMem* mem;
    Actor* h;
    Actor* h2;
    Weldar3f sp34;
    f32 sp44[3];
    f32 sp2C[2];
    f32 sp20[3];
    f32 f;

    mem = actor_getAdditionalMem(arg0, 0);
    switch (arg1) {
    case 0x2E:
        func_80801F30_chweldarboss(arg0, ((s16*)&arg2)[0], ((s16*)&arg2)[1]);
        return 1;
    case 0xB:
        return func_80802100_chweldarboss(arg0, arg2);
    case 0x3D:
        func_8080227C_chweldarboss(arg0, arg2);
        return 1;
    case 0x3F:
        if (((Unk80132ED0*)arg2)->unk24_22 != 0) {
            return 1;
        }
        switch ((u32)*(u16*)((u8*)arg0 + 0x72) >> 10) {
        case 11:
        case 12:
        case 16:
        case 22:
        case 23:
        case 26:
        case 38:
        case 39:
        case 42:
            return 1;
        case 32:
            func_80801AA0_chweldarboss(arg0, 0x21);
        default:
            func_800F79DC(((Unk80132ED0*)arg2)->unk18_5, 7, arg0->unk0);
            return 1;
        }
    case 0x40:
        if (func_80803DD8_chweldarboss(arg0) != 0) {
            if (_sueggmisc_entrypoint_0((void*)arg2) != 0) {
                func_8010114C((Unk80132ED0*)arg2, 0x2C, 0);
            }
        }
        return 1;
    case 0x90:
        h = func_80106790(func_80101080());
        if (arg2 == 0x86E) {
            _chexploder_entrypoint_15((s32)h, 2, 1.0f);
            _chexploder_entrypoint_13((s32)h, 1);
        } else if (arg2 == 0x86F) {
            *((u8*)arg0 + 0x65) &= ~1;
            _chexploder_entrypoint_6(h, 1000.0f, 1200.0f);
        } else if (arg2 == 0x870) {
            _chexploder_entrypoint_6(h, 3000.0f, 3000.0f);
            _chexploder_entrypoint_8(h, 450.0f, 450.0f);
            _chexploder_entrypoint_9(h, 1, 1);
            _chexploder_entrypoint_9(h, 2, 1);
            _chexploder_entrypoint_13((s32)h, 0xB);
            _chexploder_entrypoint_8(h, 320.0f, 320.0f);
        }
        return 1;
    case 0x8D:
        h2 = func_80106790(func_80101080());
        if (arg2 == 0x86E) {
            f = func_800F1DF4(arg0->position, h2->position);
            ml_vec3f_copy(sp44, h2->position);
            ml_translateAngleDist(sp44, f, -200.0f);
            func_80101010(sp44);
            *((u8*)mem + mem->unk66 + 0x68) = 0;
            mem->unk66++;
            return 1;
        }
        if (arg2 == 0x870) {
            sp34 = D_808048EC_chweldarboss;
            func_800F18FC(h2->position, sp34.v, sp2C);
            ml_vec3f_copy(sp20, h2->position);
            ml_translateAngleDist_3D(sp20, -sp2C[0], sp2C[1], -500.0f);
            sp20[1] = sp20[1] - 200.0f;
            func_80101010(sp20);
            return 1;
        }
        return 0;
    case 7:
        func_80801AA0_chweldarboss(arg0, 0x30);
        return 1;
    case 0x95:
        _subaddielink_entrypoint_3(&mem->unk30);
        if (mem->unk61 != 0) {
            func_800FDC28(1);
            mem->unk61 = 0;
        }
        return 1;
    case 0x96:
        if (func_800D395C() == 0) {
            return 0;
        }
        func_80802214_chweldarboss(arg0, 0xCEB, 0x4E);
        return 1;
    case 0x9F:
        func_800FDC28(0);
        func_8080373C_chweldarboss(arg0);
        func_80801AA0_chweldarboss(arg0, 0x32);
        func_80803D64_chweldarboss(arg0);
        return 1;
    default:
        return 0;
    }
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/weldarboss/func_80801944_chweldarboss.s")
#else
// NONMATCHING: only the two f32[3] arrays' stack slots differ (0x4C/0x3C wanted, 0x48/0x38 produced)
void func_80801944_chweldarboss(Actor* arg0, s32 arg1)
{
    WeldarbossMem* mem;
    s32 i;
    s32 linked;
    f32 sp4C[3];
    u8 v;
    f32 sp3C[3];

    mem = actor_getAdditionalMem(arg0, 0);
    v = func_800D731C(arg0->unk0->unk14);
    if (v != 0) {
        func_800DBE60(v, 0, mem->unk84);
    }
    for (i = 0; i != 6; i++) {
        func_800DF744(i + 3, *(u8*)((u8*)mem + 0x68 + i));
    }
    if (mem->unk6E != 0) {
        ml_vec3f_copy(sp4C, arg0->position);
        _subaddieDll_entrypoint_7(arg0, 0xF);
    }
    func_80101870(arg0, arg1);
    if (mem->unk6E != 0) {
        ml_vec3f_copy(arg0->position, sp4C);
    }
    if (arg0->unk7C_12) {
        linked = _subaddielink_entrypoint_4((s32*)&mem->unk30);
        _subaddieskeleton_entrypoint_2(arg0->unk0, 5, (f32*)((u8*)mem + 0x44));
        _subaddieskeleton_entrypoint_2(arg0->unk0, 6, (f32*)((u8*)mem + 0x50));
        if (linked != 0) {
            ml_vec3f_copy((f32*)((u8*)linked + 0x4), (f32*)((u8*)mem + 0x44));
            func_800F18FC((f32*)((u8*)mem + 0x44), (f32*)((u8*)mem + 0x50), sp3C);
            *(f32*)((u8*)linked + 0x44) = 90.0f - sp3C[0];
            *(f32*)((u8*)linked + 0x48) = sp3C[1];
        }
    }
}
#endif


#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/weldarboss/func_80801AA0_chweldarboss.s")
#else
// NONMATCHING: func_80803378 is called through a cast (jalr) since it is defined void but returns f32; flag=1 tail merged; register numbers; jump table label
void func_80801AA0_chweldarboss(Actor* arg0, s32 arg1)
{
    WeldarbossMem* mem;
    s32 flag;
    f32 sp2C[3];

    mem = actor_getAdditionalMem(arg0, 0);
    flag = 0;
    func_80102424(arg0, arg1);
    func_80803460_chweldarboss(arg0);
    switch (arg1) {
    case 2:
        func_80803CF0_chweldarboss(arg0, 0x1D, 0x30);
        mem->unk70 = 0;
        break;
    case 3:
        *((u8*)arg0 + 0x65) |= 1;
        mem->unkB4 = 4.0f;
        func_800BF744(1, 1);
        func_800FDC28(1);
        func_80803CF0_chweldarboss(arg0, 0, 0x30);
        event_sendToActorsOfType(0x341, 7, 0);
        break;
    case 4:
        *((u8*)arg0 + 0x7B) = (*((u8*)arg0 + 0x7B) & 0xFF3F) | 0x40;
        event_sendToActorsOfType(0x341, 8, 0);
        func_80803CF0_chweldarboss(arg0, 0xB, 0x30);
        break;
    case 5:
        _chintrotext_entrypoint_1(0x18B9, 6, 1, 0);
        break;
    case 8:
        flag = 1;
        if (mem->unk7A == 0) {
            mem->unk7A = 1;
            func_80802214_chweldarboss(arg0, 0x1357, 0x44);
        }
        break;
    case 7:
    case 9:
    case 13:
    case 19:
    case 21:
    case 24:
    case 37:
    case 40:
        flag = 1;
        break;
    case 12:
    case 23:
    case 39:
        flag = 1;
        arg0->unk58 = ((f32(*)(Actor*))func_80803378_chweldarboss)(arg0);
        mem->unkB2 = _subaddieaudioloop_entrypoint_3(mem->unkB2);
        break;
    case 10:
        flag = 1;
        if (mem->unk7B == 0) {
            mem->unk7B = 1;
            func_80802214_chweldarboss(arg0, 0x1358, 0x44);
        }
        break;
    case 14:
    case 25:
    case 41:
        func_80803CF0_chweldarboss(arg0, 0x1B, 0x438);
        break;
    case 11:
    case 22:
    case 38:
        flag = 1;
        arg0->unk58 = 8.0f;
        break;
    case 16:
    case 26:
    case 42:
        mem->unkB2 = _subaddieaudioloop_entrypoint_3(mem->unkB2);
        func_800F82D4(mem->unk76, 2);
        func_800F8150(mem->unk76, 0);
        func_800F4FC4();
        mem->unk60 = 1;
        func_80803CF0_chweldarboss(arg0, 0x19, 0x428);
        break;
    case 17:
    case 27:
    case 43:
        arg0->unk58 = 1.4f;
        break;
    case 28:
        if (mem->unk7E == 0) {
            mem->unk7E = 1;
            func_80802214_chweldarboss(arg0, 0x135B, 0x44);
        }
        func_80803CF0_chweldarboss(arg0, 0x39, 0x10);
        mem->unk74 = 0;
        break;
    case 35:
        mem->unk74 = 0;
        break;
    case 32:
        if (mem->unk7F == 0) {
            mem->unk7F = 1;
            func_80802214_chweldarboss(arg0, 0x135C, 0x44);
        }
        break;
    case 18:
        flag = 1;
        if (mem->unk7D == 0) {
            mem->unk7D = 1;
            func_80802214_chweldarboss(arg0, 0x135A, 0x44);
        }
        break;
    case 44:
        func_80802214_chweldarboss(arg0, 0x135E, 6);
        func_80803CF0_chweldarboss(arg0, 0x22, 0x30);
        break;
    case 45:
        mem->unk6E = 1;
        func_800FDC28(0);
        func_8080373C_chweldarboss(arg0);
        func_80802214_chweldarboss(arg0, 0x135D, 0xE);
        func_80803CF0_chweldarboss(arg0, 0x22, 0x30);
        break;
    case 46:
        arg0->unk58 = 1.0f;
        func_80803CF0_chweldarboss(arg0, 0x12, 0x430);
        break;
    case 47:
        ml_vec3f_copy(sp2C, arg0->position);
        sp2C[1] = sp2C[1] + 800.0f;
        _subaddieaudioquick_entrypoint_2(arg0, sp2C, &D_808048F8_chweldarboss);
        arg0->unk58 = 0.9f;
        _chexploder_entrypoint_5(arg0, 0x870, sp2C, arg0->rotation[1], arg0->scale, 0x100);
        func_80803CF0_chweldarboss(arg0, 0x29, 0x30);
        break;
    case 48:
        arg0->unk58 = 4.0f;
        break;
    case 49:
        if (func_800D395C() != 0) {
            func_80803D64_chweldarboss(arg0);
            _gcfrontend_entrypoint_10();
        } else {
            func_80803CF0_chweldarboss(arg0, 0x1D, 0x30);
            event_sendToActorsOfType(0x431, 7, 0);
        }
        break;
    case 6:
    case 15:
    case 20:
    case 29:
    case 30:
    case 31:
    case 33:
    case 34:
    case 36:
        break;
    }
    if (flag != 0) {
        func_8080340C_chweldarboss(arg0);
    }
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/weldarboss/func_80801F30_chweldarboss.s")
#else
// NONMATCHING: arg0 kept in stack slot instead of s0 (frame size and slots differ); jump table label
void func_80801F30_chweldarboss(Actor* arg0, s32 arg1, s32 arg2)
{
    WeldarbossMem* mem;
    Actor* found;
    s32 sp28;

    mem = actor_getAdditionalMem(arg0, 0);
    switch (arg1) {
    case 0x1355:
    case 0x1356:
        flag_setValueTrue(0x174);
        _gcfrontend_entrypoint_9(0x28);
        func_80803D64_chweldarboss(arg0);
        func_80801AA0_chweldarboss(arg0, 7);
        func_800FDC28(7);
        func_800BF744(1, 0);
        found = _subaddiefind_entrypoint_2(0x3A7, &sp28);
        while (found != NULL) {
            if (found->position[2] < -2600.0f) {
                actor_mark_delete(found);
            }
            found = _subaddiefind_entrypoint_3(0x3A7, &sp28);
        }
        break;
    case 0x135D:
        func_80801AA0_chweldarboss(arg0, 0x2E);
        break;
    case 0x135E:
        func_808036C8_chweldarboss(arg0);
        func_80802214_chweldarboss(arg0, 0x135F, 6);
        func_80803CF0_chweldarboss(arg0, 0x1F, 0x30);
        break;
    case 0x135F:
        func_80803D64_chweldarboss(arg0);
        func_80801AA0_chweldarboss(arg0, 8);
        mem->unk63 = func_808033D8_chweldarboss(arg0);
        break;
    case 0x1359:
        if (arg0->unk70_10 == 0xF) {
            func_80803D64_chweldarboss(arg0);
            func_80801AA0_chweldarboss(arg0, 0x12);
            mem->unk63 = 3;
        }
        break;
    case 0xCEB:
        if (arg2 > 0) {
            _gcfrontend_entrypoint_11();
        } else {
            _gcfrontend_entrypoint_10();
        }
        break;
    case 0x1357:
    case 0x1358:
    case 0x135A:
    case 0x135B:
    case 0x135C:
        break;
    }
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/weldarboss/func_80802100_chweldarboss.s")
#else
// NONMATCHING: original keeps arg0 on stack/a3 (no s0), we use saved register s0; addiu scheduling
s32 func_80802100_chweldarboss(Actor* arg0, s32 arg1)
{
    WeldarbossMem* mem;
    s32 ret;

    mem = actor_getAdditionalMem(arg0, 0);
    ret = 3;
    switch (arg1) {
    case 0x1D:
        if (((u32)*(u16*)((u8*)arg0 + 0x72) >> 10) == 2) {
            func_80801AA0_chweldarboss(arg0, 3);
            ret = 4;
            break;
        }
        actor_mark_delete((Actor*)_subaddielink_entrypoint_4(&mem->unk30));
        actor_mark_delete(arg0);
        func_80803D64_chweldarboss(arg0);
        flag_setValueTrue(0x9C9);
        _glcutDll_entrypoint_6(0x10F, 0x45);
        ret = 4;
        break;
    case 0x12:
        func_80801AA0_chweldarboss(arg0, 0x2F);
        ret = 4;
        break;
    case 0x39:
        mem->unk72 = 0;
        break;
    case 0x29:
        func_80803CF0_chweldarboss(arg0, 0x32, 0x30);
        event_sendToActorsOfType(0x46A, 0xA, 0);
        ret = 4;
        break;
    }
    return ret;
}
#endif

void func_80802214_chweldarboss(Actor* arg0, s32 arg1, s32 arg2)
{
    if (arg1 == 0x1359) {
        if (func_800C064C() == 0x1358) {
            func_800C067C(0x1358);
        }
    }
    _subaddiedialog_entrypoint_11(arg0->unk0, arg1, arg2, arg0->position, 0xB5);
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/weldarboss/func_8080227C_chweldarboss.s")
#else
// NONMATCHING: only stack slot placement of the case-2 locals differs (spawn at 0x30 vs 0x24, array at 0x24 vs 0x28)
s32 func_8080227C_chweldarboss(Actor* arg0, s32 arg1)
{
    WeldarbossMem* mem;

    mem = actor_getAdditionalMem(arg0, 0);
    switch (arg1) {
    case 0: {
        Actor* a0;
        a0 = func_80108528(0x468, arg0->position, 0, &arg0);
        _subaddielink_entrypoint_1((s32*)&mem->unk30, a0->unk0);
        a0->unk3C = arg0->unk0;
        break;
    }
    case 1: {
        Actor* a1;
        a1 = func_80108528(0x124, (f32*)((u8*)mem + 0x44), 0, &arg0);
        func_8010D09C(mem->unk78, (f32*)((u8*)a1 + 0x18), 0.8f);
        a1->unk3C = arg0->unk0;
        break;
    }
    case 2: {
        Actor* a2;
        f32 sp28[3];
        a2 = func_80108528(rand_iBounded(0, 3) + 0x43E, (f32*)((u8*)mem + 0x44), (s32)arg0->rotation[1], &arg0);
        func_80100120(a2);
        character_getCoords(mem->unk78, sp28);
        sp28[1] = 0.0f;
        func_80101010(sp28);
        event_sendToActor(a2, 0x8E, arg0->unk0);
        break;
    }
    }
}
#endif


void func_808023BC_chweldarboss(Actor* arg0, s32 arg1)
{
    WeldarbossMem* mem;
    s32 res;

    mem = actor_getAdditionalMem(arg0, 0);
    res = _subaddielink_entrypoint_4(&mem->unk30);
    if (res != 0) {
        func_808041C4_chweldarboss((void*)res, arg1);
    }
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/weldarboss/func_808023F8_chweldarboss.s")
#else
// NONMATCHING: float literal rodata slot shifted (earlier float users still pragmas) and mul.s result in f8 not f2
void func_808023F8_chweldarboss(Actor* arg0)
{
    f32 sp2C[3];

    if (*(u16*)((u8*)arg0 + 0x64) & 1) {
        ml_vec3f_copy(sp2C, arg0->position);
        sp2C[1] = 0.0f;
        _chbadshad_entrypoint_1(arg0, sp2C, arg0->scale * ml_map_f(arg0->position[1], 0.0f, 3000.0f, 5.0f, 1.4f));
    }
}
#endif

extern s32 D_80804908_chweldarboss[];

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/weldarboss/func_8080247C_chweldarboss.s")
#else
// NONMATCHING: only temp-register choice (t7/t9 vs v1/t7...) and .rodata vs R_ float labels differ
void func_8080247C_chweldarboss(Actor* arg0)
{
    WeldarbossMem* mem;
    Actor* link;
    WeldarbossMem* lmem;
    s32 flag;
    u8 id;
    f32 t;

    mem = actor_getAdditionalMem(arg0, 0);
    link = (Actor*)_subaddielink_entrypoint_4(&mem->unk30);
    lmem = actor_getAdditionalMem(link, 0);
    flag = 0;
    if (link == NULL) {
        return;
    }
    switch (func_801022E4(arg0)) {
    case 0x36F:
        if (mem->unk67 == 0) {
            if (func_80102320(arg0, 0.02f, 0.13f) || func_80102320(arg0, 0.26f, 0.55f)) {
                flag = 1;
            }
        }
        func_808023BC_chweldarboss(arg0, flag ? 2 : 4);
        break;
    case 0x373:
        if (func_80101E14(arg0, 0.53f)) {
            func_808023BC_chweldarboss(arg0, 2);
        }
        if (func_80101E14(arg0, 0.75f)) {
            func_808023BC_chweldarboss(arg0, 4);
        }
        flag = func_80102320(arg0, 0.53f, 0.75f);
        break;
    case 0x372:
        if (func_80101E14(arg0, 0.7f)) {
            func_808023BC_chweldarboss(arg0, 2);
        }
        flag = (0.7f < func_80101F24(arg0));
        break;
    default:
        func_808023BC_chweldarboss(arg0, 4);
        break;
    }
    if (0.0f < lmem->unk8) {
        flag = 1;
    }
    id = _subaddieaudioloop_entrypoint_7(mem->unkB0, (f32*)((u8*)link + 4), flag, D_80804908_chweldarboss, arg0->unk70_0);
    mem->unkB0 = id;
    if ((u32)id & 0xFF) {
        t = func_800F12D4(lmem->unk8, 0.0f, 1.0f, 1.2f, 0.8f);
        func_800C31DC(mem->unkB0, t);
    }
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/weldarboss/func_808026BC_chweldarboss.s")
#else
// NONMATCHING: stack slot offsets of local arrays differ by 4, delay-slot scheduling around mem->unk6F, jump table label
void func_808026BC_chweldarboss(Actor* arg0)
{
    WeldarbossMem* mem;
    f32* p;
    f32 sp60[3];
    f32 sp54[3];
    f32 sp44[3];
    f32 sp34[3];
    f32 sp30;
    s32 h;

    mem = actor_getAdditionalMem(arg0, 0);
    switch (func_801022E4(arg0)) {
    case 0x371:
        p = (f32*)((u8*)mem + 0x44);
        _subaddieaudioquick_entrypoint_3(arg0, p, &D_80804980_chweldarboss, 0.22f);
        _subaddieaudioquick_entrypoint_3(arg0, p, &D_80804970_chweldarboss, 0.24f);
        if (func_80102320(arg0, 0.2f, 0.4f) != 0) {
            if (func_8001210C(1) == 0) {
                ml_vec3f_copy(sp54, p);
                sp54[2] = 0.0f;
                ml_vec3f_copy(sp60, sp54);
                ml_translateAngleDist(sp60, arg0->rotation[1], -100.0f);
                func_800BBCB8(sp54, sp60, arg0->scale * 0.6f, 2, &D_80804928_chweldarboss);
            }
        }
        if (func_80102320(arg0, 0.24f, 0.64f) != 0) {
            if (func_8001210C(1) != 0) {
                func_800BBCB8(arg0->position, p, arg0->scale, 3, &D_80804928_chweldarboss);
            }
        }
        if (_subaddieaudioquick_entrypoint_3(arg0, arg0->position, &D_80804990_chweldarboss, 0.34f) != 0) {
            h = func_800E1540(2);
            func_800E1378(h);
            func_800E13F0(h, 10.0f);
            func_800E1410(h, -8.0f, 1.8f);
            func_800187B4(0, 1.0f, 0.4f, 0.8f);
        }
        break;
    case 0x372:
        func_80802ABC_chweldarboss(arg0, 0.5f);
        break;
    case 0x375:
        func_80802ABC_chweldarboss(arg0, 0.75f);
        break;
    case 0x3E7:
        _subaddieaudioquick_entrypoint_3(arg0, arg0->position, &D_80804918_chweldarboss, 0.15f);
        break;
    case 0x373:
        p = arg0->position;
        _subaddieaudioquick_entrypoint_3(arg0, p, &D_80804918_chweldarboss, 0.08f);
        _subaddieaudioquick_entrypoint_3(arg0, p, &D_808049A4_chweldarboss, 0.5f);
        if (func_80101E14(arg0, 0.6f) != 0) {
            mem->unk6F--;
            if (_subaddieskeleton_entrypoint_2(arg0->unk0, mem->unk66 + 7, sp44) != 0) {
                sp30 = func_800F1DF4(p, sp44);
                ml_vec3f_copy(sp34, sp44);
                ml_translateAngleDist(sp34, sp30, -200.0f);
                _chexploder_entrypoint_5(arg0, 0x86E, sp44, sp30, arg0->scale, 2);
            }
        }
        break;
    case 0x374:
        break;
    }
}
#endif

void func_808029D8_chweldarboss(Actor* arg0)
{
    WeldarbossMem* mem;
    f32 sp30[3];
    f32 r;
    f32 s;

    mem = actor_getAdditionalMem(arg0, 0);
    r = rand_fBounded(300.0f, 1000.0f);
    s = ml_map_f(r, 300.0f, 1000.0f, 1.0f, 1.5f);
    ml_vec3f_getVecFromYaw(sp30, arg0->rotation[1], r);
    ml_vec3f_add(sp30, (f32*)((u8*)mem + 0x44));
    func_800BBCB8(sp30, (f32*)((u8*)mem + 0x44), s, 1, &D_808049B4_chweldarboss);
    mem->unkB2 = _subaddieaudioloop_entrypoint_7(mem->unkB2, (f32*)((u8*)mem + 0x44), 1, &D_808049DC_chweldarboss, arg0->unk70_0);
}

extern u32 D_808049EC_chweldarboss;

void func_80802ABC_chweldarboss(Actor* arg0, f32 arg1)
{
    if (_subaddieaudioquick_entrypoint_3(arg0, arg0->position, &D_808049EC_chweldarboss, arg1)) {
        func_800E15CC(0, 10.0f, 0.8f);
        func_80018820(0, 0.8f, 0.3f);
    }
}

void func_80802B1C_chweldarboss(Actor* arg0)
{
    s32 r;
    f32 sp78[3];
    s32 i;

    r = func_800B53A4(8);
    for (i = 0; i != 8; i++) {
        ml_vec3f_getVecFromYaw(sp78, (f32)i * 45.0f, rand_fBounded(120.0f, 160.0f));
        ml_vec3f_add(sp78, arg0->position);
        sp78[1] += rand_fBounded(10.0f, 50.0f);
        func_800BABB8(r, sp78, arg0->position, 1.0f, &D_80804A10_chweldarboss);
    }
    _subaddieaudioquick_entrypoint_2(arg0, arg0->position, &D_808049FC_chweldarboss);
    func_800E15CC(0, 30.0f, 0.9f);
    func_80018820(0, 1.8f, 0.75f);
}


f32 func_80802C9C_chweldarboss(Actor* arg0, s32 arg1)
{
    f32 sp;

    sp = func_80101F24(arg0);
    switch (arg1) {
    case 0:
        return func_800F3780(sp, D_80804A4C_chweldarboss, 3);
    case 1:
        return func_800F3780(sp, D_80804A64_chweldarboss, 3);
    case 2:
        return func_800F3780(sp, D_80804A7C_chweldarboss, 3);
    }
    return 0.0f;
}

void func_80802D2C_chweldarboss(Actor* arg0, s32 arg1, s32 arg2)
{
    WeldarbossMem* mem;
    s32 res;
    f32 delta;
    f32 sp40[3];
    f32 sp34[3];
    s32 hit;

    mem = actor_getAdditionalMem(arg0, 0);
    res = timer_reachedZero(&arg0->unk58);
    delta = time_getDelta();
    arg0->unk54 = func_8010CD50(arg0, mem->unk78);
    func_80102B2C(arg0, 120.0f * delta);
    func_808029D8_chweldarboss(arg0);
    func_80802E80_chweldarboss(arg0);
    if (arg0->unk7C_12) {
        ml_vec3f_getVecFromYaw(sp40, arg0->rotation[1], 100.0f);
        ml_vec3f_copy(sp34, (f32*)((u8*)mem + 0x44));
        ml_translateAngleDist(sp34, arg0->rotation[1], -300.0f);
        hit = func_8010D490(sp34, sp40, 2300.0f, 600.0f, -1);
        if (hit != -1) {
            func_80803080_chweldarboss(arg0, hit);
        }
        switch (func_80803184_chweldarboss(arg0, hit)) {
        case 1:
            func_80801AA0_chweldarboss(arg0, arg1);
            break;
        case 2:
            return;
        }
    }
    if (res != 0) {
        func_80801AA0_chweldarboss(arg0, arg2);
    }
}

void func_80802E80_chweldarboss(Actor* arg0)
{
    f32 sp24[3];

    func_80802F14_chweldarboss(arg0, 1);
    ml_vec3f_copy(sp24, arg0->position);
    ml_translateAngleDist(sp24, arg0->rotation[1], 250.0f);
    _sudeflect_entrypoint_1(sp24, 500.0f, -100.0f, 300.0f, 2);
    ml_translateAngleDist(sp24, arg0->rotation[1], 300.0f);
    _sudeflect_entrypoint_1(sp24, 500.0f, -100.0f, 200.0f, 2);
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/weldarboss/func_80802F14_chweldarboss.s")
#else
// NONMATCHING: register allocation only (arg/limit in s1/s2/s3 swapped, same 56 instructions and branches)
void func_80802F14_chweldarboss(Actor* arg0, s32 arg1)
{
    s32 i;

    for (i = 0; i != 8; i++) {
        if (func_800F6438(i) == 0) {
            continue;
        }
        if (arg1 == 0) {
            if (func_800F682C(i) != 0) {
                if (func_800F6AA4(i) == 0) {
                    continue;
                }
            }
        }
        func_800F4EC8(i, arg0->position, 600.0f, -100.0f, 300.0f);
    }
}
#endif

void func_80802FE4_chweldarboss(Actor* arg0, s32 arg1)
{
    WeldarbossMem* mem;
    s32 res;
    f32 delta;

    mem = actor_getAdditionalMem(arg0, 0);
    res = timer_reachedZero_dupe(&arg0->unk58);
    delta = time_getDelta();
    arg0->unk54 = func_8010CD50(arg0, mem->unk78);
    func_80102B2C(arg0, 120.0f * delta);
    func_80802E80_chweldarboss(arg0);
    if (res != 0) {
        func_80801AA0_chweldarboss(arg0, arg1);
    }
}

void func_80803080_chweldarboss(Actor* arg0, s32 arg1)
{
    WeldarbossMem* mem;
    f32 sp50[3];
    f32 sp44[3];
    f32 sp38[3];
    f32 d;
    f32 sp30;
    f32 sp2C;

    mem = actor_getAdditionalMem(arg0, 0);
    if (func_800F6478(arg1) == 0) {
        return;
    }
    if (func_800F6590(arg1) != 0) {
        return;
    }
    character_getCoords(arg1, sp38);
    ml_vec3f_copy(sp50, (f32*)((u8*)mem + 0x44));
    ml_translateAngleDist(sp50, arg0->rotation[1], -600.0f);
    d = ml_vec3f_distance(sp38, (f32*)((u8*)mem + 0x44));
    sp30 = ml_map_f(d, 100.0f, 3000.0f, 550.0f, 350.0f);
    func_800F5D9C(arg1, sp44);
    sp2C = func_800F1DF4((f32*)((u8*)mem + 0x44), sp38);
    ml_translateAngleDist(sp44, sp2C, -(time_getDelta() * sp30));
    func_800F8418(arg1, sp44);
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/weldarboss/func_80803184_chweldarboss.s")
#else
// NONMATCHING: only the spilled pointer's stack slot differs (sp+0x20 vs sp+0x24); frame size and all else match
s32 func_80803184_chweldarboss(Actor* arg0, s32 arg1)
{
    WeldarbossMem* mem;
    f32 sp38[3];
    f32 sp2C[3];
    f32 sp28;
    f32* p;

    mem = actor_getAdditionalMem(arg0, 0);
    if (arg1 == -1) {
        return 0;
    }
    if (func_800F6478(arg1) == 0) {
        return 0;
    }
    sp28 = func_800F5BF0(arg1, sp2C);
    p = (f32*)((u8*)mem + 0x44);
    ml_vec3f_copy(sp38, p);
    ml_translateAngleDist(sp38, arg0->rotation[1], 100.0f);
    if (func_800F0008(sp2C, sp28, sp38, 175.0f) != 0) {
        if (character_includedInTransformMask(arg1, 0x10000) != 0) {
            func_800F7B9C(arg1, 0x86);
            mem->unk78 = character_getActiveIndex();
            func_80803DD8_chweldarboss(arg0);
            return 2;
        }
        _subaddieaudioquick_entrypoint_2(arg0, p, &D_80804A94_chweldarboss);
        func_80018820(0, 1.2f, 0.4f);
        mem->unk76 = arg1;
        return 1;
    }
    return 0;
}
#endif

void func_808032A8_chweldarboss(Actor* arg0)
{
    WeldarbossMem* mem;
    f32 sp30[3];
    f32 sp24[3];

    mem = actor_getAdditionalMem(arg0, 0);
    if (mem->unk60 != 0) {
        ml_vec3f_copy(sp30, (f32*)((u8*)mem + 0x44));
        sp30[1] -= 200.0f;
        func_800F8294(mem->unk76, sp30);
        if (func_80101E14(arg0, 0.7f) != 0) {
            _subaddieaudioquick_entrypoint_2(arg0, sp30, &D_80804AA4_chweldarboss);
            ml_vec3f_copy(sp24, arg0->position);
            ml_translateAngleDist(sp24, arg0->rotation[1], 700.0f);
            func_800F7CF4(mem->unk76, 0x92, sp24);
            func_800F8150(mem->unk76, 1);
            mem->unk60 = 0;
        }
    }
}

f32 ml_map_f(f32, f32, f32, f32, f32);

void func_80803378_chweldarboss(Actor* arg0)
{
    WeldarbossMem* mem;

    mem = actor_getAdditionalMem(arg0, 0);
    ml_map_f(mem->unk6F, 1.0f, 6.0f, 0.0f, 3.0f);
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/weldarboss/func_808033D8_chweldarboss.s")
#else
// NONMATCHING: only the delay-slot fill differs (li v1,8 vs addiu sp,sp,24)
s32 func_808033D8_chweldarboss(Actor* arg0)
{
    WeldarbossMem* mem;
    s32 ret;

    mem = actor_getAdditionalMem(arg0, 0);
    if (mem->unk62 == 0) {
        ret = 5;
    } else {
        ret = 8;
    }
    return ret;
}
#endif

void func_808034A0_chweldarboss(Actor*);
void func_800F4AF4(s32, s32);

void func_8080340C_chweldarboss(Actor* arg0)
{
    WeldarbossMem* mem;

    mem = actor_getAdditionalMem(arg0, 0);
    if (mem->unk64 == 0) {
        func_800F4AF4(mem->unk78, 0x14);
        mem->unk64 = 1;
    }
    func_808034A0_chweldarboss(arg0);
}

void func_80803460_chweldarboss(Actor* arg0)
{
    WeldarbossMem* mem;

    mem = actor_getAdditionalMem(arg0, 0);
    if (mem->unk64 != 0) {
        func_800F4B20(mem->unk78);
        mem->unk64 = 0;
    }
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/weldarboss/func_808034A0_chweldarboss.s")
#else
// NONMATCHING: only the add.s destination float register differs ($f0 vs $f8)
void func_808034A0_chweldarboss(Actor* arg0)
{
    WeldarbossMem* mem;
    f32 sp28[3];
    f32 y;

    mem = actor_getAdditionalMem(arg0, 0);
    if (mem->unk64 != 0) {
        ml_vec3f_copy(sp28, arg0->position);
        y = sp28[1] + 700.0f;
        sp28[1] = y;
        _plcamera_entrypoint_9(mem->unk78, sp28, 0.0f);
        func_80116088(func_80110014(func_800F5EF8(mem->unk78)), sp28);
    }
}
#endif

void func_80803528_chweldarboss(Actor* arg0, s32 arg1)
{
    WeldarbossMem* mem;

    mem = actor_getAdditionalMem(arg0, 0);
    if (mem->unk65 == 0) {
        if (arg0->position[1] < 300.0f) {
            if (func_800EFC7C(arg1, arg0->position) < 40000.0f) {
                if (func_80803B48_chweldarboss(mem->unk78) != 0) {
                    mem->unk65 = 1;
                    func_800F82D4(mem->unk78, 2);
                }
            }
        }
    }
}

void func_808035D0_chweldarboss(Actor* arg0)
{
    WeldarbossMem* mem;
    s32 spk;

    mem = actor_getAdditionalMem(arg0, 0);
    if (mem->unk65 != 0) {
        spk = mem->unk78;
        func_800F82D4(spk, 0);
        func_800F7B9C(spk, 0x5A);
        mem->unk65 = 0;
    }
}

extern s32 D_80804AB4_chweldarboss;

void func_80803624_chweldarboss(Actor* arg0)
{
    WeldarbossMem* mem;

    mem = actor_getAdditionalMem(arg0, 0);
    mem->unkB1 = _subaddieaudioloop_entrypoint_7(mem->unkB1, arg0->position, mem->unk6E, &D_80804AB4_chweldarboss, arg0->unk70_0);
}

void func_8080367C_chweldarboss(Actor* arg0)
{
    WeldarbossMem* mem;
    s32 state;

    state = (u32)(*(u16*)((u8*)arg0 + 0x72)) >> 10;
    if (state >= 7 && state < 0x2D) {
        mem = actor_getAdditionalMem(arg0, 0);
        func_800D2498(0xFD, mem->unk6F, 0);
    }
}

void func_808036C8_chweldarboss(Actor* arg0)
{
    WeldarbossMem* mem;

    mem = actor_getAdditionalMem(arg0, 0);
    mem->unk62 = 1;
    mem->unkAC = 2;
    mem->unkA8 = 10.0f;
    _mlwave_entrypoint_0(&mem->unk88, 300.0f, 300.0f);
    _mlwave_entrypoint_7(&mem->unk88, 0.25f);
    func_800BF744(3, 1);
}

void func_8080373C_chweldarboss(Actor* arg0)
{
    WeldarbossMem* mem;

    mem = actor_getAdditionalMem(arg0, 0);
    mem->unkAC = 4;
    mem->unkA8 = 2.0f;
}

s32 func_808038F8_chweldarboss(Actor*);
void _mlwave_entrypoint_1(void*);
f32 _mlwave_entrypoint_5(void*, s32, f32);
s32 _mlwave_entrypoint_8(void*, f32);
s32 func_800BEA88(s32);
void _glid_entrypoint_0(s32, s32, void*, Unk80132ED0*);
void _chweldarboss_entrypoint_2(void);

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/weldarboss/func_80803770_chweldarboss.s")
#else
// NONMATCHING: spill slot of the case-2 timer result (52 vs 60) and "li a1,0" vs "move a1,zero"
void func_80803770_chweldarboss(Actor* arg0)
{
    WeldarbossMem* mem;
    s32 start;
    s32 r;
    s32 res2;
    s32 res;

    mem = actor_getAdditionalMem(arg0, 0);
    start = 0;
    switch (mem->unkAC) {
    case 1:
        break;
    case 2:
        res = timer_reachedZero_dupe(&mem->unkA8);
        _mlwave_entrypoint_1(&mem->unk88);
        *(s16*)((u8*)mem + 0xAE) = (s16)_mlwave_entrypoint_5(&mem->unk88, 0, 255.0f);
        if (res != 0) {
            if (_mlwave_entrypoint_8(&mem->unk88, 0.75f) != 0) {
                *(s16*)((u8*)mem + 0xAE) = 0xFF;
                mem->unkAC = 3;
            }
        }
        start = 1;
        break;
    case 3:
        if (timer_reachedZero_dupe((f32*)((u8*)mem + 0xA4)) != 0) {
            func_808038F8_chweldarboss(arg0);
        }
        break;
    case 4:
        res2 = timer_reachedZero_dupe(&mem->unkA8);
        *(s16*)((u8*)mem + 0xAE) = (s16)ml_map_f(mem->unkA8, 0.0f, 2.0f, 0, 255.0f);
        if (res2 != 0) {
            mem->unkAC = 1;
            func_800BF744(3, 0);
        }
        start = 1;
        break;
    }
    if (start != 0) {
        r = func_800BEA88(0);
        if (r != 0) {
            _glid_entrypoint_0(r, 1, _chweldarboss_entrypoint_2, arg0->unk0);
        }
    }
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/weldarboss/func_808038F8_chweldarboss.s")
#else
// NONMATCHING: 750.0f comes from .rodata (R_8080455C label), register rotation and cx/cz stack slots differ
s32 func_808038F8_chweldarboss(Actor* arg0)
{
    WeldarbossMem* mem;
    f32 coords[3];
    f32 pos[3];
    s32 cx;
    s32 cz;
    s32 i;
    s32 count;
    f32 xrem;
    f32 zrem;

    mem = actor_getAdditionalMem(arg0, 0);
    count = 0;
    for (i = 0; i != 8; i++) {
        if (func_800F6438(i) == 0) {
            continue;
        }
        if (func_80803B48_chweldarboss(i) == 0) {
            continue;
        }
        if (func_800F6AA4(i) != 0) {
            continue;
        }
        character_getCoords(i, coords);
        if (0.0f < coords[0]) {
            cx = (s32)(coords[0] / 800.0f);
        } else {
            cx = (s32)((coords[0] / 800.0f) + -1.0f);
        }
        if (0.0f < coords[2]) {
            cz = (s32)(coords[2] / 800.0f);
        } else {
            cz = (s32)((coords[2] / 800.0f) + -1.0f);
        }
        xrem = coords[0] - (f32)(cx * 800);
        if (xrem < 50.0f) {
            goto place;
        }
        if (xrem > 750.0f) {
            goto place;
        }
        zrem = coords[2] - (f32)(cz * 800);
        if (zrem < 50.0f) {
            goto place;
        }
        if (zrem > 750.0f) {
            continue;
        }
    place:
        func_800F796C(i, 0xD);
        ml_vec3f_copy(pos, coords);
        pos[1] += 20.0f;
        _chelectricfence_entrypoint_1(arg0, pos);
        count++;
        *(f32*)((u8*)mem + 0xA4) = 2.0f;
    }
    return count;
}
#endif

s32 func_800F6478(s32);
s32 character_isStable(s32);
f32 character_getGroundHeight(s32);

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/weldarboss/func_80803B48_chweldarboss.s")
#else
// NONMATCHING: early exits use branch-likely (beqzl) where the original uses beqz+nop
s32 func_80803B48_chweldarboss(s32 arg0)
{
    if (func_800F6478(arg0) != 0) {
        if (character_isStable(arg0) != 0) {
            if (character_getGroundHeight(arg0) < 50.0f) {
                return 1;
            }
        }
    }
    return 0;
}
#endif

void chweldarboss_entrypoint_2(s32 arg0, s32 arg1, u32 arg2, u32 arg3, Unk80132ED0* arg4)
{
    WeldarbossMem* mem;
    u8 v;
    u32 end;

    mem = actor_getAdditionalMem(func_80106790(arg4), 0);
    v = mem->unkAF;
    end = (arg3 << 4) + arg2;
    if (arg2 < end) {
        do {
            arg2 += 0x10;
            *(u8*)(arg2 - 1) = v;
        } while (arg2 < end);
    }
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/weldarboss/func_80803C18_chweldarboss.s")
#else
// NONMATCHING: only a stack slot offset differs (time_getDelta result at sp+44 not sp+48)
void func_80803C18_chweldarboss(Actor* arg0)
{
    WeldarbossMem* mem;
    WeldarbossMem* m2;
    s32 linked;
    s32 a;

    mem = actor_getAdditionalMem(arg0, 0);
    linked = _subaddielink_entrypoint_4(&mem->unk30);
    mem->unk80 += time_getDelta() * 22.0f;
    if (linked != 0) {
        m2 = actor_getAdditionalMem((Actor*)linked, 0);
        if (((u32)*(u16*)((u8*)linked + 0x72) >> 10) == 1) {
            mem->unk84 = 5;
            return;
        }
        a = (s32)ml_map_f(m2->unk8, 0.0f, 1.0f, 4.0f, 0.0f);
        mem->unk84 = a + (s32)ml_remainder_f(mem->unk80, 2.0f);
    }
}
#endif

void func_80803CF0_chweldarboss(Actor* arg0, s32 arg1, u32 arg2)
{
    WeldarbossMem* mem;

    mem = actor_getAdditionalMem(arg0, 0);
    if (mem->unk72 != 0) {
        _capod_entrypoint_14();
        arg2 |= 0x2000;
    }
    _capod_entrypoint_13(arg0->unk0, 0, arg1, arg2);
    mem->unk72 = 1;
}

void func_80803D64_chweldarboss(Actor* arg0)
{
    WeldarbossMem* mem;

    mem = actor_getAdditionalMem(arg0, 0);
    if (mem->unk72 != 0) {
        mem->unk72 = 0;
        _capod_entrypoint_14();
    }
}

u32 func_80803D98_chweldarboss(Actor* arg0)
{
    s32 idx;

    idx = func_8010D290(0x10000);
    if (idx == -1) {
        idx = character_getActiveIndex();
    }
    return idx;
}

s32 func_80803DD8_chweldarboss(Actor* arg0)
{
    s32 ret = 0;

    switch (arg0->unk70_10) {
    case 11:
    case 12:
        func_80801AA0_chweldarboss(arg0, 0xE);
        ret = 1;
        break;
    case 22:
    case 23:
        func_80801AA0_chweldarboss(arg0, 0x19);
        ret = 1;
        break;
    case 38:
    case 39:
        func_80801AA0_chweldarboss(arg0, 0x29);
        ret = 1;
        break;
    case 13:
    case 14:
    case 15:
    case 16:
    case 17:
    case 18:
    case 19:
    case 20:
    case 21:
    case 24:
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
        break;
    }
    return ret;
}

void func_80803E50_chweldarboss(Actor* arg0)
{
    WeldarbossMem* mem;

    mem = actor_getAdditionalMem(arg0, 0);
    mem->unk8 = 0.0f;
    func_808041C4_chweldarboss(arg0, 1);
    _subaddielink_entrypoint_1((s32*)mem, (s32)arg0->unk3C);
    arg0->unk3C = NULL;
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/weldarboss/func_80803EA4_chweldarboss.s")
#else
// NONMATCHING: 1.4f/1.6f come from .rodata (R_ labels); frame 88 vs 80, local stack slots and register allocation differ
f32 func_800F15F8(f32, f32, f32);
void ml_translateAngleDist_3D(f32[3], f32, f32, f32);
void func_800C8CB8(s32, f32[3]);
void func_800C8E54(s32, f32, f32);
void func_800C8E84(s32, u32[3]);
s32 func_8001210C(s32);
extern u32 D_80804ABC_chweldarboss[3];
extern u32 D_80804AC8_chweldarboss[3];

void func_80803EA4_chweldarboss(Actor* arg0)
{
    WeldarbossMem* mem;
    s32 c;
    f32 delta;
    f32 scale1;
    f32 scale2;
    f32 scale3;
    f32 pos[3];
    u32 state;

    mem = actor_getAdditionalMem(arg0, 0);
    c = mem->unkC;
    delta = time_getDelta();
    state = (u32)*(u16*)((u8*)arg0 + 0x72) >> 10;
    switch (state) {
    case 1:
        *(u8*)((u8*)arg0 + 0x65) &= ~1;
        break;
    case 2:
        *(u8*)((u8*)arg0 + 0x65) |= 1;
        mem->unk8 = func_800F15F8(mem->unk8, 1.0f, delta * 1.4f);
        if (mem->unk8 == 1.0f) {
            func_808041C4_chweldarboss(arg0, 3);
        }
        break;
    case 3:
        *(u8*)((u8*)arg0 + 0x65) |= 1;
        break;
    case 4:
        *(u8*)((u8*)arg0 + 0x65) |= 1;
        mem->unk8 = func_800F15F8(mem->unk8, 0.0f, delta * 1.6f);
        if (mem->unk8 == 0.0f) {
            func_808041C4_chweldarboss(arg0, 1);
        }
        break;
    }
    scale1 = func_800F12D4(mem->unk8, 0.0f, 1.0f, 400.0f, 700.0f);
    ml_vec3f_copy(pos, arg0->position);
    ml_translateAngleDist_3D(pos, 90.0f - arg0->rotation[0], arg0->rotation[1], scale1);
    scale2 = func_800F12D4(mem->unk8, 0.0f, 1.0f, 200.0f, 600.0f);
    scale3 = func_800F12D4(mem->unk8, 0.0f, 1.0f, 400.0f, 1000.0f);
    func_800C8FE0(c, (*(u16*)((u8*)arg0 + 0x64)) & 1);
    func_800C8E54(c, scale2, scale3);
    func_800C8CB8(c, pos);
    func_800C8E84(c, func_8001210C(1) ? D_80804AC8_chweldarboss : D_80804ABC_chweldarboss);
}
#endif

void func_80804230_chweldarboss(Actor*);

s32 func_808040F4_chweldarboss(Actor* arg0, s32 arg1, s32 arg2)
{
    if (arg1 == 0x95) {
        func_80804230_chweldarboss(arg0);
        return 1;
    }
    return 0;
}

void func_8080412C_chweldarboss(Actor* arg0, s32 arg1)
{
    WeldarbossMem* mem;
    f32 a;
    f32 b;

    mem = actor_getAdditionalMem(arg0, 0);
    a = func_800F12D4(mem->unk8, 0.0f, 1.0f, 0.4f, 1.4f);
    b = func_800F12D4(mem->unk8, 0.0f, 1.0f, 0.8f, 1.2f);
    func_800DF500(b, a, b);
    func_80101870(arg0, arg1);
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/weldarboss/func_808041C4_chweldarboss.s")
#else
// NONMATCHING: case 2 uses beql+b vs the original's bne+nop+b, and the lw ra/b order differs
void func_808041C4_chweldarboss(Actor* arg0, s32 arg1)
{
    switch (arg1) {
    case 2:
        if (((u32)*(u16*)((u8*)arg0 + 0x72) >> 10) != 3) {
            break;
        }
        return;
    case 4:
        if (((u32)*(u16*)((u8*)arg0 + 0x72) >> 10) != 1) {
            break;
        }
        return;
    }
    func_80102424(arg0, arg1);
}
#endif

void func_80804230_chweldarboss(Actor* arg0)
{
    WeldarbossMem* mem;
    s32 res;

    mem = actor_getAdditionalMem(arg0, 0);
    _subaddielink_entrypoint_3(mem);
    res = func_800C8A98();
    mem->unkC = res;
    func_800C8FE0(res, 0);
}
