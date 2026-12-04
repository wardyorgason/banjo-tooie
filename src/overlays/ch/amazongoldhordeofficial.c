#include "common.h"

extern ActorData D_80801240_chamazongoldhordeofficial;
ActorData* chamazongoldhordeofficial_entrypoint_0()
{
    return &D_80801240_chamazongoldhordeofficial;
}
typedef struct {
    u8 pad0[0x8];
    s16 unk8;
    s16 unkA[15];
    s16 unk28[16];
    u8 unk48[15];
    u8 unk57[15];
    u8 pad66[4];
    s16 unk6A;
} ChAmazonGoldHordeLocal;

void func_8010A3E8(Actor *, f32);
void *actor_getAdditionalMem(Actor *, u32);
void _subaddieDll_entrypoint_10(s32, void *);
s32 _gccubesearch_entrypoint_9(s32, Prop **, s32);
Prop *_gccubesearch_entrypoint_1(s32, f32[3]);
void _gspropctrl_entrypoint_11(Prop *, f32[3]);
void _susubgame_entrypoint_0(Actor *, void *, s32);
void _susubgame_entrypoint_12(s32, s32 *);
void func_80800DB4_chamazongoldhordeofficial(Actor *, s32);
extern s32 D_808011C0_chamazongoldhordeofficial[];

void func_8080000C_chamazongoldhordeofficial(Actor *arg0)
{
    Prop *sp3C[15];
    ChAmazonGoldHordeLocal *p;
    Prop *prop;
    s32 i;

    p = actor_getAdditionalMem(arg0, 0);
    func_8010A3E8(arg0, 0.65f);
    _subaddieDll_entrypoint_10(0x125, p);
    p->unk8 = -0x3E7;
    p->unk6A = 1;
    p->unk48[0] = _gccubesearch_entrypoint_9(0x122, sp3C, 0xF);
    for (i = 0; i < p->unk48[0]; i++) {
        p->unkA[i + 1] = sp3C[i]->position[0];
        p->unk28[i + 1] = sp3C[i]->position[2];
        p->unk48[i + 1] = sp3C[i]->unk6_7;
        p->unk57[i + 1] = sp3C[i]->FlagOrRotation >> 1;
    }
    func_80800DB4_chamazongoldhordeofficial(arg0, -1);
    prop = _gccubesearch_entrypoint_1(0x127, arg0->position);
    _gspropctrl_entrypoint_11(prop, (f32 *)arg0->actorData);
    p = actor_getAdditionalMem(arg0, 0);
    _susubgame_entrypoint_0(arg0, (u8 *)p + 0x6C, 0);
    p = actor_getAdditionalMem(arg0, 0);
    _susubgame_entrypoint_12((s32)((u8 *)p + 0x6C), D_808011C0_chamazongoldhordeofficial);
}

void _suexpression_entrypoint_10(void *, Unk80132ED0 *, u32);
void _sudeflect_entrypoint_0(f32 *, f32, f32, s32);
void _subaddieDll_entrypoint_12(void *, s16 *);
void func_80800E64_chamazongoldhordeofficial(Actor *);
s32 func_80800F40_chamazongoldhordeofficial(Actor *, s32, s32);
void func_80800E18_chamazongoldhordeofficial(Actor *);
s32 func_80800C60_chamazongoldhordeofficial(Actor *);
void func_80800E94_chamazongoldhordeofficial(Actor *);
void func_80800A84_chamazongoldhordeofficial(Actor *);
void func_80102424(Actor *, s32);
void func_80102924(Actor *, f32);
void func_80102B2C(Actor *, f32);
s32 func_80102CF4(Actor *, f32);
f32 time_getDelta(void);
s32 func_80101DDC(Actor *);
void func_8010CEAC(Actor *);
f32 func_8010CD28(Actor *);
f32 func_800F5F7C(s32);
s32 func_800F56AC(s32);
s32 character_includedInTransformMask(s32, s32);
void ml_vec3f_getVecFromYaw(f32[3], f32, f32);
void ml_vec3f_add(f32[3], f32[3]);
void func_8008F8B0();
void func_8008F8D8(s32);
void func_8008F904(void *, Unk80132ED0 *);
void func_8008F990(f32 *, f32);
void func_8010D5DC(void);
void _susubgame_entrypoint_6(Actor *, void *, s32, s32, s32);
s32 func_800902E4(f32 *, f32, s32, Actor **);
s32 func_8008FE14();
s32 func_80090818();
void func_80090768(void *);
void flag_setValueTrue(GameFlag);
s32 _subaddiedialog_entrypoint_11(Unk80132ED0 *, u32, u32, f32 *, u32);
void _subaddieaudioquick_entrypoint_4(Actor *, f32 *, u32 *, u32 *);
extern u32 D_80801288_chamazongoldhordeofficial[];
extern u32 D_80801294_chamazongoldhordeofficial[];
extern u32 D_808012A0_chamazongoldhordeofficial[];
extern u32 D_808012BC_chamazongoldhordeofficial[];

