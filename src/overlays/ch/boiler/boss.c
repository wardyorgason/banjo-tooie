#include "common.h"

extern void func_800D2498(s32 itemDisplayUI, s32 value, s32 a2);
extern s32 func_800CB854(s32);
extern void func_808012C8_chboilerboss(Actor*);
extern void func_80801628_chboilerboss(Actor*);
extern void func_80802114_chboilerboss(Actor*);
extern s32 func_808023C8_chboilerboss(Actor*);
extern void func_808017F0_chboilerboss(Actor*);
extern void func_80801C24_chboilerboss(Actor*);
extern void func_808013C4_chboilerboss(Actor*);
extern void func_80801CE8_chboilerboss(Actor*);
extern void _suexpression_entrypoint_9(void*);
extern f32 rand_fBounded(f32, f32);
extern void func_800F4EC8(s32, f32*, f32, s32, f32);
extern s32 D_80802AB0_chboilerboss;
extern s32 D_80802B14_chboilerboss;
extern s32 D_80802D38_chboilerboss;
extern u32 D_80802B08_chboilerboss;
extern u32 D_80802D2C_chboilerboss;
extern u32 D_80802D60_chboilerboss;
extern void func_800F8300(s32, s32, f32*);
extern void event_sendToActorsOfType(s32, s32, s32);
extern void func_80801584_chboilerboss(Actor*, s32);
extern void func_80800B94_chboilerboss(Actor*, s32);
extern void func_808022BC_chboilerboss(Actor*);
extern s32 func_80802690_chboilerboss(Actor*, s32, s32);
extern void func_80800D50_chboilerboss(Actor*, Unk80132ED0*);
extern void func_80800E90_chboilerboss(Actor*, Unk80132ED0*);
extern void func_80801D80_chboilerboss(Actor*, s32, s32);
extern s32 func_801039E4(Unk80132ED0*);
extern s32 func_80103CB8(Actor*, s32);
extern f32 ml_max_f(f32, f32);
extern void _dbmorph_entrypoint_3(s32, s32, s32, s32, f32*);
extern void func_80802594_chboilerboss(Actor*);
extern void func_80801EB4_chboilerboss(Actor*);
extern void func_800187B4(s32, f32, f32, f32);
extern void _chintrotext_entrypoint_1(s32, s32, s32, s32);
extern void _chbaddiesetup_entrypoint_5(s32, s32, s32, s32, s32, s32);
extern void _chbaddiesetup_entrypoint_10();
extern void _chexploder_entrypoint_5(Actor*, s32, f32*, s32, f32, s32);
extern void _gcfrontend_entrypoint_10();
extern void _gcfrontend_entrypoint_11();
extern void func_80802414_chboilerboss(Actor*);
extern void func_808024DC_chboilerboss(Actor*);
extern void func_80109EEC(Actor*, s32);
extern s32 D_80802B34_chboilerboss;
extern s32 D_80802B40_chboilerboss;
extern s32 flag_getValue(s32);
extern void actor_mark_delete(Actor*);
extern s32 _subaddiedialog_entrypoint_11(Unk80132ED0*, u32, u32, f32*, u32);
extern s32 func_800BBCB8(f32*, f32*, f32, s32, s32*);
extern void* actor_getAdditionalMem(Actor*, u32);
extern void _capod_entrypoint_3(u32);
extern s32 D_80802ACC_chboilerboss;
extern s32 D_80802DBC_chboilerboss;
extern s32 D_80802E00_chboilerboss;
extern s32 D_80802D68_chboilerboss;
extern f32 D_80802B58_chboilerboss;
extern s32 _gcdialogcamera_entrypoint_0(s32, s32);
extern s32 func_800B53A4(s32);
extern s32 func_800BABB8(s32, f32[3], f32[3], f32, s32[]);
extern void func_80802730_chboilerboss(Actor*, s32, s32);
extern void func_80101CDC(Actor*, f32);
extern f32 func_8010203C(Actor*, s32);
extern f32 func_80105AC4(Actor*);
extern void func_80800F34_chboilerboss(Actor*, s32);
extern void func_808025DC_chboilerboss(Actor*);
extern void func_80802538_chboilerboss(Actor*);
extern void func_800F4AF4(s32, s32);
extern void func_800F4B20(s32);
extern u32 character_getActiveIndex(void);
extern s32 _subaddieaudioquick_entrypoint_4(Actor*, f32*, u32*, u32*);
extern u32 D_80802EB0_chboilerboss;
extern u32 D_80802EC4_chboilerboss;
extern u32 D_80802ED0_chboilerboss;
extern s32 D_80802D88_chboilerboss;
extern s32 D_80802DA4_chboilerboss;
extern s32 D_80802DB0_chboilerboss;
extern void func_800BA22C(s32, s32);
extern void ml_vec3f_copy(f32 dst[3], f32 src[3]);
extern f32 ml_normalizeAngle_f(f32);
extern void ml_translateAngleDist(f32*, f32, f32);
extern s32 _subaddieaudioquick_entrypoint_3(Actor*, f32*, u32*, f32);
extern s32 D_80802B20_chboilerboss;
extern s32 func_800E1610(s32, f32, f32, f32*);
extern void func_80018820(s32, f32, f32);
extern void func_800EC398(Unk80132ED0*, f32*);
extern void func_800F18FC(f32*, f32*, f32*);
extern void func_800EEBF0(f32*, f32*, f32);
extern void ml_vec3f_add(f32[3], f32[3]);
extern s32 D_80802E44_chboilerboss;
extern s32 D_80802E6C_chboilerboss;
extern s32 func_800C0638();
extern void func_8080238C_chboilerboss(Actor*, s32, u32);
extern Actor* _subaddiefind_entrypoint_0(f32*, s32, s32, s32);
extern Actor* func_80106790(Unk80132ED0*);
extern void _chboilerid_entrypoint_5(Actor*);
extern void _chboilerid_entrypoint_6(Actor*, s32);
extern s32 func_800CEAA8(s32);
extern void func_800CE88C(s32, s32);
extern void func_808027E4_chboilerboss(Actor*, s32, s32, s32);
extern s32 actor_disableCollision(Actor*);
extern void func_80801B88_chboilerboss(Actor*, Unk80132ED0*);
extern void func_8080221C_chboilerboss(Actor*, s32, f32);
extern Actor* func_801084B0(s32, Actor**);
extern void func_80102424(Actor*, s32);
extern void func_80102FDC(Actor*, f32);
extern void func_80105A9C(Actor*, f32);
extern f32 D_80802B4C_chboilerboss[4];

