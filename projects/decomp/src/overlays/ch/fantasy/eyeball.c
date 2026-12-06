#include "common.h"

extern u32 character_getActiveIndex(void);
extern void func_800F82D4(s32, s32);
extern void _subaddieDll_entrypoint_4(Actor*, u32);
extern s32 func_800F7B9C(s32, u32);
extern void func_800A50B0(s32);
extern s32 func_8010C754(Actor*);
extern s32 func_8010D248();
extern void func_80800950_chfantasyeyeball();
extern void _subaddielink_entrypoint_5();
extern void* actor_getAdditionalMem(Actor*, u32);
extern void _subaddieskeleton_entrypoint_1();
extern void ml_vec3f_copy(f32[], f32[]);
extern s32 collectable_isCollected(s32, s32);
extern void* _subaddielink_entrypoint_4();
extern void func_80801740_chfantasyeyeball(Actor*, f32*);
extern void func_8010C964();
extern s32 _subaddiefind_entrypoint_4(s32, Actor**, s32);
extern void func_800EEC30(f32[], f32, f32, f32);
extern s32 func_800BEF00(f32[3], f32[3], f32[3], s32);
extern f32 rand_f(void);
void func_808010B0_chfantasyeyeball(Actor*, f32*, f32*);
extern void ml_vec3f_add(f32[], f32[]);
extern void ml_vec3f_assign_value(f32[], f32, f32, f32);
extern void func_800A516C(f32[], f32[], f32[]);
extern void func_800E39D8();

extern void actor_mark_delete(Actor*);
extern void _subaddielink_entrypoint_0();

extern s32 D_80801FC0_chfantasyeyeball[];
extern void func_80801BC4_chfantasyeyeball(Actor*, f32*);
extern s32 func_80801A50_chfantasyeyeball(Actor*, s32, s32);
extern s32 func_800BABB8(s32, f32[3], f32[3], f32, s32[]);
extern void func_800BA3FC(s32, s32);
extern void func_800BA22C(s32, s32);
extern void func_800C4140(u32, f32*, u32);
extern void _chskeletonexplode_entrypoint_3(Actor*, s32, s32);
extern void _chskeletonexplode_entrypoint_4(Actor*, s32);
extern void _chskeletonexplode_entrypoint_7(Actor*, f32*);
extern Actor* func_80106790(Unk80132ED0*);
extern void* func_80101080();
extern s32 func_801015D0(Actor*);
extern void func_800DF744(s32, s32);
extern void func_800FFA88(Unk80132ED0*);
extern void character_getCoords(s32, f32[3]);
extern f32 rand_fBounded(f32, f32);

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/fantasy/eyeball/func_80800000_chfantasyeyeball.s")
#else
// NONMATCHING: temp register numbers only (t6..t8 vs v0/t6..); same instructions
void func_80800000_chfantasyeyeball(Actor* arg0)
{
    s32 idx;

    if (collectable_isCollected(0x4C, 1)) {
        actor_mark_delete(arg0);
        return;
    }
    idx = (s32)((u32)*(u16*)((u8*)arg0 + 0x76) >> 7) - 0x32;
    if ((idx == 0) && (collectable_isCollected(0x4C, 1) == 0)) {
        *(u8*)((u8*)arg0 + 0x65) |= 0x10;
    } else {
        *(u8*)((u8*)arg0 + 0x65) &= 0xFFEF;
    }
    func_808010B0_chfantasyeyeball(arg0, (f32*)((u8*)arg0 + 0x20), (f32*)((u8*)arg0 + 0x28));
    func_808010B0_chfantasyeyeball(arg0, (f32*)((u8*)arg0 + 0x18), (f32*)((u8*)arg0 + 0x1C));
    *(u8*)((u8*)arg0 + 0x65) &= 0xFFF7;
    _subaddielink_entrypoint_0(actor_getAdditionalMem(arg0, 0));
    *(f32*)((u8*)arg0 + 0x30) = 0.0f;
}
#endif