void func_80800150_chamazongoldhordeofficial(Actor *arg0)
{
    ChAmazonGoldHordeLocal *mem;
    s32 charIdx;
    f32 sp3C[3];
    f32 sp30[3];

    mem = actor_getAdditionalMem(arg0, 0);
    _suexpression_entrypoint_10(actor_getAdditionalMem(arg0, 1), arg0->unk0, 0);
    _sudeflect_entrypoint_0(arg0->position, 150.0f, 150.0f, 0xA);
    switch (arg0->unk70_10) {
    case 1:
        func_80800E64_chamazongoldhordeofficial(arg0);
        if (mem->unk8 == -0x3E7) {
            _subaddieDll_entrypoint_12(mem, &mem->unk8);
        }
        if (func_80800F40_chamazongoldhordeofficial(arg0, mem->unk8, mem->unkA[0])) {
            func_80800E18_chamazongoldhordeofficial(arg0);
        }
        func_80800C60_chamazongoldhordeofficial(arg0);
        break;
    case 2:
        func_80800E64_chamazongoldhordeofficial(arg0);
        if (func_80800F40_chamazongoldhordeofficial(arg0, mem->unkA[((u8 *)mem)[0x67] + 1], mem->unk28[((u8 *)mem)[0x67] + 1])) {
            func_80102424(arg0, 3);
        }
        func_80800C60_chamazongoldhordeofficial(arg0);
        break;
    case 3:
        func_80800E64_chamazongoldhordeofficial(arg0);
        func_80102924(arg0, (f32)(mem->unk57[((u8 *)mem)[0x67] + 1] * 2));
        func_80102B2C(arg0, time_getDelta() * 180.0f);
        if (func_80102CF4(arg0, 10.0f)) {
            func_80102424(arg0, 4);
        }
        func_80800C60_chamazongoldhordeofficial(arg0);
        break;
    case 4:
        _subaddieaudioquick_entrypoint_4(arg0, arg0->position, D_80801288_chamazongoldhordeofficial, D_808012A0_chamazongoldhordeofficial);
        _subaddieaudioquick_entrypoint_4(arg0, arg0->position, D_80801294_chamazongoldhordeofficial, D_808012BC_chamazongoldhordeofficial);
        func_80800A84_chamazongoldhordeofficial(arg0);
        if (func_80101DDC(arg0)) {
            func_80102424(arg0, 5);
        }
        func_80800C60_chamazongoldhordeofficial(arg0);
        break;
    case 5:
        func_80800E64_chamazongoldhordeofficial(arg0);
        func_80102924(arg0, (f32)(mem->unk57[((u8 *)mem)[0x67] + 1] * 2 + mem->unk6A * 120));
        func_80102B2C(arg0, time_getDelta() * 630.0f);
        if (func_80102CF4(arg0, 10.0f)) {
            if (mem->unk6A == 1) {
                mem->unk6A = -1;
            } else {
                mem->unk6A = 1;
            }
            func_80102424(arg0, 1);
        }
        func_80800C60_chamazongoldhordeofficial(arg0);
        break;
    case 6:
        func_80800C60_chamazongoldhordeofficial(arg0);
        func_80800E94_chamazongoldhordeofficial(arg0);
        break;
    case 7:
        func_8010CEAC(arg0);
        break;
    case 8:
        break;
    case 9:
        func_8010CEAC(arg0);
        break;
    case 10:
        charIdx = character_getActiveIndex();
        func_8010CEAC(arg0);
        if (!arg0->unk64_19) {
            if (func_800F5F7C(charIdx) < 10.0f) {
                if (func_800F56AC(charIdx) != 0x12) {
                    if (character_includedInTransformMask(charIdx, 1)) {
                        ml_vec3f_getVecFromYaw(sp3C, func_8010CD28(arg0), 400.0f);
                        ml_vec3f_add(sp3C, arg0->position);
                        func_8008F8B0();
                        func_8008F904(func_8010D5DC, arg0->unk0);
                        func_8008F8D8(1);
                        func_8008F990(sp3C, 300.0f);
                        _susubgame_entrypoint_6(arg0, (u8 *)actor_getAdditionalMem(arg0, 0) + 0x6C, 0x12, 0x60, 0);
                        func_80102424(arg0, 7);
                        arg0->unk64_19 = 1;
                    }
                }
            }
        }
        break;
    case 11:
        func_8010CEAC(arg0);
        func_80800E94_chamazongoldhordeofficial(arg0);
        func_800902E4(arg0->position, 500.0f, 0x1D9, &arg0);
        if (func_8008FE14() == 0x1D9) {
            if (func_80090818()) {
                ml_vec3f_getVecFromYaw(sp30, func_8010CD28(arg0), 200.0f);
                ml_vec3f_add(sp30, arg0->position);
                func_80090768(sp30);
                flag_setValueTrue(0x5A);
                _subaddiedialog_entrypoint_11(arg0->unk0, 0xF2D, 0xE, arg0->position, 0x31);
                func_80102424(arg0, 6);
            }
        }
        break;
    }
}

