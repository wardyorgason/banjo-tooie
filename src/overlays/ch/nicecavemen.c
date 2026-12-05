#define _subaddiepalette_entrypoint_2 _subaddiepalette_entrypoint_2_hdr
#include "common.h"
#include "ca/pod.h"
#undef _subaddiepalette_entrypoint_2
s32 _subaddiepalette_entrypoint_2(Actor *, void *, s32, s32);

/* Prototypes */
void* actor_getAdditionalMem(Actor*, u32);
int func_80800BF8_chnicecavemen(Actor *arg0);
void func_80102424(Actor *, s32);
s32 _subaddiedialog_entrypoint_11(Unk80132ED0*, u32, u32, f32*, u32);
s32 _subaddieskeleton_entrypoint_3(Unk80132ED0 *, s32, f32 *);
s32 _subaddieitem_entrypoint_3(Actor *, s32 *, void *);
s32 character_getActiveIndex(void);
s32 character_includedInTransformMask(s32, s32);
void func_800F8300(s32, s32, f32 *);
s32 func_800F640C(s32, s32);
void flag_setValueTrue(s32);
s32 flag_getValue(s32);
s32 _glcutDll_entrypoint_20();
void _subaddiepalette_entrypoint_0(Actor*, void*, s32);
s32 _subaddiedialog_entrypoint_8(Actor *, f32 *, s32, s32, s32);
s32 _subaddiedialog_entrypoint_9(Actor *, s32, s32, s32);
s32 _gcdialogcamera_entrypoint_0(s32, s32);
void func_80801464_chnicecavemen(Actor *, s32, s32);
s32 func_8010CB84(f32 *, u32);
void func_80801200_chnicecavemen(Actor *arg0);

/* dl2 unit prototypes */
s32 func_8010114C(Unk80132ED0 *, s32, s32);
s32 actor_disableCollision(Actor *);
void func_80101FDC(Actor *, u32);
void func_800FC6B0(u32);
void func_800FC660(s32);
s32 _chfirefx_entrypoint_5(Actor *, s32, Unk80132ED0 *);
void _chfirefx_entrypoint_2(Actor *, f32, f32, s32, s32);
void func_80102FDC(Actor *, f32);
void _gcdialogcamera_entrypoint_3(f32 *, f32);
void _gcdialogcamera_entrypoint_4(f32 *);
void _gcdialogcamera_entrypoint_5(f32 *);
void _gcdialogcamera_entrypoint_8(void);
void _subaddieitem_entrypoint_0(s32, u32, s32, s32);
void _subaddieitem_entrypoint_2(s32);
s32 _subaddiedialog_entrypoint_10(s32);
void collectable_spawnItem(u32, s32, f32 *, u32, Unk80132ED0 *);
void func_800C01A8(s16, s32);
void func_800C0850(void);
void func_80800AB8_chnicecavemen(Actor *, s32);
s32 func_8080126C_chnicecavemen(Actor *);
s32 func_80801580_chnicecavemen(Actor *);
void func_80801428_chnicecavemen(Actor *);
void func_80801508_chnicecavemen(Actor *, s32, s32);
extern f32 D_808018D8_chnicecavemen[];
extern u32 D_80801810_chnicecavemen[];
extern u32 D_80801848_chnicecavemen[];
extern u32 D_80801880_chnicecavemen[];
extern u32 D_808018B8_chnicecavemen[];

extern ActorData D_80801A5C_chnicecavemen;
ActorData* chnicecavemen_entrypoint_0()
{
    return &D_80801A5C_chnicecavemen;
}
extern ActorData D_80801AA4_chnicecavemen;
ActorData* chnicecavemen_entrypoint_1()
{
    return &D_80801AA4_chnicecavemen;
}
extern ActorData D_80801AEC_chnicecavemen;
ActorData* chnicecavemen_entrypoint_2()
{
    return &D_80801AEC_chnicecavemen;
}
extern ActorData D_80801B34_chnicecavemen;
ActorData* chnicecavemen_entrypoint_3()
{
    return &D_80801B34_chnicecavemen;
}
void func_80800030_chnicecavemen(Actor *arg0) {
    s32 state;
    s32 v;

    state = (u32)(*(u16 *)((u8 *)arg0 + 0x76)) >> 7;
    arg0->actorData[6] = 0;
    switch (state) {
    case 0x32:
        arg0->actorData[4] = 0x324;
        arg0->actorData[5] = 0x16C;
        break;
    case 0x33:
        arg0->actorData[4] = 0x325;
        arg0->actorData[5] = 0x16D;
        break;
    case 0x34:
        arg0->actorData[4] = 0x326;
        arg0->actorData[5] = 0x16E;
        break;
    }
    if (_glcutDll_entrypoint_20()) {
        v = 0xD;
    } else if (flag_getValue(arg0->actorData[4])) {
        if (flag_getValue(arg0->actorData[5])) {
            v = 0xC;
        } else {
            v = 0xA;
        }
    } else if (flag_getValue(arg0->actorData[5])) {
        v = 9;
    } else {
        v = 1;
    }
    func_80102424(arg0, v);
    func_80801200_chnicecavemen(arg0);
}

