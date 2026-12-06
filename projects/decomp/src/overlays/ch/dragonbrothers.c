#include "common.h"
#include "su/baddiedraw25d.h"
#include "su/baddieaudioquick.h"

void func_800E24D8(s32);
void func_800DF744(s32, s32);
void func_80101870(Actor*, void*);
s32 func_80090248();
s32 func_8008FA2C(s32, s32);
f32 func_800F1DCC(f32, f32);
void func_80801A4C_chdragonbrothers(Actor*, f32);
void* actor_getAdditionalMem(Actor*, u32);
s32 func_800F5EF8(s32);
s32 _ncpod_entrypoint_17(s32, s32);
void func_808008C8_chdragonbrothers(Actor*);
extern f32 D_80805A50_chdragonbrothers[];
extern s32 D_80805488_chdragonbrothers[];
void func_808012B4_chdragonbrothers(Actor*, s32);
void func_80101FDC(Actor*, u32);

s32 func_800C05B8(s32, s32, f32*, Unk80132ED0*, s32, s32, s32);
void func_8008FFBC(f32*);
f32 ml_vec2f_magnitude_sq(f32*);
f32 ml_map_f(f32, f32, f32, f32, f32);
f32 func_800F2094(f32, f32);
void func_80090708(s32);
void func_80090734(s32, f32[3]);
s32 actor_enableCollision(Actor*);
s32 actor_disableCollision(Actor*);
void func_80800D20_chdragonbrothers(Actor*, s16, s32);
void func_80800D98_chdragonbrothers(Actor*, s32);
void func_80101EE4(Actor*, f32);
void _chintrotext_entrypoint_1(s32, s32, s32, s32);
void ml_vec3f_add(f32[3], f32[3]);
extern s32 D_80805558_chdragonbrothers[];
extern s32 D_808053B0_chdragonbrothers[];
s32 func_80101DDC(Actor*);
s32 func_80101E14(Actor*, f32);
void func_80108B04(Actor*, u32);
extern u32 D_808053A0_chdragonbrothers[];
s16* _fxegg_entrypoint_1(f32*, f32);
s16* _fxegg_entrypoint_2(f32*, f32);
void _fxegg_entrypoint_3(f32*, f32);
s16* _fxegg_entrypoint_5(f32*, f32*, f32);
s16* _fxegg_entrypoint_6(f32*, f32, f32*);
void ml_getScaledVec3f(f32*, f32*, f32);
f32 rand_f(void);
void func_800BA5A8(s16*, s32);
s32 _subaddiecustomhits_entrypoint_2(Unk80132ED0*, f32*, f32, f32*, s32);
void func_808049D4_chdragonbrothers(Actor*);
extern s32 D_80805900_chdragonbrothers[];
void func_80102424(Actor*, s32);
s32 _ncpod_entrypoint_16(s32, s32, s32, s32);
s32 _ncpod_entrypoint_20(s32, s32, s32, s32);
s32 func_80800438_chdragonbrothers(Actor*);
f32 time_getDelta(void);
f32 ml_remainder_f(f32, f32);
void func_800F5A2C(s32, s32, f32[3]);
void ml_vec3f_copy(f32[3], f32[3]);
void ml_vec3f_apply_scale(f32[3], f32);
void func_800A516C(f32[3], f32[3], f32[3]);
void character_getCoords(s32, f32[3]);
s32 func_800F1EA4(f32[3], f32*);
void func_800EEC30(f32[3], f32, f32, f32);
void func_800A5240(f32*);
void func_800A526C(f32*);
void func_800A51C0();
f32 func_800F1DF4(f32[3], f32[3]);
void func_800A5144();
void func_808005A4_chdragonbrothers(f32*, s32);
void func_808006C8_chdragonbrothers(Actor*);
extern f32 D_8080557C_chdragonbrothers[];
s32 func_800BABB8(s32, f32[3], f32[3], f32, s32*);
void func_8010D930(s32, s32, f32*, s32*);
void _fxegg_entrypoint_0(s32, f32*, f32);
extern s32 D_80805918_chdragonbrothers[];
extern s32 D_80805960_chdragonbrothers[];
extern s32 D_808059A8_chdragonbrothers[];
extern s32 D_808059D8_chdragonbrothers[];
void ml_vec3f_assign_value(f32[3], f32, f32, f32);
s32 map_getCurrent(void);
s32 flag_getValue(s32);
Actor* _subaddiefind_entrypoint_2(s32, s32);
void func_80103110(Actor*, u32);
s32 func_80110024(s32);
void _ncpod_entrypoint_12(s32, s32);
void _ncpod_entrypoint_21(s32, s32, s32);
void _ncpod_entrypoint_25(s32, s32);
void _gcdialogcamera_entrypoint_6(Unk80132ED0*);
void _gcdialogcamera_entrypoint_8(void);
s32 func_8080110C_chdragonbrothers(s32, f32, f32, s32);
f32 func_80101F24(Actor*);
s32 func_8001210C(s32);
s32 func_800BBCB8(f32[3], f32[3], f32, s32, s32*);
extern s32 D_80805588_chdragonbrothers[];
extern s32 D_808055C0_chdragonbrothers[];
extern s32 D_808055DC_chdragonbrothers[];
extern Vec3f D_80805740_chdragonbrothers;
void func_800EF934(f32[3], f32[3], f32);
void ml_vec3f_sum(f32[3], f32[3], f32[3]);
Actor* func_801084B0(s32, Actor**);
s32 _sueggmisc_entrypoint_0(Unk80132ED0*);
s32 func_8010114C(Unk80132ED0*, s32, s32);
void func_808037B0_chdragonbrothers(Actor*, s32);
void func_800C3FC0(s32, f32, s32);
void func_800EFCD8(f32[3], f32, f32);
void _ncpod_entrypoint_8(s32, f32*, f32*);
s32 func_80016B54(s32, s32);
s32 func_80016B30(s32, s32);
f32 func_8080063C_chdragonbrothers(Actor*);
void* func_80101080(void);
Actor* func_80106790(Unk80132ED0*);
void _chexploder_entrypoint_9(Actor*, s32, s32);
void _chexploder_entrypoint_13(s32, u32);
void _chexploder_entrypoint_15(s32, u32, f32);
u32 character_getActiveIndex(void);
s32 func_800F7B9C(s32, u32);
extern s32 D_80805840_chdragonbrothers[];
extern s32 D_80805870_chdragonbrothers[];
f32 func_800F1828(f32*, f32*);
void func_800EEBF0(f32*, f32*, f32);
void func_801032B0(Actor*, s32, s32);
f32 rand_fBounded(f32, f32);
void actor_mark_delete(Actor*);
s32 func_808003F8_chdragonbrothers(Actor*);
void func_808036EC_chdragonbrothers(Actor*, s32);
extern s32 D_8080543C_chdragonbrothers[];
u32 func_800FDC28(u32);
Actor* func_80108528(s32, f32[3], s32, Actor**);
s32 func_800F6438(u32);
s32 func_800F6AA4(s32);
s32 func_800F6478(s32);
void _gcfrontend_entrypoint_10(void);
void _gcfrontend_entrypoint_11(void);
int rand_percentChance(f32);
s32 collectable_isSpawned(s32, s32);
void ml_vec3f_getVecFromYaw(f32[3], f32, f32);
void ml_translateAngleDist(f32*, f32, f32);
void _gcdialogcamera_entrypoint_3(f32*, f32);
void _gcdialogcamera_entrypoint_4(f32*);
extern Vec3f D_80805608_chdragonbrothers;
extern Vec3f D_80805614_chdragonbrothers;
extern f32 D_80805620_chdragonbrothers[];
extern f32 D_80805630_chdragonbrothers[];
extern f32 D_80805640_chdragonbrothers[];
s32 activePlayer_includedInTransformMask(s32);
s32 func_800C067C(s32);
s32 func_8010CB0C(f32*, u32, u32, u32);
s32 func_80101E4C(Actor*, f32*);
void func_800E1610(s32, f32, f32, f32 *);
s32 _subaddieaudioquick_entrypoint_3(Actor*, f32*, u32*, f32);
extern f32 D_80805650_chdragonbrothers[];
extern f32 D_8080565C_chdragonbrothers[];
extern f32 D_80805668_chdragonbrothers[];
extern f32 D_80805694_chdragonbrothers[];
extern s32 D_808053C8_chdragonbrothers[];
extern s32 D_808053E0_chdragonbrothers[];
extern s32 D_80805410_chdragonbrothers[];
extern s32 D_80805424_chdragonbrothers[];
extern u32 D_80805678_chdragonbrothers[];

typedef struct {
    /* 0x00 */ u8 pad0[0x20];
    /* 0x20 */ f32 unk20[4];
    /* 0x30 */ f32 unk30[3];
} UnkDragonMove;

typedef struct {
    /* 0x0 */ u8 pad0[0x76];
    /* 0x76 */ u16 unk76_6 : 7;
    /* 0x76 */ u16 unk76_7 : 9;
} UnkDragon76;

typedef struct {
    /* 0x0 */ u8 pad0[0x24];
    /* 0x24 */ u32 unk24_0 : 22;
    /* 0x24 */ u32 unk24_22 : 10;
} UnkDragon24;

typedef struct {
    /* 0x0 */ s32 unk0;
    /* 0x4 */ f32 unk4;
    /* 0x8 */ s32 unk8;
    /* 0xC */ s32 unkC;
} UnkDragonCounter;

typedef struct {
    /* 0x0 */ u8 pad0[0x18];
    /* 0x18 */ f32 unk18;
    /* 0x1C */ u8 pad1C[4];
    /* 0x20 */ s32 unk20;
    /* 0x24 */ f32 unk24[3];
    /* 0x30 */ f32 unk30[3];
    /* 0x3C */ f32 unk3C;
    /* 0x40 */ f32 unk40;
    /* 0x44 */ f32 unk44;
    /* 0x48 */ f32 unk48;
    /* 0x4C */ u8 pad4C[9];
    /* 0x55 */ u8 unk55;
    /* 0x56 */ u8 pad56[9];
    /* 0x5F */ u8 unk5F;
} UnkDragonMem;

typedef struct {
    /* 0x0 */ u8 pad0[0xA];
    /* 0xA */ u8 unkA_5 : 5;
    /* 0xA */ u8 unkA_0 : 3;
} UnkDragonFlags;

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/dragonbrothers/func_80800000_chdragonbrothers.s")
#else
// NONMATCHING: register choice and branch-likely on the four byte tests
void func_80800000_chdragonbrothers(Actor* arg0, s32 arg1)
{
    s32 val = arg1;
    u8* p = actor_getAdditionalMem(arg0, 0);

    if (p[0] != 2) {
        p[0] = val;
    }
    if (p[1] != 2) {
        p[1] = val;
    }
    if (p[2] != 2) {
        p[2] = val;
    }
    if (p[3] != 2) {
        p[3] = val;
    }
}
#endif