void _suexpression_entrypoint_8(Actor *, u32);
s32 _susubgame_entrypoint_2(Actor *, void *);
void _susubgame_entrypoint_4(Actor *, void *);
void *actor_getAdditionalMem(Actor *, u32);

void func_80800630_chamazongoldhordeofficial(Actor *arg0)
{
    void *p;

    _suexpression_entrypoint_8(arg0, 1);
    p = actor_getAdditionalMem(arg0, 0);
    if (_susubgame_entrypoint_2(arg0, (u8 *)p + 0x6C)) {
        p = actor_getAdditionalMem(arg0, 0);
        _susubgame_entrypoint_4(arg0, (u8 *)p + 0x6C);
    }
}

s16 *_gccubesearch_entrypoint_15(s32, s32, f32 *);
void _gspropctrl_entrypoint_11(Prop *, f32[3]);
s32 _gspropctrl_entrypoint_12(Prop *);

void func_80800690_chamazongoldhordeofficial(Actor *arg0)
{
    Prop *prop;

    prop = (Prop *)_gccubesearch_entrypoint_15(arg0->unk6C_9, arg0->unk6C_21, arg0->position);
    _gspropctrl_entrypoint_11(prop, arg0->position);
    arg0->rotation[1] = _gspropctrl_entrypoint_12(prop);
}