void func_800F4F34(s32, f32*, f32, f32);
s32 func_800F7B9C(s32, u32);
void func_800F82D4(s32, s32);
s32 func_80101DDC(Actor*);
void _suexpression_entrypoint_10(u32*, Unk80132ED0*, u32);
void _suexpression_entrypoint_12(void*, f32, f32);
void _subaddiepalette_entrypoint_1(Actor*, void*);
s32 func_80801178_chnicecavemen(Actor *);
s32 func_8080134C_chnicecavemen(Actor *, u8 *, s32, s32, s32);
void func_80800CC8_chnicecavemen(Actor *);
extern u8 D_80801B7C_chnicecavemen[];

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/nicecavemen/func_80800128_chnicecavemen.s")
#else
// NONMATCHING: the position pointer spill slot is sp+0x28 instead of sp+0x2C; jump table via .rodata
void func_80800128_chnicecavemen(Actor *arg0) {
    u8 *mem;
    f32 *pos;

    mem = actor_getAdditionalMem(arg0, 0);
    pos = arg0->position;
    func_800F4F34(character_getActiveIndex(), pos, 60.0f, 50.0f);
    _suexpression_entrypoint_10(actor_getAdditionalMem(arg0, 1), arg0->unk0, 0);
    switch (arg0->unk70_10) {
    case 1:
        if (flag_getValue(arg0->actorData[4])) {
            func_800F7B9C(character_getActiveIndex(), 0x93);
            func_80800AB8_chnicecavemen(arg0, 8);
        } else {
            func_8080134C_chnicecavemen(arg0, D_80801B7C_chnicecavemen, (s32)D_80801810_chnicecavemen, 7, 2);
        }
        break;
    case 5:
    case 6:
        func_80801178_chnicecavemen(arg0);
        if (*(f32 *)(mem + 0x10) > 0.75f) {
            func_80800AB8_chnicecavemen(arg0, 7);
        }
        break;
    case 7:
        func_80801178_chnicecavemen(arg0);
        if (func_80101DDC(arg0)) {
            if (*(s32 *)(mem + 0x824) != 0) {
                if (*(s32 *)(mem + 0x824) != 0) {
                    func_800F82D4(character_getActiveIndex(), 0);
                    *(s32 *)(mem + 0x824) = 0;
                }
                _subaddiedialog_entrypoint_11(arg0->unk0, 0x17D7, 0xE, pos, 0xA2);
                func_80800AB8_chnicecavemen(arg0, flag_getValue(arg0->actorData[4]) ? 4 : 2);
            }
        }
        break;
    case 9:
        if (flag_getValue(arg0->actorData[4])) {
            func_80800AB8_chnicecavemen(arg0, 8);
        } else {
            func_8080134C_chnicecavemen(arg0, D_80801B7C_chnicecavemen, (s32)D_80801848_chnicecavemen, 7, 2);
        }
        break;
    case 10:
        func_8080134C_chnicecavemen(arg0, D_80801B7C_chnicecavemen, (s32)D_80801880_chnicecavemen, 7, 3);
        break;
    case 11:
        if (func_80101DDC(arg0)) {
            func_80800AB8_chnicecavemen(arg0, 0xC);
        }
        break;
    case 12:
        func_8080134C_chnicecavemen(arg0, D_80801B7C_chnicecavemen, (s32)D_808018B8_chnicecavemen, 4, 4);
        break;
    case 2:
    case 3:
    case 4:
    case 8:
    default:
        break;
    }
    func_80800CC8_chnicecavemen(arg0);
    _subaddiepalette_entrypoint_1(arg0, mem + 0x14);
}
#endif