extern s32 flag_getValue(s32);
extern void flag_setValueTrue(s32);
extern void _sudeflect_entrypoint_0(f32*, f32, f32, s32);
extern s32 func_8010C9B0(f32*, s32);
extern s32 func_800F6720(s32);
extern s32 func_80101DDC(Actor*);
extern s32 func_80101E14(Actor*, f32);
extern s32 timer_reachedZero_dupe(f32*);
extern f32 ml_map_f(f32, f32, f32, f32, f32);
extern void func_808011D0_chfantasyeyeball(Actor*, f32, f32, f32);
extern void func_80801314_chfantasyeyeball(Actor*);
extern void func_80801378_chfantasyeyeball(Actor*);
extern void func_808013F8_chfantasyeyeball(Actor*);
extern s32 func_808017B4_chfantasyeyeball(Actor*);
extern void func_80108B04(Actor*, s32);
extern void func_800FC6B0(s32);
extern s32 func_800B53A4(s32);
extern s32 D_80801EEC_chfantasyeyeball[];
extern void _subaddiefade_entrypoint_1(void*, s32);
extern s32 actor_enableCollision(void*);
extern void func_8010C93C(Actor*, f32*, f32);
extern void func_80800950_chfantasyeyeball(Actor*, s32);
#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/fantasy/eyeball/func_808000D8_chfantasyeyeball.s")
#else
// NONMATCHING: frame size (88 vs 96) and stack slot offsets, one register move, .rodata labels
void func_808000D8_chfantasyeyeball(Actor* arg0)
{
    f32 sp54[3];
    void* mem;
    f32 f;
    s32 i;
    s32 st;

    _sudeflect_entrypoint_0(arg0->position, arg0->scale * 456.0f, arg0->scale * 224.0f, 0xE);
    if (arg0->unk7A_2 == 0) {
        switch (((u32)*(u16*)((u8*)arg0 + 0x72)) >> 10) {
        case 1:
            if (func_8010C9B0(arg0->position, 0x1388) != 0) {
                if (func_800F6720(character_getActiveIndex()) != 0) {
                    func_80800950_chfantasyeyeball(arg0, 2);
                }
            }
            break;
        case 2:
            if (func_80101DDC(arg0) != 0) {
                func_80800950_chfantasyeyeball(arg0, 3);
            }
            if (flag_getValue(0x6EC) == 0) {
                timer_reachedZero_dupe(&arg0->unk58);
                f = ml_map_f(arg0->unk58, 2.708f, 0.0f, 1.0f, 0.0f);
                func_808011D0_chfantasyeyeball(arg0, *(f32*)((u8*)arg0 + 0x20), *(f32*)((u8*)arg0 + 0x28), f);
            }
            if (func_80101E14(arg0, 0.4f) != 0) {
                func_800C4140(0x8CBB5C1E, arg0->position, 0x1B5801F4);
            } else if (func_80101E14(arg0, 0.0f) != 0) {
                func_800C4140(0x7FFB5C1D, arg0->position, 0x1B5801F4);
            }
            break;
        case 3:
            if (flag_getValue(0x6EC) == 0) {
                if (timer_reachedZero_dupe(&arg0->unk58) == 0 || arg0->unk64_19 != 0) {
                    f = ml_map_f(arg0->unk58, 2.708f, 0.0f, 1.0f, 0.0f);
                    func_808011D0_chfantasyeyeball(arg0, *(f32*)((u8*)arg0 + 0x20), *(f32*)((u8*)arg0 + 0x28), f);
                } else {
                    func_80801314_chfantasyeyeball(arg0);
                    flag_setValueTrue(0x6EC);
                }
            } else if (func_8010C9B0(arg0->position, 0x1388) != 0) {
                if (func_800F6720(character_getActiveIndex()) == 0) {
                    func_80800950_chfantasyeyeball(arg0, 4);
                } else if (timer_reachedZero_dupe((f32*)((u8*)arg0 + 0x24)) != 0) {
                    if (func_808017B4_chfantasyeyeball(arg0) != 0) {
                        func_80800950_chfantasyeyeball(arg0, 5);
                    }
                }
            }
            break;
        case 4:
            if (func_80101DDC(arg0) != 0) {
                func_80800950_chfantasyeyeball(arg0, 1);
            }
            break;
        case 5:
            if (func_80101E14(arg0, 0.55f) != 0) {
                func_800C4140((((u32)(rand_fBounded(1.15f, 1.25f) * 1023.0f)) << 21) + 0x1B5E3D, arg0->position, 0x1B5801F4);
                func_80108B04(arg0, 1);
            } else if (func_80101DDC(arg0) != 0) {
                func_80800950_chfantasyeyeball(arg0, 3);
            }
            break;
        case 7:
        case 10:
            if (func_80101DDC(arg0) != 0) {
                if (arg0->unk64_20 != 0) {
                    if (arg0->actorData[7] != 0) {
                        func_80800950_chfantasyeyeball(arg0, (((u32)*(u16*)((u8*)arg0 + 0x72)) >> 10) == 7 ? 8 : 0xB);
                    } else {
                        actor_enableCollision(_subaddielink_entrypoint_4(actor_getAdditionalMem(arg0, 0)));
                        func_80800950_chfantasyeyeball(arg0, (((u32)*(u16*)((u8*)arg0 + 0x72)) >> 10) == 7 ? 9 : 0xC);
                    }
                } else {
                    func_80800950_chfantasyeyeball(arg0, (((u32)*(u16*)((u8*)arg0 + 0x72)) >> 10) == 7 ? 9 : 0xC);
                }
            }
            if (arg0->unk64_20 != 0) {
                timer_reachedZero_dupe(&arg0->unk58);
                f = ml_map_f(arg0->unk58, 2.708f, 0.0f, 1.0f, 0.0f);
                func_808011D0_chfantasyeyeball(arg0, *(f32*)((u8*)arg0 + 0x20), *(f32*)((u8*)arg0 + 0x28), f);
            }
            if (func_80101E14(arg0, 0.35f) != 0) {
                func_80801740_chfantasyeyeball(arg0, sp54);
                for (i = 0; i < 8; i++) {
                    st = func_800B53A4(3);
                    func_800BA3FC(st, i + 0x9DF);
                    func_800BABB8(st, sp54, sp54, 3.0f, D_80801EEC_chfantasyeyeball);
                }
                func_800C4140(0xBFDB5C13, arg0->position, 0x1B5801F4);
                func_80108B04(arg0, 2);
            }
            break;
        case 8:
        case 11:
            mem = _subaddielink_entrypoint_4(actor_getAdditionalMem(arg0, 0));
            if (timer_reachedZero_dupe(&arg0->unk58) != 0) {
                func_80800950_chfantasyeyeball(arg0, (((u32)*(u16*)((u8*)arg0 + 0x72)) >> 10) == 8 ? 9 : 0xC);
            } else {
                f = ml_map_f(arg0->unk58, 2.708f, 0.0f, 1.0f, 0.0f);
                func_808011D0_chfantasyeyeball(arg0, *(f32*)((u8*)arg0 + 0x20), *(f32*)((u8*)arg0 + 0x28), f);
            }
            _subaddiefade_entrypoint_1(mem, (s32)ml_map_f(arg0->unk58, 1.5f, 0.0f, 255.0f, 0.0f));
            break;
        case 6:
            mem = _subaddielink_entrypoint_4(actor_getAdditionalMem(arg0, 0));
            if (timer_reachedZero_dupe(&arg0->unk58) != 0) {
                func_80801314_chfantasyeyeball(arg0);
                func_80800950_chfantasyeyeball(arg0, 1);
            }
            f = ml_map_f(arg0->unk58, 1.5f, 0.0f, 0.0f, 1.0f);
            _subaddiefade_entrypoint_1(mem, (s32)(f * 255.0f));
            func_808011D0_chfantasyeyeball(arg0, *(f32*)((u8*)arg0 + 0x18), *(f32*)((u8*)arg0 + 0x1C), f);
            break;
        case 9:
        case 12:
            if (arg0->unk64_20 != 0) {
                timer_reachedZero_dupe(&arg0->unk58);
                timer_reachedZero_dupe((f32*)((u8*)arg0 + 0x2C));
                if (arg0->unk64_19 == 0) {
                    func_80801314_chfantasyeyeball(arg0);
                    func_800FC6B0(0x18);
                    func_800FFA88(arg0->unk0);
                    return;
                }
                f = ml_map_f(arg0->unk58, 2.708f, 0.0f, 1.0f, 0.0f);
                func_808011D0_chfantasyeyeball(arg0, *(f32*)((u8*)arg0 + 0x20), *(f32*)((u8*)arg0 + 0x28), f);
            } else if (timer_reachedZero_dupe((f32*)((u8*)arg0 + 0x2C)) != 0) {
                func_800FFA88(arg0->unk0);
            }
            *(u8*)((u8*)arg0 + 0x9B) = (u32)ml_map_f(*(f32*)((u8*)arg0 + 0x2C), 1.5f, 0.0f, 255.0f, 0.0f);
            break;
        }
        func_808013F8_chfantasyeyeball(arg0);
        func_8010C93C(arg0, arg0->position, 0.75f);
        st = ((u32)*(u16*)((u8*)arg0 + 0x72)) >> 10;
        if (st != 9 && st != 0xC) {
            if (arg0->unk64_20 != 0) {
                func_80801378_chfantasyeyeball(arg0);
            }
        }
    }
}
#endif

