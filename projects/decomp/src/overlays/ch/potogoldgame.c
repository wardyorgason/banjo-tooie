#include "common.h"

extern void func_808011DC_chpotogoldgame(Actor*);
extern void func_80801244_chpotogoldgame(Actor*);
extern void func_808013BC_chpotogoldgame(Actor*, s32, s32, s32, s32, s32*);
extern void func_80801870_chpotogoldgame(s32, s32, s32, s32);
extern void func_80801494_chpotogoldgame(Actor*, s32);
extern void func_80801558_chpotogoldgame(Actor*);
extern s32 func_808016E8_chpotogoldgame(s32*, s32*, s32*, s32*);
extern void chpotogoldgame_entrypoint_1(s32, s32, s32, s32, s32, s32);
extern s32 func_80801A7C_chpotogoldgame(Actor*);
extern void func_8080219C_chpotogoldgame(Actor*, s32, s32);
extern s32 collectable_isSpawned(s32, s32);
extern s32 func_800D395C();
extern s32 flag_getValue(GameFlag);
extern void flag_setValueTrue(GameFlag);
extern void func_800FC6B0(u32);
extern void func_80800434_chpotogoldgame(Actor*, s32);
extern void _sueggmisc_entrypoint_3();
extern s32 timer_reachedValueInc(f32*, f32);
extern s32 _subaddielink_entrypoint_4(s32*);
extern s32 _subaddiefind_entrypoint_4(s32, s32*, s32);
extern void ml_vec3f_copy(f32*, f32*);
extern void ml_vec3f_add(f32*, f32*);
extern void ml_vec3f_getVecFromYaw(f32*, f32, f32);
extern f32 ml_map_f(f32, f32, f32, f32, f32);
extern f32 ml_normalizeAngle_f(f32);
extern f32 ml_remainder_f(f32, f32);
extern s32 func_800F3214(f32*, f32*, f32*, f32);
extern void func_800BF48C(s32, s32, s32);
extern void func_800C8C90(f32*);
extern s32 func_800BBCB8(f32*, f32*, f32, s32, s32*);
extern void func_800FC660(s32);
extern u32 character_getActiveIndex(void);
extern void character_getCoords(s32, f32*);
extern f32 func_800F5F24(u32);
extern void _subaddiedialog_entrypoint_11(Unk80132ED0*, u32, u32, f32*, u32);
extern void _capod_entrypoint_2(Unk80132ED0*, u32, s32);
extern void _capod_entrypoint_6(Unk80132ED0*, s32, s32);
extern void _capod_entrypoint_7(s32, s32);
extern void _capod_entrypoint_8(s32);
extern void _gcdialogcamera_entrypoint_6(Unk80132ED0*);
extern void _gcdialogcamera_entrypoint_8();
extern s32 D_808024FC_chpotogoldgame[];
extern f32 D_80802540_chpotogoldgame[];
extern f32 D_8080254C_chpotogoldgame[];
extern f32 D_80802558_chpotogoldgame[];
extern s32 func_80801998_chpotogoldgame(s16*);
extern s32 _chpotogoldgame_entrypoint_3;

void func_80800000_chpotogoldgame(Actor* arg0)
{
    func_808011DC_chpotogoldgame(arg0);
    arg0->unk64_20 = 0;
    if (flag_getValue(0x6B6)) {
        func_80800434_chpotogoldgame(arg0, 0xF);
    } else if (collectable_isSpawned(0x49, 1) || collectable_isSpawned(0x17, 4) || flag_getValue(0x1DB) || func_800D395C()) {
        *(f32*)((u8*)arg0 + 0x18) = 2.0f;
        *(f32*)((u8*)arg0 + 0x2C) = 2.0f;
        *(f32*)((u8*)arg0 + 0x28) = 2.0f;
        *(f32*)((u8*)arg0 + 0x30) = 2.0f;
        *(f32*)((u8*)arg0 + 0x1C) = 2.0f;
        if (func_800D395C()) {
            func_80800434_chpotogoldgame(arg0, 0xD);
        } else {
            func_80800434_chpotogoldgame(arg0, 4);
        }
    } else {
        *(f32*)((u8*)arg0 + 0x18) = 0.0f;
        *(f32*)((u8*)arg0 + 0x2C) = 0.0f;
        *(f32*)((u8*)arg0 + 0x28) = 0.0f;
        *(f32*)((u8*)arg0 + 0x30) = 0.0f;
        *(f32*)((u8*)arg0 + 0x1C) = 0.0f;
    }
    func_80801A7C_chpotogoldgame(arg0);
    func_80801494_chpotogoldgame(arg0, 1);
    func_80801558_chpotogoldgame(arg0);
    arg0->actorData[7] = 0;
    _sueggmisc_entrypoint_3();
}

extern void* actor_getAdditionalMem(Actor*, u32);
extern void func_800CE88C(s32, s32);
extern void func_800D2498(s32, s32, s32);
extern s32 character_includedInTransformMask(s32, s32);
extern void func_80108B04(Actor*, u32);
extern s32 func_8010CB84(f32*, u32);
extern Actor* _subaddiefind_entrypoint_2(s32, s32);
extern s32 func_800CEA84(s32);
extern s32 func_8080206C_chpotogoldgame(Actor*);