void func_808003B8_chnicecavemen(Actor* arg0) 
{
    _suexpression_entrypoint_8(arg0, 1);
}
void func_80800624_chnicecavemen(Actor *, s32);
void func_8080077C_chnicecavemen(Actor *, s32, s32);
s32 func_80800C6C_chnicecavemen(Actor *);
s32 func_808013D0_chnicecavemen(Actor *, s32, s32);

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/nicecavemen/func_808003D8_chnicecavemen.s")
#else
// NONMATCHING: arg2 reload register (t6 vs v0), msg/spr slot order, placement of the return-3 block (semantically equal)
s32 func_808003D8_chnicecavemen(Actor *arg0, s32 arg1, s32 arg2) {
    s32 h;
    s32 msg;
    s32 spr;

    switch (arg1) {
    case 0x2E:
        func_8080077C_chnicecavemen(arg0, *(s16 *)((u8 *)&arg2), *(s16 *)((u8 *)&arg2 + 2));
        return 1;
    case 0x29:
        _subaddiepalette_entrypoint_4(arg0, (u8 *)actor_getAdditionalMem(arg0, 0) + 0x14);
        return 1;
    case 0xB:
        if (arg2 != 1) {
            if (arg2 == 9 || arg2 == 0xC || arg2 == 0x10) {
                func_800F7F98(character_getActiveIndex(), 0);
                if (!func_80800C6C_chnicecavemen(arg0)) {
                    if (flag_getValue(arg0->actorData[5])) {
                        msg = 0x17D9;
                    } else {
                        msg = 0x17D4;
                    }
                    func_80801464_chnicecavemen(arg0, 3, 1);
                    _subaddiedialog_entrypoint_11(arg0->unk0, msg, 0xE, arg0->position, 0xA2);
                }
                return 4;
            }
            return 3;
        }
        if (character_includedInTransformMask(character_getActiveIndex(), 0x400)) {
            spr = 0x1811;
        } else {
            spr = 0x17FD;
        }
        func_80801464_chnicecavemen(arg0, 3, 1);
        _subaddiedialog_entrypoint_11(arg0->unk0, spr, 0xE, arg0->position, 0xA2);
        return 4;
    case 0x1F:
        func_80800624_chnicecavemen(arg0, *(s32 *)&arg2);
        return 1;
    case 0x52:
        _gcdialogcamera_entrypoint_3(D_808018D8_chnicecavemen, arg0->scale);
        return 1;
    case 0x57:
        return func_808013D0_chnicecavemen(arg0, arg2 & 0xFFFF, (s32)((u32)(arg2 & 0xFFFF0000) >> 16));
    case 0x95:
        h = _suexpression_entrypoint_7(arg0, 1, 0xA2);
        _suexpression_entrypoint_12((void *)h, 60.0f, 15.0f);
        _suexpression_entrypoint_17(h, 0x320);
        return 1;
    }
    return 0;
}
#endif

s32 func_801022E4(Actor *);
s32 func_801015D0(Actor *);
void func_800DF744(s32, s32);
f32 func_800F12D4(f32, f32, f32, f32, f32);
void func_800DF6BC(s32, s32);
void _subaddiepalette_entrypoint_3(Actor *, void *, s32);

typedef struct {
    /* 0x00 */ u8 pad0[0x14];
    /* 0x14 */ u16 unk14;
    /* 0x16 */ u16 pad16;
    /* 0x18 */ s16 unk18;
    /* 0x1A */ u8 pad1A[2];
    /* 0x1C */ f32 unk1C;
    /* 0x20 */ f32 unk20;
} UnkAddMemNiceCave;

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/nicecavemen/func_80800624_chnicecavemen.s")
#else
// NONMATCHING: locals p/b/a/v kept in stack slots by the original instead of registers, branch shape of the 0x2D5/0x2D6 test (semantically equal)
void func_80800624_chnicecavemen(Actor *arg0, s32 arg1) {
    s32 a;
    s32 v;
    UnkAddMemNiceCave *p;
    s32 b;
    s32 c;

    p = (UnkAddMemNiceCave *)actor_getAdditionalMem(arg0, 0);
    func_801022E4(arg0);
    b = func_801015D0(arg0);
    if (arg0->unk6C_9 == 0x42C) {
        a = 1;
    } else {
        a = 0;
    }
    if (b == 0x2D5 || b == 0x2D6) {
        v = 1;
    } else {
        v = 0;
    }
    func_800DF744(3, a);
    func_800DF744(4, a);
    func_800DF744(5, v);
    func_800DF744(7, ((u32)(*(u16 *)((u8 *)arg0 + 0x76)) >> 7) - 0x31);
    func_800DF744(8, ((u32)(*(u16 *)((u8 *)arg0 + 0x76)) >> 7) - 0x31);
    if (p->unk18 == 1) {
        c = (s32)func_800F12D4(p->unk1C, 0.0f, p->unk20, 0.0f, 255.0f);
    } else if (p->unk14 == 0x7E7) {
        c = 0;
    } else {
        c = 0xFF;
    }
    func_800DF6BC(c, 0xFF);
    _subaddiepalette_entrypoint_3(arg0, (u8 *)p + 0x14, arg1);
}
#endif

