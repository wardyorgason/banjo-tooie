#include "common.h"
#include "core2/1EC8070.h"

extern ActorData D_80802434_chchuffy;
extern s32 D_808025A0_chchuffy;
extern s32 D_80802630_chchuffy;
extern s32 D_808025E4_chchuffy;
extern s32 D_80802690_chchuffy;
typedef struct {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
} Uffy8080247C;
extern Uffy8080247C D_8080247C_chchuffy[];
extern s32 func_80800110_chchuffy(s32);
extern s32 func_8080000C_chchuffy(s32);
void rom_read_word(u32, u32 *);
extern u32 D_808024B4_chchuffy[];
extern void func_808001DC_chchuffy(void);
extern s32 func_80800264_chchuffy(void);
extern void func_80800410_chchuffy(Actor*, s32);
extern void func_808017D4_chchuffy(Actor*, s32);
extern void func_808018F8_chchuffy(Actor*);
extern s32 flag_getValue(s32);
extern void flag_setValueTrue(s32);
extern void flag_setValueFalse(s32);
extern s32 map_getCurrent(void);
extern s32 func_800C2FDC(u8);
extern void func_800C3058(u8, s32);
extern u8 func_800C4350(u8, f32*, s16*);
extern void _sumumbofx_entrypoint_1(void*, s32);
extern Actor* func_80106790(Unk80132ED0*);
extern void ml_vec3f_copy(f32[3], f32[3]);
extern void actor_mark_delete(Actor*);
extern s32 D_808023DC_chchuffy[];
extern s16 D_8080247E_chchuffy[];
extern s32 func_800BBCB8(f32[3], f32[3], f32, s32, s32*);
extern void* actor_getAdditionalMem(Actor*, u32);
extern s32 _subaddiedialog_entrypoint_11(Unk80132ED0*, u32, u32, f32*, u32);
extern s32 _subaddieaudioloop_entrypoint_7(s32, f32*, s32, s32*, s32);
extern void _capod_entrypoint_13(Unk80132ED0*, Unk80132ED0*, u32, u32);
extern f32 func_800F1828(f32*, f32*);
extern f32 func_800F1DF4(f32[3], f32[3]);
extern void _glcutDll_entrypoint_21(void);
extern s32 _glcutDll_entrypoint_19(u32);
extern void _capod_entrypoint_14(void);
extern void func_800D9290();
extern void _chintrotext_entrypoint_2(s32);
extern f32 rand_fBounded(f32, f32);
extern s32 rand_iBounded(s32, s32);
extern f32 rand_f(void);
extern void func_8080059C_chchuffy(Actor*);
extern void func_80801CF8_chchuffy(Actor*, s32);
extern void func_80801D94_chchuffy(Actor*, s32);
extern void func_80802060_chchuffy(Actor*, Unk80132ED0*);
extern void func_80800FBC_chchuffy(Actor*);
extern s32 func_808016D0_chchuffy(Actor*);
extern s32 func_80800864_chchuffy(Actor*, s32, Unk80132ED0*);
extern void func_80802164_chchuffy(Actor*);
extern void func_80801DDC_chchuffy(Actor*);
extern void func_80801B8C_chchuffy(Actor*);
extern s32 func_80801FA4_chchuffy(Actor*, s32, s32);
extern s32 chchuffy_entrypoint_1(Unk80132ED0*, f32*, f32*);
extern void _gcsectionskip_entrypoint_1(s32, s32, s32, s32, s32);
extern void func_800F7F00(s32, f32*, f32*, f32, s32, s32, f32);
extern void func_8008FA94(f32*, f32*);
extern u32 func_800DB9B0(void);
extern u32 func_8010A654(Actor*, s32);
extern void func_8010D254(f32*);
extern int func_800F0064(f32*, f32, f32*);
extern u32 character_getActiveIndex(void);
extern s32 func_80800110_chchuffy(s32);
extern void func_8080167C_chchuffy(s32*);
extern void _glcutDll_entrypoint_24(u32, u32, u32);
extern s32 actor_disableCollision(Actor*);
extern s32 actor_enableCollision(Actor*);
extern void func_80102424(Actor*, s32);
extern s32 func_800DA9E4(s32, s32);
extern void flag_setValue(s32, s32);
extern void _glcutDll_entrypoint_6(u32, u32);
extern void func_80108B04(Actor*, u32);
extern s32 func_80102320(Actor*, f32, f32);
extern s32 func_80101E4C(Actor*, f32*);
extern s32 func_80101E14(Actor*, f32);
extern s32 activePlayer_includedInTransformMask(s32);
extern void _subaddieaudioquick_entrypoint_2(Actor*, f32*, s32*);
extern s32 _subaddieaudioquick_entrypoint_3(Actor*, f32*, u32*, f32);
extern s32 D_808024D0_chchuffy[];
extern s32 D_808024E8_chchuffy[];
extern s32 D_8080238C_chchuffy[];
extern s32 D_808023A0_chchuffy[];
extern s32 D_808023C8_chchuffy[];
extern s32 D_8080267C_chchuffy[];
extern s32 D_808026A4_chchuffy[];
extern s32 D_808026AC_chchuffy[];
extern f32 D_808026B0_chchuffy;
extern f32 D_808026B8_chchuffy;
extern f32 D_808026BC_chchuffy;
extern s32 D_808026C4_chchuffy[];
extern s32 D_808026D0_chchuffy[];
extern s32 D_808026DC_chchuffy[];
extern s32 D_808026E8_chchuffy[];
extern Actor* func_801084B0(s32, Actor**);
extern void func_80800818_chchuffy(Actor*, s32, s32);
extern void func_80801D3C_chchuffy(Actor*, s32);
extern void func_80801EAC_chchuffy(Actor*);
extern void func_80801F04_chchuffy(Actor*);
ActorData* chchuffy_entrypoint_0()
{
    return &D_80802434_chchuffy;
}
#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/uffy/func_8080000C_chchuffy.s")
#else
// NONMATCHING: frame 8 too big, one value spilled to s0, stack slots and register names differ
s32 func_8080000C_chchuffy(s32 arg0)
{
    u32 sp2C;
    u32 temp_a2;
    u32 temp_t6;

    arg0 = D_808024B4_chchuffy[arg0];
    temp_a2 = (arg0 & 0xFFFF) + 0xB0000000;
    temp_t6 = ((arg0 & 0xFFFF0000) >> 0x10);
    if (temp_a2 & 2)
    {
        temp_a2 = (temp_a2 >> 2) << 2;
        rom_read_word(temp_a2, &sp2C);
        arg0 = (sp2C & 0xFFFF0000) >> 0x10;
    }
    else
    {
        rom_read_word(temp_a2, &sp2C);
        arg0 = sp2C & 0xFFFF;
    }

    if (temp_t6 != 0)
    {
        temp_t6 += 0xB0000000;
        if (temp_t6 & 2)
        {
            temp_t6 = (temp_t6 >> 2) << 2;
            rom_read_word(temp_t6, &sp2C);
            arg0 += (sp2C & 0xFFFF0000) >> 0x10;
        }
        else
        {
            rom_read_word(temp_t6, &sp2C);
            arg0 += sp2C & 0xFFFF;
        }
    }
    return arg0 + 0xA0;
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/uffy/func_80800110_chchuffy.s")
#else
// NONMATCHING: branch-likely vs plain (beql/bnel vs beq/bne), loop-increment and delay-slot placement, result kept in v1 not v0
s32 func_80800110_chchuffy(s32 arg0)
{
    s32 map;
    u32 i;

    if (arg0 != 0 && arg0 != 1) {
        if (arg0 == 4) {
            map = map_getCurrent();
            for (i = 0; i < 7; i++) {
                if (func_8080000C_chchuffy(i) == map) {
                    break;
                }
            }
        }
    } else {
        s16* p = (s16*)((u8*)D_8080247C_chchuffy + arg0 * 2);
        for (i = 0; i < 7; i++, p += 4) {
            if (flag_getValue(*p) != 0) {
                break;
            }
        }
    }
    return (i < 7) ? (s32)i : -1;
}
#endif

void func_808001DC_chchuffy(void)
{
    s32 map = map_getCurrent();
    Uffy8080247C* p = D_8080247C_chchuffy;
    s32 i;

    for (i = 0; i < 7; i++, p++) {
        if (func_8080000C_chchuffy(i) == map) {
            flag_setValueTrue(p->unk0);
            flag_setValueFalse(p->unk2);
        } else {
            flag_setValueFalse(p->unk0);
        }
    }
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/uffy/func_80800264_chchuffy.s")
#else
// NONMATCHING: only register numbers differ (map in s1 not s3, table base in s3 not s1)
s32 func_80800264_chchuffy(void)
{
    s32 map = map_getCurrent();
    s32 i;

    for (i = 0; i < 7; i++) {
        if (func_8080000C_chchuffy(i) == map) {
            continue;
        }
        if (flag_getValue(D_8080247C_chchuffy[i].unk2) != 0) {
            return 1;
        }
    }
    return 0;
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/uffy/chchuffy_entrypoint_1.s")
#else
// NONMATCHING: frame 8 too big, outgoing spill slots shifted, v0/v1 choice for result
s32 chchuffy_entrypoint_1(Unk80132ED0* arg0, f32* arg1, f32* arg2)
{
    Actor* actor;
    u8* mem;
    s32 mode;

    actor = func_80106790(arg0);
    mem = (u8*)actor_getAdditionalMem(actor, 0);
    ml_vec3f_copy(arg1, (f32*)(mem + 0x4C));
    arg2[0] = 90.0f - func_800F1828((f32*)(mem + 0x4C), (f32*)(mem + 0x58));
    arg2[1] = func_800F1DF4((f32*)(mem + 0x4C), (f32*)(mem + 0x58));
    arg2[2] = 0.0f;
    mode = (u32)(*(u16*)((u8*)actor + 0x72)) >> 10;
    return (mode < 4) ? 1 : 0;
}
#endif

void func_808013E8_chchuffy(Actor*, f32*, f32*);

void func_80800398_chchuffy(Actor* arg0)
{
    u8* mem = (u8*)actor_getAdditionalMem(arg0, 0);
    f32 sp20[3];

    sp20[0] = 90.0f - func_800F1828((f32*)(mem + 0x4C), (f32*)(mem + 0x58));
    sp20[1] = func_800F1DF4((f32*)(mem + 0x4C), (f32*)(mem + 0x58));
    sp20[2] = 0.0f;
    func_808013E8_chchuffy(arg0, (f32*)(mem + 0x4C), sp20);
}

void func_80800410_chchuffy(Actor* arg0, s32 arg1)
{
    u8* base;
    f32 f;

    base = (u8*)actor_getAdditionalMem(arg0, 0);
    f = rand_fBounded(-13.0f, 13.0f);
    *(f32*)(base + arg1 * 12 + 0x154) = f;
    *(f32*)(base + arg1 * 12 + 0x158) = rand_fBounded(10.0f, 20.0f);
    *(f32*)(base + arg1 * 12 + 0x15C) = rand_fBounded(-13.0f, 13.0f);
    *(f32*)(base + arg1 * 12 + 0x1D0) = rand_fBounded(250.0f, 450.0f);
    ml_vec3f_copy((f32*)(base + arg1 * 12 + 0x64), (f32*)(base + 0x14));
    *(f32*)(base + arg1 * 12 + 0x6C) += 25.0f;
    *(f32*)(base + arg1 * 4 + 0x244) = rand_fBounded(0.2f, 0.4f);
    *(s32*)(base + arg1 * 4 + 0x27C) = rand_iBounded(0xB9, 0xFA);
    *(u8*)(base + arg1 + 0x26C) = rand_iBounded(0, 6);
}

void func_80800524_chchuffy(Actor* arg0)
{
    void* mem;
    s32 i;

    mem = actor_getAdditionalMem(arg0, 0);
    *(s32*)((u8*)mem + 0x2A8) = 0x9DD;
    for (i = 0; i < 10; i++) {
        func_80800410_chchuffy(arg0, i);
    }
    {
        u8* p = (u8*)arg0->unk0->unk0;
        *(u8*)(p + 0xA) = (*(u8*)(p + 0xA) & 0xFF07) | 0x18;
    }
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/uffy/func_8080059C_chchuffy.s")
#else
// NONMATCHING: only the loop pointer registers (s2..s6) and the float constants coming from .rodata not R_808022B8..CC
extern f32 time_getDelta(void);
void func_8080059C_chchuffy(Actor* arg0)
{
    u8* mem;
    f32 delta;
    f32 zero;
    s32 i;

    delta = time_getDelta();
    mem = (u8*)actor_getAdditionalMem(arg0, 0);
    zero = 0.0f;
    for (i = 0; i < 10; i++) {
        if (*(s32*)(mem + i * 4 + 0x27C) < 10) {
            if (zero < *(f32*)(mem + 0x278)) {
                func_80800410_chchuffy(arg0, i);
            } else {
                *(f32*)(mem + i * 12 + 0x1D0) = zero;
                ml_vec3f_clear((f32*)(mem + i * 12 + 0x154));
                ml_vec3f_copy((f32*)(mem + i * 12 + 0x64), (f32*)(mem + 0x14));
                *(f32*)(mem + i * 4 + 0x244) = zero;
            }
        }
        if (*(s32*)(mem + i * 4 + 0x27C) >= 0x3D) {
            *(f32*)(mem + i * 4 + 0x244) += 0.12f;
        } else {
            *(f32*)(mem + i * 12 + 0x1D0) -= 10.0f;
            *(f32*)(mem + i * 4 + 0x244) *= 0.9f;
        }
        *(s32*)(mem + i * 4 + 0x27C) -= rand_iBounded(6, 0xC);
        *(f32*)(mem + i * 12 + 0x154) += *(f32*)(mem + i * 12 + 0x1D0) * delta;
        *(f32*)(mem + i * 12 + 0x158) *= 1.1f;
        *(f32*)(mem + i * 12 + 0x15C) *= 1.1f;
        ml_vec3f_sum((f32*)(mem + i * 12 + 0xDC), (f32*)(mem + i * 12 + 0x64), (f32*)(mem + i * 12 + 0x154));
    }
    if (zero < *(f32*)(mem + 0x38)) {
        func_80800410_chchuffy(arg0, arg0->unk6C_0);
        arg0->unk6C_0 = (arg0->unk6C_0 + 1) & 0x1FF;
        if (arg0->unk6C_0 == 10) {
            *(f32*)(mem + 0x278) = 0.2f;
            arg0->unk6C_0 = 0;
        }
        *(f32*)(mem + 0x3C) = rand_fBounded(27000.0f, 30000.0f);
    } else {
        *(f32*)(mem + 0x278) -= time_getDelta();
    }
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/uffy/func_80800818_chchuffy.s")
#else
// NONMATCHING: only the scratch register names differ (t9/t0 vs t0/t1).
void func_80800818_chchuffy(Actor* arg0, s32 arg1, s32 arg2)
{
    arg2 |= 4;
    _subaddiedialog_entrypoint_11(arg0->unk0, arg1, arg2, arg0->position, 0x6F);
    *(u8*)((u8*)arg0 + 0x74) |= 0x40;
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/uffy/func_80800864_chchuffy.s")
#else
// NONMATCHING: scratch register numbers only, plus one reload of arg0 for the func_80800818 call
typedef struct {
    u32 unk18_0 : 11;
    u32 unk18_11 : 4;
    u32 unk18_15 : 17;
} UffyUnk18;

s32 func_80800864_chchuffy(Actor* arg0, s32 arg1, Unk80132ED0* arg2)
{
    Actor* spawn;
    Actor* child;

    switch (arg1) {
    case 0x3D:
        spawn = func_801084B0(0x316, &arg0);
        arg0->unk3C = spawn->unk0;
        spawn->unk3C = arg0->unk0;
        break;
    case 0x3E:
        if (arg0->unk3C == NULL) {
            break;
        }
        child = func_80106790(arg0->unk3C);
        if (arg2->unk24_22 != 0) {
            break;
        }
        switch (((UffyUnk18*)((u8*)arg0->unk0 + 0x18))->unk18_11) {
        case 1:
            *(u8*)((u8*)child + 0x65) |= 0x10;
            if (activePlayer_includedInTransformMask(1)) {
                _gcsectionskip_entrypoint_1(0, 0, 0, 1, 0);
                break;
            }
            if (arg0->unk74_30) {
                break;
            }
            func_80800818_chchuffy(arg0, 0x121E, 0);
            break;
        case 2:
            *(u8*)((u8*)child + 0x65) |= 8;
            if (activePlayer_includedInTransformMask(-1)) {
                _gcsectionskip_entrypoint_1(0, 0, 0, 2, 0);
            }
            break;
        }
        break;
    default:
        return 0;
    }
    return 1;
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/uffy/func_808009CC_chchuffy.s")
#else
// NONMATCHING: jtbl/R_ labels come out as .rodata, one spill slot 32 vs 36, scratch regs t7/t8 vs t6/t7, final mem reload in v0 vs t9
extern f32 func_80101F24(Actor*);
extern s32 func_801022E4(Actor*);
extern s32 func_80101DDC(Actor*);
extern void func_80103140(Actor*, u32, u16);
extern void func_80090734(s32, f32*);
extern void func_800E1610(s32, f32, f32, f32*);
extern f32 _sumumbofx_entrypoint_22(void*);
extern void func_800FE844(u32);
extern void func_800FE734(u32);
extern f32 time_getDelta(void);
extern void _glcutDll_entrypoint_17(void);
extern void _chbaddiesetup_entrypoint_1(s32*, s32);
extern void _chchuffyglow_entrypoint_0(s32);
extern void func_8080130C_chchuffy(Actor*);
extern void func_8080115C_chchuffy(Actor*);
extern s32 D_80802320_chchuffy[];
extern u32 D_80802334_chchuffy[];
extern u32 D_80802348_chchuffy[];
extern s32 D_8080235C_chchuffy[];
extern s32 D_80802374_chchuffy[];

void func_808009CC_chchuffy(Actor* arg0)
{
    u8* mem;
    Actor* child;

    mem = (u8*)actor_getAdditionalMem(arg0, 0);
    switch ((u32)*(u16*)((u8*)arg0 + 0x72) >> 10) {
    case 1:
        if (flag_getValue(0x9DE) == 0) {
            break;
        }
        flag_setValue(0x9DE, 0);
        _capod_entrypoint_13(arg0->unk0, 0, 0, 0);
        func_80090734(2, (f32*)(mem + 0x2C));
        func_8080130C_chchuffy(arg0);
        func_808017D4_chchuffy(arg0, 2);
        *(f32*)(mem + 4) = 0.0f;
        _chbaddiesetup_entrypoint_1((s32*)_chchuffyglow_entrypoint_0, (s32)arg0->unk0);
        break;
    case 2:
        func_80800398_chchuffy(arg0);
        break;
    case 3:
        func_80800398_chchuffy(arg0);
        flag_setValueTrue(0x95);
        flag_setValueTrue(0x4ED);
        child = func_80106790(arg0->unk3C);
        func_80103140(child, 0x87A, child->unk0->unk16);
        actor_enableCollision(child);
        if (func_80101E14(arg0, 0.73f) || func_80101E14(arg0, 0.75f)) {
            func_800E1610(2, 100.0f, 0.65f, (f32*)(mem + 0x20));
            _subaddieaudioquick_entrypoint_2(arg0, arg0->position, D_80802320_chchuffy);
        }
        _subaddieaudioquick_entrypoint_3(arg0, arg0->position, D_80802334_chchuffy, 0.9f);
        _subaddieaudioquick_entrypoint_3(arg0, arg0->position, D_80802348_chchuffy, 0.95f);
        if (func_80101F24(arg0) < 0.1f) {
            if (rand_f() < 0.04f) {
                _subaddieaudioquick_entrypoint_2(arg0, (f32*)(mem + 0x4C), D_8080235C_chchuffy);
            }
        } else if (func_80101F24(arg0) < 0.95f) {
            if (rand_f() < 0.04f) {
                _subaddieaudioquick_entrypoint_2(arg0, (f32*)(mem + 0x4C), D_80802374_chchuffy);
            }
        }
        if (func_80101E14(arg0, 0.95f)) {
            flag_setValue(0x9DF, 1);
        }
        break;
    case 4:
        func_80800398_chchuffy(arg0);
        if (_sumumbofx_entrypoint_22(actor_getAdditionalMem(arg0, 1)) < 0.05f) {
            _sumumbofx_entrypoint_1(arg0, 1);
            func_808017D4_chchuffy(arg0, 5);
        }
        /* fall through */
    case 5:
        if (*(f32*)(mem + 4) < 20000.0f) {
            *(f32*)(mem + 4) = *(f32*)(mem + 4) + 250.0f;
        }
        break;
    case 6:
        if (*(f32*)(mem + 0x38) <= 0.0f) {
            func_808017D4_chchuffy(arg0, 7);
        }
        break;
    case 7:
        if (10000.0f < *(f32*)(mem + 4)) {
            *(f32*)(mem + 4) = *(f32*)(mem + 4) - 250.0f;
        }
        if (func_80101DDC(arg0)) {
            flag_setValue(0x66B, 1);
            if (flag_getValue(0x6B7)) {
                _glcutDll_entrypoint_17();
                _capod_entrypoint_14();
            } else {
                _glcutDll_entrypoint_24(func_8080000C_chchuffy(func_80800110_chchuffy(1)), -1, 0x70);
                func_800FE844(0);
                func_800FE734(0);
            }
        }
        break;
    case 8:
        if (0.75f < func_80101F24(arg0)) {
            if (*(f32*)(mem + 4) < 20000.0f) {
                *(f32*)(mem + 4) = *(f32*)(mem + 4) + 250.0f;
            }
        }
        if (arg0->unk74_30) {
            if (0.0f < arg0->unk58) {
                arg0->unk58 = arg0->unk58 - time_getDelta();
            } else {
                if (func_808016D0_chchuffy(arg0) == 0) {
                    _glcutDll_entrypoint_17();
                    _capod_entrypoint_14();
                }
                func_808017D4_chchuffy(arg0, 5);
            }
        } else if (func_80101DDC(arg0)) {
            *(u8*)((u8*)arg0 + 0x74) |= 0x40;
            arg0->unk58 = 2.0f;
        }
        break;
    }
    switch (func_801022E4(arg0)) {
    case 0x99:
        func_8080115C_chchuffy(arg0);
        break;
    case 0x9A:
        func_80800FBC_chchuffy(arg0);
        break;
    }
    *(f32*)(mem + 0x38) = *(f32*)(mem + 0x38) - time_getDelta();
}
#endif

void func_80800EF4_chchuffy(Actor* arg0)
{
    s32 v = func_80800110_chchuffy(4);
    if (D_8080247C_chchuffy[v].unk4 != -1) {
        _capod_entrypoint_13(arg0->unk0, 0, D_8080247C_chchuffy[v].unk4, 0x2830);
    }
}

void func_80800F54_chchuffy(Actor* arg0)
{
    s32 v = func_80800110_chchuffy(4);
    if (D_8080247C_chchuffy[v].unk6 != -1) {
        _capod_entrypoint_13(arg0->unk0, 0, D_8080247C_chchuffy[v].unk6, 0x2830);
        _chintrotext_entrypoint_2(1);
    }
}

void func_80800FBC_chchuffy(Actor* arg0)
{
    u8* mem = (u8*)actor_getAdditionalMem(arg0, 0);

    if (rand_f() < 0.25f) {
        func_80801D3C_chchuffy(arg0, 1);
    }
    func_8080059C_chchuffy(arg0);
    if (func_80102320(arg0, 0.65f, 0.72f)) {
        func_80801EAC_chchuffy(arg0);
    }
    func_80801F04_chchuffy(arg0);
    func_80801DDC_chchuffy(arg0);
    if (func_80101E4C(arg0, D_808024D0_chchuffy)) {
        _subaddieaudioquick_entrypoint_2(arg0, (f32*)(mem + 8), D_8080238C_chchuffy);
        func_80801D94_chchuffy(arg0, 5);
        *(f32*)(mem + 0x38) = 0.3f;
    }
    if (func_80101E4C(arg0, D_808024E8_chchuffy)) {
        _subaddieaudioquick_entrypoint_2(arg0, (f32*)(mem + 8), D_8080238C_chchuffy);
    }
    if (func_80101E14(arg0, 0.925f) || func_80101E14(arg0, 0.965f)) {
        _subaddieaudioquick_entrypoint_2(arg0, (f32*)(mem + 0x2C), D_808023A0_chchuffy);
        func_80801CF8_chchuffy(arg0, 5);
    }
    if (func_80101E14(arg0, 0.7f)) {
        *(f32*)(mem + 0x38) = 3.0f;
    }
    _subaddieaudioquick_entrypoint_3(arg0, (f32*)(mem + 0x4C), D_808023C8_chchuffy, 0.88f);
}

extern s32 D_808024FC_chchuffy[];
extern s32 D_80802534_chchuffy[];
void func_8080115C_chchuffy(Actor* arg0)
{
    u8* mem = (u8*)actor_getAdditionalMem(arg0, 0);

    if (rand_f() < 0.25f) {
        func_80801D3C_chchuffy(arg0, 1);
    }
    func_80801F04_chchuffy(arg0);
    func_8080059C_chchuffy(arg0);
    if ((u32)*(u16*)((u8*)arg0 + 0x72) >> 10 == 5) {
        return;
    }
    if (func_80102320(arg0, 0.21f, 0.31f)) {
        func_80801EAC_chchuffy(arg0);
    }
    func_80801DDC_chchuffy(arg0);
    if (func_80101E4C(arg0, D_808024FC_chchuffy)) {
        _subaddieaudioquick_entrypoint_2(arg0, (f32*)(mem + 8), D_8080238C_chchuffy);
        func_80801D94_chchuffy(arg0, 5);
        *(f32*)(mem + 0x38) = 0.3f;
    }
    if (func_80101E4C(arg0, D_80802534_chchuffy)) {
        _subaddieaudioquick_entrypoint_2(arg0, (f32*)(mem + 8), D_8080238C_chchuffy);
    }
    if (func_80101E14(arg0, 0.02f) || func_80101E14(arg0, 0.035f)) {
        _subaddieaudioquick_entrypoint_2(arg0, (f32*)(mem + 0x2C), D_808023A0_chchuffy);
        func_80801CF8_chchuffy(arg0, 5);
    }
    if (func_80101E14(arg0, 0.59f) || func_80101E14(arg0, 0.49f)) {
        _subaddieaudioquick_entrypoint_2(arg0, (f32*)(mem + 0x20), D_808023C8_chchuffy);
    }
}

typedef struct {
    s32 unk0;
    s32 unk4;
} UffyPair8;

s32 _chmumbopad_entrypoint_0(s32);
void _sumumbofx_entrypoint_0(void*, s32, s32, s32);
void _sumumbofx_entrypoint_2(void*);
void _sumumbofx_entrypoint_12(void*, f32*, f32*, f32*);
void _sumumbofx_entrypoint_15(void*, f32);
void _sumumbofx_entrypoint_24(void*, f32);
extern s32 D_80802568_chchuffy[];
extern s32 D_80802570_chchuffy[];
extern s32 D_8080257C_chchuffy[];

void func_8080130C_chchuffy(Actor* arg0)
{
    void* mem;
    s32 sp34[2];
    Vec3f sp28;
    Vec3f sp1C;

    _sumumbofx_entrypoint_0(arg0, 1, 0x41, (s16)_chmumbopad_entrypoint_0(0));
    mem = actor_getAdditionalMem(arg0, 1);
    _sumumbofx_entrypoint_2(mem);
    _sumumbofx_entrypoint_24(mem, 2.25f);
    _sumumbofx_entrypoint_15(mem, 3.0f);
    *(UffyPair8*)sp34 = *(UffyPair8*)D_80802568_chchuffy;
    sp28 = *(Vec3f*)D_80802570_chchuffy;
    sp1C = *(Vec3f*)D_8080257C_chchuffy;
    _sumumbofx_entrypoint_12(mem, sp28.f, (f32*)sp34, sp1C.f);
}

extern void _sumumbofx_entrypoint_6(void*, f32, f32, s32, s32, Vec3f*, Vec3f*, Vec3f*);
extern s32 _sumumbofx_entrypoint_27(void*);
extern s32 _sumumbofx_entrypoint_5(void*, f32);
extern void _sumumbofx_entrypoint_18(void*, f32);
extern void _sumumbofx_entrypoint_16(void*, f32);
extern void _sumumbofx_entrypoint_11(void*, Vec3f*);
extern void _sumumbofx_entrypoint_14(void*);
extern void _chglowbo_entrypoint_6(void);
extern s32 func_80101DDC(Actor*);
extern void func_80090708(s32);
extern Vec3f D_80802588_chchuffy;
extern Vec3f D_80802594_chchuffy;

void func_808013E8_chchuffy(Actor* arg0, f32* arg1, f32* arg2)
{
    u8* mem = (u8*)actor_getAdditionalMem(arg0, 1);
    Vec3f sp58;
    Vec3f sp4C;
    Vec3f sp40;
    Vec3f sp34;

    sp58 = D_80802588_chchuffy;
    sp4C = D_80802594_chchuffy;
    func_8010D254((f32*)&sp40);
    ml_vec3f_assign_value((f32*)&sp58, 0.0f, -675.0f, -155.0f);
    _sumumbofx_entrypoint_6(mem, 700.0f, 300.0f, 0, 0x14, &sp58, (Vec3f*)arg1, (Vec3f*)arg2);
    ml_vec3f_clear((f32*)&sp58);
    _sumumbofx_entrypoint_6(mem, 900.0f, 150.0f, 0x14, 0x2D, &sp58, (Vec3f*)arg1, (Vec3f*)arg2);
    ml_vec3f_assign_value((f32*)&sp58, 160.0f, -150.0f, 260.0f);
    _sumumbofx_entrypoint_6(mem, 750.0f, 45.0f, 0x2D, 0x37, &sp58, (Vec3f*)arg1, (Vec3f*)arg2);
    ml_vec3f_assign_value((f32*)&sp58, 160.0f, 650.0f, 235.0f);
    _sumumbofx_entrypoint_6(mem, 275.0f, 90.0f, 0x37, 0x41, &sp58, (Vec3f*)arg1, (Vec3f*)arg2);
    switch ((u32)*(u16*)((u8*)arg0 + 0x72) >> 10) {
    case 2:
        if (_sumumbofx_entrypoint_27(mem)) {
            if (_sumumbofx_entrypoint_5(mem, 4.6f)) {
                _sumumbofx_entrypoint_18(mem, 4.0f);
                func_808017D4_chchuffy(arg0, 3);
            }
        }
        break;
    case 3:
        if (func_80101E14(arg0, 0.8f)) {
            _chglowbo_entrypoint_6();
        }
        if (func_80101DDC(arg0)) {
            _sumumbofx_entrypoint_16(mem, 2.0f);
            func_808017D4_chchuffy(arg0, 4);
            func_80090708(0);
        }
        break;
    }
    ml_vec3f_copy((f32*)&sp34, (f32*)((u8*)arg0 + 0x18));
    sp34.pos.y += 500.0f;
    _sumumbofx_entrypoint_11(mem, &sp34);
    _sumumbofx_entrypoint_14(mem);
}

void func_8080167C_chchuffy(s32* arg0)
{
    if (_glcutDll_entrypoint_19(0x72) != 0) {
        _capod_entrypoint_14();
        func_800D9290();
        _glcutDll_entrypoint_21();
    } else {
        *arg0 = 0xD0;
    }
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/uffy/func_808016D0_chchuffy.s")
#else
// NONMATCHING: only branch-likely vs plain branch (beqzl/bnezl) and the trailing return layout differ
s32 func_808016D0_chchuffy(Actor* arg0)
{
    s32 map = map_getCurrent();

    switch (map) {
    case 0xEC:
        if (!flag_getValue(0x98)) {
            return 0;
        }
        if (flag_getValue(0x588)) {
            return 0;
        }
        if (flag_getValue(0x8A)) {
            return 0;
        }
        func_8080167C_chchuffy(&map);
        _glcutDll_entrypoint_24(0xEA, map, 0x1F);
        return 1;
    case 0x114:
        if (flag_getValue(0x588)) {
            func_8080167C_chchuffy(&map);
            _glcutDll_entrypoint_24(0x114, -1, 0x35);
            return 1;
        }
        if (!flag_getValue(0x189)) {
            return 0;
        }
        if (!flag_getValue(0x15E)) {
            return 0;
        }
        func_8080167C_chchuffy(&map);
        _glcutDll_entrypoint_24(0x114, -1, 0x38);
        return 1;
    }
    return 0;
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/uffy/func_808017D4_chchuffy.s")
#else
// NONMATCHING: 1.2f resolves to .rodata not R_80802318 (earlier float users are pragmas); t9/t0 vs t0/t1
void func_808017D4_chchuffy(Actor* arg0, s32 arg1)
{
    u8* mem = (u8*)actor_getAdditionalMem(arg0, 0);
    s32 state = (u32)*(u16*)((u8*)arg0 + 0x72) >> 10;

    if (state == 5) {
        actor_disableCollision(arg0);
    }
    func_80102424(arg0, arg1);
    state = (u32)*(u16*)((u8*)arg0 + 0x72) >> 10;
    switch (state) {
    case 6:
        func_80800EF4_chchuffy(arg0);
        *(f32*)(mem + 0x38) = 1.2f;
        break;
    case 8:
        flag_setValue(0x6E4, flag_getValue(0x6B7));
        if (func_800DA9E4(0x6B7, 0)) {
            _glcutDll_entrypoint_6(map_getCurrent(), 0x72);
        }
        *(u8*)((u8*)arg0 + 0x74) &= ~0x40;
        func_80800F54_chchuffy(arg0);
        func_808001DC_chchuffy();
        break;
    case 5:
        actor_enableCollision(arg0);
        break;
    case 1:
        actor_enableCollision(arg0);
        break;
    }
}
#endif

void func_808018F8_chchuffy(Actor* arg0)
{
    s32 idx = func_80800110_chchuffy(4);

    if (flag_getValue(D_8080247C_chchuffy[idx].unk0)) {
        if (func_80800264_chchuffy()) {
            func_808017D4_chchuffy(arg0, 6);
        } else {
            func_808017D4_chchuffy(arg0, 5);
        }
    } else if (flag_getValue(*(s16*)((u8*)D_8080247E_chchuffy + idx * 8))) {
        func_808017D4_chchuffy(arg0, 8);
    } else {
        actor_mark_delete(arg0);
    }
}

extern s32 _sumumbofx_entrypoint_10(void*);
extern void _sumumbofx_entrypoint_8(void*, s32);
extern void func_800DF5D8(u32, u32, u32, s32);
extern void func_80101870(Actor*, void*);
extern void func_800DBEFC(void*, s32, f32*);
extern void func_800E2588(u32);
extern void func_800E2594(u32, void*);
extern void func_800E2720(void*, u8, s32, void*, f32*, s32);
extern void func_800E2A14(s32);

void func_808019A4_chchuffy(Actor* arg0, s32 arg1)
{
    u8* mem = (u8*)actor_getAdditionalMem(arg0, 0);
    s32 i;
    s32 v;
    f32 sp58[3];

    ml_vec3f_clear(arg0->position);
    if (actor_getAdditionalMem(arg0, 1) != NULL) {
        v = _sumumbofx_entrypoint_10(actor_getAdditionalMem(arg0, 1));
        func_800DF5D8(v, 0xFF, v, 0xFF);
    }
    func_80101870(arg0, (void*)arg1);
    func_800DBEFC(arg0->unk0->unk4, 7, (f32*)(mem + 0x14));
    func_800DBEFC(arg0->unk0->unk4, 5, (f32*)(mem + 8));
    func_800DBEFC(arg0->unk0->unk4, 8, (f32*)(mem + 0x20));
    func_800DBEFC(arg0->unk0->unk4, 4, (f32*)(mem + 0x2C));
    func_800DBEFC(arg0->unk0->unk4, 0xA, (f32*)(mem + 0x4C));
    func_800DBEFC(arg0->unk0->unk4, 9, (f32*)(mem + 0x58));
    if (actor_getAdditionalMem(arg0, 1) != NULL) {
        _sumumbofx_entrypoint_8(actor_getAdditionalMem(arg0, 1), arg1);
    }
    if ((s32)((u32)*(u16*)((u8*)arg0 + 0x72) >> 10) < 6) {
        return;
    }
    func_800E2588(1);
    v = (s32)asset_load(*(s32*)(mem + 0x2A8));
    func_800E2594(arg1, (void*)v);
    for (i = 0; i < 10; i++) {
        sp58[0] = *(f32*)(mem + i * 4 + 0x244);
        sp58[1] = *(f32*)(mem + i * 4 + 0x244);
        sp58[2] = *(f32*)(mem + i * 4 + 0x244);
        func_800E2720((void*)arg1, *(u8*)(mem + i + 0x26C), 0, (void*)(mem + i * 12 + 0xDC), sp58,
                      *(s32*)(mem + i * 4 + 0x27C));
    }
    func_800E2A14(arg1);
}

void func_80801B8C_chchuffy(Actor* arg0)
{
    u8* mem = (u8*)actor_getAdditionalMem(arg0, 0);

    mem[1] = 0;
    *(f32*)(mem + 0x3C) = 0.0f;
    *(f32*)(mem + 4) = 20000.0f;
    mem[0] = 0;
    *(f32*)(mem + 0x48) = 1.0f;
    func_80800524_chchuffy(arg0);
    if (map_getCurrent() == 0xD7) {
        if (func_80800110_chchuffy(0) == -1) {
            if (!flag_getValue(0x95)) {
                func_808017D4_chchuffy(arg0, 1);
            } else {
                func_808017D4_chchuffy(arg0, 5);
            }
        } else {
            func_808018F8_chchuffy(arg0);
        }
    } else {
        func_808018F8_chchuffy(arg0);
    }
    if (!arg0->unk64_17) {
        func_80108B04(arg0, 0);
    }
}

void func_80801C78_chchuffy(Actor* arg0)
{
    u8* mem = (u8*)actor_getAdditionalMem(arg0, 0);

    if (mem[0] != 0) {
        func_800C2FDC(mem[0]);
        mem[0] = 0;
    }
    if (mem[1] != 0) {
        func_800C2FDC(mem[1]);
        mem[1] = 0;
    }
    if (actor_getAdditionalMem(arg0, 1) != NULL) {
        _sumumbofx_entrypoint_1(arg0, 1);
    }
}

void func_80801CF8_chchuffy(Actor* arg0, s32 arg1)
{
    void* mem = actor_getAdditionalMem(arg0, 0);
    func_800BBCB8((f32*)((u8*)mem + 0x2C), NULL, 1.0f, arg1, &D_808025A0_chchuffy);
}

void func_80801D3C_chchuffy(Actor* arg0, s32 arg1)
{
    f32* mem = (f32*)actor_getAdditionalMem(arg0, 0);
    if (arg0->unk7C_12) {
        func_800BBCB8(mem + 2, NULL, 1.0f, arg1, &D_808025E4_chchuffy);
    }
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/uffy/func_80801D94_chchuffy.s")
#else
// NONMATCHING: original also homes arg0 (sw a0,0x20(sp)) at entry; mine omits it.
void func_80801D94_chchuffy(Actor* arg0, s32 arg1)
{
    f32* mem = (f32*)actor_getAdditionalMem(arg0, 0);
    func_800BBCB8(mem + 2, NULL, 1.0f, arg1, &D_80802630_chchuffy);
}
#endif

void func_80801DDC_chchuffy(Actor* arg0)
{
    u8* mem = (u8*)actor_getAdditionalMem(arg0, 0);

    if (arg0->unk5F == 0) {
        arg0->unk5F = func_800C4350(0, (f32*)(mem + 0x14), (s16*)D_8080267C_chchuffy);
    } else {
        if (*(f32*)(mem + 0x3C) > 2000.0f && arg0->unk7C_12 != 0) {
            func_800C3058(arg0->unk5F, *(f32*)(mem + 0x3C));
            func_800C4350(arg0->unk5F, (f32*)(mem + 0x14), NULL);
        }
        *(f32*)(mem + 0x3C) -= 1000.0f;
    }
}

void func_80801EAC_chchuffy(Actor* arg0)
{
    u8* mem = (u8*)actor_getAdditionalMem(arg0, 0);
    *(u8*)mem = _subaddieaudioloop_entrypoint_7(*(u8*)mem, (f32*)(mem + 0x20), 1, &D_80802690_chchuffy, arg0->unk70_0);
}

void func_80801F04_chchuffy(Actor* arg0)
{
    u8* mem = (u8*)actor_getAdditionalMem(arg0, 0);

    if (mem[1] == 0) {
        mem[1] = func_800C4350(0, (f32*)(mem + 0x20), (s16*)D_808023DC_chchuffy);
    } else {
        func_800C3058(mem[1], (s32)*(f32*)(mem + 4));
        func_800C4350(mem[1], (f32*)(mem + 0x20), NULL);
    }
}

void func_80801F84_chchuffy(Actor* arg0)
{
    ml_vec3f_clear(arg0->position);
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/uffy/func_80801FA4_chchuffy.s")
#else
// NONMATCHING: arg2 re-materialised from a2 instead of homed at sp+0x20, and the merged return-1 blocks sit at different points
s32 func_80801FA4_chchuffy(Actor* arg0, s32 arg1, s32 arg2)
{
    switch (arg1) {
    case 0x95:
        func_80103140(arg0, (u16)(flag_getValue(0x95) ? 0x87A : 0x879), arg0->unk0->unk16);
        actor_setCollision(arg0, flag_getValue(0x95));
        return 1;
    case 0x2E:
        *(u8*)((u8*)arg0 + 0x74) &= ~0x40;
        return 1;
    case 0x3E:
        func_80802060_chchuffy(arg0, (Unk80132ED0*)arg2);
        return 1;
    }
    return 0;
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/uffy/func_80802060_chchuffy.s")
#else
// NONMATCHING: only local stack-slot offsets differ (sp1C/sp2C/sp38/ch at 28/44/56/40 vs 60/44/32/56)
void func_80802060_chchuffy(Actor* arg0, Unk80132ED0* arg1)
{
    f32 sp1C[3];
    s32 ch;
    f32 sp2C[3];
    f32 sp38[3];
    s16* prop;

    ch = (u32)*(u16*)((u8*)arg1 + 0x1A) >> 5;
    if (!character_isStable(ch)) {
        return;
    }
    if ((u32)func_800F55D0(ch) != (u32)arg0->unk0) {
        return;
    }
    character_getCoords(ch, sp38);
    prop = _gccubesearch_entrypoint_6(D_808026A4_chchuffy, (s32)sp38);
    if (prop != NULL) {
        _gspropctrl_entrypoint_11((Prop*)prop, sp2C);
    } else {
        chchuffy_entrypoint_1(arg0->unk3C, sp2C, sp1C);
        if (sp38[2] < sp2C[2]) {
            ml_translateAngleDist(sp2C, arg0->rotation[1] - 180.0f, 500.0f);
        } else {
            ml_translateAngleDist(sp2C, arg0->rotation[1], 500.0f);
        }
        sp2C[0] = sp38[0];
    }
    func_800F77E8(ch, sp2C);
}
#endif

void func_80802164_chchuffy(Actor* arg0)
{
    f32 sp2C[3];

    func_8010A654(arg0, func_800DB9B0() < 1);
    if (flag_getValue(0x95)) {
        func_8010D254(sp2C);
        if (func_800F0064(sp2C, 130.0f, (f32*)D_808026AC_chchuffy)) {
            if (D_808026B0_chchuffy < sp2C[1] && sp2C[1] <= D_808026BC_chchuffy) {
                func_800F7F00(character_getActiveIndex(), (f32*)D_808026AC_chchuffy, &D_808026B8_chchuffy, 80.0f, 2, 2, 0.0f);
            }
        }
        if (arg0->unk64_20) {
            if (!activePlayer_includedInTransformMask(1)) {
                func_8008FA94((f32*)D_808026C4_chchuffy, (f32*)D_808026D0_chchuffy);
            }
        }
        if (arg0->unk64_19) {
            if (!activePlayer_includedInTransformMask(-1)) {
                func_8008FA94((f32*)D_808026DC_chchuffy, (f32*)D_808026E8_chchuffy);
            }
        }
    }
}

extern ActorData D_808026F4_chchuffy;
ActorData* chchuffy_entrypoint_2()
{
    return &D_808026F4_chchuffy;
}