void func_80800124_chpotogoldgame(Actor* arg0)
{
    u8* p;
    s32 i;
    s32 s0;

    p = (u8*)actor_getAdditionalMem(arg0, 0);
    switch (arg0->unk70_10) {
    case 1:
        func_80801A7C_chpotogoldgame(arg0);
        if (flag_getValue(0x9F6) && flag_getValue(0x9F7) && flag_getValue(0x9F8) && flag_getValue(0x9F9)) {
            func_80800434_chpotogoldgame(arg0, 2);
        }
        break;
    case 2:
        if (func_80801A7C_chpotogoldgame(arg0)) {
            func_808013BC_chpotogoldgame(arg0, p[0x64], p[0x65], p[0x66], 0, 0);
            p[0x65]++;
            if (p[0x65] == 4) {
                p[0x65] = 0;
                p[0x66]++;
                if (p[0x66] == 5) {
                    p[0x66] = 0;
                    p[0x64]++;
                    if (p[0x64] == 5) {
                        func_80800434_chpotogoldgame(arg0, 4);
                    }
                }
            }
        }
        break;
    case 4:
        if (arg0->unk64_20) {
            if (_subaddiefind_entrypoint_2(0x1CD, 0) == NULL) {
                arg0->unk64_20 = 0;
                if (character_includedInTransformMask(character_getActiveIndex(), 0x10220)) {
                    func_80800434_chpotogoldgame(arg0, 0xC);
                } else {
                    func_80800434_chpotogoldgame(arg0, 5);
                }
            }
        }
        break;
    case 5:
        if (p[0x64] < 5) {
            func_808011DC_chpotogoldgame(arg0);
            for (i = 0; i < 4; i++) {
                func_808013BC_chpotogoldgame(arg0, p[0x64], i, p[0x66], 0, 0);
            }
            p[0x66]++;
            if (p[0x66] == 5) {
                p[0x66] = 0;
                p[0x64]++;
            }
        }
        break;
    case 7:
        func_80801244_chpotogoldgame(arg0);
        s0 = func_8080206C_chpotogoldgame(arg0);
        func_800D2498(0xEB, s0, 0);
        if (s0 == 100) {
            arg0->actorData[2] = (s32)(45.0f - (f32)func_800CEA84(0));
            if (func_800D395C()) {
                func_80800434_chpotogoldgame(arg0, 0xE);
            } else {
                func_80800434_chpotogoldgame(arg0, 8);
            }
            func_800CE88C(0, 0);
        }
        break;
    case 12:
        if (func_8010CB84(arg0->position, 500) == 0) {
            if (character_includedInTransformMask(character_getActiveIndex(), 0x10220) == 0) {
                func_80108B04(arg0, 0);
                func_80800434_chpotogoldgame(arg0, 4);
            }
        }
        break;
    case 3:
    case 6:
    case 8:
    case 9:
    case 10:
    case 11:
        break;
    }
    func_80801558_chpotogoldgame(arg0);
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/potogoldgame/func_80800434_chpotogoldgame.s")
#else
// NONMATCHING: stack frame 0x68 vs 0x70 (local slot offsets), jump table label
typedef struct {
    f32 a[3];
} PotoV3;
extern PotoV3 D_808024F0_chpotogoldgame;
extern s16 func_800D211C(s32);
extern void func_80802124_chpotogoldgame(Actor*, s32, s32);
extern void func_8080117C_chpotogoldgame(Actor*);
extern void func_8080111C_chpotogoldgame(Actor*);
extern void func_8080227C_chpotogoldgame(Actor*);
extern void func_80101FDC(Actor*, u32);
extern void func_800F8294(s32, f32*);
extern void func_800CE8D8(s32, f32, s32);
extern void func_800CE928(s32, void*, Unk80132ED0*);
extern void _gcfrontend_entrypoint_9(s32);
extern void func_800F7C0C(s32, s32, f32);
extern void func_800F7CF4(s32, s32, f32*);
extern s32 _chpotogoldgame_entrypoint_0;
extern u32 func_800FDC28(u32);

void func_80800434_chpotogoldgame(Actor* arg0, s32 arg1)
{
    u8* mem;
    PotoV3 sp5C;
    s32 s0;
    s32 i;
    s32 l1;
    s32 l2;
    s32 l3;

    mem = (u8*)actor_getAdditionalMem(arg0, 0);
    switch (arg1) {
    case 2:
        flag_setValueTrue(0x1DB);
        func_80108B04(arg0, 0);
        mem[0x65] = 0;
        mem[0x66] = 0;
        mem[0x64] = 0;
        func_80802124_chpotogoldgame(arg0, 0, 0x10);
        break;
    case 5:
        if (func_800D211C(0x84) == 100) {
            s0 = 0x1425;
        } else if (collectable_isSpawned(0x49, 1)) {
            s0 = 0x13D1;
        } else if (collectable_isSpawned(0x17, 4)) {
            s0 = 0x13D0;
        } else if (flag_getValue(0x1E2)) {
            s0 = 0x13CF;
        } else {
            s0 = 0x13CD;
        }
        func_800F8294(character_getActiveIndex(), arg0->position);
        func_8080219C_chpotogoldgame(arg0, s0, 0x4E);
        mem[0x65] = 0;
        mem[0x66] = 0;
        mem[0x64] = 0;
        arg0->unk64_20 = 0;
        break;
    case 6:
        func_8080219C_chpotogoldgame(arg0, 0xCEC, 0xE);
        func_800CE8D8(0, 45.0f, 0x2D);
        func_800CE928(0, &_chpotogoldgame_entrypoint_0, arg0->unk0);
        _gcfrontend_entrypoint_9(0x71);
        break;
    case 7:
        sp5C = D_808024F0_chpotogoldgame;
        for (l1 = 0; l1 < 5; l1++) {
            for (l2 = 0; l2 < 4; l2++) {
                for (l3 = 0; l3 < 5; l3++) {
                    func_808013BC_chpotogoldgame(arg0, l1, l2, l3, 0, 0);
                }
            }
        }
        func_808011DC_chpotogoldgame(arg0);
        func_8080227C_chpotogoldgame(arg0);
        func_800F7C0C(character_getActiveIndex(), 0x5F, -1.0f);
        func_800F7CF4(character_getActiveIndex(), 0x5E, sp5C.a);
        func_800CE88C(0, 1);
        func_800FDC28(0xC);
        flag_setValueTrue(0x1E2);
        break;
    case 8:
        s0 = func_8080206C_chpotogoldgame(arg0);
        if (func_800D211C(0x84) == 100) {
            if (s0 < 100) {
                func_800FC6B0(0x17);
                i = 0x141E;
            } else if ((s32)arg0->actorData[2] < func_800D211C(0x89)) {
                func_800FC6B0(0x16);
                i = 0x1421;
            } else if (func_800D211C(0x89) == arg0->actorData[2]) {
                func_800FC6B0(0x17);
                i = 0x1420;
            } else {
                func_800FC6B0(0x17);
                i = 0x141F;
            }
        } else if (collectable_isSpawned(0x49, 1)) {
            if (func_800D211C(0x84) == s0) {
                func_800FC6B0(0x17);
                i = 0x13D9;
            } else if (s0 < func_800D211C(0x84)) {
                func_800FC6B0(0x17);
                i = 0x13D7;
            } else if (s0 == 100) {
                func_800FC6B0(0x16);
                i = 0x1422;
            } else {
                func_800FC6B0(0x16);
                i = 0x13D8;
            }
        } else if (collectable_isSpawned(0x17, 4)) {
            if (s0 < 0x5A) {
                func_800FC6B0(0x17);
                i = 0x13D5;
            } else if (s0 == 100) {
                func_800FC6B0(0x16);
                i = 0x1423;
            } else {
                func_800FC6B0(0x16);
                i = 0x13D6;
            }
        } else if (s0 < 0x4B) {
            func_800FC6B0(0x17);
            i = 0x13D2;
        } else if (s0 < 0x5A) {
            func_800FC6B0(0x16);
            i = 0x13D3;
        } else if (s0 == 100) {
            func_800FC6B0(0x16);
            i = 0x1424;
        } else {
            func_800FC6B0(0x16);
            i = 0x13D4;
        }
        func_8080219C_chpotogoldgame(arg0, i, 0xE);
        func_800F7C0C(character_getActiveIndex(), 0x5F, 0.0f);
        func_800FDC28(0);
        break;
    case 9:
        func_8080117C_chpotogoldgame(arg0);
        break;
    case 10:
        func_8080111C_chpotogoldgame(arg0);
        break;
    case 11:
        func_8080117C_chpotogoldgame(arg0);
        break;
    case 12:
        if (character_includedInTransformMask(character_getActiveIndex(), 0x10220) == 0) {
            func_8080219C_chpotogoldgame(arg0, 0x141D, 0xE);
        }
        break;
    case 4:
        func_8080227C_chpotogoldgame(arg0);
        func_80108B04(arg0, 1);
        break;
    case 13:
        func_800F8294(character_getActiveIndex(), arg0->position);
        if (func_800D211C(0x84) == 100) {
            func_8080219C_chpotogoldgame(arg0, 0x1439, 0xE);
        } else {
            func_8080219C_chpotogoldgame(arg0, 0x1438, 0xE);
        }
        break;
    case 14:
        s0 = func_8080206C_chpotogoldgame(arg0);
        if (func_800D211C(0x84) == 100) {
            if (s0 < 100) {
                func_800FC6B0(0x17);
                i = 0x143A;
            } else if ((s32)arg0->actorData[2] < func_800D211C(0x89)) {
                func_800FC6B0(0x16);
                i = 0x143D;
            } else if (func_800D211C(0x89) == arg0->actorData[2]) {
                func_800FC6B0(0x17);
                i = 0x143C;
            } else {
                func_800FC6B0(0x17);
                i = 0x143B;
            }
        } else if (func_800D211C(0x84) == s0) {
            func_800FC6B0(0x17);
            i = 0x1440;
        } else if (s0 < func_800D211C(0x84)) {
            func_800FC6B0(0x17);
            i = 0x143F;
        } else if (s0 == 100) {
            func_800FC6B0(0x16);
            i = 0x143E;
        } else {
            func_800FC6B0(0x16);
            i = 0x1441;
        }
        func_8080219C_chpotogoldgame(arg0, i, 0xE);
        func_800FDC28(0);
        break;
    case 3:
        break;
    }
    func_80101FDC(arg0, arg1);
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/potogoldgame/func_80800A94_chpotogoldgame.s")
#else
// NONMATCHING: registers, jump table / rodata labels, 0xB held in v0 for the later state compare, one return-0 branch shape
extern s16 func_800D211C(s32);
extern void func_808010A0_chpotogoldgame(Actor*);
extern void func_8080111C_chpotogoldgame(Actor*);
extern void func_8080227C_chpotogoldgame(Actor*);
extern Actor* func_80108528(s32, f32[3], s32, Actor**);
extern void _chappearfx_entrypoint_1(Actor*, s32, s32, f32);
extern s32 func_800F7B9C(s32, u32);
extern void func_800C0850(void);
extern void _gcfrontend_entrypoint_10(void);

s32 func_80800A94_chpotogoldgame(Actor* arg0, s32 arg1, s32 arg2)
{
    Actor* child;

    switch (arg1) {
    case 0x3D:
        if (arg0->unk64_20) {
            return 0;
        }
        child = func_80108528(0x1CD, arg0->position, 0, &arg0);
        child->unk74_7 = 0x32;
        arg0->unk64_20 = 1;
        if (arg2 == 0) {
            _chappearfx_entrypoint_1(child, 0x20, 0, 1.0f);
        }
        return 1;
    case 0x30:
        switch (((s16*)&arg2)[0]) {
        case 0x141F:
        case 0x1420:
        case 0x1421:
            if (((s16*)&arg2)[1]) {
                return func_800D211C(0x89);
            }
            return arg0->actorData[2];
        case 0x1422:
        case 0x1423:
        case 0x1424:
            return arg0->actorData[2];
        case 0x1425:
            return func_800D211C(0x89);
        case 0x13D2:
        case 0x13D3:
        case 0x13D4:
        case 0x13D5:
        case 0x13D6:
        case 0x13D9:
        case 0x141E:
            return func_8080206C_chpotogoldgame(arg0);
        case 0x13D7:
        case 0x13D8:
            if (((s16*)&arg2)[1]) {
                return func_800D211C(0x84);
            }
            return func_8080206C_chpotogoldgame(arg0);
        case 0x13CD:
        case 0x13CF:
            switch (((s16*)&arg2)[1]) {
            case 1:
                return 0x2D;
            case 2:
                return 0x5A;
            default:
                return 0x4B;
            }
        case 0x13D0:
            if (((s16*)&arg2)[1]) {
                return 0x2D;
            }
            return 0x5A;
        case 0x13D1:
            return func_800D211C(0x84);
        case 0x1438:
            if (((s16*)&arg2)[1]) {
                return func_800D211C(0x84);
            }
            return 0x2D;
        case 0x1439:
            if (((s16*)&arg2)[1]) {
                return func_800D211C(0x89);
            }
            return 0x2D;
        case 0x143A:
            return func_8080206C_chpotogoldgame(arg0);
        case 0x143D:
            if (((s16*)&arg2)[1]) {
                return func_800D211C(0x89);
            }
            return arg0->actorData[2];
        case 0x143C:
            return arg0->actorData[2];
        case 0x143B:
            if (((s16*)&arg2)[1]) {
                return func_800D211C(0x89);
            }
            return arg0->actorData[2];
        case 0x1440:
            return func_8080206C_chpotogoldgame(arg0);
        case 0x143F:
            if (((s16*)&arg2)[1]) {
                return func_800D211C(0x84);
            }
            return func_8080206C_chpotogoldgame(arg0);
        case 0x143E:
            return arg0->actorData[2];
        case 0x1441:
            if (((s16*)&arg2)[1]) {
                return func_800D211C(0x84);
            }
            return func_8080206C_chpotogoldgame(arg0);
        }
        return 1;
    case 0x2E:
        switch (((s16*)&arg2)[0]) {
        case 0xCEC:
            func_80800434_chpotogoldgame(arg0, 7);
            return 1;
        case 0x13CD:
        case 0x13CF:
        case 0x13D0:
        case 0x13D1:
        case 0x1425:
            if (((s16*)&arg2)[1]) {
                func_80800434_chpotogoldgame(arg0, 6);
            } else {
                func_80800434_chpotogoldgame(arg0, 0xC);
            }
            return 1;
        case 0x13D3:
            func_808010A0_chpotogoldgame(arg0);
            func_80800434_chpotogoldgame(arg0, 9);
            return 1;
        case 0x13D6:
        case 0x1423:
            func_808010A0_chpotogoldgame(arg0);
            func_80800434_chpotogoldgame(arg0, 0xA);
            return 1;
        case 0x13D4:
        case 0x1424:
            func_808010A0_chpotogoldgame(arg0);
            func_80800434_chpotogoldgame(arg0, 0xB);
            return 1;
        case 0x13D2:
        case 0x13D5:
        case 0x13D7:
        case 0x13D8:
        case 0x13D9:
        case 0x141E:
        case 0x141F:
        case 0x1420:
        case 0x1421:
        case 0x1422:
            func_808010A0_chpotogoldgame(arg0);
            func_80800434_chpotogoldgame(arg0, 5);
            return 1;
        case 0x141D:
            func_8080227C_chpotogoldgame(arg0);
            func_800F7B9C(character_getActiveIndex(), 0x93);
            return 1;
        case 0x1438:
        case 0x1439:
            func_80800434_chpotogoldgame(arg0, 6);
            return 1;
        case 0x143A:
        case 0x143B:
        case 0x143C:
        case 0x143D:
        case 0x143E:
        case 0x143F:
        case 0x1440:
        case 0x1441:
            func_808010A0_chpotogoldgame(arg0);
            func_8080219C_chpotogoldgame(arg0, 0x1442, 0x4E);
            return 1;
        case 0x1442:
            if (((s16*)&arg2)[1]) {
                func_80800434_chpotogoldgame(arg0, 6);
            } else {
                func_8080227C_chpotogoldgame(arg0);
                func_800C0850();
                _gcfrontend_entrypoint_10();
            }
            return 1;
        }
        return 1;
    case 0xB:
        if (arg2 == 5 && arg0->unk70_10 == 0xB) {
            func_8080111C_chpotogoldgame(arg0);
            return 4;
        }
        if (arg2 == 0) {
            func_80800434_chpotogoldgame(arg0, 4);
            return 4;
        }
        if (arg2 == 3 || arg2 == 5) {
            func_80800434_chpotogoldgame(arg0, 5);
            return 4;
        }
        func_80800434_chpotogoldgame(arg0, 5);
        return 4;
    case 0x95:
        if (arg0->unk70_10 == 4) {
            func_80108B04(arg0, 1);
            arg0->unk64_20 = 0;
        }
        return 1;
    }
    return 0;
}
#endif

extern Actor* func_80106790(Unk80132ED0*);

void chpotogoldgame_entrypoint_0(Actor* arg0, Unk80132ED0* arg1)
{
    if (func_800D395C()) {
        func_80800434_chpotogoldgame(func_80106790(arg1), 0xE);
    } else {
        func_80800434_chpotogoldgame(func_80106790(arg1), 8);
    }
}

extern s32 func_8080206C_chpotogoldgame(Actor*);
extern s16 func_800D211C(s32);
extern void func_800D2054(s32, s32, s32);

void func_808010A0_chpotogoldgame(Actor* arg0)
{
    s32 ret = func_8080206C_chpotogoldgame(arg0);

    if (func_800D211C(0x84) == 0x64) {
        func_800D2054(1, 0x89, arg0->actorData[2]);
    } else {
        if (ret == 0x64) {
            func_800D2054(1, 0x89, arg0->actorData[2]);
        }
        func_800D2054(0, 0x84, ret);
    }
}

extern Prop* _gccubesearch_entrypoint_1(s32, f32*);
extern void _gspropctrl_entrypoint_11(Prop*, f32*);
extern void collectable_spawnItem(s32, s32, f32*, s32, void*);
extern void func_80802124_chpotogoldgame(Actor*, s32, s32);

void func_8080111C_chpotogoldgame(Actor* arg0)
{
    f32 sp24[3];
    Prop* prop;

    prop = _gccubesearch_entrypoint_1(0x1F6, arg0->position);
    _gspropctrl_entrypoint_11(prop, sp24);
    collectable_spawnItem(0x49, 1, sp24, 1, NULL);
    func_80802124_chpotogoldgame(arg0, 3, 0x10);
}

void func_8080117C_chpotogoldgame(Actor* arg0)
{
    f32 sp24[3];
    Prop* prop;

    prop = _gccubesearch_entrypoint_1(0x201, arg0->position);
    _gspropctrl_entrypoint_11(prop, sp24);
    collectable_spawnItem(0x17, 4, sp24, 1, NULL);
    func_80802124_chpotogoldgame(arg0, 5, 0x10);
}

extern void* actor_getAdditionalMem(Actor*, u32);
extern void _subaddielink_entrypoint_0(s32*);

void func_808011DC_chpotogoldgame(Actor* arg0)
{
    u8* p;
    s32 i;

    p = actor_getAdditionalMem(arg0, 1);
    for (i = 0; i < 0xF0; i += 0x18) {
        *(u8*)((u8*)p + i + 0x14) = 0;
        _subaddielink_entrypoint_0((s32*)((u8*)p + i + 0xC));
    }
}

typedef struct {
    /* 0x00 */ f32 unk0[3];
    /* 0x0C */ s32 unkC;
    /* 0x10 */ s32 unk10;
    /* 0x14 */ u8 unk14;
    /* 0x15 */ u8 pad15[3];
} PotoGoldEntry;

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/potogoldgame/func_80801244_chpotogoldgame.s")
#else
// NONMATCHING: register numbers, stack slots (frame 0x90 vs 0x88) and instruction order only
void func_80801244_chpotogoldgame(Actor* arg0)
{
    s32 sp50;
    s32 sp54;
    s32 sp58;
    PotoGoldEntry* mem;
    Actor* sp60[10];
    PotoGoldEntry* e;
    s32* p;
    s32 i;
    s32 n;

    mem = actor_getAdditionalMem(arg0, 1);
    i = 0;
    e = mem;
    p = &mem->unkC;
    while (i < 0xF0 && e->unk14 != 0) {
        if (_subaddielink_entrypoint_4(p) == 0) {
            if (func_808016E8_chpotogoldgame(e, &sp58, &sp54, &sp50)) {
                func_808013BC_chpotogoldgame(arg0, sp54, sp58, sp50, 1, e);
            }
        }
        i += 0x18;
        e++;
        p += 6;
    }
    n = _subaddiefind_entrypoint_4(0x15F, (s32*)sp60, 0xA);
    i = 0;
    if (n > 0) {
        p = &mem->unkC;
        for (i = 0; i < n; i++) {
            ml_vec3f_copy(mem[i].unk0, sp60[i]->position);
            _subaddielink_entrypoint_1(p, sp60[i]->unk0);
            mem[i].unk14 = 1;
            p += 6;
        }
    }
    if (i < 0xA) {
        for (; i < 0xA; i++) {
            mem[i].unk14 = 0;
        }
    }
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/potogoldgame/func_808013BC_chpotogoldgame.s")
#else
// NONMATCHING: operand order of one commutative addu only
void func_808013BC_chpotogoldgame(Actor* arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32* arg5)
{
    u8* mem;

    mem = actor_getAdditionalMem(arg0, 0);
    if (arg4 != 0) {
        if (*(u8*)(mem + arg1 * 0x14 + arg2 * 5 + arg3) == 0) {
            if (arg5 != 0) {
                func_800BBCB8(arg5, arg5, 1.0f, 0x1E, D_808024FC_chpotogoldgame);
            }
            func_800FC660(0xE);
        }
    }
    *(u8*)(mem + arg1 * 0x14 + arg2 * 5 + arg3) = arg4;
    func_80801870_chpotogoldgame(arg2, arg1, arg3, arg4);
}
#endif

void func_80801494_chpotogoldgame(Actor* arg0, s32 arg1)
{
    u8* mem;
    s32 i;
    s32 j;
    s32 k;

    mem = actor_getAdditionalMem(arg0, 0);
    for (i = 0; i < 5; i++) {
        for (j = 0; j < 4; j++) {
            for (k = 0; k < 5; k++) {
                *(u8*)(mem + i * 0x14 + j * 5 + k) = arg1;
                func_80801870_chpotogoldgame(j, i, k, arg1);
            }
        }
    }
}

typedef struct {
    f32 f[3];
} Vec3fLocal;

extern s32 func_8080206C_chpotogoldgame(Actor*);

void func_80801558_chpotogoldgame(Actor* arg0)
{
    Vec3fLocal sp5C;
    Vec3fLocal sp50;
    Vec3fLocal sp44;
    s32 val;
    f32 f;

    sp50 = *(Vec3fLocal*)D_80802540_chpotogoldgame;
    sp44 = *(Vec3fLocal*)D_8080254C_chpotogoldgame;
    val = func_8080206C_chpotogoldgame(arg0);
    f = ml_map_f(val, 100.0f, 0.0f, 0.0f, 0.5f);
    f += ml_map_f(*(f32*)((u8*)arg0 + 0x2C), 0.0f, 2.0f, 0.0f, 0.1f);
    f += ml_map_f(*(f32*)((u8*)arg0 + 0x30), 0.0f, 2.0f, 0.0f, 0.1f);
    f += ml_map_f(*(f32*)((u8*)arg0 + 0x18), 0.0f, 2.0f, 0.0f, 0.1f);
    f += ml_map_f(*(f32*)((u8*)arg0 + 0x28), 0.0f, 2.0f, 0.0f, 0.1f);
    f += ml_map_f(*(f32*)((u8*)arg0 + 0x1C), 0.0f, 2.0f, 0.0f, 0.1f);
    func_800F3214(sp5C.f, sp50.f, sp44.f, f);
    func_800BF48C(((s32*)sp5C.f)[0], ((s32*)sp5C.f)[1], ((s32*)sp5C.f)[2]);
    func_800C8C90(sp5C.f);
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/potogoldgame/func_808016E8_chpotogoldgame.s")
#else
// NONMATCHING: loop is pointer-walked (strength reduced) instead of indexed; s0 saved, frame 80 vs 72
typedef struct {
    /* 0x00 */ f32 lo;
    /* 0x04 */ f32 hi;
} PotoGoldRange;

typedef struct {
    /* 0x00 */ PotoGoldRange r[4];
} PotoGoldRangeTable;

extern s32 func_800F1EA4(f32* arg0, f32* arg1);

s32 func_808016E8_chpotogoldgame(s32* arg0, s32* arg1, s32* arg2, s32* arg3)
{
    PotoGoldRangeTable sp24;
    f32 ang;
    s32 v;

    sp24 = *(PotoGoldRangeTable*)D_80802558_chpotogoldgame;
    *arg1 = 0;
    for (v = 0; v < 4; v++) {
        if (sp24.r[v].lo < ((f32*)arg0)[1]) {
            return 0;
        }
        if (sp24.r[v].hi < ((f32*)arg0)[1]) {
            break;
        }
        *arg1 = v + 1;
    }
    if (v >= 4) {
        return 0;
    }
    func_800F1EA4((f32*)arg0, &ang);
    ang = ml_normalizeAngle_f(ang - 7.0f);
    *arg2 = (s32)(ang / 72.0f);
    ang = ml_remainder_f(ang, 72.0f);
    if (58.0f < ang) {
        return 0;
    }
    *arg3 = (s32)(ang / 12.0f);
    if (10.0f < ml_remainder_f(ang, 12.0f)) {
        return 0;
    }
    return 1;
}
#endif

extern s32 _chpotogoldgame_entrypoint_1;
extern s32 func_800BEA88(s32);
extern void _glid_entrypoint_0(s32, s32, void*, Unk80132ED0*);

void func_80801870_chpotogoldgame(s32 arg0, s32 arg1, s32 arg2, s32 arg3)
{
    s32 temp;

    arg1 = (arg3 & 1) << 4 | arg1;
    temp = func_800BEA88(0);
    _glid_entrypoint_0(temp, arg0 * 5 - arg2 + 5, &_chpotogoldgame_entrypoint_1, arg1);
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/potogoldgame/chpotogoldgame_entrypoint_1.s")
#else
// NONMATCHING: register numbers and instruction order only (end/flag/val allocation)
void chpotogoldgame_entrypoint_1(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5)
{
    u32 end;
    u32 p;
    s32 flag;
    s32 val;
    s32 t;

    end = arg2 + (arg3 << 4);
    flag = arg4 & 0x10;
    val = arg4 & 0xF;
    p = arg2;
    while (p < end) {
        t = func_80801998_chpotogoldgame((s16*)arg1);
        if (t == val) {
            if (flag != 0) {
                *(u8*)(p + 0xC) = 100;
                *(u8*)(p + 0xD) = 100;
                *(u8*)(p + 0xE) = 100;
            } else {
                *(u8*)(p + 0xC) = 255;
                *(u8*)(p + 0xD) = 255;
                *(u8*)(p + 0xE) = 255;
            }
        }
        p += 0x10;
        arg1 += 0x10;
    }
}
#endif

extern void ml_vec3s_to_vec3f(f32* dst, s16* src);
extern s32 func_800F1EA4(f32* arg0, f32* arg1);

s32 func_80801998_chpotogoldgame(s16* arg0)
{
    f32 sp18[4];

    ml_vec3s_to_vec3f(sp18, arg0);
    func_800F1EA4(sp18, &sp18[3]);
    return sp18[3] / 72.0f;
}

void chpotogoldgame_entrypoint_2(Actor* arg0, Unk80132ED0* arg1)
{
    s32 a1;
    s32 v;

    v = func_80106790(arg1)->unk6C_9;
    switch (v) {
        case 0x15A:
            a1 = 0x9F6;
            break;
        case 0x15B:
            a1 = 0x9F7;
            break;
        case 0x15C:
            a1 = 0x9F8;
            break;
        case 0x15D:
            a1 = 0x9F9;
            break;
        default:
            return;
    }
    if (flag_getValue(a1) == 0) {
        func_800FC6B0(0xE);
        flag_setValueTrue(a1);
    }
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/potogoldgame/func_80801A7C_chpotogoldgame.s")
#else
// NONMATCHING: callback address re-materialised per call instead of spilled to a stack slot; frame 0x20 vs 0x28
s32 func_80801A7C_chpotogoldgame(Actor* arg0)
{
    s32 ret = 1;
    void* cb;

    if (flag_getValue(0x9F6) || flag_getValue(0x1DB)) {
        ret = timer_reachedValueInc((f32*)((u8*)arg0 + 0x18), 2.0f) & 1;
    }
    if (flag_getValue(0x9F7) || flag_getValue(0x1DB)) {
        ret &= timer_reachedValueInc((f32*)((u8*)arg0 + 0x2C), 2.0f);
    }
    if (flag_getValue(0x9F8) || flag_getValue(0x1DB)) {
        ret &= timer_reachedValueInc((f32*)((u8*)arg0 + 0x28), 2.0f);
    }
    if (flag_getValue(0x9F9) || flag_getValue(0x1DB)) {
        ret &= timer_reachedValueInc((f32*)((u8*)arg0 + 0x30), 2.0f);
    }
    if (flag_getValue(0x9F6) && flag_getValue(0x9F7) && flag_getValue(0x9F8) && flag_getValue(0x9F9)) {
        ret &= timer_reachedValueInc((f32*)((u8*)arg0 + 0x1C), 2.0f);
    }
    _glid_entrypoint_0(func_800BEA88(0), 0x18, cb = &_chpotogoldgame_entrypoint_3, arg0->unk0);
    _glid_entrypoint_0(func_800BEA88(0), 0x15, cb, arg0->unk0);
    _glid_entrypoint_0(func_800BEA88(0), 0x17, cb, arg0->unk0);
    _glid_entrypoint_0(func_800BEA88(0), 0x16, cb, arg0->unk0);
    _glid_entrypoint_0(func_800BEA88(0), 0x19, cb, arg0->unk0);
    return ret;
}
#endif

void chpotogoldgame_entrypoint_3(s32 arg0, s32 arg1, u8* arg2, u32 arg3, Unk80132ED0* arg4)
{
    Actor* a;
    u8* end;
    u8 v;

    a = func_80106790(arg4);
    switch (arg0) {
    case 0x15:
        v = (u8)ml_map_f(*(f32*)((u8*)a + 0x2C), 0.0f, 2.0f, 100.0f, 255.0f);
        break;
    case 0x16:
        v = (u8)ml_map_f(*(f32*)((u8*)a + 0x30), 0.0f, 2.0f, 100.0f, 255.0f);
        break;
    case 0x17:
        v = (u8)ml_map_f(*(f32*)((u8*)a + 0x28), 0.0f, 2.0f, 100.0f, 255.0f);
        break;
    case 0x18:
        v = (u8)ml_map_f(*(f32*)((u8*)a + 0x18), 0.0f, 2.0f, 100.0f, 255.0f);
        break;
    case 0x19:
        v = (u8)ml_map_f(*(f32*)((u8*)a + 0x1C), 0.0f, 2.0f, 100.0f, 255.0f);
        break;
    }
    end = arg2 + arg3 * 16;
    while (arg2 < end) {
        arg2[0xC] = v;
        arg2[0xD] = v;
        arg2[0xE] = v;
        arg2 += 16;
    }
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/potogoldgame/func_8080206C_chpotogoldgame.s")
#else
// NONMATCHING: only frame size (0x20 vs 0x28) and the count spill slot (sp+0x1C vs sp+0x18) differ
s32 func_8080206C_chpotogoldgame(Actor* arg0)
{
    s32 count = 0;
    u8 (*grid)[4][5] = actor_getAdditionalMem(arg0, 0);
    s32 i;
    s32 j;
    s32 k;

    for (i = 0; i < 5; i++) {
        for (j = 0; j < 4; j++) {
            for (k = 0; k < 5; k++) {
                if (grid[i][j][k] != 0) {
                    count++;
                }
            }
        }
    }
    return count;
}
#endif

void func_80802124_chpotogoldgame(Actor* arg0, s32 arg1, s32 arg2)
{
    switch (arg0->actorData[7]) {
        case 0:
            _capod_entrypoint_2(arg0->unk0, 0x29, 0x10);
        case 1:
            arg0->actorData[7] = 2;
        case 2:
            _capod_entrypoint_6(arg0->unk0, arg1, arg2);
            break;
    }
}

void func_8080219C_chpotogoldgame(Actor* arg0, s32 arg1, s32 arg2)
{
    f32 sp3C[3];
    f32 sp30[3];

    switch (arg0->actorData[7]) {
        case 0:
            _capod_entrypoint_2(arg0->unk0, 0x29, 0x10);
        default:
            _capod_entrypoint_8(1);
            arg0->actorData[7] = 1;
            _gcdialogcamera_entrypoint_6(arg0->unk0);
            _gcdialogcamera_entrypoint_8();
            _capod_entrypoint_7(5, 1);
        case 1:
            break;
    }
    character_getCoords(character_getActiveIndex(), sp3C);
    ml_vec3f_getVecFromYaw(sp30, func_800F5F24(character_getActiveIndex()), 300.0f);
    ml_vec3f_add(sp3C, sp30);
    _subaddiedialog_entrypoint_11(arg0->unk0, arg1, arg2, sp3C, 0x22);
}

extern void _capod_entrypoint_3(u32);

void func_8080227C_chpotogoldgame(Actor* arg0)
{
    if (arg0->actorData[7] != 0) {
        _capod_entrypoint_3(0);
        arg0->actorData[7] = 0;
    }
}

extern ActorData D_80802578_chpotogoldgame;
ActorData* chpotogoldgame_entrypoint_4()
{
    return &D_80802578_chpotogoldgame;
}