void func_8080077C_chnicecavemen(Actor *arg0, s32 arg1, s32 arg2) {
    void *mem;
    s32 sp38;
    s32 sp34;
    s32 sp30;
    s32 sp2C;
    s32 v;

    switch (arg1) {
    case 0x17D5:
    case 0x1803:
        if (arg2 > 0) {
            mem = actor_getAdditionalMem(arg0, 0);
            func_800FC660(0xE);
            func_80800AB8_chnicecavemen(arg0, flag_getValue(arg0->actorData[4]) ? 6 : 5);
            _subaddieitem_entrypoint_0((s32)mem, arg0->actorData[6], -1, 1);
            _subaddieitem_entrypoint_2((s32)mem);
        } else {
            _subaddiedialog_entrypoint_11(arg0->unk0, 0x17D6, 0xF, arg0->position, 0xA2);
        }
        break;
    case 0x17D7:
        if (!func_80800BF8_chnicecavemen(arg0)) {
            func_80801428_chnicecavemen(arg0);
        }
        func_80800AB8_chnicecavemen(arg0, flag_getValue(arg0->actorData[4]) ? 0xC : 9);
        break;
    case 0x17D8:
        func_80801508_chnicecavemen(arg0, 1, 0x30);
        collectable_spawnItem(0x2D, 1, NULL, 1, NULL);
        break;
    case 0x17FD:
    case 0x1811:
        func_80801428_chnicecavemen(arg0);
        func_80800AB8_chnicecavemen(arg0, 0xC);
        break;
    default:
        sp38 = _subaddiedialog_entrypoint_9(arg0, arg1, (s32)D_80801810_chnicecavemen, 7);
        sp34 = _subaddiedialog_entrypoint_9(arg0, arg1, (s32)D_80801848_chnicecavemen, 7);
        sp30 = _subaddiedialog_entrypoint_9(arg0, arg1, (s32)D_80801880_chnicecavemen, 7);
        sp2C = _subaddiedialog_entrypoint_9(arg0, arg1, (s32)D_808018B8_chnicecavemen, 4);
        if (_subaddiedialog_entrypoint_10(sp38) || _subaddiedialog_entrypoint_10(sp30)) {
            if (func_80801580_chnicecavemen(arg0)) {
                v = func_8080126C_chnicecavemen(arg0);
                _subaddiedialog_entrypoint_11(arg0->unk0, v, 0x4E, arg0->position, 0xA2);
                break;
            }
            func_800C01A8(100, 0);
            func_800C0850();
            func_80801428_chnicecavemen(arg0);
            func_80800AB8_chnicecavemen(arg0, flag_getValue(arg0->actorData[4]) ? 0xA : 1);
            break;
        }
        if (_subaddiedialog_entrypoint_10(sp34)) {
            func_80801428_chnicecavemen(arg0);
            func_80800AB8_chnicecavemen(arg0, 9);
            break;
        }
        if (_subaddiedialog_entrypoint_10(sp2C)) {
            if (!func_80800BF8_chnicecavemen(arg0)) {
                func_80801428_chnicecavemen(arg0);
            }
            func_80800AB8_chnicecavemen(arg0, 0xC);
            break;
        }
        if (flag_getValue(arg0->actorData[4])) {
            v = flag_getValue(arg0->actorData[5]) ? 0xC : 0xA;
        } else {
            v = flag_getValue(arg0->actorData[5]) ? 9 : 1;
        }
        func_80801428_chnicecavemen(arg0);
        func_80800AB8_chnicecavemen(arg0, v);
        break;
    }
}