extern void func_800A51C0();
extern void func_80109FE8(Actor*, s32);
extern void flag_setValueTrue(GameFlag);
extern void _gcfrontend_entrypoint_9(s32);
extern s32 actor_enableCollision(Actor*);
extern u32 func_800FDC28(u32);
extern void func_808026F0_chboilerboss(Actor*);
extern f32 D_80802B5C_chboilerboss;
extern void _capod_entrypoint_2(Unk80132ED0*, u32, s32);
extern void _capod_entrypoint_6(Unk80132ED0*, s32, s32);
extern s32 _plcamera_entrypoint_10(s32);
extern s32 _plcamera_entrypoint_9(u32, f32[3], f32);
extern s32 func_800F5EF8(s32);
extern void* func_80110014(s32);
extern void func_80116088(void*, f32*);
extern void _capod_entrypoint_7(s32, s32);
extern void _capod_entrypoint_8(s32);
extern void _gcdialogcamera_entrypoint_3(f32*, f32);
extern void _gcdialogcamera_entrypoint_4(f32*);
extern void _gcdialogcamera_entrypoint_5(f32*);
extern void _gcdialogcamera_entrypoint_8(void);
extern f32 D_80802AA0_chboilerboss[];
extern f32 D_80802EA4_chboilerboss;
extern void _chexploder_entrypoint_12(Actor*, s32);
extern void _subaddieaudioquick_entrypoint_2(Actor*, f32[3], s32*);
extern s32 func_800D395C();
extern void collectable_spawnItem(u32, s32, f32*, u32, Unk80132ED0*);
extern void flag_setValueFalse(GameFlag);
extern s32 D_80802F60_chboilerboss;
extern s32 D_80802EF8_chboilerboss;
extern void func_808010F4_chboilerboss(Actor*);
extern s32 func_800AE0E8(s16);
extern s32 func_800AE080(s16);
extern s32 D_80802EE4_chboilerboss;
extern void func_800CE8D8(s32, f32, s32);
extern s32 func_800CEAA8(s32);
extern void func_800CE88C(s32, s32);
extern s32 func_800CEAD0(s32);
extern void func_800C4AF0(f32*, void*);
extern s32 timer_reachedZero(f32*);
extern void func_80109EF4(Actor*, s32);
extern s32 func_80101DDC(Actor*);
extern void _subaddiefade_entrypoint_3(Actor*);
extern void func_80802098_chboilerboss(Actor*);
extern void func_80801464_chboilerboss(Actor*, f32*, f32);
extern void func_808014F4_chboilerboss(Actor*, f32*, f32);
extern void func_808019C8_chboilerboss(s32, f32*);
extern void func_80801A08_chboilerboss(s32, f32*);
extern int rand_percentChance(f32);
extern f32 func_80101F24(Actor*);
extern s32 func_80101E14(Actor*, f32);
extern void func_80801A74_chboilerboss(Actor*, f32*, f32*, s32);
extern void func_80801B00_chboilerboss(Actor*, f32*);
extern void func_80801B44_chboilerboss(Actor*, f32*);
extern s32 func_800B2768(s32);
extern s32 func_80103CDC(Actor*, s32);
extern s32 func_800B2840(s32);
extern void _dbmorph_entrypoint_4(s32, s32, s32, s32, s32);
extern void func_800DF744(s32, s32);
extern void func_800DF5D8(u32, u32, u32, s32);

