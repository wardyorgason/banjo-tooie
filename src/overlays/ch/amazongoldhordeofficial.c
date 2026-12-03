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

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/amazongoldhordeofficial/func_80800150_chamazongoldhordeofficial.s")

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

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/amazongoldhordeofficial/func_808006F8_chamazongoldhordeofficial.s")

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