extern s32 D_808018E8_chnicecavemen[];
s32 func_801021BC(Actor *, s32);
s32 func_800BBCB8(f32[3], f32[3], f32, s32, s32 *);

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/nicecavemen/func_80800AB8_chnicecavemen.s")
#else
// NONMATCHING: register numbers and reload scheduling of arg0 (a0 vs t7); arg0 forced to stack via &arg0
void func_80800AB8_chnicecavemen(Actor *arg0, s32 arg1) {
    void *p;
    s32 v;
    s32 t;
    Actor **pp;

    pp = &arg0;
    p = actor_getAdditionalMem(arg0, 0);
    switch (arg1) {
    case 0xB:
        if (func_801021BC(arg0, 0xB)) {
            break;
        }
        arg1 = 0xC;
    case 0xC:
        func_80800C6C_chnicecavemen(arg0);
        break;
    case 8:
        t = (u32)(*(u16 *)((u8 *)arg0 + 0x76)) >> 7;
        v = 0;
        switch (t) {
        case 0x32:
            v = 0x10;
            break;
        case 0x33:
            v = 0xC;
            break;
        case 0x34:
            v = 9;
            break;
        }
        func_80801508_chnicecavemen(arg0, v, 0x28);
        func_800F7F98(character_getActiveIndex(), 1);
        if (_subaddiepalette_entrypoint_2(arg0, (u8 *)p + 0x14, 0x7E7, 0x40400000)) {
            func_800BBCB8(arg0->position, NULL, 1.0f, 1, D_808018E8_chnicecavemen);
        }
        break;
    case 7:
        break;
    }
    func_80102424(arg0, arg1);
}
#endif

int func_80800BF8_chnicecavemen(Actor *arg0) {
    s32 b;
    s32 c;

    if (!collectable_isSpawned(0x2D, 1)) {
        b = func_800DA980(0x16C, 3) == 3;
        c = func_800DA980(0x324, 3) == 3;
        return b && c;
    }
    return 0;
}

s32 func_80800C6C_chnicecavemen(Actor *arg0) {
    if (func_80800BF8_chnicecavemen(arg0)) {
        func_80102424(arg0, 4);
        _subaddiedialog_entrypoint_11(arg0->unk0, 0x17D8, 0xE, arg0->position, 0xA2);
        return 1;
    }
    return 0;
}

s32 func_801022E4(Actor *);
f32 func_80101F24(Actor *);
s32 func_80101E14(Actor *, f32);
s32 func_80101E4C(Actor *, f32 *);
s32 _subaddieskeleton_entrypoint_2(Unk80132ED0 *, s32, f32 *);
void ml_vec3f_copy(f32[3], f32[3]);
void ml_translateAngleDist(f32 *, f32, f32);
s32 func_800BABB8(s32, f32[3], f32[3], f32, s32[]);
s32 func_800BBCB8(f32[3], f32[3], f32, s32, s32 *);
int rand_percentChance(f32);
s32 rand_iBounded(s32, s32);
void func_8010D930(s32, s32, f32 *, s32 *);
void _subaddieaudioquick_entrypoint_2(Actor *, f32[3], s32 *);
s32 _subaddieaudioquick_entrypoint_3(Actor *, f32 *, u32 *, f32);
s32 _subaddieaudioquick_entrypoint_4(Actor *, f32 *, u32 *, u32 *);
s32 _subaddieaudioloop_entrypoint_4(Actor *, f32 *, u32, u32 *);
extern s32 D_80801BC0_chnicecavemen[];
extern s32 D_80801CA0_chnicecavemen[];
extern u32 D_80801CB8_chnicecavemen[];
extern u32 D_80801CD0_chnicecavemen[];
extern s32 D_80801BEC_chnicecavemen[];
extern u32 D_80801B8C_chnicecavemen[];
extern u32 D_80801C60_chnicecavemen[];
extern f32 D_80801D1C_chnicecavemen[];
extern s32 D_80801CEC_chnicecavemen[];
extern s32 D_80801CF4_chnicecavemen[];
extern s32 D_80801D08_chnicecavemen[];
extern u32 D_80801D28_chnicecavemen[];
extern u32 D_80801D38_chnicecavemen[];
extern u32 D_80801D48_chnicecavemen[];
extern u32 D_80801D5C_chnicecavemen[];
extern u32 D_80801D70_chnicecavemen[];
extern u32 D_80801C8C_chnicecavemen[];
extern u32 D_80801DA8_chnicecavemen[];
extern u32 D_80801C78_chnicecavemen[];
extern u32 D_80801D94_chnicecavemen[];
extern u32 D_80801DB8_chnicecavemen[];
extern s32 D_80801C1C_chnicecavemen[];
extern u32 D_80801BA8_chnicecavemen[];