extern ActorData D_80802C0C_chboilerboss;
ActorData* chboilerboss_entrypoint_0()
{
    return &D_80802C0C_chboilerboss;
}
extern ActorData D_80802C54_chboilerboss;
ActorData* chboilerboss_entrypoint_1()
{
    return &D_80802C54_chboilerboss;
}
extern ActorData D_80802C9C_chboilerboss;
ActorData* chboilerboss_entrypoint_2()
{
    return &D_80802C9C_chboilerboss;
}
extern ActorData D_80802CE4_chboilerboss;
ActorData* chboilerboss_entrypoint_3()
{
    return &D_80802CE4_chboilerboss;
}
extern void flag_setValueFalse(s32);
extern s32 _glcutDll_entrypoint_20(void);
extern void _chintrotext_entrypoint_2(s32);
extern void func_80105BAC(Actor*);
extern void func_80109FE8(Actor*, s32);
extern void _suexpression_entrypoint_7(Actor*, s32, s32);
extern s32 _gccubesearch_entrypoint_9(s32, Prop**, s32);
extern void ml_vec3s_to_vec3f(f32*, s16*);
extern void func_80102424(Actor*, s32);
extern void func_800F608C(s32, s32);
extern void func_800F8294(s32, f32*);
extern void func_800F497C(s32);
extern void func_800F49A8(s32, s32);
extern void func_800F49D4(s32, void*, s32);
extern void func_800F4A58(s32, s32, f32);
extern void func_8010D5DC();
extern void func_808024B8_chboilerboss(s32);
typedef struct {
    u8 pad0[0x2A];
    u8 unk2A;
} BossU2A;

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/boiler/boss/func_80800030_chboilerboss.s")
#else
// NONMATCHING: frame 80 vs 72 (dst spilled, computed before the count guard), li 0x32 shared in one register, bitfield-update scheduling and registers
void func_80800030_chboilerboss(Actor* arg0)
{
    u8* p;
    Prop* sp3C[2];
    s32 count;
    s32 i;
    s32 j;
    s32 idx;
    f32* dst;
    u32 bit;

    p = actor_getAdditionalMem(arg0, 0);
    flag_setValueFalse(0x670);
    if (flag_getValue(0x86) && !_glcutDll_entrypoint_20()) {
        _chintrotext_entrypoint_2(1);
        actor_mark_delete(arg0);
        return;
    }
    arg0->unk5C[2] = 0x32;
    arg0->actorData[5] = 0x32;
    *(f32*)&arg0->actorData[4] = arg0->rotation[1];
    ((BossU2A*)arg0->unk0)->unk2A |= 0x8;
    bit = arg0->unk0->unk28_11;
    ((BossU2A*)arg0->unk0)->unk2A =
        (bit << 4) | (((BossU2A*)arg0->unk0)->unk2A & ~0x10);
    ((BossU2A*)arg0->unk0)->unk2A =
        (bit << 5) | (((BossU2A*)arg0->unk0)->unk2A & ~0x20);
    func_80105A9C(arg0, D_80802B4C_chboilerboss[0]);
    func_80105BAC(arg0);
    func_80109FE8(arg0, 0);
    _suexpression_entrypoint_7(arg0, 1, 0x42);
    count = _gccubesearch_entrypoint_9(0x3DA, sp3C, 2);
    dst = (f32*)(p + 0x68);
    for (i = 0; i < count; i++) {
        for (j = 0; j < count; j++) {
            if (i + 0x32 == sp3C[j]->unk6_7) {
                break;
            }
        }
        ml_vec3s_to_vec3f(dst, sp3C[j]->position);
        dst += 3;
    }
    idx = character_getActiveIndex();
    if (_glcutDll_entrypoint_20()) {
        func_80102424(arg0, 0x11);
        return;
    }
    if (flag_getValue(0x179)) {
        *(s32*)(p + 0x60) = 1;
        *(s16*)(p + 0x66) = 1;
        *(u8*)(p + 0x56) = 1;
        func_800F608C(idx, 1);
        func_800F8294(idx, (f32*)(p + 0x74));
        func_800F497C(idx);
        func_8080238C_chboilerboss(arg0, 0xF9E, 0x10F);
        func_80800F34_chboilerboss(arg0, 4);
        func_808024B8_chboilerboss((s32)arg0);
        func_80802730_chboilerboss(arg0, 2, 1);
    } else {
        *(s32*)(p + 0x60) = 0;
        func_800F608C(idx, 1);
        func_800F8294(idx, (f32*)(p + 0x68));
        func_800F497C(idx);
        func_800F49A8(idx, 1);
        func_800F49D4(idx, (void*)func_8010D5DC, (s32)arg0->unk0);
        func_800F4A58(idx, (s32)(p + 0x74), 300.0f);
        _chintrotext_entrypoint_2(1);
        func_8080238C_chboilerboss(arg0, 0xFA8, 0x40);
        func_808027E4_chboilerboss(arg0, 0x13, 0x20, 0);
    }
}
#endif
void func_80800304_chboilerboss(Actor* arg0) 
{
    _suexpression_entrypoint_8(arg0, 1);
}
#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/boiler/boss/func_80800324_chboilerboss.s")
#else
// NONMATCHING: stack frame 0x70 vs 0x60 (local slot layout: vec3 arrays and sp28/sp2C at different offsets), jtbl label
void func_80800324_chboilerboss(Actor* arg0) {
    u8* mem;
    s32 sp58;
    f32 sp4C[3];
    f32 sp40[3];
    f32 sp34[3];
    f32* sp2C;
    f32* sp28;
    s32* p;

    mem = actor_getAdditionalMem(arg0, 0);
    _suexpression_entrypoint_10(actor_getAdditionalMem(arg0, 1), arg0->unk0, 0);
    _subaddieskeleton_entrypoint_3(arg0->unk0, 4, (f32*)mem);
    _subaddieskeleton_entrypoint_3(arg0->unk0, 5, (f32*)(mem + 0xC));
    sp2C = (f32*)(mem + 0x18);
    _subaddieskeleton_entrypoint_3(arg0->unk0, 6, sp2C);
    sp28 = (f32*)(mem + 0x3C);
    _subaddieskeleton_entrypoint_3(arg0->unk0, 7, sp28);
    _subaddieskeleton_entrypoint_3(arg0->unk0, 8, (f32*)(mem + 0x30));
    _subaddieskeleton_entrypoint_3(arg0->unk0, 9, (f32*)(mem + 0x24));
    func_808012C8_chboilerboss(arg0);
    func_80801628_chboilerboss(arg0);
    func_80802114_chboilerboss(arg0);
    func_808023C8_chboilerboss(arg0);
    switch (arg0->unk70_10) {
        case 1:
            break;
        case 2:
            func_808017F0_chboilerboss(arg0);
            if (func_80101DDC(arg0) != 0) {
                func_80800F34_chboilerboss(arg0, 3);
            }
            func_80801C24_chboilerboss(arg0);
            break;
        case 3:
            if (func_80101DDC(arg0) != 0) {
                func_800F82D4(character_getActiveIndex(), 0);
                func_8080238C_chboilerboss(arg0, 0xF97, 0x10E);
                func_80800F34_chboilerboss(arg0, 4);
            }
            break;
        case 4:
            break;
        case 5:
            func_80105834(arg0);
            func_808013C4_chboilerboss(arg0);
            func_80801CE8_chboilerboss(arg0);
            break;
        case 6:
            func_80105834(arg0);
            func_80801CE8_chboilerboss(arg0);
            if (func_80101E14(arg0, 0.2f) != 0) {
                if (rand_percentChance(0.5f)) {
                    p = &D_80802B34_chboilerboss;
                } else {
                    p = &D_80802B40_chboilerboss;
                }
                _subaddieaudioquick_entrypoint_2(arg0, sp28, p);
            }
            if (func_80101DDC(arg0) != 0) {
                func_80800F34_chboilerboss(arg0, 5);
            }
            break;
        case 10:
            if (func_80101DDC(arg0) != 0) {
                func_80800F34_chboilerboss(arg0, 5);
            }
            if (func_80101E14(arg0, 0.8f) != 0) {
                sp58 = 3 - arg0->unk0->unk28_11 - arg0->unk0->unk28_12 - arg0->unk0->unk28_13;
                if (func_800CEAD0(0) != 0) {
                    flag_setValueTrue(0x670);
                    func_8080221C_chboilerboss(arg0, 1, 1.0e10f);
                } else {
                    func_8080221C_chboilerboss(arg0, 1, 5.0f);
                }
                *(f32*)(mem + 0x48) = rand_fBounded(((f32*)&D_80802B5C_chboilerboss)[sp58 * 2], ((f32*)&D_80802B5C_chboilerboss)[sp58 * 2 + 1]);
            }
            _subaddieaudioquick_entrypoint_3(arg0, sp28, &D_80802D2C_chboilerboss, 0.2f);
            break;
        case 7:
            _suexpression_entrypoint_9(actor_getAdditionalMem(arg0, 1));
            if (func_80101E14(arg0, 0.5f) != 0) {
                func_80801464_chboilerboss(arg0, sp4C, 40.0f);
                func_800BBCB8(sp4C, sp2C, arg0->scale, 8, &D_80802AB0_chboilerboss);
                _subaddieaudioquick_entrypoint_2(arg0, sp4C, &D_80802B14_chboilerboss);
                func_80108B04(arg0, 0x223);
            }
            if (func_80101DDC(arg0) != 0) {
                func_80800F34_chboilerboss(arg0, 5);
            }
            _subaddieaudioquick_entrypoint_3(arg0, sp28, &D_80802B08_chboilerboss, 0.2f);
            break;
        case 8:
            _suexpression_entrypoint_9(actor_getAdditionalMem(arg0, 1));
            if (func_80101E14(arg0, 0.5f) != 0) {
                func_808014F4_chboilerboss(arg0, sp40, 40.0f);
                func_800BBCB8(sp40, sp2C, arg0->scale, 8, &D_80802AB0_chboilerboss);
                _subaddieaudioquick_entrypoint_2(arg0, sp40, &D_80802B14_chboilerboss);
                func_80108B04(arg0, 0x224);
            }
            if (func_80101DDC(arg0) != 0) {
                func_80800F34_chboilerboss(arg0, 5);
            }
            _subaddieaudioquick_entrypoint_3(arg0, sp28, &D_80802B08_chboilerboss, 0.2f);
            break;
        case 9:
            _suexpression_entrypoint_9(actor_getAdditionalMem(arg0, 1));
            if (func_80101E14(arg0, 0.3f) != 0) {
                ml_vec3f_copy(sp34, sp2C);
                sp34[1] -= 120.0f;
                func_800BBCB8(sp2C, sp34, arg0->scale, 0x10, &D_80802D38_chboilerboss);
                _subaddieaudioquick_entrypoint_2(arg0, sp2C, &D_80802B14_chboilerboss);
                func_80108B04(arg0, 0x225);
            }
            if (func_80101DDC(arg0) != 0) {
                func_80800F34_chboilerboss(arg0, 5);
            }
            _subaddieaudioquick_entrypoint_3(arg0, sp28, &D_80802B08_chboilerboss, 0.0f);
            break;
        case 11:
            sp2C = arg0->position;
            func_800F4EC8(character_getActiveIndex(), sp2C, 340.0f, 0, 300.0f);
            _subaddieDll_entrypoint_7(arg0, 8);
            _subaddieaudioloop_entrypoint_4(arg0, sp2C, 1, &D_80802D60_chboilerboss);
            break;
        case 12:
        case 13:
            break;
    }
    func_808025DC_chboilerboss(arg0);
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/boiler/boss/func_808008B0_chboilerboss.s")
#else
// NONMATCHING: instruction scheduling only: addiu t6,a2,-11 hoisted one block earlier in the original; jtbl label
s32 func_808008B0_chboilerboss(Actor* arg0, s32 arg1, s32 arg2) {
    u8* mem;

    mem = actor_getAdditionalMem(arg0, 0);
    switch (arg1) {
        case 0x3F:
            func_80800D50_chboilerboss(arg0, (Unk80132ED0*)arg2);
            return 1;
        case 0x40:
            func_80800E90_chboilerboss(arg0, (Unk80132ED0*)arg2);
            return 1;
        case 0x2E:
            func_80801D80_chboilerboss(arg0, ((s16*)&arg2)[0], ((s16*)&arg2)[1]);
            return 1;
        case 0x3D:
            func_80801584_chboilerboss(arg0, arg2);
            return 1;
        case 0x90:
            func_808022BC_chboilerboss(arg0);
            return 1;
        case 0x32:
            *(s16*)(mem + 0x64) = 1;
            func_800F8300(character_getActiveIndex(), 2, arg0->position);
            return 1;
        case 0x1F:
            func_80800B94_chboilerboss(arg0, *(s32*)&arg2);
            return 1;
        case 0xB:
            switch (arg2) {
                case 8:
                    if (func_800D395C() != 0) {
                        func_808026F0_chboilerboss(arg0);
                        _gcfrontend_entrypoint_10();
                        return 4;
                    }
                    func_808027E4_chboilerboss(arg0, 0x14, 0x30, 0);
                    event_sendToActorsOfType(0x46D, 7, 0);
                    return 4;
                case 0x14:
                    func_808026F0_chboilerboss(arg0);
                    actor_mark_delete(arg0);
                    return 4;
                case 0x13:
                    func_808026F0_chboilerboss(arg0);
                    func_808024DC_chboilerboss(arg0);
                    return 4;
                default:
                    return 3;
            }
        case 0x52:
            _gcdialogcamera_entrypoint_3(D_80802AA0_chboilerboss, arg0->scale);
            return 1;
        case 0x57:
            return func_80802690_chboilerboss(arg0, arg2 & 0xFFFF, (u32)(arg2 & 0xFFFF0000) >> 16);
        case 0x95:
            if (mem[0x56] != 0) {
                func_800FDC28(1);
                mem[0x56] = 0;
            }
            break;
        case 0x96:
            if (func_800D395C() == 0) {
                return 0;
            }
            func_8080238C_chboilerboss(arg0, 0xCEB, 0x4A);
            return 1;
        case 0x9F:
            func_800FDC28(0);
            func_80800F34_chboilerboss(arg0, 4);
            func_8080221C_chboilerboss(arg0, 0, 5.0f);
            mem[0x55] = 0;
            break;
        default:
            return 0;
    }
    return 1;
}
#endif

extern s32 func_801015D0(Actor*);

void func_80800B94_chboilerboss(Actor* arg0, s32 arg1)
{
    s32 b13;
    s32 b12;
    s32 b11;
    s32 a;
    s32 b;
    s32 c;

    b13 = arg0->unk0->unk28_13;
    b12 = arg0->unk0->unk28_12;
    b11 = arg0->unk0->unk28_11;
    func_801015D0(arg0);
    func_808010F4_chboilerboss(arg0);
    func_800DF744(3, (b11 != 0) ? ((b13 != 0) ? 0 : 1) : 0);
    func_800DF744(4, b13);
    func_800DF744(5, b13);
    func_800DF744(6, (b11 != 0) ? ((b12 != 0) ? 0 : 1) : 0);
    func_800DF744(7, b12);
    func_800DF744(8, b12);
    func_800DF744(9, (b11 != 0) ? 0 : 1);
    func_800DF744(0xA, b11);
    func_800DF744(0xB, b11);
    if (arg0->unk0->unk28_11) {
        a = func_800B2768(arg1);
        b = func_80103CDC(arg0, arg1);
        c = func_800B2840(arg1);
        if (func_800AE0E8(arg0->unk0->unk10) != 0) {
            _dbmorph_entrypoint_4(a, b, c, 1, func_800AE080(arg0->unk0->unk10));
        }
        func_800DF5D8(arg0->unk98, arg0->unk99, arg0->unk9A, 0xFF);
    }
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/boiler/boss/func_80800D50_chboilerboss.s")
#else
// NONMATCHING: arg0/mem kept in s0 and spill slots differ, func_800C4AF0 tail call duplicated vs merged, jtbl label
void func_80800D50_chboilerboss(Actor* arg0, Unk80132ED0* arg1) {
    u8* mem;

    mem = actor_getAdditionalMem(arg0, 0);
    func_80801B88_chboilerboss(arg0, arg1);
    if (((s32)arg0->unk70_10 >= 5) && ((s32)arg0->unk70_10 < 0xB)) {
        if (func_800CB854(0) == 7) {
            *(f32*)(mem + 0x5C) = 1.5f;
            func_80109EEC(arg0, 0x40);
        }
        switch (arg0->unk70_10) {
            case 6:
            case 7:
            case 8:
            case 9:
            case 10:
                break;
            default:
                if (arg0->unk0->unk28_11 != 0) {
                    func_80800F34_chboilerboss(arg0, 6);
                    return;
                }
                if (rand_percentChance(0.5f)) {
                    func_800C4AF0((f32*)(mem + 0x3C), &D_80802B34_chboilerboss);
                } else {
                    func_800C4AF0((f32*)(mem + 0x3C), &D_80802B40_chboilerboss);
                }
                break;
        }
    }
}
#endif

void func_80800E64_chboilerboss(Actor* arg0)
{
    func_800D2498(0xC7, arg0->unk5C[2], 0);
}

void func_80800E90_chboilerboss(Actor* arg0, Unk80132ED0* arg1)
{
    func_80801B88_chboilerboss(arg0, arg1);
    if (func_800CEAA8(0)) {
        func_800CE88C(0, 0);
    }
    ((u8*)actor_getAdditionalMem(arg0, 0))[0x55] = 0;
    func_8080238C_chboilerboss(arg0, 0xF98, 2);
    func_808027E4_chboilerboss(arg0, 0x1F, 0x430, 0);
    func_80800F34_chboilerboss(arg0, 0xB);
    actor_disableCollision(arg0);
    arg0->unk5C[2] = 0;
    func_80800E64_chboilerboss(arg0);
    func_8080221C_chboilerboss(arg0, 0, 5.0f);
}

void func_80800F34_chboilerboss(Actor* arg0, s32 arg1) {
    u8* mem;
    s32 sp20;

    mem = actor_getAdditionalMem(arg0, 0);
    sp20 = 0;
    func_80102424(arg0, arg1);
    func_80802594_chboilerboss(arg0);
    switch (arg1) {
        case 7:
            func_808027E4_chboilerboss(arg0, 2, 0x30, 0);
            func_8080238C_chboilerboss(arg0, 0xF99, 0x40);
            func_80109FE8(arg0, 0);
            break;
        case 8:
            func_808027E4_chboilerboss(arg0, 4, 0x30, 0);
            func_8080238C_chboilerboss(arg0, 0xF9A, 0x40);
            func_80109FE8(arg0, 0);
            break;
        case 9:
            func_808027E4_chboilerboss(arg0, 6, 0x30, 0);
            func_8080238C_chboilerboss(arg0, 0xF9B, 0x40);
            func_80109FE8(arg0, 0);
            break;
        case 5:
            func_80801EB4_chboilerboss(arg0);
            sp20 = 1;
            break;
        case 10:
            sp20 = 1;
            break;
        case 2:
            func_800187B4(0, 1.6f, 0.25f, 2.0f);
            func_808024B8_chboilerboss((s32)arg0);
            func_808027E4_chboilerboss(arg0, 0, 0x20, 0);
            _chintrotext_entrypoint_1(0x18B9, 0, 1, 0);
            *(s32*)(mem + 0x60) = 1;
            break;
        case 6:
            sp20 = 1;
            break;
        case 12:
            *((u8*)arg0 + 0x65) = *((u8*)arg0 + 0x65) & 0xFFFE;
            break;
        case 3:
        case 4:
        case 11:
            break;
    }
    mem[0x58] = sp20;
    func_808024DC_chboilerboss(arg0);
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/boiler/boss/func_808010F4_chboilerboss.s")
#else
// NONMATCHING: frame 0x38 vs 0x40 and local spill slots sp28/sp2C swapped; R_ labels vs .rodata
void func_808010F4_chboilerboss(Actor* arg0) {
    f32* mem;
    s32 sp38;
    s32 sp28;
    s32 sp2C;
    f32 f0;

    if ((arg0->unk0->unk28_11 != 0) && (arg0->unk64_16 != 0)) {
        mem = actor_getAdditionalMem(arg0, 0);
        sp38 = func_801039E4(arg0->unk0);
        f0 = func_80101F24(arg0);
        switch (arg0->unk70_10) {
            case 2:
                if (f0 < 0.15f) {
                    mem[0x4C / 4] = 6.6666665f * f0;
                } else {
                    mem[0x4C / 4] = 1.0f;
                }
                mem[0x50 / 4] = mem[0x4C / 4];
                break;
            case 6:
                if (f0 < 0.5f) {
                    mem[0x4C / 4] = f0 + f0;
                } else {
                    f0 = 1.0f - f0;
                    mem[0x4C / 4] = f0 + f0;
                }
                mem[0x50 / 4] = mem[0x4C / 4];
                break;
            case 7:
            case 8:
            case 9:
                if (f0 < 0.15f) {
                    mem[0x4C / 4] = 6.6666665f * f0;
                } else {
                    mem[0x4C / 4] = 1.0f;
                }
                mem[0x50 / 4] = mem[0x4C / 4];
                break;
            case 3:
            case 4:
            case 5:
            default:
                mem[0x50 / 4] = mem[0x4C / 4] = ml_max_f(mem[0x4C / 4] - 0.2f, 0.0f);
                break;
        }
        sp28 = func_800B2768(sp38);
        sp2C = func_80103CB8(arg0, sp38);
        _dbmorph_entrypoint_3(sp28, sp2C, func_800B2840(sp38), 1, &mem[0x4C / 4]);
    }
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/boiler/boss/func_808012C8_chboilerboss.s")
#else
// NONMATCHING: register choice only ($v0/$v1 swapped)
void func_808012C8_chboilerboss(Actor* arg0)
{
    s32 v;

    if ((s32)arg0->unk70_10 >= 0xB) {
        return;
    }
    if ((s32)arg0->unk70_10 >= 5) {
        func_80800E64_chboilerboss(arg0);
    }
    if (arg0->unk70_10 == 7 || arg0->unk70_10 == 8 || arg0->unk70_10 == 9) {
        return;
    }
    v = arg0->unk5C[2];
    if ((s32)arg0->actorData[5] <= v) {
        return;
    }
    arg0->actorData[5] = v;
    if (arg0->unk0->unk28_13 && v < 0x29) {
        func_80800F34_chboilerboss(arg0, 7);
        return;
    }
    if (arg0->unk0->unk28_12 && (s32)arg0->actorData[5] < 0x1F) {
        func_80800F34_chboilerboss(arg0, 8);
        return;
    }
    if (arg0->unk0->unk28_11 && (s32)arg0->actorData[5] < 0x10) {
        func_80800F34_chboilerboss(arg0, 9);
    }
}
#endif

void func_808013C4_chboilerboss(Actor* arg0)
{
    u8* p = actor_getAdditionalMem(arg0, 0);

    if (p[0x55] == 3) {
        return;
    }
    if (*(f32*)(p + 0x48) != 0.0f) {
        return;
    }
    if (func_800C0638() != 0) {
        return;
    }
    func_80800F34_chboilerboss(arg0, 10);
    if (p[0x54] != 0) {
        return;
    }
    func_8080238C_chboilerboss(arg0, 0xF9C, 0);
    p[0x54]++;
}

void func_80801464_chboilerboss(Actor* arg0, f32* arg1, f32 arg2)
{
    f32* p = actor_getAdditionalMem(arg0, 0);

    ml_vec3f_copy(arg1, p);
    ml_translateAngleDist(arg1, ml_normalizeAngle_f(arg0->rotation[1] + 90.0f), 15.0f);
    ml_translateAngleDist(arg1, arg0->rotation[1], arg2);
    arg1[1] -= 10.0f;
}

void func_808014F4_chboilerboss(Actor* arg0, f32* arg1, f32 arg2)
{
    f32* p = actor_getAdditionalMem(arg0, 0);

    ml_vec3f_copy(arg1, p + 3);
    ml_translateAngleDist(arg1, ml_normalizeAngle_f(arg0->rotation[1] - 90.0f), 15.0f);
    ml_translateAngleDist(arg1, arg0->rotation[1], arg2);
    arg1[1] -= 10.0f;
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/boiler/boss/func_80801584_chboilerboss.s")
#else
// NONMATCHING: register allocation only (t0/t1 vs a0/t1, one extra a0 load)
void func_80801584_chboilerboss(Actor* arg0, s32 arg1)
{
    Actor* a;
    s32 idx;

    a = func_801084B0(arg1, &arg0);
    a->unk3C = arg0->unk0;
    func_80102424(a, a->unk70_10);
    func_80102FDC(a, arg0->scale);
    idx = 3 - arg0->unk0->unk28_11 - arg0->unk0->unk28_12 - arg0->unk0->unk28_13;
    func_80105A9C(arg0, D_80802B4C_chboilerboss[idx]);
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/boiler/boss/func_80801628_chboilerboss.s")
#else
// NONMATCHING: temp register numbers for the flag bits, float literals in .rodata instead of R_80802A6C/70/74
void func_80801628_chboilerboss(Actor* arg0)
{
    u8* p;
    s32 b13;
    s32 b12;
    s32 b11;
    f32 sp2C[3];

    p = actor_getAdditionalMem(arg0, 0);
    b12 = arg0->unk0->unk28_12;
    b11 = arg0->unk0->unk28_11;
    b13 = arg0->unk0->unk28_13;
    if ((s32)arg0->unk70_10 >= 0xB) {
        return;
    }
    if (b11 != 0 && b13 == 0) {
        if (arg0->unk70_10 == 5) {
            if (rand_percentChance(0.5f)) {
                func_80801464_chboilerboss(arg0, sp2C, 75.0f);
                func_808019C8_chboilerboss((s32)arg0, sp2C);
            }
        } else {
            if (rand_percentChance(0.15f)) {
                func_80801464_chboilerboss(arg0, sp2C, 75.0f);
                func_808019C8_chboilerboss((s32)arg0, sp2C);
            }
        }
    }
    if (b11 != 0 && b12 == 0) {
        if (arg0->unk70_10 == 5) {
            if (rand_percentChance(0.5f)) {
                func_808014F4_chboilerboss(arg0, sp2C, 75.0f);
                func_808019C8_chboilerboss((s32)arg0, sp2C);
            }
        } else {
            if (rand_percentChance(0.15f)) {
                func_808014F4_chboilerboss(arg0, sp2C, 75.0f);
                func_808019C8_chboilerboss((s32)arg0, sp2C);
            }
        }
    }
    if (b11 == 0 && arg0->unk70_10 != 9) {
        if (rand_percentChance(0.4f)) {
            ml_vec3f_copy(sp2C, (f32*)(p + 0x18));
            ml_translateAngleDist(sp2C, arg0->rotation[1], 75.0f);
            func_80801A08_chboilerboss((s32)arg0, sp2C);
        }
    }
}
#endif

void func_808017F0_chboilerboss(Actor* arg0)
{
    u8* p;
    f32 sp30[3];
    f32 sp24[3];

    p = actor_getAdditionalMem(arg0, 0);
    if (func_80101F24(arg0) < 0.7f) {
        if (rand_percentChance(0.4f)) {
            ml_vec3f_copy(sp30, arg0->position);
            sp30[1] += 30.0f;
            func_80801B00_chboilerboss(arg0, sp30);
        }
    }
    if (func_80101E14(arg0, 0.0f)) {
        ml_vec3f_copy(sp30, arg0->position);
        sp30[1] -= 250.0f;
        func_80801A74_chboilerboss(arg0, arg0->position, sp30, 0);
    }
    if (func_80101E14(arg0, 0.45f)) {
        ml_vec3f_copy(sp24, (f32*)(p + 0x24));
        sp24[1] = arg0->position[1];
        ml_vec3f_copy(sp30, sp24);
        sp30[1] -= 100.0f;
        func_80801A74_chboilerboss(arg0, sp24, sp30, 1);
    }
    if (func_80101E14(arg0, 0.65f)) {
        ml_vec3f_copy(sp24, (f32*)(p + 0x30));
        sp24[1] = arg0->position[1];
        ml_vec3f_copy(sp30, sp24);
        sp30[1] -= 100.0f;
        func_80801A74_chboilerboss(arg0, sp24, sp30, 1);
    }
    if (func_80101E14(arg0, 0.85f)) {
        ml_vec3f_copy(sp24, (f32*)(p + 0x30));
        sp24[1] = arg0->position[1] + 25.0f;
        func_80801B44_chboilerboss(arg0, sp24);
    }
}

void func_808019C8_chboilerboss(s32 arg0, f32* arg1)
{
    func_800BBCB8(arg1, NULL, 1.0f, 1, &D_80802ACC_chboilerboss);
}

void func_80801A08_chboilerboss(s32 arg0, f32* arg1)
{
    s32 id = func_800B53A4(1);
    func_800BABB8(id, arg1, NULL, 1.0f, (s32*)&D_80802ACC_chboilerboss);
    func_800BABB8(id, arg1, NULL, 1.0f, (s32*)&D_80802D68_chboilerboss);
}

void func_80801A74_chboilerboss(Actor* arg0, f32* arg1, f32* arg2, s32 arg3)
{
    s32 id;
    s32* p;

    id = func_800BABB8(0, arg1, arg2, arg0->scale, &D_80802D88_chboilerboss);
    p = arg3 ? &D_80802DA4_chboilerboss : &D_80802DB0_chboilerboss;
    func_800BABB8(id, arg1, arg2, arg0->scale, p);
    func_800BA22C(id, 0x10);
}

void func_80801B00_chboilerboss(Actor* arg0, f32* arg1)
{
    func_800BBCB8(arg1, NULL, arg0->scale, 4, &D_80802DBC_chboilerboss);
}

void func_80801B44_chboilerboss(Actor* arg0, f32* arg1)
{
    func_800BBCB8(arg1, NULL, arg0->scale, 8, &D_80802E00_chboilerboss);
}

void func_80801B88_chboilerboss(Actor* arg0, Unk80132ED0* arg1)
{
    f32 sp34[3];
    f32 sp28[3];
    f32 sp20[2];

    func_800EC398(arg1, sp34);
    func_800F18FC(sp34, arg0->position, sp20);
    func_800EEBF0(sp28, sp20, 40.0f);
    ml_vec3f_add(sp28, sp34);
    func_800BBCB8(sp34, sp28, 0.7f, 6, &D_80802E44_chboilerboss);
    func_800BBCB8(sp34, sp28, 1.0f, 3, &D_80802E6C_chboilerboss);
}

void func_80801C24_chboilerboss(Actor* arg0)
{
    u8* p = actor_getAdditionalMem(arg0, 0);

    if (_subaddieaudioquick_entrypoint_3(arg0, (f32*)(p + 0x3C), (u32*)&D_80802EA4_chboilerboss, 0.1f) == 0) {
        if (_subaddieaudioquick_entrypoint_3(arg0, (f32*)(p + 0x24), (u32*)&D_80802B20_chboilerboss, 0.65f) != 0 ||
            _subaddieaudioquick_entrypoint_3(arg0, (f32*)(p + 0x30), (u32*)&D_80802B20_chboilerboss, 0.88f) != 0) {
            func_800E1610(0, 10.0f, 0.9f, arg0->position);
            func_80018820(0, 1.0f, 0.3f);
        }
    }
}

void func_80801CE8_chboilerboss(Actor* arg0)
{
    u8* p = actor_getAdditionalMem(arg0, 0);

    if (_subaddieaudioquick_entrypoint_3(arg0, (f32*)(p + 0x24), &D_80802B20_chboilerboss, 0.0f) == 0) {
        if (_subaddieaudioquick_entrypoint_3(arg0, (f32*)(p + 0x30), &D_80802B20_chboilerboss, 0.5f) == 0) {
            return;
        }
    }
    func_800E1610(0, 15.0f, 0.6f, arg0->position);
    func_80018820(0, 0.5f, 0.2f);
}

void func_80801D80_chboilerboss(Actor* arg0, s32 arg1, s32 arg2) {
    f32 sp2C;

    switch (arg1) {
        case 0xF97:
        case 0xF9E:
            func_80802414_chboilerboss(arg0);
            break;
        case 0xF99:
        case 0xF9A:
        case 0xF9B:
            func_80109FE8(arg0, 1);
            func_808026F0_chboilerboss(arg0);
            func_808024DC_chboilerboss(arg0);
            break;
        case 0xF98:
            sp2C = arg0->position[1] + 200.0f;
            _chbaddiesetup_entrypoint_5((s32)_chbaddiesetup_entrypoint_10, 5, *(s32*)&arg0->position[0], *(s32*)&sp2C, *(s32*)&arg0->position[2], *(s32*)&arg0->rotation[1]);
            _chexploder_entrypoint_5(arg0, 0x795, arg0->position, *(s32*)&arg0->rotation[1], arg0->scale, 3);
            func_800FDC28(0);
            func_80800F34_chboilerboss(arg0, 0xC);
            break;
        case 0xCEB:
            if (arg2 > 0) {
                _gcfrontend_entrypoint_11();
            } else {
                _gcfrontend_entrypoint_10();
            }
            break;
        case 0xF9C:
        case 0xF9D:
            break;
    }
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/boiler/boss/func_80801EB4_chboilerboss.s")
#else
// NONMATCHING: float temp registers and one stack slot 4 bytes off (24 vs 28)
void func_80801EB4_chboilerboss(Actor* arg0)
{
    func_80101CDC(arg0, func_8010203C(arg0, arg0->unk70_10) * (D_80802B58_chboilerboss / func_80105AC4(arg0)));
}
#endif

void func_80801F10_chboilerboss(Actor* arg0)
{
    if (flag_getValue(0x86) != 0) {
        actor_mark_delete(arg0);
    }
}

typedef struct {
    u8 pad0[0x18];
    u32 unk18_17 : 15;
    u32 unk18_16 : 1;
    u32 unk18_5 : 11;
    u32 unk18_1 : 4;
    u32 unk18_0 : 1;
} BossUnk18;

typedef struct {
    u8 pad0[0x1B];
    u8 unk1B_7 : 1;
    u8 unk1B_6 : 1;
    u8 unk1B_5 : 1;
    u8 unk1B_4_1 : 4;
    u8 unk1B_0 : 1;
    u8 pad1C[0xE];
    u8 unk2A;
} BossUnk1B;

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/boiler/boss/func_80801F44_chboilerboss.s")
#else
// NONMATCHING: register choice only (t7/t8 swapped in the unk65 store)
void func_80801F44_chboilerboss(Actor* arg0)
{
    Actor* a;

    if (!arg0->unk64_20) {
        a = func_80106790(arg0->unk3C);
        switch (arg0->unk6C_9) {
        case 0x223:
            ((BossUnk1B*)a->unk0)->unk2A &= ~0x20;
            ((BossUnk1B*)a->unk0)->unk1B_4_1 = ((BossUnk18*)a->unk0)->unk18_1 | 1;
            break;
        case 0x224:
            ((BossUnk1B*)a->unk0)->unk2A &= ~0x10;
            ((BossUnk1B*)a->unk0)->unk1B_4_1 = ((BossUnk18*)a->unk0)->unk18_1 | 2;
            break;
        case 0x225:
            ((BossUnk1B*)a->unk0)->unk2A &= ~0x8;
            ((BossUnk1B*)a->unk0)->unk1B_4_1 = ((BossUnk18*)a->unk0)->unk18_1 | 4;
            break;
        }
        *(u8*)((u8*)arg0 + 0x65) |= 0x10;
    }
    if (func_80101DDC(arg0)) {
        _subaddiefade_entrypoint_3(arg0);
    }
    func_80802098_chboilerboss(arg0);
}
#endif

void func_80802098_chboilerboss(Actor* arg0)
{
    switch (arg0->unk6C_9) {
    case 0x223:
    case 0x224:
        _subaddieaudioquick_entrypoint_4(arg0, arg0->position, &D_80802EB0_chboilerboss, &D_80802EC4_chboilerboss);
        break;
    case 0x225:
        _subaddieaudioquick_entrypoint_4(arg0, arg0->position, &D_80802EB0_chboilerboss, &D_80802ED0_chboilerboss);
        break;
    }
}

void func_80802114_chboilerboss(Actor* arg0)
{
    u8* p = actor_getAdditionalMem(arg0, 0);

    if (timer_reachedZero((f32*)(p + 0x5C))) {
        func_80109EF4(arg0, 0x40);
    }
    timer_reachedZero((f32*)(p + 0x48));
    switch (p[0x55]) {
    case 0:
        if (func_800CEAA8(0)) {
            func_800CE88C(0, 0);
        }
        break;
    case 1:
        func_800CE8D8(0, 150.0f, 0x96);
        func_800CE88C(0, 1);
        p[0x55] = 2;
        break;
    case 2:
        if (func_800CEAD0(0)) {
            p[0x55] = 3;
            func_800C4AF0(NULL, &D_80802EE4_chboilerboss);
            func_80800F34_chboilerboss(arg0, 0xA);
            func_8080238C_chboilerboss(arg0, 0xF9D, 0);
        }
        break;
    }
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/boiler/boss/func_8080221C_chboilerboss.s")
#else
// NONMATCHING: child pointer lives in $a3 instead of $a2 (register choice only)
void func_8080221C_chboilerboss(Actor* arg0, s32 arg1, f32 arg2)
{
    Actor* a;

    if (arg0->unk3C == NULL) {
        a = _subaddiefind_entrypoint_0(arg0->position, 0x321, -1, 0);
        if (a == NULL) {
            return;
        }
        arg0->unk3C = a->unk0;
    }
    a = func_80106790(arg0->unk3C);
    if (arg1 != 0) {
        _chboilerid_entrypoint_6(a, arg2);
    } else {
        _chboilerid_entrypoint_5(a);
    }
    ml_vec3f_copy((f32*)((u8*)a + 0x18), arg0->position);
}
#endif

void func_808022BC_chboilerboss(Actor* arg0)
{
    Unk80132ED0* a;
    Unk80132ED0* b;

    a = func_80106790(func_80101080());
    b = func_80106790(func_80101080());
    _chexploder_entrypoint_12(b, 0x4B);
    func_808027E4_chboilerboss(arg0, 8, 0x30, (s32)a->unk0);
    _subaddieaudioquick_entrypoint_2(arg0, arg0->position, &D_80802F60_chboilerboss);
    func_800BABB8(0, arg0->position, arg0->position, arg0->scale, (s32*)&D_80802EF8_chboilerboss);
    if (func_800D395C() == 0) {
        collectable_spawnItem(0xB, 1, arg0->position, 1, 0);
    }
    flag_setValueTrue(0x86);
    flag_setValueFalse(0x670);
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/boiler/boss/func_8080238C_chboilerboss.s")
#else
// NONMATCHING: register choice for a0 copy / ori temp, extra a2 spill, two instruction swaps
void func_8080238C_chboilerboss(Actor* arg0, s32 arg1, u32 arg2)
{
    _subaddiedialog_entrypoint_11(arg0->unk0, arg1, arg2 | 0x104, arg0->position, 0x42);
}
#endif

s32 func_808023C8_chboilerboss(Actor* arg0)
{
    u8* p = actor_getAdditionalMem(arg0, 0);
    if (*(s32*)(p + 0x60) == 0 && *(s16*)(p + 0x64) != 0) {
        func_80800F34_chboilerboss(arg0, 2);
    }
    return 0;
}

void func_80802414_chboilerboss(Actor* arg0)
{
    u8* p;

    p = actor_getAdditionalMem(arg0, 0);
    func_808026F0_chboilerboss(arg0);
    func_800A51C0();
    func_80800F34_chboilerboss(arg0, 5);
    func_80109FE8(arg0, 1);
    p[0x55] = 1;
    *(f32*)(p + 0x48) = D_80802B5C_chboilerboss * 0.5f;
    *(s32*)(p + 0x60) = 2;
    flag_setValueTrue(0x179);
    _gcfrontend_entrypoint_9(0x24);
    actor_enableCollision(arg0);
    func_800FDC28(3);
}

void func_808024B8_chboilerboss(s32 arg0)
{
    func_800FDC28(0x1);
}

void func_808024DC_chboilerboss(Actor* arg0)
{
    u8* p = actor_getAdditionalMem(arg0, 0);
    if (p[0x57] == 0 && p[0x58] != 0 && p[0x59] == 0) {
        func_80802538_chboilerboss(arg0);
        p[0x58] = 0;
    }
}

void func_80802538_chboilerboss(Actor* arg0)
{
    u8* p = actor_getAdditionalMem(arg0, 0);
    if (p[0x57] == 0) {
        func_800F4AF4(character_getActiveIndex(), 0x14);
        p[0x57] = 1;
    }
    func_808025DC_chboilerboss(arg0);
}

void func_80802594_chboilerboss(Actor* arg0)
{
    u8* p = actor_getAdditionalMem(arg0, 0);
    if (p[0x57] != 0) {
        func_800F4B20(character_getActiveIndex());
        p[0x57] = 0;
    }
}

void func_808025DC_chboilerboss(Actor* arg0)
{
    u8* p;
    f32 sp28[3];

    p = actor_getAdditionalMem(arg0, 0);
    if (*(u8*)(p + 0x57) == 0) {
        return;
    }
    if (_plcamera_entrypoint_10(character_getActiveIndex()) != 0x14) {
        *(u8*)(p + 0x57) = 0;
        return;
    }
    ml_vec3f_copy(sp28, arg0->position);
    sp28[1] += 400.0f;
    _plcamera_entrypoint_9(character_getActiveIndex(), sp28, 0);
    func_80116088(func_80110014(func_800F5EF8(character_getActiveIndex())), sp28);
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/boiler/boss/func_80802690_chboilerboss.s")
#else
// NONMATCHING: branch polarity (beqz vs bnez) and order of the two result constants
s32 func_80802690_chboilerboss(Actor* arg0, s32 arg1, s32 arg2)
{
    s32 ret;
    if (_gcdialogcamera_entrypoint_0(arg1, arg2) == 0) {
        ret = 1;
    } else {
        if (*(u8*)((u8*)actor_getAdditionalMem(arg0, 0) + 0x59) != 2) {
            func_80802730_chboilerboss(arg0, 2, 1);
        }
        ret = 2;
    }
    return ret;
}
#endif

void func_808026F0_chboilerboss(Actor* arg0)
{
    u8* p = actor_getAdditionalMem(arg0, 0);
    if (p[0x59] != 0) {
        _capod_entrypoint_3(0);
        p[0x59] = 0;
    }
}

void func_80802730_chboilerboss(Actor* arg0, s32 arg1, s32 arg2)
{
    u8* p;

    p = actor_getAdditionalMem(arg0, 0);
    switch (*(u8*)(p + 0x59)) {
    case 0:
        _capod_entrypoint_2(arg0->unk0, 0x14, 0);
        /* fallthrough */
    case 1:
        _capod_entrypoint_8(1);
        *(u8*)(p + 0x59) = 2;
        _gcdialogcamera_entrypoint_3(D_80802AA0_chboilerboss, arg0->scale);
        _gcdialogcamera_entrypoint_4(arg0->position);
        _gcdialogcamera_entrypoint_5(arg0->rotation);
        _gcdialogcamera_entrypoint_8();
        /* fallthrough */
    case 2:
        _capod_entrypoint_7(arg1, arg2);
        break;
    }
}

void func_808027E4_chboilerboss(Actor* arg0, s32 arg1, s32 arg2, s32 arg3)
{
    u8* p;

    p = actor_getAdditionalMem(arg0, 0);
    if (arg3 == 0) {
        arg3 = (s32)arg0->unk0;
    }
    switch (*(u8*)(p + 0x59)) {
    case 0:
        _capod_entrypoint_2(arg0->unk0, 0x14, arg2);
        /* fallthrough */
    case 2:
        *(u8*)(p + 0x59) = 1;
        break;
    case 1:
        break;
    default:
        return;
    }
    _capod_entrypoint_6(arg3, arg1, arg2);
}