void func_80800CD8_chamazongoldhordeofficial(Actor *, s32, s32);
void func_80801060_chamazongoldhordeofficial(Actor *);
s32 func_80800C18_chamazongoldhordeofficial(void);
void func_80800E18_chamazongoldhordeofficial(Actor *);
void func_80102424(Actor *, s32);
void _capod_entrypoint_14(void);
void _glcutDll_entrypoint_6(u32, u32);
s32 _glcutDll_entrypoint_20();
f32 func_8010CD28(Actor *);
void ml_vec3f_assign_value(f32[3], f32, f32, f32);
void _gcdialogcamera_entrypoint_3(s32 *, f32);
void _gcdialogcamera_entrypoint_5(f32 *);
s32 _susubgame_entrypoint_3(Actor *, void *, s32, u32);
void _susubgame_entrypoint_5(Actor *, void *, s32, s32, s32);
void _susubgame_entrypoint_6(Actor *, void *, s32, s32, s32);
s32 _suexpression_entrypoint_7(Actor *, u32, s16);
void _suexpression_entrypoint_12(void *, f32, f32);
s32 flag_getValue(GameFlag);
void func_80108B04(Actor *, u32);
s32 _subaddiedialog_entrypoint_11(Unk80132ED0 *, u32, u32, f32 *, u32);
s32 activePlayer_getTransformation();
s32 func_800EA090(void);
void ml_vec3f_getVecFromYaw(f32[3], f32, f32);
void ml_vec3f_add(f32[3], f32[3]);
void func_8008F8B0();
void func_8008F8D8(s32);
void func_8008F904(void *, Unk80132ED0 *);
void func_8008F990(f32 *, f32);
void func_800904C8(s32);
void func_8010D5DC(void);

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/amazongoldhordeofficial/func_808006F8_chamazongoldhordeofficial.s")
#else
// NONMATCHING: arg0 kept in a3 with spills instead of s0 (frame/branch shape follow), jtbl label
s32 func_808006F8_chamazongoldhordeofficial(Actor *arg0, s32 arg1, s32 arg2)
{
    f32 sp3C[3];
    f32 sp30[3];

    switch (arg1) {
    case 0x2F: case 0x30: case 0x31: case 0x33: case 0x34: case 0x35: case 0x36: case 0x37:
    case 0x38: case 0x39: case 0x3A: case 0x3B: case 0x3C: case 0x3E: case 0x3F: case 0x40:
    case 0x41: case 0x42: case 0x43: case 0x44: case 0x45: case 0x46: case 0x47: case 0x48:
    case 0x49: case 0x4A: case 0x4B: case 0x4C: case 0x4D: case 0x4E: case 0x4F: case 0x50:
    case 0x51: case 0x52: case 0x54: case 0x55: case 0x56:
    default:
        return 0;
    case 0x3D:
        func_80801060_chamazongoldhordeofficial(arg0);
        return 1;
    case 0x2E:
        func_80800CD8_chamazongoldhordeofficial(arg0, ((s16 *)&arg2)[0], ((s16 *)&arg2)[1]);
        return 1;
    case 0xB:
        if (arg2 == 4) {
            _capod_entrypoint_14();
            _glcutDll_entrypoint_6(0x119, 0x34);
            return 4;
        }
        return 3;
    case 0x53:
        ml_vec3f_assign_value(sp3C, 0.0f, func_8010CD28(arg0), 0.0f);
        _gcdialogcamera_entrypoint_3(D_808011C0_chamazongoldhordeofficial, arg0->scale);
        _gcdialogcamera_entrypoint_5(sp3C);
        return 1;
    case 0x57:
        return _susubgame_entrypoint_3(arg0, (u8 *)actor_getAdditionalMem(arg0, 0) + 0x6C, arg2 & 0xFFFF, (u32)(arg2 & 0xFFFF0000) >> 16);
    case 0x95:
        _suexpression_entrypoint_7(arg0, 1, 0x31);
        _suexpression_entrypoint_12(actor_getAdditionalMem(arg0, 1), 80.0f, 10.0f);
        if (flag_getValue(0x5A) || _glcutDll_entrypoint_20()) {
            func_80102424(arg0, 6);
            if (!_glcutDll_entrypoint_20()) {
                func_80108B04(arg0, 0);
            }
            if (flag_getValue(0x59C)) {
                return 1;
            }
            if (_glcutDll_entrypoint_20()) {
                return 1;
            }
            _susubgame_entrypoint_5(arg0, (u8 *)actor_getAdditionalMem(arg0, 0) + 0x6C, 3, 1, 0x2000);
            _subaddiedialog_entrypoint_11(arg0->unk0, 0xF59, 0xE, arg0->position, 0x31);
            return 1;
        }
        if (func_80800C18_chamazongoldhordeofficial() && activePlayer_getTransformation() == 1) {
            func_80800690_chamazongoldhordeofficial(arg0);
            func_80102424(arg0, 0xA);
            return 1;
        }
        if (func_800EA090() == 1 && !flag_getValue(0x59C) && activePlayer_getTransformation() == 1) {
            func_80800690_chamazongoldhordeofficial(arg0);
            ml_vec3f_getVecFromYaw(sp30, arg0->rotation[1], 300.0f);
            ml_vec3f_add(sp30, arg0->position);
            func_8008F8B0();
            func_8008F904(func_8010D5DC, arg0->unk0);
            func_8008F8D8(1);
            func_8008F990(sp30, 300.0f);
            _susubgame_entrypoint_6(arg0, (u8 *)actor_getAdditionalMem(arg0, 0) + 0x6C, 0xF, 0x60, 0);
            func_80102424(arg0, 9);
            return 1;
        }
        func_80800E18_chamazongoldhordeofficial(arg0);
        return 1;
    case 0x32:
        func_800904C8(0x8D);
        if (arg0->unk70_10 == 9) {
            _subaddiedialog_entrypoint_11(arg0->unk0, 0xF0D, 0xE, arg0->position, 0x31);
        } else {
            func_80102424(arg0, 0xB);
        }
        return 1;
    }
}
#endif