typedef struct {
    u32 w[7];
} NcBlob;

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/nicecavemen/func_80800CC8_chnicecavemen.s")
#else
// NONMATCHING: the original keeps anim and the CSE'd position pointer on the stack (no s1); ours uses s1, so frame/saved regs differ; jump table and float literals via .rodata
void func_80800CC8_chnicecavemen(Actor *arg0) {
    s32 anim;
    f32 frac;
    s32 flag;
    f32 sp88[3];
    f32 sp7C[3];
    f32 sp70[3];
    NcBlob sp54;
    s32 sp50;
    s32 sp4C;
    f32 sp40[3];
    f32 sp34[3];
    f32 *pos;

    anim = func_801022E4(arg0);
    frac = func_80101F24(arg0);
    flag = 0;
    switch (anim) {
    case 0x2CD:
        if (func_80101E14(arg0, 0.7f)) {
            if (_subaddieskeleton_entrypoint_2(arg0->unk0, 4, sp88)) {
                ml_vec3f_copy(sp7C, sp88);
                ml_translateAngleDist(sp7C, arg0->rotation[1], -50.0f);
                sp7C[1] += 30.0f;
                func_800BABB8(0, sp88, sp7C, 1.0f, D_80801BC0_chnicecavemen);
            }
            _subaddieaudioquick_entrypoint_2(arg0, arg0->position, D_80801CA0_chnicecavemen);
        }
        flag = 1;
        break;
    case 0x2CF:
        if (_subaddieaudioquick_entrypoint_4(arg0, arg0->position, D_80801CB8_chnicecavemen, D_80801CD0_chnicecavemen)) {
            if (rand_percentChance(0.4f)) {
                if (_subaddieskeleton_entrypoint_2(arg0->unk0, 5, sp70)) {
                    func_800BBCB8(sp70, arg0->position, 1.0f, 3, D_80801BEC_chnicecavemen);
                }
            }
        }
        flag = (0.4f < frac) ? 1 : 0;
        break;
    case 0x2CE:
        sp54 = *(NcBlob *)D_80801B8C_chnicecavemen;
        _subaddieaudioquick_entrypoint_4(arg0, arg0->position, D_80801C60_chnicecavemen, (u32 *)&sp54);
        flag = (frac < 0.6f) ? 1 : 0;
        break;
    case 0x2D0:
    case 0x2D1:
    case 0x2D2:
        if (func_80101E4C(arg0, D_80801D1C_chnicecavemen)) {
            func_8010D930(4, arg0->unk70_0, arg0->position, D_80801CEC_chnicecavemen);
        }
        if (func_80101E14(arg0, 0.83f)) {
            func_8010D930(4, arg0->unk70_0, arg0->position, D_80801CF4_chnicecavemen);
        }
        if (func_80101E14(arg0, 0.08f)) {
            func_8010D930(4, arg0->unk70_0, arg0->position, D_80801D08_chnicecavemen);
        }
        break;
    case 0x2D6:
        _subaddieaudioquick_entrypoint_3(arg0, arg0->position, D_80801D28_chnicecavemen, 0.05f);
        _subaddieaudioquick_entrypoint_3(arg0, arg0->position, D_80801D38_chnicecavemen, 0.16f);
        break;
    case 0x2D4:
        _subaddieaudioquick_entrypoint_4(arg0, arg0->position, D_80801D48_chnicecavemen, D_80801D5C_chnicecavemen);
        break;
    case 0x2D3:
        _subaddieaudioquick_entrypoint_4(arg0, arg0->position, D_80801C60_chnicecavemen, D_80801D70_chnicecavemen);
        break;
    case 0x2E2:
        sp50 = 0;
        _subaddieaudioquick_entrypoint_4(arg0, arg0->position, D_80801C8C_chnicecavemen, D_80801DA8_chnicecavemen);
        if (_subaddieaudioquick_entrypoint_3(arg0, arg0->position, D_80801C78_chnicecavemen, 0.3f)) {
            sp50 = 1;
            sp4C = 4;
        }
        if (_subaddieaudioquick_entrypoint_3(arg0, arg0->position, D_80801D94_chnicecavemen, 0.84f)) {
            sp50 = 1;
            sp4C = 6;
        }
        if (sp50 != 0) {
            if (_subaddieskeleton_entrypoint_2(arg0->unk0, sp4C, sp40)) {
                ml_vec3f_copy(sp34, sp40);
                ml_translateAngleDist(sp34, arg0->rotation[1] - 30.0f, -20.0f);
                sp34[1] -= 30.0f;
                func_800BBCB8(sp40, sp34, 1.0f, rand_iBounded(4, 8), D_80801C1C_chnicecavemen);
            }
        }
        break;
    case 0x2E1:
        _subaddieaudioquick_entrypoint_4(arg0, arg0->position, D_80801C8C_chnicecavemen, D_80801DB8_chnicecavemen);
        _subaddieaudioquick_entrypoint_3(arg0, arg0->position, D_80801C78_chnicecavemen, 0.3f);
        break;
    case 0x2D5:
    case 0x2D7:
    case 0x2D8:
    case 0x2D9:
    case 0x2DA:
    case 0x2DB:
    case 0x2DC:
    case 0x2DD:
    case 0x2DE:
    case 0x2DF:
    case 0x2E0:
    default:
        break;
    }
    _subaddieaudioloop_entrypoint_4(arg0, arg0->position, flag, D_80801BA8_chnicecavemen);
}
#endif