extern f32 D_80805570_chdragonbrothers[];
void collectable_spawnItem(u32, s32, f32 *, u32, Unk80132ED0 *);
void _chintrotext_entrypoint_2(s32);
s32 func_800D395C(void);
s32 _suexpression_entrypoint_7(Actor *, u32, s16);
s32 _glcutDll_entrypoint_20();

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/dragonbrothers/func_80800070_chdragonbrothers.s")
#else
// NONMATCHING: one branch tested the opposite way (beqz vs bnez) in the 0x1D2 flag spawn condition; same effect
void func_80800070_chdragonbrothers(Actor *arg0) {
    u8 *mem;
    s32 cut;

    mem = actor_getAdditionalMem(arg0, 0);
    cut = _glcutDll_entrypoint_20();
    *(s32 *)(mem + 0x20) = -1;
    arg0->unk74_7 = arg0->unk74_7 - 0x32;
    if (map_getCurrent() == 0x12B) {
        arg0->unk7A_8 = 0;
    } else {
        arg0->unk7A_8 = 1;
    }
    if (arg0->unk7A_8) {
        func_801032B0(arg0, 0x7FD, arg0->unk0->unk16);
    }
    mem[1] = 0;
    mem[5] = 0;
    mem[9] = 0;
    mem[2] = 0;
    mem[6] = 0;
    mem[0xA] = 0;
    mem[3] = 0;
    mem[7] = 0;
    mem[0xB] = 0;
    mem[0] = 0;
    mem[4] = 0;
    mem[8] = 0;
    mem[0x5C] = 8;
    *(s32 *)(mem + 0x10) = 4;
    if (cut == 0) {
        if (flag_getValue(0x1D5) && flag_getValue(0x1D6)) {
            if ((arg0->unk7A_8 && flag_getValue(0x1D2)) || (!arg0->unk7A_8 && flag_getValue(0x1D2))) {
                collectable_spawnItem(0x3D, 1, D_80805570_chdragonbrothers, 0, arg0->unk0);
            }
        }
        if ((arg0->unk7A_8 && flag_getValue(0x1D5)) || (!arg0->unk7A_8 && flag_getValue(0x1D6))) {
            _chintrotext_entrypoint_2(1);
            actor_mark_delete(arg0);
            return;
        }
        if (func_800D395C()) {
            if (arg0->unk7A_8) {
                arg0->unk64_19 = 1;
            }
        } else if ((arg0->unk7A_8 && flag_getValue(0x1D6)) || (!arg0->unk7A_8 && flag_getValue(0x1D5))) {
            arg0->unk64_19 = 1;
        }
    }
    if (arg0->unk64_19) {
        *(s32 *)(mem + 0xC) = 0xC;
    } else {
        *(s32 *)(mem + 0xC) = 6;
    }
    mem[0x58] = 0;
    mem[0x59] = 0;
    mem[0x5D] = 0;
    mem[0x5E] = 0;
    mem[0x60] = 0;
    mem[0x5F] = 0;
    mem[0x55] = 0;
    _suexpression_entrypoint_7(arg0, 1, arg0->unk7A_8 ? 0x75 : 0x76);
    if (cut) {
        func_808012B4_chdragonbrothers(arg0, 1);
    } else {
        arg0->unk64_16 = 0;
        if ((arg0->unk7A_8 && flag_getValue(0x1D3)) || (!arg0->unk7A_8 && flag_getValue(0x1D4))) {
            func_808012B4_chdragonbrothers(arg0, 4);
        }
    }
}
#endif

void func_808003D8_chdragonbrothers(Actor* arg0) 
{
    _suexpression_entrypoint_8(arg0, 1);
}
#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/dragonbrothers/func_808003F8_chdragonbrothers.s")
#else
// NONMATCHING: jump table reloc is .rodata instead of jtbl_ label
s32 func_808003F8_chdragonbrothers(Actor* arg0) {
    switch (arg0->unk70_10) {
        case 7:
        case 8:
        case 9:
        case 10:
        case 11:
        case 12:
        case 13:
            return 1;
        default:
            return 0;
    }
}
#endif

s32 func_80800438_chdragonbrothers(Actor* arg0)
{
    u8* p = actor_getAdditionalMem(arg0, 0);

    if (!arg0->unk74_29) {
        return 0;
    }
    _ncpod_entrypoint_17(func_800F5EF8(*(s32*)(p + 0x20)), 0);
    *(u8*)((u8*)arg0 + 0x74) &= ~0x20;
    return 1;
}

void func_808004A4_chdragonbrothers(Actor* arg0, s32 arg1)
{
    u8* p = actor_getAdditionalMem(arg0, 0);
    f32 sp38[3];
    f32 sp2C[3];
    f32 sp20[3];

    if (arg1 != 0) {
        func_800F5A2C(*(s32*)(p + 0x20), 5, sp20);
        ml_vec3f_copy(sp38, sp20);
        ml_vec3f_apply_scale(sp38, 1.25f);
        sp38[1] = sp38[1] + 375.0f;
        func_800A516C(sp2C, sp20, sp38);
    } else {
        character_getCoords(*(s32*)(p + 0x20), sp38);
        func_800F1EA4(sp38, &sp2C[1]);
        sp2C[2] = 0.0f;
        sp2C[0] = 0.0f;
        func_800EEC30(sp38, 0.0f, sp2C[1], 4500.0f);
        sp2C[1] = -sp2C[1];
    }
    func_800A5240(sp38);
    func_800A526C(sp2C);
    func_800A51C0();
    func_800A5240(sp38);
    func_800A526C(sp2C);
}