extern s32 flag_getValue(s32);
extern void flag_setValueTrue(s32);
extern void _subaddiedialog_entrypoint_11(Unk80132ED0*, s32, s32, f32*, s32);
extern void func_800C3F48(s32);
extern void func_80102424(Actor*, s32);
extern void func_80800F78_chfantasyeyeball(Actor*, Actor*);
extern void func_80801290_chfantasyeyeball(Actor*, s32, s32);
extern s32 func_80800FEC_chfantasyeyeball(Actor*);
extern f32 func_808016B4_chfantasyeyeball(Actor*);
void func_80800950_chfantasyeyeball(Actor* arg0, s32 arg1)
{
    Unk80132ED0* child;

    switch (arg1) {
    case 2:
        if (flag_getValue(0x6EC) == 0) {
            func_80801290_chfantasyeyeball(arg0, 0x40800000, 0);
        }
        if (flag_getValue(0x6D4) == 0) {
            flag_setValueTrue(0x6D4);
            _subaddiedialog_entrypoint_11(arg0->unk0, 0x141A, 0xF, arg0->position, 0x22);
        }
        break;
    case 3:
        *(f32*)((u8*)arg0 + 0x24) = func_808016B4_chfantasyeyeball(arg0);
        break;
    case 4:
    case 5:
        break;
    case 7:
    case 10:
        if (arg0->unk64_20) {
            if (flag_getValue(0x6D5) == 0) {
                flag_setValueTrue(0x6D5);
                _subaddiedialog_entrypoint_11(arg0->unk0, 0x141B, 0xF, arg0->position, 0x22);
            }
        }
        func_800C4140(0xB31B5DB8, arg0->position, 0x1B5801F4);
        if (arg0->unk64_20) {
            func_80800FEC_chfantasyeyeball(arg0);
            func_80801290_chfantasyeyeball(arg0, 0x402D4FDF, 0);
        }
        break;
    case 8:
    case 11:
        func_800C3F48(0x4CBB5CEE);
        break;
    case 6:
        func_800C3F48(0x4CBB5CED);
        _subaddieDll_entrypoint_4(arg0, 1);
        func_80801290_chfantasyeyeball(arg0, 0x3FC00000, 1);
        break;
    case 9:
    case 12:
        if (arg0->unk64_20) {
            child = (Unk80132ED0*)arg0->actorData[7];
            if (child != NULL) {
                func_80800F78_chfantasyeyeball(arg0, func_80106790(child));
            } else if (flag_getValue(0x6BD) == 0) {
                flag_setValueTrue(0x6BD);
                _subaddiedialog_entrypoint_11(arg0->unk0, 0x141C, 0xF, arg0->position, 0x22);
            }
        }
        *(u8*)((u8*)arg0 + 0x65) &= 0xFFF7;
        *(f32*)((u8*)arg0 + 0x2C) = 1.5f;
        break;
    }
    func_80102424(arg0, arg1);
}