s32 func_80101E14(Actor *, f32);
void _subaddieskeleton_entrypoint_2(Unk80132ED0 *, s16, f32 *);
f32 ml_normalizeAngle_f(f32);
s32 func_800BABB8(s32, f32 *, f32 *, f32, s32 *);
void func_800BA994(s32, s16, s16, s16, s32, s32, s16);
void func_800BA670(s32, s16);
void func_800BA22C(s32, s32);
extern s16 D_808012D0_chamazongoldhordeofficial[];
extern s32 D_808012DC_chamazongoldhordeofficial[];
extern s16 D_808012F4_chamazongoldhordeofficial[];
extern s32 D_808012FC_chamazongoldhordeofficial[];

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/amazongoldhordeofficial/func_80800A84_chamazongoldhordeofficial.s")
#else
// NONMATCHING: frame 8 too big, actor in s3 not s2, loop tail bne vs sltiu/bnez
void func_80800A84_chamazongoldhordeofficial(Actor *arg0)
{
    f32 sp54[5];
    s32 handle;
    u32 i;
    s16 *p;

    if (!arg0->unk7C_12) {
        return;
    }
    for (i = 0; i < 6; i++) {
        if (func_80101E14(arg0, *(f32 *)&D_808012DC_chamazongoldhordeofficial[i])) {
            _subaddieskeleton_entrypoint_2(arg0->unk0, D_808012D0_chamazongoldhordeofficial[i], sp54);
            sp54[3] = ml_normalizeAngle_f(arg0->rotation[1] + 180.0f - 45.0f);
            sp54[4] = ml_normalizeAngle_f(sp54[3] + 90.0f);
            p = D_808012F4_chamazongoldhordeofficial;
            while (*p != -1) {
                handle = func_800BABB8(0, sp54, NULL, 1.0f, D_808012FC_chamazongoldhordeofficial);
                func_800BA994(handle, 0x118, (s16)sp54[3], 0x258, 0x140, (s32)sp54[4], 0x320);
                func_800BA670(handle, *p);
                func_800BA22C(handle, 2);
                p++;
            }
            break;
        }
    }
}
#endif

s32 func_800F640C(s32, s32);

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/amazongoldhordeofficial/func_80800C18_chamazongoldhordeofficial.s")
#else
// NONMATCHING: the || result is kept in a0 (then moved to v0) instead of v0; epilogue scheduled differently
s32 func_80800C18_chamazongoldhordeofficial(void)
{
    return func_800F640C(character_getActiveIndex(), 0x1D9) || func_8008FE14() == 0x1D9;
}
#endif

s32 func_800F56AC(s32);
s32 flag_getValue(GameFlag);
s32 _subaddiedialog_entrypoint_7(Actor *, f32 *, s32 *);

extern s32 D_80801340_chamazongoldhordeofficial[];
extern s32 D_80801324_chamazongoldhordeofficial[];

s32 func_80800C60_chamazongoldhordeofficial(Actor *arg0)
{
    if (func_800F56AC(character_getActiveIndex()) == 0x12) {
        return 0;
    }
    if (flag_getValue(0x5A)) {
        _subaddiedialog_entrypoint_7(arg0, arg0->position, D_80801340_chamazongoldhordeofficial);
    } else {
        _subaddiedialog_entrypoint_7(arg0, arg0->position, D_80801324_chamazongoldhordeofficial);
    }
}

void _susubgame_entrypoint_4(Actor *, void *);
void collectable_spawnItem(u32, s32, f32 *, u32, Unk80132ED0 *);
void _capod_entrypoint_13(Unk80132ED0 *, Unk80132ED0 *, u32, u32);
void flag_setValueTrue(GameFlag);
void _glcutDll_entrypoint_6(u32, u32);
void func_80800E18_chamazongoldhordeofficial(Actor *);

void func_80800CD8_chamazongoldhordeofficial(Actor *arg0, s32 arg1, s32 arg2)
{
    void *p;

    switch (arg1) {
    case 0xF2D:
        p = actor_getAdditionalMem(arg0, 0);
        _susubgame_entrypoint_4(arg0, (u8 *)p + 0x6C);
        collectable_spawnItem(5, 1, NULL, 1, NULL);
        _capod_entrypoint_13(arg0->unk0, NULL, 4, 0x2830);
        break;
    case 0xF0D:
    case 0xF59:
        p = actor_getAdditionalMem(arg0, 0);
        _susubgame_entrypoint_4(arg0, (u8 *)p + 0x6C);
        flag_setValueTrue(0x59C);
        _glcutDll_entrypoint_6(0xB8, 0xD);
        break;
    case 0xF2E:
        break;
    default:
        func_80800E18_chamazongoldhordeofficial(arg0);
        break;
    }
}