void func_808005A4_chdragonbrothers(f32* arg0, s32 arg1)
{
    switch (arg1) {
        case 0:
            arg0[0] = 5500.0f;
            arg0[1] = -10.0f;
            arg0[2] = 1200.0f;
            break;
        case 1:
            arg0[0] = 4750.0f;
            arg0[1] = -5.0f;
            arg0[2] = 650.0f;
            break;
        case 2:
            arg0[0] = 4000.0f;
            arg0[1] = 0.0f;
            arg0[2] = 300.0f;
            break;
    }
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/dragonbrothers/func_8080063C_chdragonbrothers.s")
#else
// NONMATCHING: frame 8 bytes small, stack slots and float registers
f32 func_8080063C_chdragonbrothers(Actor* arg0)
{
    f32 sp28[3];
    f32 sp38;
    f32 sp3C;

    sp3C = *(f32*)((u8*)actor_getAdditionalMem(arg0, 0) + 0x18);
    sp38 = func_800F1DCC(sp3C, *(f32*)((u8*)arg0 + 0x18)) * 20.0f;
    func_8008FFBC(sp28);
    sp28[1] = ml_vec2f_magnitude_sq(sp28);
    return sp3C + sp38 * ml_map_f(sp28[1], 0.0f, 5000.0f, 0.0f, 1.0f);
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/dragonbrothers/func_808006C8_chdragonbrothers.s")
#else
// NONMATCHING: add.s operand order on the unk44 update, scheduling of the 0.0f store, .rodata vs R_ label for 0.085f
void func_808006C8_chdragonbrothers(Actor* arg0)
{
    f32 sp60[4];
    f32 sp5C;
    f32 sp50[3];
    f32 sp44[3];
    f32 dt;
    UnkDragonMem* p;
    s32 i;

    p = actor_getAdditionalMem(arg0, 0);
    dt = time_getDelta();
    if (!arg0->unk74_29) {
        return;
    }
    character_getCoords(p->unk20, sp60);
    sp5C = func_8080063C_chdragonbrothers(arg0);
    p->unk44 = (func_800F1DCC(sp5C, p->unk3C) - p->unk44) * 0.085f + p->unk44;
    p->unk40 = p->unk40 + p->unk44;
    if (func_80016B54(0, 0) == 0) {
        if (func_80016B30(0, 3) == 1) {
            switch (p->unk55) {
                case 2:
                    p->unk55 = 1;
                    func_800C3FC0(0x488, 1.0f, 0x2EE0);
                    break;
                case 1:
                    p->unk55 = 0;
                    func_800C3FC0(0x488, 1.0f, 0x2EE0);
                    break;
                case 0:
                    p->unk55 = 2;
                    func_800C3FC0(0x487, 1.0f, 0x2EE0);
                    break;
            }
            func_808005A4_chdragonbrothers(p->unk30, p->unk55);
        }
    }
    for (i = 0; i < 3; i++) {
        p->unk24[i] = (p->unk30[i] - p->unk24[i]) * dt * 5.0f + p->unk24[i];
    }
    func_800EFCD8(sp50, p->unk40, p->unk24[0]);
    sp50[1] = p->unk24[2];
    sp44[0] = p->unk24[1];
    sp44[2] = 0.0f;
    sp44[1] = p->unk40;
    _ncpod_entrypoint_8(func_80110024(func_800F5EF8(p->unk20)), sp50, sp44);
    p->unk3C = sp5C;
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/dragonbrothers/func_808008C8_chdragonbrothers.s")
#else
// NONMATCHING: only the temp registers (t9/t0 vs t0/t1) of the final |= 0x20 differ
void func_808008C8_chdragonbrothers(Actor* arg0)
{
    UnkDragonMem* p = actor_getAdditionalMem(arg0, 0);
    f32 sp28[3];
    f32 f;

    if (arg0->unk74_29) {
        return;
    }
    character_getCoords(p->unk20, sp28);
    f = func_800F1DF4(D_8080557C_chdragonbrothers, sp28);
    p->unk40 = f;
    p->unk3C = f;
    p->unk44 = 0.0f;
    p->unk48 = 0.0f;
    func_808005A4_chdragonbrothers(p->unk24, p->unk55);
    func_808005A4_chdragonbrothers(p->unk30, p->unk55);
    _ncpod_entrypoint_16(func_800F5EF8(p->unk20), arg0->unk0, 3, 0x804);
    *(u8*)((u8*)arg0 + 0x74) |= 0x20;
    func_808006C8_chdragonbrothers(arg0);
    func_800A5144();
}
#endif

void func_8080098C_chdragonbrothers(Actor* arg0, s32 arg1, s32 arg2)
{
    UnkDragonMem* p = actor_getAdditionalMem(arg0, 0);

    switch (p->unk5F) {
        case 0:
            func_80800438_chdragonbrothers(arg0);
            _ncpod_entrypoint_16(func_800F5EF8(p->unk20), arg0->unk0, 3, 0);
            /* fallthrough */
        case 1:
            _ncpod_entrypoint_12(func_80110024(func_800F5EF8(p->unk20)), 1);
            p->unk5F = 2;
            _gcdialogcamera_entrypoint_6(arg0->unk0);
            _gcdialogcamera_entrypoint_8();
            _ncpod_entrypoint_25(func_80110024(func_800F5EF8(p->unk20)), 0);
            /* fallthrough */
        case 2:
            _ncpod_entrypoint_21(func_800F5EF8(p->unk20), arg1, arg2);
            break;
    }
}

void func_80800A80_chdragonbrothers(Actor* arg0, s32 arg1, s32 arg2, s32 arg3)
{
    u8* p = actor_getAdditionalMem(arg0, 0);

    switch (p[0x5F]) {
        case 0:
            func_80800438_chdragonbrothers(arg0);
            _ncpod_entrypoint_16(func_800F5EF8(*(s32*)(p + 0x20)), arg0->unk0, 3, 0);
            /* fallthrough */
        case 2:
            p[0x5F] = 1;
            /* fallthrough */
        case 1:
            _ncpod_entrypoint_20(func_800F5EF8(*(s32*)(p + 0x20)), arg3, arg1, arg2);
            break;
    }
}

void func_80800B34_chdragonbrothers(Actor* arg0, s32 arg1)
{
    u8* p = actor_getAdditionalMem(arg0, 0);

    if (p[0x5F] != 0) {
        s32 v = func_800F5EF8(*(s32*)(p + 0x20));
        _ncpod_entrypoint_17(v, 0);
        p[0x5F] = 0;
        if (arg1 != 0) {
            func_808008C8_chdragonbrothers(arg0);
        }
    }
}

void func_80800B9C_chdragonbrothers(Actor* arg0, s32 arg1, f32* arg2)
{
    if (arg1 != 0) {
        if (*(u8*)((u8*)arg0 + 0x64) == 0) {
            func_80090734(1, arg2);
        }
    } else {
        if (*(u8*)((u8*)arg0 + 0x64) != 0) {
            func_80090708(0);
        }
    }
    *(u8*)((u8*)arg0 + 0x64) = arg1;
}

void func_80800C08_chdragonbrothers(Actor* arg0)
{
    f32 f;
    f32 sp28[3];

    f = func_80101F24(arg0);
    if (f < 0.1f) {
        return;
    }
    if (0.9f < f) {
        return;
    }
    if (!arg0->unk7C_12) {
        return;
    }
    if (func_8001210C(7) != 0) {
        _subaddieskeleton_entrypoint_2(arg0->unk0, 4, sp28);
        if (!arg0->unk7A_8) {
            sp28[1] = sp28[1] + 100.0f;
            func_800BBCB8(sp28, NULL, arg0->scale, 1, D_80805588_chdragonbrothers);
            _subaddieaudioloop_entrypoint_4(arg0, sp28, 1, D_808055C0_chdragonbrothers);
        } else {
            sp28[1] = sp28[1] + 200.0f;
            func_800BBCB8(sp28, NULL, arg0->scale, 1, D_808055DC_chdragonbrothers);
        }
    }
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/dragonbrothers/func_80800D20_chdragonbrothers.s")
#else
// NONMATCHING: only the temp registers of the final |= 0x40 differ
void func_80800D20_chdragonbrothers(Actor* arg0, s16 arg1, s32 arg2)
{
    s32 msg;

    arg2 |= 6;
    if ((*(u8*)((u8*)arg0 + 0x7A) & 1) != 0) {
        msg = 0x75;
    } else {
        msg = 0x76;
    }
    func_800C05B8(arg1, arg2, arg0->position, arg0->unk0, 0, 0, msg);
    *(u8*)((u8*)arg0 + 0x74) |= 0x40;
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/dragonbrothers/func_80800D98_chdragonbrothers.s")
#else
// NONMATCHING: register allocation/scheduling, original keeps one s32 var (b-to-next, sll/sra before s16 arg), jtbl reloc
void func_80800D98_chdragonbrothers(Actor* arg0, s32 arg1) {
    u8* mem;
    s16 v;
    s32 a;

    mem = actor_getAdditionalMem(arg0, 0);
    if (*(s32*)(mem + 0x10) == 4) {
        *(s32*)(mem + 0x20) = _character_findCharOfTransform(1);
    }
    *(s32*)(mem + 0x10) = arg1;
    switch (arg1) {
        case 2:
        case 4:
        case 7:
        case 9:
        case 10:
            break;
        case 1:
            a = 0x2A;
            if (arg0->unk7A_8) {
                a = 0x29;
            }
            _gcfrontend_entrypoint_9(a);
            a = 1;
            if (arg0->unk7A_8) {
                if (func_800DA9E4(0x1D3, 1) == 0) {
                    if (flag_getValue(0x1D6) != 0) {
                        a = 0x129C;
                    } else if (flag_getValue(0x1D4) != 0) {
                        a = 0x129A;
                    } else {
                        a = 0x1296;
                    }
                } else {
                    a = 0x1298;
                }
            } else {
                if (func_800DA9E4(0x1D4, 1) == 0) {
                    if (flag_getValue(0x1D5) != 0) {
                        a = 0x129D;
                    } else if (flag_getValue(0x1D3) != 0) {
                        a = 0x129B;
                    } else {
                        a = 0x1297;
                    }
                } else {
                    a = 0x1299;
                }
            }
            if (a != 0) {
                func_80800D20_chdragonbrothers(arg0, a, 1);
                return;
            }
            break;
        case 5:
            *(u8*)(mem + 0x58) = 3;
            func_80800B9C_chdragonbrothers((Actor*)mem, 1, arg0->position);
            func_80800A80_chdragonbrothers(arg0, 2, 0x420, 0);
            return;
        case 6:
            v = 0x12A6;
            if (arg0->unk7A_8) {
                v = 0x12A5;
            }
            func_80800D20_chdragonbrothers(arg0, v, 1);
            func_8080098C_chdragonbrothers(arg0, 2, 1);
            return;
        case 3:
            if (arg0->unk7A_8) {
                if (flag_getValue(0x1D6) != 0) {
                    flag_setValueTrue(0x1D2);
                    v = 0x12A3;
                } else {
                    v = 0x12A1;
                }
            } else {
                v = 0x12A2;
                if (flag_getValue(0x1D5) != 0) {
                    flag_setValueFalse(0x1D2);
                    v = 0x12A4;
                }
            }
            func_8080098C_chdragonbrothers(arg0, 2, 1);
            func_80800D20_chdragonbrothers(arg0, v, 1);
            return;
        case 8:
            func_800FDC28(0);
            *(u8*)(mem + 0x58) = 1;
            if (func_800D395C() != 0) {
                func_80800A80_chdragonbrothers(arg0, 0x14, 0x420, 0);
            } else {
                func_80800A80_chdragonbrothers(arg0, 0x14, 0x400, 0);
            }
            return;
        case 11:
            arg0->unk58 = 3.0f;
            break;
        case 12:
            func_80800A80_chdragonbrothers(arg0, 0x1D, 0x430, 0);
            return;
        case 13:
            func_80800B9C_chdragonbrothers((Actor*)mem, 1, arg0->position);
            v = 0x12AF;
            if (arg0->unk7A_8) {
                v = 0x12AE;
            }
            func_80800D20_chdragonbrothers(arg0, v, 1);
            return;
        case 14:
        case 15:
            *(u8*)(mem + 0x5B) = *(u8*)(mem + 0x5B) + 1;
        case 16:
        case 17:
            arg0->unk58 = 0.0f;
            break;
    }
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/dragonbrothers/func_8080110C_chdragonbrothers.s")
#else
// NONMATCHING: tail branch-likely vs plain branch and one extra result move
s32 func_8080110C_chdragonbrothers(s32 arg0, f32 arg1, f32 arg2, s32 arg3)
{
    s32 i;
    s32 ret;

    for (i = 0; i != 0x168; i += 0x5A) {
        if (func_800F2094((f32)i, arg1) < 10.0f) {
            return 0;
        }
    }
    ret = 1;
    if (func_800F2094(arg2, arg1) < 5.0f) {
        ret = 0;
    }
    return ret;
}
#endif

f32 func_808011C0_chdragonbrothers(Actor* arg0, s32 arg1)
{
    UnkDragonMem* p = actor_getAdditionalMem(arg0, 0);
    f32 base = p->unk18;
    f32 step = 1.0f;
    f32 cand = step;
    f32 b;
    f32 d;
    s32 i = 0;

    if (arg1 != 0) {
        b = base;
    } else {
        b = *(f32*)((u8*)arg0 + 0x48);
    }
    do {
        if (arg1 == 0) {
            d = b + cand;
            if (func_8080110C_chdragonbrothers(arg0, d, base, arg1)) {
                return d;
            }
        }
        d = b - cand;
        if (func_8080110C_chdragonbrothers(arg0, d, base, arg1)) {
            return d;
        }
        cand = cand + step;
    } while (i == 0);
    return b;
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/dragonbrothers/func_808012B4_chdragonbrothers.s")
#else
// NONMATCHING: register numbers/scheduling, a0-vs-a3 for flag arg, b-to-next after if-assign, jtbl reloc
void func_808012B4_chdragonbrothers(Actor* arg0, s32 arg1) {
    u8* mem;
    f32* p;
    s32 a;
    f32 v[3];

    mem = actor_getAdditionalMem(arg0, 0);
    switch (arg0->unk70_10) {
        case 7:
        case 8:
        case 9:
        case 10:
        case 11:
        case 12:
        case 13:
        case 14:
        case 18:
        case 19:
        case 22:
            break;
        case 3:
        case 4:
            arg0->unk64_16 = 1;
            break;
        case 5:
            func_80800B9C_chdragonbrothers((Actor*)mem, 0, arg0->position);
            break;
        case 6:
            func_80800B9C_chdragonbrothers((Actor*)mem, 0, arg0->position);
            func_80800000_chdragonbrothers(arg0, 1);
            *(u8*)(mem + 0x5A) = 0;
            *(u8*)(mem + 0x59) = 1;
            break;
        case 23:
            arg0->unk64_20 = 0;
            break;
        case 15:
        case 20:
        case 21:
            *(u8*)(mem + 0x5A) = 0;
            break;
        case 16:
        case 17:
            *(u8*)(mem + 0x54) = 0;
            break;
    }
    func_80102424(arg0, arg1);
    switch (arg0->unk70_10) {
        case 3:
        case 4:
        case 7:
        case 13:
        case 18:
            break;
        case 5:
            func_80800A80_chdragonbrothers(arg0, 0, 0x420, 0);
            func_800FDC28(1);
            if (arg0->unk7A_8) {
                if (flag_getValue(0x1D3) != 0) {
                    break;
                }
                _chintrotext_entrypoint_1(0x18B9, 9, 1, 0);
                return;
            }
            if (flag_getValue(0x1D4) != 0) {
                break;
            }
            _chintrotext_entrypoint_1(0x18B9, 0xA, 1, 0);
            return;
        case 6:
            p = arg0->position;
            func_80800A80_chdragonbrothers(arg0, 5, 0x420, 0);
            func_80800B9C_chdragonbrothers((Actor*)mem, 1, p);
            func_80101EE4(arg0, 0.5f);
            *(u8*)(mem + 0x5A) = 1;
            break;
        case 8:
            arg0->unk79_4 = arg0->unk79_4 - 1;
            break;
        case 9:
            if (arg0->unk64_19) {
                arg0->unk58 = 0.0f;
            } else {
                arg0->unk58 = 0.5f;
            }
            break;
        case 10:
            if (arg0->unk64_19) {
                arg0->unk58 = 1.0f;
            } else {
                arg0->unk58 = 2.0f;
            }
            break;
        case 11:
            a = 0x407;
            if (arg0->unk7A_8) {
                a = 0x406;
            }
            arg0->unk6C_0 = 1;
            if (arg0->unk64_19) {
                arg0->unk58 = 1.5f;
            } else {
                arg0->unk58 = 3.0f;
            }
            *(u8*)(mem + 0x5D) = 1;
            if (func_800DA9E4(a, 1) == 0) {
                func_80800D98_chdragonbrothers(arg0, 0xC);
            }
        case 12:
            _subaddieaudioquick_entrypoint_2(arg0, arg0->position, D_80805558_chdragonbrothers);
            break;
        case 14:
            actor_disableCollision(arg0);
            func_80800000_chdragonbrothers(arg0, 0);
            a = 0x405;
            if (arg0->unk7A_8) {
                a = 0x404;
            }
            if (flag_getValue(a) == 0) {
                func_80800B9C_chdragonbrothers((Actor*)mem, 1, arg0->position);
                func_80800A80_chdragonbrothers(arg0, 0xC, 0x420, 0);
            }
            arg0->unk54 = func_808011C0_chdragonbrothers(arg0, 1);
            *(u8*)(mem + 0x5E) = 0;
            break;
        case 16:
            arg0->unk6C_0 = 0;
            actor_enableCollision(arg0);
            *(f32*)((u8*)arg0 + 0x24) = 0.0f;
            *(u8*)(mem + 0x54) = 1;
            break;
        case 17:
            if (arg0->unk64_19) {
                *(f32*)((u8*)arg0 + 0x34) = 45.0f;
            } else {
                *(f32*)((u8*)arg0 + 0x34) = 30.0f;
            }
            *(f32*)((u8*)arg0 + 0x1C) = 0.0f;
            if (func_800F1DCC(arg0->rotation[1], *(f32*)(mem + 0x18)) < 0.0f) {
                func_80800D98_chdragonbrothers(arg0, 0x10);
            } else {
                func_80800D98_chdragonbrothers(arg0, 0xE);
            }
            *(u8*)(mem + 0x5B) = 0;
            *(u8*)(mem + 0x54) = 1;
            break;
        case 19:
            p = arg0->position;
            actor_disableCollision(arg0);
            _subaddieaudioquick_entrypoint_2(arg0, p, D_808053B0_chdragonbrothers);
            func_80800B9C_chdragonbrothers((Actor*)mem, 1, p);
            func_80800A80_chdragonbrothers(arg0, 9, 0x420, 0);
            a = 0x1D6;
            if (arg0->unk7A_8) {
                a = 0x1D5;
            }
            flag_setValueTrue(a);
            func_80800000_chdragonbrothers(arg0, 2);
            arg0->unk54 = func_808011C0_chdragonbrothers(arg0, 1);
            func_80800D98_chdragonbrothers(arg0, 0xA);
            break;
        case 20:
            *(u8*)(mem + 0x59) = 0;
            *(u8*)(mem + 0x5A) = 1;
            break;
        case 15:
        case 21:
            *(u8*)(mem + 0x5A) = 1;
            break;
        case 22:
            arg0->unk64_20 = 1;
            arg0->rotation[1] = 0.0f;
            func_80800A80_chdragonbrothers(arg0, 0x18, 0x420, 0);
            break;
        case 23:
            p = arg0->position;
            a = 0x12CB;
            if (arg0->unk7A_8) {
                a = 0x12CA;
            }
            func_80800D20_chdragonbrothers(arg0, a, 1);
            v[1] = 1500.0f;
            func_800EFCD8(v, arg0->rotation[1], -600.0f);
            ml_vec3f_add(p, v);
            func_80800D98_chdragonbrothers(arg0, 7);
            break;
        case 2:
            arg0->unk64_16 = 0;
            break;
    }
}
#endif

void func_8080183C_chdragonbrothers(Actor* arg0)
{
    u8* p = actor_getAdditionalMem(arg0, 0);

    if (arg0->unk64_19) {
        arg0->unk79_4 = 3;
    } else {
        arg0->unk79_4 = 3;
    }
    *(s8*)(p + 0x5E) = *(s8*)(p + 0x5E) + 1;
    actor_enableCollision(arg0);
    func_808012B4_chdragonbrothers(arg0, 8);
}

void func_808018BC_chdragonbrothers(Actor* arg0)
{
    u8* p = actor_getAdditionalMem(arg0, 0);

    *(s32*)(p + 0x14) = 0;
    if (arg0->unk64_19) {
        arg0->unk79_4 = 4;
    } else {
        arg0->unk79_4 = 2;
    }
    func_808012B4_chdragonbrothers(arg0, 0xE);
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/dragonbrothers/func_80801924_chdragonbrothers.s")
#else
// NONMATCHING: register allocation, scheduling, bgezl vs bgez+b for lim, jtbl reloc
void func_80801924_chdragonbrothers(Actor* arg0, Actor* arg1) {
    u8* p = actor_getAdditionalMem(arg0, 0);
    u32 lim = 2;

    if (arg0->unk64_19) {
        lim = 3;
    }
    if (arg0->unk6C_0 < lim) {
        s32 cnt = *(s32*)(p + 0xC) - 1;

        *(s32*)(p + 0xC) = cnt;
        *(s32*)(p + 0x14) = *(s32*)(p + 0x14) + 1;
        if (cnt <= 0) {
            func_808012B4_chdragonbrothers(arg0, 0x13);
            return;
        }
        *(p + arg1->unk74_7 + 4) = *(p + arg1->unk74_7 + 4) + 1;
        if (*(u8*)(p + arg1->unk74_7 + 4) >= 3) {
            *(p + arg1->unk74_7) = 2;
        }
        switch (arg0->unk70_10) {
            case 8:
            case 9:
            case 10:
                func_808012B4_chdragonbrothers(arg0, 0xB);
                break;
            case 11:
            case 12:
            case 13:
                arg0->unk6C_0 = arg0->unk6C_0 + 1;
                func_808012B4_chdragonbrothers(arg0, 0xC);
                break;
        }
    }
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/dragonbrothers/func_80801A4C_chdragonbrothers.s")
#else
// NONMATCHING: float register allocation and reload of unk50 after store (value kept in register); same arithmetic
void func_80801A4C_chdragonbrothers(Actor *arg0, f32 arg1) {
    f32 dt;
    f32 lim;
    f32 v;

    dt = time_getDelta();
    if (arg1 > 2.0f) {
        lim = arg1 * 15.5f;
        v = arg0->unk50;
        if (lim < v) {
            arg0->unk50 = v - (v - arg1) * 0.006f * 60.0f;
        } else {
            arg0->unk50 = v + arg1 * 0.015f * 60.0f;
            if (lim < arg0->unk50) {
                arg0->unk50 = lim;
            }
        }
    } else if (arg1 < -2.0f) {
        lim = arg1 * 15.5f;
        v = arg0->unk50;
        if (v < lim) {
            arg0->unk50 = v - (v - arg1) * 0.006f * 60.0f;
        } else {
            arg0->unk50 = v + arg1 * 0.015f * 60.0f;
            if (arg0->unk50 < lim) {
                arg0->unk50 = lim;
            }
        }
    } else {
        arg0->unk50 = arg0->unk50 * 0.9f;
    }
    if (75.0f < arg0->unk50) {
        arg0->unk50 = 75.0f;
    } else if (arg0->unk50 < -75.0f) {
        arg0->unk50 = -75.0f;
    }
    arg0->rotation[1] = arg0->rotation[1] + arg0->unk50 * dt;
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/dragonbrothers/func_80801C44_chdragonbrothers.s")
#else
// NONMATCHING: zero temp at sp+0x2C not sp+0x24, two tail instructions reordered
void func_80801C44_chdragonbrothers(Actor* arg0, s32 arg1)
{
    f32 sp24;
    f32 sp28;
    f32 sum;
    u8* p;

    sp24 = 0.0f;
    p = actor_getAdditionalMem(arg0, 0);
    sp28 = *(f32*)(p + 0x18) + (f32)arg1;
    if (arg1 == 0) {
        sp24 = func_800F1DCC(sp28, *(f32*)((u8*)arg0 + 0x18)) * 10.0f;
    }
    sum = sp28 + sp24;
    *(f32*)(p + 0x1C) = sum;
    sp24 = func_800F1DCC(sum, arg0->rotation[1]);
    arg0->unk54 = sp28;
    func_80801A4C_chdragonbrothers(arg0, sp24);
}
#endif

void func_80801CEC_chdragonbrothers(Actor* arg0)
{
    func_80801A4C_chdragonbrothers(arg0, func_800F1DCC(arg0->unk54, arg0->rotation[1]));
    func_80801A4C_chdragonbrothers(arg0, func_800F1DCC(arg0->unk54, arg0->rotation[1]));
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/dragonbrothers/func_80801D40_chdragonbrothers.s")
#else
// NONMATCHING: frame 112 vs 120 and stack slots, shared tail (func_80800D98 + clear unk74_30) placed at the end, branch-likely vs plain branch on early returns, jump table relocs (.rodata vs jtbl_ labels)
s32 func_80801D40_chdragonbrothers(Actor* arg0, s32 arg1, s32 arg2)
{
    u8* mem;
    Vec3f sp64;
    Vec3f sp4C;
    f32 sp3C[3];
    f32 sp30[3];
    f32 sp48;
    u32 idx;
    s32 v1;
    Actor* a;

    mem = actor_getAdditionalMem(arg0, 0);
    switch (arg1) {
        case 0x96:
            mem[0x63] = 1;
            if (func_800D395C() == 0) {
                return 0;
            }
            func_80800D20_chdragonbrothers(arg0, 0xCEB, 0x40);
            return 1;
        case 0x9F:
            func_800FDC28(0);
            mem[0x59] = 0;
            if (func_80800438_chdragonbrothers(arg0) != 0) {
                func_808004A4_chdragonbrothers(arg0, 1);
            }
            return 1;
        case 0x3D:
            sp64 = D_80805608_chdragonbrothers;
            func_800EF934(sp64.f, sp64.f, arg0->rotation[1]);
            a = func_80108528(0x379, sp64.f, (s32)arg0->rotation[1], &arg0);
            a->unk64_19 = arg0->unk64_19;
            a->unk3C = arg0->unk0;
            return 1;
        case 0x54:
            a = func_80106790((Unk80132ED0*)arg2);
            if (*(s32*)(mem + 0xC) <= 0) {
                return 1;
            }
            ((s8*)(mem + 8))[a->unk74_7]--;
            if ((a->unk79_4 == 2 && arg0->unk7A_8) || (a->unk79_4 == 3 && !arg0->unk7A_8)) {
                func_80801924_chdragonbrothers(arg0, a);
                return 1;
            }
            if (arg0->unk70_10 == 8 || arg0->unk70_10 == 9 || arg0->unk70_10 == 10 || arg0->unk70_10 == 13) {
                if (arg0->unk7A_8) {
                    if (func_800DA9E4(0x1D7, 1) == 0) {
                        func_80800D20_chdragonbrothers(arg0, 0x129E, 1);
                    }
                } else {
                    if (func_800DA9E4(0x1D8, 1) == 0) {
                        func_80800D20_chdragonbrothers(arg0, 0x129F, 1);
                    }
                }
            }
            return 1;
        case 0x3E:
            if (!arg0->unk64_16) {
                return 1;
            }
            if (((Unk80132ED0*)arg2)->unk24_22 != 0) {
                return 1;
            }
            switch (arg0->unk70_10) {
                case 8:
                case 9:
                case 10:
                case 11:
                case 12:
                case 13:
                case 14:
                case 15:
                case 16:
                case 17:
                case 18:
                    idx = character_getActiveIndex();
                    if (func_800F6438(idx) != 0) {
                        if (func_800F6AA4(idx) == 0) {
                            if (func_800F6478(idx) != 0) {
                                func_800F7B9C(idx, 0x51);
                            }
                        }
                    }
                    break;
            }
            return 1;
        case 0x2E:
            v1 = ((s16*)&arg2)[0];
            if (v1 == 0xCEB) {
                if (((s16*)&arg2)[1] == 1) {
                    _gcfrontend_entrypoint_11();
                } else {
                    _gcfrontend_entrypoint_10();
                }
                return 1;
            }
            switch (*(s32*)(mem + 0x10)) {
                case 1:
                    switch (v1) {
                        case 0x1296:
                        case 0x1297:
                        case 0x1298:
                        case 0x1299:
                        case 0x129A:
                        case 0x129B:
                        case 0x129C:
                        case 0x129D:
                            if (arg0->unk7A_8) {
                                func_800FDC28(8);
                            } else {
                                func_800FDC28(9);
                            }
                            func_80800B34_chdragonbrothers(arg0, 1);
                            func_808012B4_chdragonbrothers(arg0, 0xA);
                            goto tail2268;
                        default:
                            return 1;
                    }
                case 3:
                    if (v1 == 0x12A1 || v1 == 0x12A2) {
                        func_808012B4_chdragonbrothers(arg0, 0x16);
                        goto tail2268;
                    }
                    if (v1 == 0x12A3 || v1 == 0x12A4) {
                        goto tail2268;
                    }
                    return 1;
                case 6:
                    if (v1 == 0x12A5 || v1 == 0x12A6) {
                        func_808012B4_chdragonbrothers(arg0, 0x10);
                        func_80800B34_chdragonbrothers(arg0, 1);
                        func_80800B9C_chdragonbrothers((Actor*)mem, 0, arg0->position);
                    }
                    goto tail2268;
                case 12:
                case 13:
                    if (v1 == 0x12AE || v1 == 0x12AF) {
                        func_80800B34_chdragonbrothers(arg0, 1);
                        func_80800B9C_chdragonbrothers((Actor*)mem, 0, arg0->position);
                        goto tail2268;
                    }
                    return 1;
                case 2:
                case 4:
                case 5:
                case 7:
                case 8:
                case 9:
                case 10:
                case 11:
                default:
                    return 1;
            }
        case 0x2F:
            if (((s16*)&arg2)[1] != 1) {
                return 1;
            }
            if (func_800D395C() != 0) {
                return 1;
            }
            if (collectable_isSpawned(0x3D, 1) != 0) {
                return 1;
            }
            sp4C = D_80805614_chdragonbrothers;
            sp48 = *(f32*)(mem + 0x18);
            if (func_800F2094(0.0f, sp48) < 10.0f) {
                ml_vec3f_getVecFromYaw(sp4C.f, (f32)(rand_percentChance(0.5f) ? 4 : -4) + sp48, 3100.0f);
            }
            collectable_spawnItem(0x3D, 1, sp4C.f, 1, arg0->unk0);
            return 1;
        case 0xD:
            func_80800A80_chdragonbrothers(arg0, 0x16, 0x400, (s32)func_80101080());
            return 1;
        case 0xB:
            if (arg2 == 0x14) {
                if (func_800D395C() != 0) {
                    _gcfrontend_entrypoint_10();
                    return 4;
                }
                func_80800B34_chdragonbrothers(arg0, 0);
                func_80800B9C_chdragonbrothers((Actor*)mem, 0, arg0->position);
                func_808004A4_chdragonbrothers(arg0, 1);
                return 4;
            } else if (arg2 == 0x16) {
                func_808012B4_chdragonbrothers(arg0, 0x16);
                return 4;
            } else if (arg2 == 0x1A) {
                func_80800D98_chdragonbrothers(arg0, 8);
                return 4;
            }
            return 3;
        case 0x52:
            if (arg0->unk70_10 == 0xF) {
                ml_vec3f_copy(sp3C, arg0->position);
                ml_translateAngleDist(sp3C, arg0->rotation[1], arg0->scale * 650.0f);
                _gcdialogcamera_entrypoint_3(D_80805620_chdragonbrothers, arg0->scale);
                _gcdialogcamera_entrypoint_4(sp3C);
                return 1;
            } else if (arg0->unk70_10 == 0x13) {
                ml_vec3f_copy(sp30, arg0->position);
                ml_translateAngleDist(sp30, arg0->rotation[1], arg0->scale * 600.0f);
                _gcdialogcamera_entrypoint_3(D_80805630_chdragonbrothers, arg0->scale);
                _gcdialogcamera_entrypoint_4(sp30);
                return 1;
            } else {
                _gcdialogcamera_entrypoint_3(D_80805640_chdragonbrothers, arg0->scale);
            }
            return 1;
    }
    return 0;
tail2268:
    func_80800D98_chdragonbrothers(arg0, 0);
    arg0->unk74_30 = 0;
    return 1;
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/dragonbrothers/func_80802534_chdragonbrothers.s")
#else
// NONMATCHING: register choice and one trailing move v0
s32 func_80802534_chdragonbrothers(s32 arg0)
{
    return func_80090248() != 0 && func_8008FA2C(-1, 0) != 0;
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/dragonbrothers/func_80802574_chdragonbrothers.s")
#else
// NONMATCHING: frame 136 vs 128 and stack slots, temp registers, delay-slot scheduling and branch-likely vs plain branches at case ends, tail value reload (v0 vs t3), jump table and rodata float relocs
void func_80802574_chdragonbrothers(Actor* arg0)
{
    f32 dt;
    u8* mem;
    f32* p28;
    f32 sp6C[3];
    f32 sp60[3];
    f32 sp54[3];
    f32 sp40[3];
    f32 sp34[3];
    f32 k;
    s32 n;
    s32 a0;
    s32 st;

    dt = time_getDelta();
    mem = actor_getAdditionalMem(arg0, 0);
    st = arg0->unk70_10;
    if (st >= 5) {
        if (mem[0x63] == 0) {
            character_getCoords(*(s32*)(mem + 0x20), sp6C);
            func_800F1EA4(sp6C, (f32*)(mem + 0x18));
            *(f32*)((u8*)arg0 + 0x18) = *(f32*)((u8*)arg0 + 0x20);
            *(f32*)((u8*)arg0 + 0x20) = *(f32*)(mem + 0x18);
            if (mem[0x61] != 0) {
                if (activePlayer_includedInTransformMask(0x10000) != 0) {
                    if (mem[0x62] != 0) {
                        mem[0x62] = 0;
                        func_80800438_chdragonbrothers(arg0);
                    }
                } else {
                    if (mem[0x62] == 0) {
                        mem[0x62] = 1;
                        func_808008C8_chdragonbrothers(arg0);
                    }
                }
            }
            switch (arg0->unk70_10) {
                case 7:
                case 8:
                case 9:
                case 10:
                case 11:
                case 12:
                case 13:
                case 14:
                case 16:
                case 17:
                case 18:
                    if (sp6C[1] < -200.0f || (sp6C[1] < -10.0f && ml_vec2f_magnitude_sq(sp6C) > 10824100.0f)) {
                        if (mem[0x61] != 0) {
                            mem[0x61] = 0;
                            func_80800438_chdragonbrothers(arg0);
                            func_808004A4_chdragonbrothers(arg0, 0);
                        }
                    } else {
                        if (mem[0x61] == 0) {
                            mem[0x61] = 1;
                            func_808008C8_chdragonbrothers(arg0);
                        }
                    }
                    break;
                case 15:
                    break;
            }
        }
    }
    p28 = arg0->position;
    if (arg0->unk70_10 == 0x17) {
        func_800EFCD8(sp60, arg0->rotation[1], 1000.0f * dt);
        sp60[1] = 800.0f * dt;
        ml_vec3f_add(arg0->position, sp60);
    } else {
        ml_vec3f_getVecFromYaw(arg0->position, arg0->rotation[1], 250.0f);
        arg0->position[1] = -200.0f;
    }
    if (arg0->unk7A_8) {
        if (mem[0x5C] == 2) {
            if (flag_getValue(0x406) == 0) {
                func_80800B9C_chdragonbrothers((Actor*)mem, 1, p28);
                mem[0x5C] = 0xA;
                func_800C067C(0x129E);
            }
        }
    } else if (mem[0x5C] == 3) {
        if (flag_getValue(0x407) == 0) {
            func_80800B9C_chdragonbrothers((Actor*)mem, 1, p28);
            mem[0x5C] = 0xA;
            func_800C067C(0x129F);
        }
    }
    switch (arg0->unk70_10) {
        case 3:
            a0 = *(s32*)(mem + 0x10);
            if (a0 == 4) {
                if (func_8010CB0C(D_80805650_chdragonbrothers, 0x8FC, 10, -10) != 0) {
                    if (func_8008FA2C(1, 0) != 0) {
                        func_80800D98_chdragonbrothers(arg0, 5);
                    }
                }
            } else if (a0 == 5) {
                if (mem[0x58] == 2) {
                    func_80800D98_chdragonbrothers(arg0, 0);
                    func_808012B4_chdragonbrothers(arg0, 5);
                }
            }
            break;
        case 4:
            if (*(s32*)(mem + 0x10) == 4) {
                if (func_8010CB0C(D_8080565C_chdragonbrothers, 0x8FC, 10, -10) != 0) {
                    if (func_8008FA2C(1, 0) != 0) {
                        mem[0x58] = 3;
                        func_80800D98_chdragonbrothers(arg0, 1);
                        func_808012B4_chdragonbrothers(arg0, 6);
                    }
                }
            }
            break;
        case 5:
            if (func_80101DDC(arg0) != 0) {
                func_80800D98_chdragonbrothers(arg0, 1);
                func_808012B4_chdragonbrothers(arg0, 6);
            }
            func_80801C44_chdragonbrothers(arg0, 0);
            break;
        case 6:
            if (func_80101E4C(arg0, D_80805668_chdragonbrothers) != 0) {
                if (arg0->unk7C_12) {
                    _subaddieskeleton_entrypoint_2(arg0->unk0, 4, sp54);
                } else {
                    ml_vec3f_copy(sp54, p28);
                }
                _subaddieaudioquick_entrypoint_2(arg0, sp54, D_808053C8_chdragonbrothers);
            }
            break;
        case 7:
            if (func_800F2094(arg0->rotation[1], *(f32*)(mem + 0x18)) < 10.0f) {
                func_8080183C_chdragonbrothers(arg0);
            }
            func_80801C44_chdragonbrothers(arg0, 0);
            break;
        case 8:
            func_80801C44_chdragonbrothers(arg0, 0);
            if (func_80101E14(arg0, 0.1f) != 0) {
                _subaddieaudioquick_entrypoint_2(arg0, p28, D_808053E0_chdragonbrothers);
            } else if (func_80101E14(arg0, 0.25f) != 0) {
                func_80108B04(arg0, 0);
            } else if (func_80101DDC(arg0) != 0) {
                if (arg0->unk79_4 > 0) {
                    func_808012B4_chdragonbrothers(arg0, 9);
                } else if (mem[0x5D] != 0 && ((s8*)mem)[0x5E] == 3 && mem[0x61] != 0) {
                    func_808018BC_chdragonbrothers(arg0);
                } else {
                    func_808012B4_chdragonbrothers(arg0, 0xA);
                }
            }
            break;
        case 9:
            if (arg0->unk58 > 0.0f) {
                arg0->unk58 = arg0->unk58 - time_getDelta();
            } else if (mem[0x61] != 0 && mem[0x63] == 0) {
                func_808012B4_chdragonbrothers(arg0, 8);
            }
            func_80801C44_chdragonbrothers(arg0, 0);
            break;
        case 10:
            if (arg0->unk58 > 0.0f) {
                arg0->unk58 = arg0->unk58 - time_getDelta();
            } else if (mem[0x61] != 0 && mem[0x63] == 0) {
                func_8080183C_chdragonbrothers(arg0);
            }
            func_80801C44_chdragonbrothers(arg0, 0);
            break;
        case 11:
        case 12:
            if (func_80101DDC(arg0) != 0) {
                if (*(s32*)(mem + 0x10) == 0xC) {
                    func_80800D98_chdragonbrothers(arg0, 0xD);
                }
                func_808012B4_chdragonbrothers(arg0, 0xD);
            }
            if (*(s32*)(mem + 0x10) == 0) {
                if (arg0->unk58 > 0.0f) {
                    arg0->unk58 = arg0->unk58 - dt;
                }
            }
            func_80801C44_chdragonbrothers(arg0, 0);
            break;
        case 13:
            func_80801C44_chdragonbrothers(arg0, 0);
            if (*(s32*)(mem + 0x10) != 0) {
                break;
            }
            n = 2;
            if (arg0->unk64_19) {
                n = 3;
            }
            if (arg0->unk6C_0 < n && *(s32*)(mem + 0x14) < n) {
            } else {
                if (func_80802534_chdragonbrothers((s32)arg0) != 0 || flag_getValue(arg0->unk7A_8 ? 0x404 : 0x405) != 0) {
                    func_808018BC_chdragonbrothers(arg0);
                    break;
                }
            }
            if (arg0->unk58 > 0.0f) {
                arg0->unk58 = arg0->unk58 - dt;
                break;
            }
            if (((s8*)mem)[0x60] > 0) {
                func_80800000_chdragonbrothers(arg0, 0);
                break;
            }
            if (func_80802534_chdragonbrothers((s32)arg0) != 0 || flag_getValue(arg0->unk7A_8 ? 0x404 : 0x405) != 0) {
                func_808018BC_chdragonbrothers(arg0);
            }
            break;
        case 14:
            if (func_80101DDC(arg0) != 0) {
                if (func_800DA9E4(arg0->unk7A_8 ? 0x404 : 0x405, 1) == 0) {
                    func_808012B4_chdragonbrothers(arg0, 0xF);
                    func_80800D98_chdragonbrothers(arg0, 6);
                } else {
                    func_808012B4_chdragonbrothers(arg0, 0x10);
                }
            }
            func_80801CEC_chdragonbrothers(arg0);
            break;
        case 15:
            func_80801CEC_chdragonbrothers(arg0);
            break;
        case 16:
            if (func_80101DDC(arg0) != 0) {
                func_808012B4_chdragonbrothers(arg0, 0x11);
            }
            func_80801CEC_chdragonbrothers(arg0);
            break;
        case 17:
            ml_vec3f_getVecFromYaw(sp40, arg0->rotation[1], 2300.0f);
            _subaddieaudioloop_entrypoint_4(arg0, sp40, 1, D_80805678_chdragonbrothers);
            arg0->unk58 = arg0->unk58 + dt;
            arg0->unk54 = *(f32*)(mem + 0x18);
            a0 = *(s32*)(mem + 0x10);
            if (a0 == 0xE) {
                k = arg0->unk64_19 ? 0.6499938965f : 1.299987793f;
                *(f32*)((u8*)arg0 + 0x24) = ml_map_f(arg0->unk58, 0.0f, k, 0.0f, *(f32*)((u8*)arg0 + 0x34));
                k = arg0->unk64_19 ? 1.0f : 1.5f;
                if (k < arg0->unk58) {
                    if (func_800F1DCC(arg0->rotation[1], arg0->unk54) <= 0.0f) {
                        func_80800D98_chdragonbrothers(arg0, 0xF);
                    }
                }
            } else if (a0 == 0xF) {
                k = arg0->unk64_19 ? 0.4499969482f : 0.8499908447f;
                *(f32*)((u8*)arg0 + 0x24) = ml_map_f(arg0->unk58, 0.0f, k, *(f32*)((u8*)arg0 + 0x34), 0.0f);
                k = arg0->unk64_19 ? 0.4499969482f : 0.8499908447f;
                if (k < arg0->unk58) {
                    func_80800D98_chdragonbrothers(arg0, 0x10);
                }
            } else if (a0 == 0x10) {
                k = arg0->unk64_19 ? 0.6499938965f : 1.299987793f;
                *(f32*)((u8*)arg0 + 0x24) = ml_map_f(arg0->unk58, 0.0f, k, 0.0f, -*(f32*)((u8*)arg0 + 0x34));
                k = arg0->unk64_19 ? 1.0f : 1.5f;
                if (k < arg0->unk58) {
                    if (func_800F1DCC(arg0->rotation[1], arg0->unk54) >= 0.0f) {
                        func_80800D98_chdragonbrothers(arg0, 0x11);
                    }
                }
            } else if (a0 == 0x11) {
                k = arg0->unk64_19 ? 0.4499969482f : 0.8499908447f;
                *(f32*)((u8*)arg0 + 0x24) = ml_map_f(arg0->unk58, 0.0f, k, -*(f32*)((u8*)arg0 + 0x34), 0.0f);
                k = arg0->unk64_19 ? 0.4499969482f : 0.8499908447f;
                if (k < arg0->unk58) {
                    func_80800D98_chdragonbrothers(arg0, 0xE);
                }
            }
            arg0->rotation[1] = arg0->rotation[1] - *(f32*)((u8*)arg0 + 0x24) * dt;
            n = 2;
            if (arg0->unk64_19) {
                n = 4;
            }
            if (n < mem[0x5B] || mem[0x63] != 0) {
                func_80800D98_chdragonbrothers(arg0, 0);
                func_808012B4_chdragonbrothers(arg0, 0x12);
            }
            break;
        case 18:
            func_80801C44_chdragonbrothers(arg0, 0);
            if (func_80101E14(arg0, 0.999f) != 0) {
                func_808012B4_chdragonbrothers(arg0, 7);
                func_80800000_chdragonbrothers(arg0, 1);
            }
            break;
        case 19:
            func_80800C08_chdragonbrothers(arg0);
            func_80801CEC_chdragonbrothers(arg0);
            a0 = *(s32*)(mem + 0x10);
            if (a0 == 3) {
                if (arg0->unk58 > 0.0f) {
                    arg0->unk58 = arg0->unk58 - time_getDelta();
                } else {
                    func_808012B4_chdragonbrothers(arg0, 0x14);
                }
            } else if (a0 == 0xA) {
                if (func_80101E14(arg0, 0.92f) != 0) {
                    ml_vec3f_getVecFromYaw(sp34, arg0->rotation[1], 3100.0f);
                    func_800E1610(2, 150.0f, 0.85f, sp34);
                    _subaddieaudioquick_entrypoint_2(arg0, sp34, D_80805410_chdragonbrothers);
                } else if (func_80101DDC(arg0) != 0) {
                    func_80800D98_chdragonbrothers(arg0, 3);
                }
            }
            break;
        case 20:
            if (func_80101DDC(arg0) != 0) {
                func_808012B4_chdragonbrothers(arg0, 0x15);
            }
            break;
        case 21:
            break;
        case 22:
            if (func_80101E4C(arg0, D_80805694_chdragonbrothers) != 0) {
                _subaddieaudioquick_entrypoint_2(arg0, p28, D_80805424_chdragonbrothers);
            }
            if (func_80101DDC(arg0) != 0) {
                func_808012B4_chdragonbrothers(arg0, 0x17);
                func_80800A80_chdragonbrothers(arg0, 0x1A, 0x420, 0);
            }
            break;
        case 23:
            _subaddieaudioquick_entrypoint_3(arg0, p28, (u32*)D_80805424_chdragonbrothers, 0.1f);
            a0 = *(s32*)(mem + 0x10);
            if (a0 == 7) {
            } else if (a0 == 8) {
                if (mem[0x58] == 0) {
                    func_80800D98_chdragonbrothers(arg0, 9);
                }
            } else if (a0 == 9) {
                func_808012B4_chdragonbrothers(arg0, 2);
                func_80800D98_chdragonbrothers(arg0, 0);
            }
            break;
    }
    if (mem[0x5A] == 0) {
        _suexpression_entrypoint_9(actor_getAdditionalMem(arg0, 1));
    }
    _suexpression_entrypoint_10(actor_getAdditionalMem(arg0, 1), arg0->unk0, 0);
    func_808006C8_chdragonbrothers(arg0);
    if (mem[0x59] == 1) {
        func_800D2498(arg0->unk7A_8 ? 0xF9 : 0xFA, *(s32*)(mem + 0xC), 0);
    }
}
#endif

void func_808034DC_chdragonbrothers(Actor* arg0, void* arg1)
{
    if (arg0->unk64_20) {
        func_800DF744(3, 1);
        func_800DF744(4, 1);
        func_800DF744(5, 1);
    } else {
        func_800DF744(3, 0);
        func_800DF744(4, 0);
        func_800DF744(5, 0);
    }
    func_80101870(arg0, arg1);
}

extern ActorData D_808056A8_chdragonbrothers;
ActorData* chdragonbrothers_entrypoint_0()
{
    return &D_808056A8_chdragonbrothers;
}
#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/dragonbrothers/func_80803574_chdragonbrothers.s")
#else
// NONMATCHING: frame 48 not 40 and temp register numbers in the two *90 multiplies
void func_80803574_chdragonbrothers(Actor* arg0)
{
    Actor* a;
    s32 idx;
    s32 ang;

    arg0->unk74_7 = arg0->unk74_7 - 0x32;
    ml_vec3f_copy((f32*)((u8*)arg0 + 0x18), arg0->position);
    *(f32*)((u8*)arg0 + 0x8) = *(f32*)((u8*)arg0 + 0x1C) - 310.0f;
    if (map_getCurrent() == 0x12B) {
        arg0->unk7A_8 = 0;
    } else {
        arg0->unk7A_8 = 1;
    }
    if ((arg0->unk7A_8 && flag_getValue(0x1D5)) || (!arg0->unk7A_8 && flag_getValue(0x1D6))) {
        actor_mark_delete(arg0);
    } else {
        a = _subaddiefind_entrypoint_2(0x377, 0);
        idx = arg0->unk74_7;
        arg0->unk3C = a->unk0;
        func_800EFCD8(arg0->position, (f32)(idx * 90), 2700.0f);
        ang = arg0->unk74_7;
        arg0->rotation[1] = (f32)(ang * 90);
    }
}
#endif

void func_808036E4_chdragonbrothers(s32 arg0) 
{
}
void func_808036EC_chdragonbrothers(Actor* arg0, s32 arg1) {
    if (arg0->unk70_10 == 4) {
        actor_disableCollision(arg0);
    }
    func_80102424(arg0, arg1);
    switch (arg0->unk70_10) {
        case 2:
            *(f32*)((u8*)arg0 + 0x24) = 200.0f;
            break;
        case 3:
            break;
        case 4:
            actor_enableCollision(arg0);
            break;
        case 5:
            arg0->unk58 = 0.0f;
            break;
        case 6:
        case 7:
            break;
        case 8:
            *(f32*)((u8*)arg0 + 0x24) = 400.0f;
            break;
        case 9:
            *(f32*)((u8*)arg0 + 0x24) = 400.0f;
            break;
    }
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/dragonbrothers/func_808037B0_chdragonbrothers.s")
#else
// NONMATCHING: temp register numbers, addu operand order, actor pointer reloaded from its spill instead of held in a2
void func_808037B0_chdragonbrothers(Actor* arg0, s32 arg1)
{
    Actor* a;
    u8* p;
    u32 nv;

    a = func_80106790(arg0->unk3C);
    p = actor_getAdditionalMem(a, 0);
    if (*(u8*)(p + arg0->unk74_7 + 4) + *(s8*)(p + arg0->unk74_7 + 8) < 3) {
        if (arg0->unk70_10 == 4 || arg0->unk70_10 == 5) {
            if (func_808003F8_chdragonbrothers(a)) {
                _subaddieaudioquick_entrypoint_2(arg0, arg0->position, D_8080543C_chdragonbrothers);
                nv = (*(u8*)((u8*)arg0 + 0x79) & ~0xF0) | ((arg1 - 0x26B) << 4);
                *(u8*)((u8*)arg0 + 0x79) = nv;
                *(u8*)(p + 0x5C) = (nv & 0xFF) >> 4;
                func_808036EC_chdragonbrothers(arg0, 5);
                *(s8*)(p + arg0->unk74_7 + 8) = *(s8*)(p + arg0->unk74_7 + 8) + 1;
            }
        }
    }
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/dragonbrothers/func_808038AC_chdragonbrothers.s")
#else
// NONMATCHING: fp register numbers, frame size 40 vs 48, addu/mul operand order, jtbl reloc
void func_808038AC_chdragonbrothers(Actor* arg0) {
    f32 dt;
    u8* mem;

    dt = time_getDelta();
    mem = actor_getAdditionalMem(func_80106790(arg0->unk3C), 0);
    if (*(f32*)((u8*)arg0 + 8) <= *(f32*)((u8*)arg0 + 0x1C) - 450.0f) {
        arg0->unk64_16 = 0;
    } else {
        arg0->unk64_16 = 1;
    }
    if (*(f32*)((u8*)arg0 + 8) <= *(f32*)((u8*)arg0 + 0x1C) - 310.0f) {
        arg0->unk64_20 = 0;
    } else {
        arg0->unk64_20 = 1;
    }
    switch (arg0->unk70_10) {
        case 1:
            switch (*(u8*)(mem + arg0->unk74_7)) {
                case 0:
                    break;
                case 2:
                    func_808036EC_chdragonbrothers(arg0, 9);
                    break;
                case 1:
                    func_808036EC_chdragonbrothers(arg0, 2);
                    break;
            }
            break;
        case 2:
            if (*(f32*)((u8*)arg0 + 8) < *(f32*)((u8*)arg0 + 0x1C)) {
                f32 f12 = *(f32*)((u8*)arg0 + 0x24);

                *(f32*)((u8*)arg0 + 8) = *(f32*)((u8*)arg0 + 8) + f12 * dt;
                if (*(f32*)((u8*)arg0 + 0x1C) - 40.0f < *(f32*)((u8*)arg0 + 8)) {
                    *(f32*)((u8*)arg0 + 0x24) = f12 * (1.0f - 3.5f * dt);
                }
                _subaddieaudioloop_entrypoint_4(arg0, arg0->position, 1, D_808053A0_chdragonbrothers);
            } else {
                func_808036EC_chdragonbrothers(arg0, 3);
            }
            break;
        case 3:
            if (func_80101DDC(arg0) != 0) {
                func_808036EC_chdragonbrothers(arg0, 4);
            }
            break;
        case 4:
            switch (*(u8*)(mem + arg0->unk74_7)) {
                case 2:
                    func_808036EC_chdragonbrothers(arg0, 9);
                    break;
                case 0:
                    func_808036EC_chdragonbrothers(arg0, 6);
                    break;
            }
            break;
        case 5:
            if (func_80101E14(arg0, 0.5f) != 0) {
                if (arg0->unk7C_12) {
                    func_80108B04(arg0, arg0->unk79_4);
                }
            }
            if (func_80101DDC(arg0) != 0) {
                if (0.0f < arg0->unk58) {
                    arg0->unk58 = arg0->unk58 - time_getDelta();
                } else {
                    func_808036EC_chdragonbrothers(arg0, 4);
                }
            }
            break;
        case 6:
        case 7:
            if (func_80101DDC(arg0) != 0) {
                switch (*(u8*)(mem + arg0->unk74_7)) {
                    case 2:
                        func_808036EC_chdragonbrothers(arg0, 9);
                        break;
                    case 0:
                        func_808036EC_chdragonbrothers(arg0, 8);
                        break;
                }
            }
            break;
        case 8:
            if (*(f32*)((u8*)arg0 + 0x1C) - 310.0f < *(f32*)((u8*)arg0 + 8)) {
                f32 f12 = *(f32*)((u8*)arg0 + 0x24);

                *(f32*)((u8*)arg0 + 8) = *(f32*)((u8*)arg0 + 8) - f12 * dt;
                if (*(f32*)((u8*)arg0 + 0x1C) - 75.0f < *(f32*)((u8*)arg0 + 8)) {
                    *(f32*)((u8*)arg0 + 0x24) = f12 * (1.0f + 1.5f * dt);
                }
                if (*(f32*)((u8*)arg0 + 8) < *(f32*)((u8*)arg0 + 0x1C) - 310.0f) {
                    *(f32*)((u8*)arg0 + 8) = *(f32*)((u8*)arg0 + 0x1C) - 310.0f;
                }
                _subaddieaudioloop_entrypoint_4(arg0, arg0->position, 1, D_808053A0_chdragonbrothers);
            }
            switch (*(u8*)(mem + arg0->unk74_7)) {
                case 2:
                    func_808036EC_chdragonbrothers(arg0, 9);
                    break;
                case 1:
                    func_808036EC_chdragonbrothers(arg0, 2);
                    break;
            }
            break;
        case 9:
            if (*(f32*)((u8*)arg0 + 0x1C) - 450.0f < *(f32*)((u8*)arg0 + 8)) {
                f32 f12 = *(f32*)((u8*)arg0 + 0x24);

                *(f32*)((u8*)arg0 + 8) = *(f32*)((u8*)arg0 + 8) - f12 * dt;
                if (*(f32*)((u8*)arg0 + 0x1C) - 150.0f < *(f32*)((u8*)arg0 + 8)) {
                    *(f32*)((u8*)arg0 + 0x24) = f12 * (1.0f + 1.5f * dt);
                }
                if (*(f32*)((u8*)arg0 + 8) < *(f32*)((u8*)arg0 + 0x1C) - 450.0f) {
                    *(f32*)((u8*)arg0 + 8) = *(f32*)((u8*)arg0 + 0x1C) - 450.0f;
                }
                _subaddieaudioloop_entrypoint_4(arg0, arg0->position, 1, D_808053A0_chdragonbrothers);
            }
            switch (*(u8*)(mem + arg0->unk74_7)) {
                case 1:
                    func_808036EC_chdragonbrothers(arg0, 2);
                    break;
                case 0:
                    func_808036EC_chdragonbrothers(arg0, 6);
                    break;
            }
            break;
    }
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/dragonbrothers/func_80803DC4_chdragonbrothers.s")
#else
// NONMATCHING: arg2 is reloaded from its arg slot instead of a separate spilled local, .rodata vs R_ label for 153.5f, original has one dead trailing `b end; move v0,zero`
s32 func_80803DC4_chdragonbrothers(Actor* arg0, s32 arg1, Unk80132ED0* arg2)
{
    Unk80132ED0* o;
    Vec3f sp20;
    Actor* spawnee;

    switch (arg1) {
        case 0x3D:
            sp20 = D_80805740_chdragonbrothers;
            func_800EF934(sp20.f, sp20.f, arg0->rotation[1]);
            spawnee = func_801084B0(0x37A, &arg0);
            spawnee->rotation[0] = 153.5f;
            spawnee->unk50 = 63.5f;
            spawnee->unk79_4 = arg0->unk79_4;
            spawnee->unk74_7 = arg0->unk74_7;
            ml_vec3f_sum(spawnee->position, arg0->position, sp20.f);
            return 1;
        case 0x3E:
            o = arg2;
            if (_sueggmisc_entrypoint_0(o) != 0) {
                func_8010114C(o, 0x2C, 0);
                func_808037B0_chdragonbrothers(arg0, o->unk24_22);
                return 1;
            }
            return 1;
    }
    return 0;
}
#endif

void func_80803EFC_chdragonbrothers(Actor* arg0, void* arg1)
{
    func_800DF744(1, arg0->unk64_20);
    func_80101870(arg0, arg1);
}

extern ActorData D_8080574C_chdragonbrothers;
ActorData* chdragonbrothers_entrypoint_1()
{
    return &D_8080574C_chdragonbrothers;
}
#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/dragonbrothers/func_80803F4C_chdragonbrothers.s")
#else
// NONMATCHING: stack slot offsets, register choice, order of the 0x457A lui, .rodata vs R_ label
void func_80803F4C_chdragonbrothers(Actor* arg0)
{
    UnkDragonMem* p;
    f32 sp2C[3];
    f32 dist;
    s32 idx;

    p = actor_getAdditionalMem(func_80106790(arg0->unk3C), 0);
    idx = arg0->unk74_7 - 0x32;
    arg0->unk74_7 = idx;
    character_getCoords(p->unk20, sp2C);
    sp2C[1] = sp2C[1] + 30.0f;
    arg0->rotation[0] = func_800F1828(arg0->position, sp2C);
    if (arg0->unk64_19) {
        dist = 6000.0f;
    } else {
        dist = 4000.0f;
    }
    func_800EEBF0((f32*)((u8*)arg0 + 0x28), arg0->rotation, dist);
    if (map_getCurrent() == 0x12B) {
        arg0->unk7A_8 = 0;
    } else {
        arg0->unk7A_8 = 1;
    }
    if (arg0->unk7A_8) {
        func_801032B0(arg0, 0x814, arg0->unk0->unk16);
    }
    *(f32*)((u8*)arg0 + 0x18) = rand_fBounded(50.0f, 100.0f);
    *(f32*)((u8*)arg0 + 0x1C) = rand_fBounded(5.0f, 10.0f);
    *(f32*)((u8*)arg0 + 0x20) = rand_fBounded(5.0f, 10.0f);
}
#endif

void func_808040A0_chdragonbrothers(s32 arg0) 
{
}
extern s32 D_80805448_chdragonbrothers[];
extern s32 D_80805460_chdragonbrothers[];
extern s32 D_80805474_chdragonbrothers[];
extern s32 D_80805794_chdragonbrothers[];
extern s32 D_808057A8_chdragonbrothers[];
extern s32 D_808057E0_chdragonbrothers[];
extern s32 D_80805810_chdragonbrothers[];
void _chexploder_entrypoint_3(Actor *, f32 *, s32);
void func_800E1610(s32, f32, f32, f32 *);
void _subaddiefade_entrypoint_3(Actor *);
void ml_getScaledVec3f(f32 *, f32 *, f32);
s32 func_800C6A7C(f32 *, f32 *, f32 *, s32);

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/dragonbrothers/func_808040A8_chdragonbrothers.s")
#else
// NONMATCHING: position pointer kept in s1 instead of spilled to stack; stack slots differ
void func_808040A8_chdragonbrothers(Actor *arg0) {
    f32 dt;
    f32 v4C[3];
    f32 v40[3];
    f32 v34[3];
    f32 *v18;
    s32 hit;

    dt = time_getDelta();
    arg0->unk58 = arg0->unk58 + dt;
    if (arg0->unk70_10 == 1) {
        ml_getScaledVec3f(v4C, (f32 *)&arg0->actorData[4], dt);
        ml_vec3f_sum(v40, arg0->position, v4C);
        hit = func_800C6A7C(arg0->position, v40, v34, 0x20020);
        ml_vec3f_copy(arg0->position, v40);
        if (hit) {
            _chexploder_entrypoint_3(arg0, v40, 8);
            func_800E1610(2, 100.0f, 0.85f, v40);
            if (arg0->unk7A_8) {
                _subaddieaudioquick_entrypoint_2(arg0, 0, D_80805794_chdragonbrothers);
            } else {
                _subaddieaudioquick_entrypoint_2(arg0, arg0->position, D_80805448_chdragonbrothers);
            }
        } else if (arg0->position[1] < -400.0f) {
            _subaddiefade_entrypoint_3(arg0);
        }
        v18 = (f32 *)&arg0->actorData[0];
        ml_getScaledVec3f(v40, v18, dt);
        ml_vec3f_add(arg0->rotation, v18);
        if (0.25f < arg0->unk58) {
            if (!arg0->unk7A_8) {
                func_800BBCB8(arg0->position, 0, arg0->scale, 1, D_808057A8_chdragonbrothers);
                if (!arg0->unk64_20 && 0.3f < arg0->unk58) {
                    _subaddieaudioquick_entrypoint_2(arg0, arg0->position, D_80805460_chdragonbrothers);
                    arg0->unk64_20 = 1;
                }
            } else {
                func_800BBCB8(arg0->position, 0, arg0->scale, 1, D_808057E0_chdragonbrothers);
                func_800BBCB8(arg0->position, 0, arg0->scale, 2, D_80805810_chdragonbrothers);
                if (!arg0->unk64_20 && 0.3f < arg0->unk58) {
                    _subaddieaudioquick_entrypoint_2(arg0, arg0->position, D_80805474_chdragonbrothers);
                    arg0->unk64_20 = 1;
                }
            }
        }
    }
}
#endif

void func_80804318_chdragonbrothers(Actor* arg0, void* arg1)
{
    func_800DF744(1, 1);
    func_80101870(arg0, arg1);
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/dragonbrothers/func_80804350_chdragonbrothers.s")
#else
// NONMATCHING: arg2 not spilled to its arg slot (read from a2), delay-slot scheduling of the case tests, original keeps a dead trailing `b end; move v0,zero; li v0,1`
s32 func_80804350_chdragonbrothers(Actor* arg0, s32 arg1, Actor* arg2)
{
    Actor* sp24;

    switch (arg1) {
        case 0x0F:
        case 0x90:
            sp24 = func_80106790(func_80101080());
            _chexploder_entrypoint_9(sp24, 1, 2);
            _chexploder_entrypoint_13((s32)sp24, 6);
            if (arg0->unk7A_8) {
                _chexploder_entrypoint_15((s32)sp24, 2, 1.0f);
            } else {
                _chexploder_entrypoint_15((s32)sp24, 4, 1.0f);
            }
            if (arg0->unk7A_8) {
                func_800BBCB8(arg0->position, arg0->position, arg0->scale, 6, D_80805840_chdragonbrothers);
            } else {
                func_800BBCB8(arg0->position, arg0->position, arg0->scale, 6, D_80805870_chdragonbrothers);
            }
            return 1;
        case 0x3E:
            if ((*(u32*)((u8*)arg2 + 0x24) >> 22) == 0) {
                func_800F7B9C(character_getActiveIndex(), 0x51);
            }
            return 1;
        default:
            return 0;
    }
    return 1;
}
#endif

extern ActorData D_808058A8_chdragonbrothers;
ActorData* chdragonbrothers_entrypoint_2()
{
    return &D_808058A8_chdragonbrothers;
}
extern s16 D_808058F0_chdragonbrothers[];
void *func_800EC3E8(void *);
s32 func_800AF5A0(void *);

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/dragonbrothers/func_8080449C_chdragonbrothers.s")
#else
// NONMATCHING: register allocation only (unk0 temp register)
void func_8080449C_chdragonbrothers(Actor *arg0) {
    Actor *a;
    UnkDragonCounter *p;
    UnkDragonMem *m;

    p = actor_getAdditionalMem(arg0, 0);
    func_800EEBF0((f32 *)&arg0->actorData[4], arg0->rotation, 2500.0f);
    arg0->unk58 = 0.5f;
    actor_enableCollision(arg0);
    *((u8 *)arg0->unk0 + 0x2A) |= 4;
    a = _subaddiefind_entrypoint_2(0x377, 0);
    m = actor_getAdditionalMem(a, 0);
    arg0->unk3C = a->unk0;
    if (map_getCurrent() == 0x12B) {
        arg0->unk7A_8 = 0;
    } else {
        arg0->unk7A_8 = 1;
    }
    *(s16 *)((u8 *)arg0->unk0 + 0x14) = D_808058F0_chdragonbrothers[arg0->unk79_4];
    *(f32 *)&arg0->actorData[0] = rand_fBounded(50.0f, 100.0f);
    *(f32 *)&arg0->actorData[1] = rand_fBounded(5.0f, 10.0f);
    *(f32 *)&arg0->actorData[2] = rand_fBounded(5.0f, 10.0f);
    p->unk4 = 0.0f;
    p->unkC = func_800AF5A0(func_800EC3E8(arg0->unk0));
    arg0->unk64_20 = 1;
    arg0->scale = 1.5f;
    *(s8 *)((u8 *)m + 0x60) += 1;
}
#endif

void func_80804610_chdragonbrothers(Actor* arg0)
{
    UnkDragonCounter* p = actor_getAdditionalMem(arg0, 0);
    UnkDragonFlags* q;

    p->unk4 = ml_remainder_f(time_getDelta() * 30.0f + p->unk4, (f32)p->unkC);
    q = (UnkDragonFlags*)arg0->unk0->unk0;
    q->unkA_5 = (s32)p->unk4 % p->unkC;
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/dragonbrothers/func_808046CC_chdragonbrothers.s")
#else
// NONMATCHING: stack slots of the two vec3 locals, mtc1 scheduling, rodata/jtbl relocs
void func_808046CC_chdragonbrothers(Actor* arg0) {
    f32* mem;
    f32 dt;
    f32 step;
    s16* fx;
    f32 v70[3];
    f32 v5C[3];

    mem = actor_getAdditionalMem(arg0, 0);
    dt = time_getDelta();
    mem[4] = mem[4] - dt;
    step = ml_map_f(mem[2], 0.0f, 2.0f, 0.0333f, 0.1f);
    while (mem[4] <= 0.0f) {
        mem[4] = mem[4] + step;
        fx = 0;
        ml_vec3f_copy(v70, arg0->position);
        switch (arg0->unk79_4) {
            case 1:
            case 3:
            case 5:
                if (rand_f() < 0.5f) {
                    fx = _fxegg_entrypoint_2(v70, arg0->scale);
                } else {
                    fx = _fxegg_entrypoint_1(v70, arg0->scale);
                }
                break;
            case 2:
                break;
            case 6:
                break;
            case 7:
                ml_getScaledVec3f(v5C, (f32*)((u8*)arg0 + 0x28), 0.5f);
                fx = _fxegg_entrypoint_6(arg0->position, arg0->scale, v5C);
                break;
            case 4:
                fx = _fxegg_entrypoint_5(arg0->position, (f32*)((u8*)arg0 + 0x28), arg0->scale);
                break;
        }
        if (fx != 0) {
            func_800BA5A8(fx, 0x200);
        }
    }
    if (arg0->unk79_4 == 2) {
        if (func_8001210C(1) == 0) {
            _fxegg_entrypoint_3(arg0->position, arg0->scale);
        }
    }
}
#endif

void func_808048A4_chdragonbrothers(s32 arg0) 
{
}
#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/dragonbrothers/func_808048AC_chdragonbrothers.s")
#else
// NONMATCHING: frame size 88 vs 80 (one extra stack word), jtbl reloc
s32 func_808048AC_chdragonbrothers(Actor* arg0) {
    f32* pos = arg0->position;
    f32 v44[3];
    f32 v38[3];
    Actor* other;
    u8* mem;

    if (_subaddiecustomhits_entrypoint_2(arg0->unk3C, pos, 90.0f, v44, 0) != 0) {
        other = func_80106790(arg0->unk3C);
        mem = actor_getAdditionalMem(other, 0);
        ml_vec3f_sum(v38, pos, (f32*)((u8*)arg0 + 0x28));
        func_808049D4_chdragonbrothers(arg0);
        arg0->unk64_20 = 0;
        *(s8*)(mem + 0x60) = *(s8*)(mem + 0x60) - 1;
        _subaddieaudioquick_entrypoint_2(arg0, pos, D_80805900_chdragonbrothers);
        actor_mark_delete(arg0);
        switch (other->unk70_10) {
            case 7:
            case 8:
            case 9:
            case 10:
            case 11:
            case 12:
            case 13:
                func_8010114C(arg0->unk3C, 0x54, (s32)arg0->unk0);
                return 1;
            default:
                if (*(s8*)(mem + arg0->unk74_7 + 8) > 0) {
                    *(s8*)(mem + arg0->unk74_7 + 8) = *(s8*)(mem + arg0->unk74_7 + 8) - 1;
                }
                return 1;
        }
    }
    return 0;
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/dragonbrothers/func_808049D4_chdragonbrothers.s")
#else
// NONMATCHING: only $s0/$s1 are swapped for the actor pointer and the position pointer
void func_808049D4_chdragonbrothers(Actor* arg0)
{
    s32 t = arg0->unk79_4;
    f32* pos = arg0->position;

    if (t == 4) {
        func_800BABB8(0, pos, NULL, arg0->scale, D_80805918_chdragonbrothers);
        func_800BABB8(0, pos, NULL, arg0->scale, D_80805960_chdragonbrothers);
        func_800BABB8(0, pos, NULL, arg0->scale, D_808059A8_chdragonbrothers);
        func_8010D930(6, -1, pos, D_808059D8_chdragonbrothers);
    } else {
        _fxegg_entrypoint_0(t, pos, arg0->scale);
    }
}
#endif

extern u32 D_808059EC_chdragonbrothers[];
s32 func_808048AC_chdragonbrothers(Actor *);
void func_808049D4_chdragonbrothers(Actor *);
void func_80804610_chdragonbrothers(Actor *);
void func_808046CC_chdragonbrothers(Actor *);
void _subaddiefade_entrypoint_3(Actor *);
void ml_getScaledVec3f(f32 *, f32 *, f32);

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/dragonbrothers/func_80804AA4_chdragonbrothers.s")
#else
// NONMATCHING: stack slot layout of locals only
void func_80804AA4_chdragonbrothers(Actor *arg0) {
    u8 *mem;
    f32 dt;
    f32 v50[3];
    f32 v44[3];
    f32 v38[3];
    f32 *pos;
    f32 *v18;

    mem = actor_getAdditionalMem(arg0, 0);
    dt = time_getDelta();
    *(f32 *)(mem + 8) += dt;
    if (arg0->unk70_10 == 1) {
        if (0.0f < arg0->unk58 || func_808048AC_chdragonbrothers(arg0) == 0) {
            pos = arg0->position;
            v18 = (f32 *)&arg0->actorData[0];
            ml_vec3f_copy(v18, pos);
            ml_getScaledVec3f(v50, (f32 *)&arg0->actorData[4], dt);
            ml_vec3f_sum(v44, pos, v50);
            *(f32 *)&arg0->actorData[5] = *(f32 *)&arg0->actorData[5] - 25.0f;
            if (0.0f < arg0->unk58) {
                arg0->unk58 = arg0->unk58 - dt;
            } else if (func_800C6A7C(pos, v44, v38, 0x20020)) {
                func_808049D4_chdragonbrothers(arg0);
                actor_mark_delete(arg0);
            }
            ml_vec3f_copy(pos, v44);
            ml_getScaledVec3f(v44, v18, dt);
            ml_vec3f_add(arg0->rotation, v18);
            func_80804610_chdragonbrothers(arg0);
            func_808046CC_chdragonbrothers(arg0);
            if (arg0->unk79_4 == 2) {
                _subaddieaudioloop_entrypoint_4(arg0, pos, 1, D_808059EC_chdragonbrothers);
            }
            if (arg0->position[1] < -1000.0f) {
                mem = actor_getAdditionalMem(func_80106790(arg0->unk3C), 0);
                arg0->unk64_20 = 0;
                mem[0x60]--;
                _subaddiefade_entrypoint_3(arg0);
            }
        }
    }
}
#endif

s32 func_80804C6C_chdragonbrothers(s32 arg0, s32 arg1, s32 arg2)
{
    if (arg1 != 0xF) {
        return 0;
    }
    return 1;
}

void func_80804C90_chdragonbrothers(Actor* arg0, void* arg1)
{
    func_800E24D8(1);
    _subaddiedraw25d_entrypoint_2(arg0, arg1);
}

extern ActorData D_80805A08_chdragonbrothers;
ActorData* chdragonbrothers_entrypoint_3()
{
    return &D_80805A08_chdragonbrothers;
}
void func_80804CD0_chdragonbrothers(Actor* arg0)
{
    ml_vec3f_assign_value(arg0->position, 0.0f, -500.0f, 3150.0f);
    arg0->rotation[2] = 180.0f;
    arg0->scale = 1.68f;
    if (map_getCurrent() == 0x12B) {
        arg0->unk7A_8 = 0;
    } else {
        arg0->unk7A_8 = 1;
    }
    if ((arg0->unk7A_8 && !flag_getValue(0x1D5)) || (!arg0->unk7A_8 && !flag_getValue(0x1D6))) {
        arg0->unk3C = _subaddiefind_entrypoint_2(0x377, 0)->unk0;
        func_80103110(arg0, 1);
    }
}

void func_80804DB0_chdragonbrothers(s32 arg0) 
{
}
#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/dragonbrothers/func_80804DB8_chdragonbrothers.s")
#else
// NONMATCHING: address materialisation order around the jump-table chain
void func_80804DB8_chdragonbrothers(Actor* arg0, u32 arg1)
{
    s32 state = arg0->unk70_10;

    switch (state) {
        case 1:
            break;
        case 2:
        case 4:
            _subaddieaudioquick_entrypoint_2(arg0, D_80805A50_chdragonbrothers, &D_80805488_chdragonbrothers);
            break;
    }
    func_80101FDC(arg0, arg1);
}
#endif

extern u32 D_808053A0_chdragonbrothers[];
void func_80804DB8_chdragonbrothers(Actor *, u32);

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/dragonbrothers/func_80804E1C_chdragonbrothers.s")
#else
// NONMATCHING: scheduling, constant 1 kept in a0 vs at, frame size only
void func_80804E1C_chdragonbrothers(Actor *arg0) {
    f32 dt;
    u8 *mem;

    dt = time_getDelta();
    if (arg0->unk3C != NULL) {
        mem = actor_getAdditionalMem(func_80106790(arg0->unk3C), 0);
        switch (arg0->unk70_10) {
            case 1:
                if (mem[0x58] == 1) {
                    func_80804DB8_chdragonbrothers(arg0, 2);
                }
                break;
            case 2:
                if (-500.0f < arg0->position[1]) {
                    arg0->position[1] = arg0->position[1] - 150.0f * dt;
                    _subaddieaudioloop_entrypoint_4(arg0, D_80805A50_chdragonbrothers, 1, D_808053A0_chdragonbrothers);
                } else {
                    func_80804DB8_chdragonbrothers(arg0, 3);
                    mem[0x58] = 0;
                }
                break;
            case 3:
                if (mem[0x58] == 1) {
                    func_80804DB8_chdragonbrothers(arg0, 4);
                }
                break;
            case 4:
                if (arg0->position[1] < -200.0f) {
                    arg0->position[1] = arg0->position[1] + 150.0f * dt;
                    _subaddieaudioloop_entrypoint_4(arg0, D_80805A50_chdragonbrothers, 1, D_808053A0_chdragonbrothers);
                } else {
                    func_80804DB8_chdragonbrothers(arg0, 1);
                    mem[0x58] = 2;
                }
                break;
        }
    }
}
#endif

extern ActorData D_80805A5C_chdragonbrothers;
ActorData* chdragonbrothers_entrypoint_4()
{
    return &D_80805A5C_chdragonbrothers;
}