extern s32 collectable_isSpawned(s32, s32);
extern void func_800FC6B0(s32);
extern void func_80101074(void*);
extern Unk80132ED0* func_800D10D4(s32, s32, f32*, s32, s32);
extern void actor_disableCollision(Actor*);
extern Actor* func_80108528(s32, f32*, s32, Actor**);
extern f32 ml_vec3f_distance(f32*, f32*);
extern void func_8010D12C(s32, f32*, f32, s32);
extern f32 ml_map_f(f32, f32, f32, f32, f32);
extern void func_800F18FC(f32*, f32*, f32*);
extern void func_800EEBF0(f32*, f32*, f32);
extern void _subaddielink_entrypoint_1(void*, s32);
extern s32 _subaddielink_entrypoint_3(void*);
extern void func_80108B04(Actor*, s32);
extern s32 D_80801E98_chfantasyeyeball;
#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/fantasy/eyeball/func_80800B68_chfantasyeyeball.s")
#else
// NONMATCHING: frame size (96 vs 88) and stack slot offsets, andi 0xDF vs 0xFFDF; same operations
s32 func_80800B68_chfantasyeyeball(Actor* arg0, s32 arg1, s32 arg2)
{
    Actor* child0;
    Actor* child;
    f32 sp48[3];
    f32 sp3C[3];
    f32 sp2C[4];
    Actor* sp28;
    f32 d;

    switch (arg1) {
    case 0x3F:
        switch (((u32)*(u16*)((u8*)arg0 + 0x72)) >> 10) {
        case 1:
        case 2:
        case 4:
        case 6:
            func_80800950_chfantasyeyeball(arg0, 7);
            break;
        case 3:
        case 5:
            func_80800950_chfantasyeyeball(arg0, 10);
            break;
        }
        if (collectable_isCollected(0x4C, 1) == 0) {
            func_800FC6B0(0xE);
        }
        return 1;
    case 0x40:
        if (*(f32*)((u8*)arg0 + 0x30) <= 0.0f) {
            if (arg0->unk7A_2 == 0) {
                func_800C4140(0x3FEFA49D, arg0->position, 0x4B000FA);
            }
        }
        *(f32*)((u8*)arg0 + 0x30) = 2.0f;
        return 1;
    case 0x38:
        func_80101074(&D_80801E98_chfantasyeyeball);
        return 7;
    case 0x3D:
        switch (arg2) {
        case 0:
            if (collectable_isCollected(0x4C, 1) == 0) {
                if (collectable_isSpawned(0x4C, 1) == 0) {
                    child0 = (Actor*)func_80106790(func_800D10D4(0x4C, 1, arg0->position, 3, 0));
                    _subaddielink_entrypoint_1(actor_getAdditionalMem(arg0, 0), *(s32*)child0);
                    *(u8*)((u8*)child0 + 0x77) &= 0xDF;
                    actor_disableCollision(child0);
                }
            }
            return 1;
        case 1:
            func_80801740_chfantasyeyeball(arg0, sp3C);
            child = func_80108528(0x483, sp3C, 0, &arg0);
            character_getCoords(character_getActiveIndex(), sp3C);
            sp3C[1] += 40.0f;
            child->unk58 = ml_vec3f_distance(child->position, sp3C) / 1200.0f;
            func_8010D12C(character_getActiveIndex(), sp3C, child->unk58, 0);
            d = ml_vec3f_distance(child->position, sp3C);
            child->unk58 = d / 1200.0f;
            *(f32*)((u8*)child + 0x34) = ml_map_f(d, 500.0f, 5000.0f, 100.0f, 600.0f);
            func_800F18FC(child->position, sp3C, sp48);
            func_800EEBF0((f32*)((u8*)child + 0x28), sp48, 1200.0f);
            return 1;
        case 2:
            func_80801740_chfantasyeyeball(arg0, sp2C);
            child = func_80108528(0x483, sp2C, 0, &arg0);
            child->scale = 3.0f;
            _chskeletonexplode_entrypoint_7(child, child->position);
            return 1;
        default:
            return 0;
        }
    case 0xF:
        sp28 = func_80106790((Unk80132ED0*)func_80101080());
        _chskeletonexplode_entrypoint_3(sp28, 3, 2);
        _chskeletonexplode_entrypoint_4(sp28, 6);
        return 1;
    case 0x1F:
        func_801015D0(arg0);
        func_800DF744(3, 1);
        return 1;
    case 0x2E:
        switch (((s16*)&arg2)[0]) {
        case 0x141A:
        case 0x141B:
        case 0x141C:
            *(u8*)((u8*)arg0 + 0x65) &= 0xFFF7;
            break;
        }
        return 1;
    case 0x95:
        if (_subaddielink_entrypoint_3(actor_getAdditionalMem(arg0, 0)) == 0) {
            if (collectable_isCollected(0x4C, 1) == 0) {
                if (arg0->unk64_20) {
                    func_80108B04(arg0, 0);
                }
            }
        }
        return 1;
    }
    return 0;
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/fantasy/eyeball/func_80800F78_chfantasyeyeball.s")
#else
// NONMATCHING: register numbering and one stack slot (sp+0x18 vs sp+0x1C)
void func_80800F78_chfantasyeyeball(Actor* arg0, Actor* arg1)
{
    void* temp;

    *(u8*)((u8*)arg0 + 0x65) &= 0xFFEF;
    *(u8*)((u8*)arg1 + 0x65) |= 0x10;
    func_80800950_chfantasyeyeball(arg1, 6);
    temp = actor_getAdditionalMem(arg0, 0);
    _subaddielink_entrypoint_5(temp, actor_getAdditionalMem(arg1, 0));
}
#endif

s32 func_80800FEC_chfantasyeyeball(Actor* arg0)
{
    Actor* sp3C[15];
    s32 count;
    s32 best;
    s32 idx;
    s32 i;
    s32 v;

    count = _subaddiefind_entrypoint_4(0x482, sp3C, 0xF);
    idx = -1;
    best = 0xFF;
    i = 0;
    if (count > 0) {
        do {
            if ((s32)((u32)*(u16*)((u8*)sp3C[i] + 0x72) >> 10) < 7) {
                if (arg0 != sp3C[i]) {
                    v = (s32)((u32)*(u16*)((u8*)sp3C[i] + 0x76) >> 7);
                    if (v < best) {
                        idx = i;
                        best = v;
                    }
                }
            }
            i++;
        } while (i < count);
    }
    if (idx == -1) {
        *(s32*)((u8*)arg0 + 0x34) = 0;
        return 0;
    }
    *(s32*)((u8*)arg0 + 0x34) = (s32)sp3C[idx]->unk0;
    return 1;
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/fantasy/eyeball/func_808010B0_chfantasyeyeball.s")
#else
// NONMATCHING: registers, stack slots (sp54 at sp+100 vs sp+84) and the 2500.0f rodata label differ; same operations
void func_808010B0_chfantasyeyeball(Actor* arg0, f32* arg1, f32* arg2)
{
    f32 sp54[3];
    f32 sp64[3];
    f32 start;
    f32 end;

    start = rand_f() * 360.0f;
    end = start + 360.0f;
    *arg1 = rand_f() * 20.0f + 20.0f;
    *arg2 = start;
    if (start < end)
    {
        do
        {
            func_800EEC30(sp54, *arg1, *arg2, 2500.0f);
            ml_vec3f_add(sp54, (f32*)((u8*)arg0 + 4));
            if (!func_800BEF00((f32*)((u8*)arg0 + 4), sp54, sp64, 0))
            {
                return;
            }
            *arg2 = *arg2 + 30.0f;
        } while (*arg2 < end);
    }
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/fantasy/eyeball/func_808011D0_chfantasyeyeball.s")
#else
// NONMATCHING: constant 500.0f and the spilled arg3 land in f4/f6 the other way round
void func_808011D0_chfantasyeyeball(Actor* arg0, f32 arg1, f32 arg2, f32 arg3)
{
    f32 sp3C[3];
    f32 sp30[3];
    f32 sp24[3];

    func_800EEC30(sp30, arg1, arg2, arg3 * 500.0f + 2000.0f);
    ml_vec3f_add(sp30, arg0->position);
    ml_vec3f_assign_value(sp24, arg0->position[0], arg0->position[1] + arg0->scale * 224.0f, arg0->position[2]);
    func_800A516C(sp3C, sp24, sp30);
    func_800E39D8(sp30, sp3C);
}
#endif

void func_80801290_chfantasyeyeball(Actor* arg0, s32 arg1, s32 arg2)
{
    _subaddieDll_entrypoint_4(arg0, 1);
    arg0->unk58 = 2.708f;
    arg0->unk64_19 = 1;
    if (arg2 == 0) {
        func_800F7B9C(character_getActiveIndex(), 0x6B);
        func_800A50B0(1);
        func_800F82D4(character_getActiveIndex(), 2);
    }
}

void func_80801314_chfantasyeyeball(Actor* arg0)
{
    func_800F82D4(character_getActiveIndex(), 0);
    _subaddieDll_entrypoint_4(arg0, 0);
    func_800F7B9C(character_getActiveIndex(), 0x6C);
    func_800A50B0(2);
    *(u8*)((u8*)arg0 + 0x65) &= 0xFFF7;
}

void func_80801378_chfantasyeyeball(Actor* arg0)
{
    void* temp;

    if (collectable_isCollected(0x4C, 1) == 0) {
        if (arg0->unk7C_12) {
            temp = _subaddielink_entrypoint_4(actor_getAdditionalMem(arg0, 0));
            if (temp != NULL) {
                func_80801740_chfantasyeyeball(arg0, (f32*)temp + 1);
                ((f32*)temp)[2] -= 48.0f;
                func_8010C964(temp);
            }
        }
    }
}

extern void* func_8010262C(void*, u32);
extern f32 time_getDelta(void);
extern f32 ml_normalizeAngle_f(f32);
extern f32 func_800F1FF0(f32, f32, f32, f32, f32);
extern void func_800E0ACC(void*);
extern void func_800E0AF0(void*, f32);
extern void func_800E0AFC(void*, u8, f32, f32, f32, f32);
extern void func_800E0B8C(void*, u8, f32, f32, f32, f32);
extern f32 func_80013970(f32);

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/fantasy/eyeball/func_808013F8_chfantasyeyeball.s")
#else
// NONMATCHING: frame 0x78 vs 0x70 (stack slot offsets of locals only) and .rodata vs R_ label for 2520.0f

void func_808013F8_chfantasyeyeball(Actor* arg0)
{
    void* sp6C;
    f32 sp60[3];
    f32 sp54[3];
    f32 sp4C[2];
    f32 delta;
    f32 c;
    f32 x;
    f32 y;
    f32 z;
    f32 a;
    f32 b;

    sp6C = func_8010262C(arg0->unk0, 3);
    if (sp6C == NULL) {
        return;
    }
    delta = time_getDelta();
    if (((s32)((u32)*(u16*)((u8*)arg0 + 0x72) >> 10)) >= 7) {
        return;
    }
    character_getCoords(character_getActiveIndex(), sp54);
    func_80801740_chfantasyeyeball(arg0, sp60);
    func_800F18FC(sp60, sp54, sp4C);
    if (sp4C[0] < 310.0f) {
        if (180.0f < sp4C[0]) {
            sp4C[0] = 320.0f;
        }
    }
    if ((((s32)((u32)*(u16*)((u8*)arg0 + 0x72) >> 10)) == 1) || (((s32)((u32)*(u16*)((u8*)arg0 + 0x72) >> 10)) == 4)) {
        sp4C[0] = ml_normalizeAngle_f(80.0f - sp4C[0]);
    } else {
        sp4C[0] = ml_normalizeAngle_f(45.0f - sp4C[0]);
    }
    sp4C[1] = ml_normalizeAngle_f(sp4C[1] - *(f32*)((u8*)arg0 + 0x48));
    a = delta + delta;
    b = 90.0f * delta;
    *(f32*)((u8*)arg0 + 0x54) = func_800F1FF0(*(f32*)((u8*)arg0 + 0x54), sp4C[1], 0.75f, a, b);
    *(f32*)((u8*)arg0 + 0x50) = func_800F1FF0(*(f32*)((u8*)arg0 + 0x50), sp4C[0], 0.75f, a, b);
    func_800E0ACC(sp6C);
    func_800E0AF0(sp6C, 1.0f);
    func_800E0AFC(sp6C, 0x2C, -1.0f, *(f32*)((u8*)arg0 + 0x50), 0.0f, 0.0f);
    func_800E0AFC(sp6C, 1, -1.0f, 0.0f, *(f32*)((u8*)arg0 + 0x54), 0.0f);
    if (timer_reachedZero_dupe((f32*)((u8*)arg0 + 0x30))) {
        return;
    }
    c = ml_map_f(*(f32*)((u8*)arg0 + 0x30), 2.0f, 0.0f, 1.0f, 0.0f);
    x = func_80013970(1800.0f * c);
    y = func_80013970(2520.0f * c);
    z = func_80013970(1080.0f * c);
    func_800E0B8C(sp6C, 1, -1.0f, x * 0.25f * c + 1.0f, y * 0.25f * c + 1.0f, z * 0.25f * c + 1.0f);
}
#endif

f32 func_808016B4_chfantasyeyeball(Actor* arg0)
{
    Actor* sp28[10];
    s32 count;
    s32 i;

    count = 0;
    for (i = _subaddiefind_entrypoint_4(0x482, sp28, 0xA) - 1; i >= 0; i--) {
        if ((s32)sp28[i]->unk70_10 < 7) {
            count++;
        }
    }
    return count * 0.5f;
}

void func_80801740_chfantasyeyeball(Actor* arg0, f32* arg1)
{
    if (arg0->unk7C_12) {
        _subaddieskeleton_entrypoint_1(arg0, 4, arg1);
    } else {
        ml_vec3f_copy(arg1, (f32*)arg0 + 1);
        arg1[1] += arg0->scale * 224.0f;
    }
}

s32 func_808017B4_chfantasyeyeball(Actor* arg0)
{
    f32 f;

    f = func_8010C754(arg0);
    if ((5000.0f < f) || (f < 500.0f)) {
        return 0;
    }
    return func_8010D248();
}

extern ActorData D_80801F28_chfantasyeyeball;
ActorData* chfantasyeyeball_entrypoint_0()
{
    return &D_80801F28_chfantasyeyeball;
}
extern s32 timer_reachedValueInc(f32*, f32);
extern void ml_vec3f_translate_scale(f32*, f32*, f32);
extern void ml_getdiff_vec3f(f32*, f32*, f32*);
extern void func_800EFDE8(f32*, f32*, f32*);
extern s32 func_800BF340(f32*, f32*, f32*, u32, f32);
extern s32 _subaddieaudioloop_entrypoint_4(Actor*, f32*, u32, s32*);
extern s32 rand_iBounded(s32, s32);
extern s32 D_80801FB0_chfantasyeyeball[];
extern s32 D_80801F70_chfantasyeyeball[];

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/fantasy/eyeball/func_8080182C_chfantasyeyeball.s")
#else
// NONMATCHING: FP temp register numbers only ($f10/$f16/$f18 allocation); same instructions
void func_8080182C_chfantasyeyeball(Actor* arg0)
{
    f32 sp4C[3];
    f32 sp40[3];
    s32 sp3C;

    if (timer_reachedValueInc((f32*)((u8*)arg0 + 0x24), 5.0f)) {
        func_80801BC4_chfantasyeyeball(arg0, NULL);
        return;
    }
    ml_vec3f_copy(sp4C, (f32*)((u8*)arg0 + 4));
    if (*(f32*)((u8*)arg0 + 0x24) <= *(f32*)((u8*)arg0 + 0x58)) {
        ml_vec3f_translate_scale((f32*)((u8*)arg0 + 0x18), (f32*)((u8*)arg0 + 0x28), time_getDelta());
        ml_vec3f_assign_value((f32*)((u8*)arg0 + 4), *(f32*)((u8*)arg0 + 0x18),
                              func_80013970(ml_map_f(*(f32*)((u8*)arg0 + 0x24), 0.0f, *(f32*)((u8*)arg0 + 0x58), 0.0f, 180.0f)) * *(f32*)((u8*)arg0 + 0x34) + *(f32*)((u8*)arg0 + 0x1C),
                              *(f32*)((u8*)arg0 + 0x20));
    } else {
        *(f32*)((u8*)arg0 + 0x2C) += -2000.0f * time_getDelta();
        ml_vec3f_translate_scale((f32*)((u8*)arg0 + 4), (f32*)((u8*)arg0 + 0x28), time_getDelta());
    }
    if (func_800BF340(sp4C, (f32*)((u8*)arg0 + 4), sp40, 0x20020, *(f32*)((u8*)arg0 + 0x38) * 33.0f)) {
        ml_getdiff_vec3f((f32*)((u8*)arg0 + 0x18), (f32*)((u8*)arg0 + 4), sp4C);
        func_800EFDE8((f32*)((u8*)arg0 + 0x18), (f32*)((u8*)arg0 + 0x18), sp40);
        ml_getdiff_vec3f((f32*)((u8*)arg0 + 0x18), (f32*)((u8*)arg0 + 4), (f32*)((u8*)arg0 + 0x18));
        func_80801BC4_chfantasyeyeball(arg0, (f32*)((u8*)arg0 + 0x18));
        return;
    }
    _subaddieaudioloop_entrypoint_4(arg0, (f32*)((u8*)arg0 + 4), 1, D_80801FB0_chfantasyeyeball);
    sp3C = func_800B53A4(1);
    func_800BA3FC(sp3C, rand_iBounded(0, 9) + 0x9DF);
    func_800BABB8(sp3C, (f32*)((u8*)arg0 + 4), NULL, 1.0f, D_80801F70_chfantasyeyeball);
    *(f32*)((u8*)arg0 + 0x44) += *(f32*)((u8*)arg0 + 0x50) * time_getDelta();
    *(f32*)((u8*)arg0 + 0x48) += *(f32*)((u8*)arg0 + 0x54) * time_getDelta();
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/fantasy/eyeball/func_80801A50_chfantasyeyeball.s")
#else
// NONMATCHING: frame size (64 vs 56), one stack slot (48 vs 40/44) and arg2 not spilled; same calls and constants
s32 func_80801A50_chfantasyeyeball(Actor* arg0, s32 arg1, s32 arg2)
{
    f32 sp2C[3];
    Actor* actor;

    switch (arg1) {
    case 0x3E:
        character_getCoords(character_getActiveIndex(), sp2C);
        func_80801BC4_chfantasyeyeball(arg0, sp2C);
        return 1;
    case 0x3F:
        if (((ActorData*)arg2)->unk18 & 1) {
            func_80801BC4_chfantasyeyeball(arg0, func_80106790((Unk80132ED0*)arg2)->position);
        } else {
            func_80801BC4_chfantasyeyeball(arg0, NULL);
        }
        return 1;
    case 0xF:
        actor = func_80106790((Unk80132ED0*)func_80101080());
        _chskeletonexplode_entrypoint_3(actor, 3, 2);
        _chskeletonexplode_entrypoint_4(actor, 6);
        func_800FFA88(arg0->unk0);
        return 1;
    case 0x1F:
        func_801015D0(arg0);
        func_800DF744(3, 1);
        return 1;
    case 0x95:
        arg0->unk54 = rand_fBounded(180.0f, 360.0f);
        arg0->unk50 = rand_fBounded(180.0f, 360.0f);
        ml_vec3f_copy((f32*)((u8*)arg0 + 0x18), arg0->position);
        *(f32*)((u8*)arg0 + 0x24) = 0.0f;
        return 1;
    }
    return 0;
}
#endif

void func_80801BC4_chfantasyeyeball(Actor* arg0, f32* arg1)
{
    f32* pos;
    s32 i;
    s32 handle;

    pos = arg0->position;
    for (i = 0; i < 8; i++) {
        handle = func_800BABB8(0, pos, arg1 != NULL ? arg1 : pos, 1.0f, D_80801FC0_chfantasyeyeball);
        func_800BA3FC(handle, i + 0x9DF);
        func_800BA22C(handle, 3);
    }
    _chskeletonexplode_entrypoint_7(arg0, arg1 != NULL ? arg1 : pos);
    func_800C4140(0x7FFF441F, pos, 0x4B000FA);
}

extern ActorData D_80802008_chfantasyeyeball;
ActorData* chfantasyeyeball_entrypoint_1()
{
    return &D_80802008_chfantasyeyeball;
}