s32 func_80801178_chnicecavemen(Actor *arg0) {
    void *p;
    s32 sp28[3];

    p = actor_getAdditionalMem(arg0, 0);
    _subaddieskeleton_entrypoint_3(arg0->unk0, 4, (f32 *)sp28);
    if (_subaddieitem_entrypoint_3(arg0, sp28, p)) {
        *(s32 *)((u8 *)p + 0x824) = 1;
        func_800F8300(character_getActiveIndex(), 2, arg0->position);
        flag_setValueTrue(arg0->actorData[5]);
        return 1;
    }
    return 0;
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/nicecavemen/func_80801200_chnicecavemen.s")
#else
// NONMATCHING: branch-likely vs plain branch and li order differ
void func_80801200_chnicecavemen(Actor *arg0) {
    void *p;
    s32 v;

    p = actor_getAdditionalMem(arg0, 0);
    if (flag_getValue(arg0->actorData[4]) == 0 && _glcutDll_entrypoint_20() == 0) {
        v = 0x7E6;
    } else {
        v = 0x7E7;
    }
    _subaddiepalette_entrypoint_0(arg0, (u8 *)p + 0x14, (u16)v);
}
#endif

int rand_percentChance(f32);

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/nicecavemen/func_8080126C_chnicecavemen.s")
#else
// NONMATCHING: delay-slot scheduling of li t1/li v1 vs bne in the tail
s32 func_8080126C_chnicecavemen(Actor *arg0) {
    s32 idx;
    s32 ret;
    s32 cur;

    idx = character_getActiveIndex();
    cur = arg0->actorData[6];
    if (cur == 0) {
        if (rand_percentChance(0.5f)) {
            if (func_800F640C(idx, 0x3CA) > 0) {
                arg0->actorData[6] = 0x3CA;
            } else {
                arg0->actorData[6] = 0x3CB;
            }
        } else if (func_800F640C(idx, 0x3CB) > 0) {
            arg0->actorData[6] = 0x3CB;
        } else {
            arg0->actorData[6] = 0x3CA;
        }
    } else if (func_800F640C(idx, cur) == 0) {
        if (arg0->actorData[6] == 0x3CA) {
            arg0->actorData[6] = 0x3CB;
        } else {
            arg0->actorData[6] = 0x3CA;
        }
    }
    if (arg0->actorData[6] == 0x3CA) {
        ret = 0x17D5;
    } else {
        ret = 0x1803;
    }
    return ret;
}
#endif

s32 func_8080134C_chnicecavemen(Actor *arg0, u8 *arg1, s32 arg2, s32 arg3, s32 arg4) {
    s32 ret;

    arg1[0xE] = arg4;
    ret = _subaddiedialog_entrypoint_8(arg0, arg0->position, (s32)arg1, arg2, arg3);
    if (ret == 0) {
        return 0;
    }
    if (_subaddiedialog_entrypoint_9(arg0, ret, arg2, arg3) != 3) {
        func_80801464_chnicecavemen(arg0, 2, 0);
    }
    return 1;
}

s32 func_808013D0_chnicecavemen(Actor *arg0, s32 arg1, s32 arg2) {
    if (_gcdialogcamera_entrypoint_0(arg1, arg2)) {
        if (arg0->actorData[0] != 2) {
            func_80801464_chnicecavemen(arg0, 2, 1);
        }
        return 2;
    }
    return 1;
}

void func_80801428_chnicecavemen(Actor *arg0) {
    if (arg0->actorData[0]) {
        _capod_entrypoint_3(0);
        arg0->actorData[0] = 0;
    }
}

void func_80801464_chnicecavemen(Actor *arg0, s32 arg1, s32 arg2) {
    switch (arg0->actorData[0]) {
    case 0:
        _capod_entrypoint_2(arg0->unk0, 0x13, 0);
    case 1:
        _capod_entrypoint_8(1);
        arg0->actorData[0] = 2;
        _gcdialogcamera_entrypoint_3(D_808018D8_chnicecavemen, arg0->scale);
        _gcdialogcamera_entrypoint_4(arg0->position);
        _gcdialogcamera_entrypoint_5(arg0->rotation);
        _gcdialogcamera_entrypoint_8();
    case 2:
        _capod_entrypoint_7(arg1, arg2);
        break;
    }
}

void func_80801508_chnicecavemen(Actor *arg0, s32 arg1, s32 arg2) {
    switch (arg0->actorData[0]) {
    case 0:
        _capod_entrypoint_2(arg0->unk0, 0x13, *(s32 *)&arg2);
    case 2:
        arg0->actorData[0] = 1;
    case 1:
        _capod_entrypoint_6(arg0->unk0, arg1, *(s32 *)&arg2);
        break;
    }
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/nicecavemen/func_80801580_chnicecavemen.s")
#else
// NONMATCHING: register choice (a0 vs t6/t7) and instruction order only
s32 func_80801580_chnicecavemen(Actor *arg0) {
    s32 idx;
    s32 ret;

    idx = character_getActiveIndex();
    if (character_includedInTransformMask(idx, 0x201) == 0) {
        return 0;
    }
    if (func_8010CB84(arg0->position, 0x12C) == 0) {
        return 0;
    }
    ret = func_800F640C(idx, 0x3CA) > 0;
    if (!ret) {
        ret = func_800F640C(idx, 0x3CB) > 0;
    }
    return ret;
}
#endif

void func_80801604_chnicecavemen(Actor *arg0) {
    switch ((u32)(*(u16 *)((u8 *)arg0 + 0x76)) >> 7) {
    case 0x32:
    case 0x33:
        _chfirefx_entrypoint_2(arg0, 1.2f, 50.0f, 0xF, 0xD);
        arg0->actorData[4] = ((u32)(*(u16 *)((u8 *)arg0 + 0x76)) >> 7) + 0x2F2;
        break;
    case 0x34:
        _chfirefx_entrypoint_2(arg0, 1.5f, 100.0f, 0x14, 5);
        arg0->actorData[4] = 0x326;
        func_80102FDC(arg0, 1.0f);
        break;
    }
    if (flag_getValue(arg0->actorData[4]) || _glcutDll_entrypoint_20()) {
        actor_disableCollision(arg0);
        func_80101FDC(arg0, 2);
    }
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/nicecavemen/func_808016E8_chnicecavemen.s")
#else
// NONMATCHING: arg2 kept in a3 (move a3,a2 / move a2,a3) instead of its home slot sw/lw 32(sp)
s32 func_808016E8_chnicecavemen(Actor *arg0, s32 arg1, Unk80132ED0 *arg2) {
    if (arg1 == 0x40) {
        if (arg2->unk18_16) {
            func_8010114C(arg2, 0x92, 0);
        }
        actor_disableCollision(arg0);
        func_80101FDC(arg0, 2);
        flag_setValueTrue(arg0->actorData[4]);
        func_800FC6B0(0xE);
        return 1;
    }
    return _chfirefx_entrypoint_5(arg0, arg1, arg2);
}
#endif