s32 rand_iBounded(s32, s32);
void *actor_getAdditionalMem(Actor *, u32);
void func_80102424(Actor *, s32);

void func_80800DB4_chamazongoldhordeofficial(Actor *arg0, s32 arg1)
{
    u8 *p;

    p = actor_getAdditionalMem(arg0, 0);
    do {
        p[0x67] = rand_iBounded(0, p[0x48] - 1);
    } while (arg1 == p[0x67]);
    *(f32 *)((u8 *)arg0 + 0x24) = 700.0f;
}

void func_80800E18_chamazongoldhordeofficial(Actor *arg0)
{
    u8 *p;

    p = actor_getAdditionalMem(arg0, 0);
    func_80800DB4_chamazongoldhordeofficial(arg0, p[0x67]);
    func_80102424(arg0, 2);
    *(s16 *)(p + 8) = -0x3E7;
}

extern u32 D_808011D0_chamazongoldhordeofficial[];
extern u32 D_8080135C_chamazongoldhordeofficial[];
void _subaddieaudioquick_entrypoint_4(Actor *, f32 *, u32 *, u32 *);

void func_80800E64_chamazongoldhordeofficial(Actor *arg0)
{
    _subaddieaudioquick_entrypoint_4(arg0, arg0->position, D_808011D0_chamazongoldhordeofficial, D_8080135C_chamazongoldhordeofficial);
}

extern u32 D_80801368_chamazongoldhordeofficial[];
extern s32 D_80801380_chamazongoldhordeofficial[];
s32 func_80101E14(Actor *, f32);

void func_80800E94_chamazongoldhordeofficial(Actor *arg0)
{
    u8 *p;
    s32 ret;

    _subaddieaudioquick_entrypoint_4(arg0, arg0->position, D_808011D0_chamazongoldhordeofficial, D_80801368_chamazongoldhordeofficial);
    if (func_80101E14(arg0, 0.5f)) {
        p = actor_getAdditionalMem(arg0, 0);
        p[0x68]++;
        ret = _glcutDll_entrypoint_20() ? 1 : 5;
        if (ret < p[0x68]) {
            _subaddieaudioquick_entrypoint_2(arg0, arg0->position, D_80801380_chamazongoldhordeofficial);
            p[0x68] = 0;
        }
    }
}

s32 func_800F0064(f32 *, f32, f32 *);
f32 time_getDelta(void);
void func_80102924(Actor *, f32);
f32 func_80102D78(Actor *, f32 *);
void func_80102B2C(Actor *, f32);
s32 func_8010B990(Actor *, s32);
s32 func_80102CF4(Actor *, f32);

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/amazongoldhordeofficial/func_80800F40_chamazongoldhordeofficial.s")
#else
// NONMATCHING: 630.0f lands in .rodata not late_rodata, position-pointer spill 4 bytes low, && result in a0 not v0
s32 func_80800F40_chamazongoldhordeofficial(Actor *arg0, s32 arg1, s32 arg2)
{
    f32 sp34[3];
    f32 speed;
    s32 found;

    sp34[0] = arg1;
    sp34[1] = arg0->position[1];
    sp34[2] = arg2;
    if (func_800F0064(arg0->position, 200.0f, sp34)) {
        speed = time_getDelta() * 630.0f;
    } else {
        speed = time_getDelta() * 180.0f;
    }
    func_80102924(arg0, func_80102D78(arg0, sp34));
    func_80102B2C(arg0, speed);
    found = func_800F0064(arg0->position, 80.0f, sp34);
    if (!found) {
        func_8010B990(arg0, 0x201005);
    }
    return func_80102CF4(arg0, 10.0f) && found;
}
#endif

void ml_vec3f_getVecFromYaw(f32[3], f32, f32);
void ml_vec3f_add(f32[3], f32[3]);
Actor *func_80108528(s32, f32[3], s32, Actor **);
f32 func_800F1DCC(f32, f32);

void func_80801060_chamazongoldhordeofficial(Actor *arg0)
{
    f32 sp1C[3];
    Actor *sp18;

    ml_vec3f_getVecFromYaw(sp1C, arg0->rotation[1], 200.0f);
    ml_vec3f_add(sp1C, arg0->position);
    sp18 = func_80108528(0x1D9, sp1C, 0, &arg0);
    sp18->rotation[1] = func_800F1DCC(arg0->rotation[1], 180.0f);
}
