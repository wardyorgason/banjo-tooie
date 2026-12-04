#include "common.h"

extern void* actor_getAdditionalMem(Actor*, u32);
extern void func_800C8B84(s32);
extern void func_800CE8D8(s32, f32, s32);
extern void func_800CE928(s32, s32, s32);
extern void func_800CE88C(s32, s32);
extern void func_800C0534(u32, u32, f32*, Unk80132ED0*, s32, s32, s32, s32);
extern s32 flag_getValue(s32);
extern void flag_setValueFalse(s32);
extern s32 map_getCurrent(void);
extern void _chmrtannoy_entrypoint_0(void);
extern void _subaddieaudioloop_entrypoint_2(Actor*);
extern s8 _subaddieaudioloop_entrypoint_3(u8);
extern void _sumumbofx_entrypoint_1(Actor*, s32);
extern s16 _chmumbopad_entrypoint_0(s32);
extern void _sumumbofx_entrypoint_0(Actor*, s32, s32, s16);
extern void _sumumbofx_entrypoint_2(void*);
extern void _sumumbofx_entrypoint_24(void*, s32);
extern void _sumumbofx_entrypoint_25(void*, s32, s32*);
extern void _sumumbofx_entrypoint_28(void*, f32*, s32, s32);
extern s32 _subaddieaudioloop_entrypoint_7(s32, f32*, s32, s32*, s32);
extern f32 ml_mapNormal_f(f32, f32, f32);
extern f32 rand_f(void);
extern void func_800C31DC(u8, f32);
extern s32 D_80802408_chfactoryempspell;

void func_80801038_chfactoryempspell(Actor*);
void chfactoryempspell_entrypoint_0(s32, s32);
void func_80801AB4_chfactoryempspell(Actor*);
void func_80801E48_chfactoryempspell(Actor*);
void func_80801E9C_chfactoryempspell(Actor*, s32);
void func_80801F30_chfactoryempspell(Actor*);
void func_80801B2C_chfactoryempspell(Actor*);
void func_808016AC_chfactoryempspell(Actor*);
void func_80801FE0_chfactoryempspell(Actor*);

extern void _subaddieDll_entrypoint_4(Actor*, u32);
extern void func_80101FDC(Actor*, u32);
extern Actor* _subaddiefind_entrypoint_2(s32, s32*);
extern Actor* _subaddiefind_entrypoint_3(s32, s32*);
extern void flag_setValueTrue(s32);
extern s32 event_sendToActorsOfType(s32, s32, s32);
extern void _capod_entrypoint_13(void*, s32, u32, u32);
extern void _chglowbo_entrypoint_6(void);
extern s32 func_800CEAA8(s32);
extern s32 func_800CEA84(s32);
extern void _sumumbofx_entrypoint_15(void*, f32);
extern void _sumumbofx_entrypoint_16(void*, f32);
extern void _sumumbofx_entrypoint_17(void*, f32);
extern void _sumumbofx_entrypoint_18(void*, f32);
extern void _sumumbofx_entrypoint_20(void*, f32);
extern void _sumumbofx_entrypoint_5(void*, f32);
extern f32 _sumumbofx_entrypoint_26(void*);
extern s32 _sumumbofx_entrypoint_27(void*);
void func_80801130_chfactoryempspell(s32, void*, f32);
void func_808012C0_chfactoryempspell(f32, f32);
void func_80801844_chfactoryempspell(Actor*);
void func_80801C00_chfactoryempspell(Actor*, f32);
void func_80800A08_chfactoryempspell(Actor*);

extern s32 _subaddiedialog_entrypoint_11(void*, u32, u32, f32*, u32);
#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/factory/empspell/func_80800000_chfactoryempspell.s")
#else
// NONMATCHING: frame 144 vs 152 (stack slots uniformly 8 lower), register choice, jump-table and R_ labels
void func_80800000_chfactoryempspell(Actor* arg0)
{
    func_80800A08_chfactoryempspell(arg0);
    switch (arg0->unk70_10) {
    case 2: {
        u8* mem;
        if (flag_getValue(0x9DE)) {
            func_80801F30_chfactoryempspell(arg0);
            mem = actor_getAdditionalMem(arg0, 0);
            _sumumbofx_entrypoint_15(mem, 3.0f);
            _capod_entrypoint_13(arg0->unk0, 0, 0xA, 0x810);
            *(u8*)((u8*)arg0 + 0x65) &= 0xFFEF;
            flag_setValueTrue(0xA05);
            event_sendToActorsOfType(0x2B0, 0xBB, 0xB);
            func_80101FDC(arg0, 3);
            flag_setValueTrue(0x57F);
        }
        break;
    }
    case 3: {
        u8* mem;
        mem =actor_getAdditionalMem(arg0, 0);
        func_80801130_chfactoryempspell((s32)arg0, mem, 1.0f);
        func_80801C00_chfactoryempspell(arg0, 1.0f);
        if (_sumumbofx_entrypoint_27(mem)) {
            _sumumbofx_entrypoint_18(mem, 3.0f);
            func_80101FDC(arg0, 4);
        }
        break;
    }
    case 4: {
        u8* mem;
        mem =actor_getAdditionalMem(arg0, 0);
        func_80801130_chfactoryempspell((s32)arg0, mem, 0.75f);
        _sumumbofx_entrypoint_5(mem, 1.5f);
        func_80801C00_chfactoryempspell(arg0, _sumumbofx_entrypoint_26(mem));
        if (_sumumbofx_entrypoint_27(mem)) {
            _sumumbofx_entrypoint_17(mem, 5.0f);
            func_80101FDC(arg0, 5);
        }
        break;
    }
    case 5: {
        s32 sp;
        Actor* p1;
        Actor* p2;
        u8* mem;
        p1 =_subaddiefind_entrypoint_2(0x3BA, &sp);
        p2 = _subaddiefind_entrypoint_3(0x3BA, &sp);
        mem = actor_getAdditionalMem(arg0, 0);
        func_80801130_chfactoryempspell((s32)arg0, mem, *(f32*)((u8*)p1 + 0x34));
        func_80801C00_chfactoryempspell(arg0, *(f32*)((u8*)p1 + 0x34));
        if (p1->unk70_10 == 3) {
            func_80101FDC(p1, 5);
            *(f32*)((u8*)p1 + 0x34) = 1.0f;
            func_80101FDC(p2, 5);
            *(f32*)((u8*)p2 + 0x34) = 1.0f;
            func_80101FDC(arg0, 6);
            _sumumbofx_entrypoint_20(mem, 5.0f);
        }
        break;
    }
    case 6: {
        u8* mem;
        mem =actor_getAdditionalMem(arg0, 0);
        func_80801130_chfactoryempspell((s32)arg0, mem, 1.0f);
        func_808012C0_chfactoryempspell(0.1f, 0.1f);
        func_80801E9C_chfactoryempspell(arg0, 0x3F800000);
        func_80801C00_chfactoryempspell(arg0, 1.0f);
        if (_sumumbofx_entrypoint_27(mem)) {
            *(u8*)((u8*)arg0 + 0x65) |= 8;
            func_80101FDC(arg0, 7);
            _sumumbofx_entrypoint_20(mem, 5.0f);
        }
        break;
    }
    case 7: {
        s32 sp;
        Actor* p1;
        Actor* p2;
        u8* mem;
        f32 v;
        p1 =_subaddiefind_entrypoint_2(0x3BA, &sp);
        p2 = _subaddiefind_entrypoint_3(0x3BA, &sp);
        mem = actor_getAdditionalMem(arg0, 0);
        v = 1.0f - _sumumbofx_entrypoint_26(mem);
        *(f32*)((u8*)p1 + 0x34) = v;
        *(f32*)((u8*)p2 + 0x34) = v;
        func_80801130_chfactoryempspell((s32)arg0, mem, v);
        func_808012C0_chfactoryempspell(0.2f, 0.2f);
        func_80801E9C_chfactoryempspell(arg0, *(s32*)&v);
        func_80801C00_chfactoryempspell(arg0, 1.0f);
        if (_sumumbofx_entrypoint_27(mem)) {
            _chmrtannoy_entrypoint_0();
            _subaddiedialog_entrypoint_11(arg0->unk0, 0x1339, 4, arg0->position, 0);
            flag_setValueTrue(0x9DF);
            _chglowbo_entrypoint_6();
            func_808016AC_chfactoryempspell(arg0);
            func_80101FDC(arg0, 8);
        }
        break;
    }
    case 8: {
        s32 sp;
        Actor* p1;
        u8* mem;
        p1 =_subaddiefind_entrypoint_2(0x3BA, &sp);
        mem = actor_getAdditionalMem(arg0, 0);
        func_80801130_chfactoryempspell((s32)arg0, mem, *(f32*)((u8*)p1 + 0x34));
        func_808012C0_chfactoryempspell(0.07f, 0.05f);
        func_80801844_chfactoryempspell(arg0);
        func_80801E9C_chfactoryempspell(arg0, *(s32*)((u8*)p1 + 0x34));
        if (func_800CEAA8(0)) {
            func_80101FDC(arg0, 9);
        }
        break;
    }
    case 9: {
        s32 sp;
        Actor* p1;
        u8* mem;
        p1 =_subaddiefind_entrypoint_2(0x3BA, &sp);
        mem = actor_getAdditionalMem(arg0, 0);
        func_80801130_chfactoryempspell((s32)arg0, mem, *(f32*)((u8*)p1 + 0x34));
        func_808012C0_chfactoryempspell(0.07f, 0.05f);
        func_80801844_chfactoryempspell(arg0);
        func_80801E9C_chfactoryempspell(arg0, *(s32*)((u8*)p1 + 0x34));
        if (!flag_getValue(0xA05) || (f32)func_800CEA84(0) < 2.0f) {
            *(u8*)((u8*)arg0 + 0x28) = _subaddieaudioloop_entrypoint_3(*(u8*)((u8*)arg0 + 0x28));
            _sumumbofx_entrypoint_16(mem, 2.0f);
            func_80101FDC(arg0, 0xA);
        }
        break;
    }
    case 10: {
        s32 sp;
        Actor* p1;
        u8* mem;
        p1 =_subaddiefind_entrypoint_2(0x3BA, &sp);
        mem = actor_getAdditionalMem(arg0, 0);
        func_80801130_chfactoryempspell((s32)arg0, mem, *(f32*)((u8*)p1 + 0x34));
        func_80801C00_chfactoryempspell(arg0, *(f32*)((u8*)p1 + 0x34));
        func_80801844_chfactoryempspell(arg0);
        if (_sumumbofx_entrypoint_27(mem)) {
            if (!flag_getValue(0x329)) {
                func_808012C0_chfactoryempspell(1.0f, 1.0f);
            }
            func_80801AB4_chfactoryempspell(arg0);
            func_80801E48_chfactoryempspell(arg0);
            *(u8*)((u8*)arg0 + 0x65) &= 0xFFF7;
            func_80101FDC(arg0, 0xB);
        }
        break;
    }
    case 11: {
        s32 sp;
        Actor* p1;
        Actor* p2;
        p1 =_subaddiefind_entrypoint_2(0x3BA, &sp);
        p2 = _subaddiefind_entrypoint_3(0x3BA, &sp);
        _sumumbofx_entrypoint_1(arg0, 0);
        func_80101FDC(p1, 1);
        func_80101FDC(p2, 1);
        *(f32*)((u8*)p1 + 0x58) = 1.2f;
        *(f32*)((u8*)p2 + 0x58) = 1.2f;
        _subaddieDll_entrypoint_4(arg0, 0);
        flag_setValueFalse(0x9DE);
        func_80101FDC(arg0, 1);
        break;
    }
    case 1:
    default:
        break;
    }
}
#endif

extern void _subaddieDll_entrypoint_4(Actor*, u32);
extern void func_80101FDC(Actor*, u32);
extern void flag_setValue(s32, s32);
extern Actor* _subaddiefind_entrypoint_2(s32, s32*);
extern Actor* _subaddiefind_entrypoint_3(s32, s32*);
extern void _sumumbofx_entrypoint_17(void*, f32);
extern void _sumumbofx_entrypoint_4(void*);
extern void _sumumbofx_entrypoint_3(void*, f32);
extern u8 func_80100D24(void*, s32, s32, s32, s32, s32);
extern void func_80100E18(s16);
extern s32 func_80100A74(s32, s32);
extern s32 func_80100AC4(s32);
extern void func_800DF818(s32);
extern void func_800DF660(s32, s32, s32, s32);
extern void func_800DF720(s32);

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/factory/empspell/func_80800630_chfactoryempspell.s")
#else
// NONMATCHING: frame size, loop counter/pointer register choice and spills, scheduling of one addiu
s32 func_80800630_chfactoryempspell(Actor* arg0, s32 arg1, s32 arg2)
{
    u8* mem;
    Actor* p5C;
    Actor* p58;
    u8* mem2;
    s32 sp60;
    s32 i;
    s32 x;
    s16 sp3E;

    mem = actor_getAdditionalMem(arg0, 1);
    switch (arg1) {
    case 0x2E:
        if (((s16*)&arg2)[0] == 0x1339) {
            func_80801038_chfactoryempspell(arg0);
        }
        return 1;
    case 0x30:
        if (((s16*)&arg2)[0] == 0x1339) {
            return 0x2D;
        }
    case 0xB:
        if (arg2 == 0xA) {
            func_80801038_chfactoryempspell(arg0);
        }
        return 3;
    case 0x4B:
        _subaddieDll_entrypoint_4(arg0, 1);
        func_80101FDC(arg0, 2);
        return 1;
    case 0x95:
        flag_setValue(0x9DE, flag_getValue(0xA06) || flag_getValue(0xA05));
        if (flag_getValue(0xA05)) {
            p5C = _subaddiefind_entrypoint_2(0x3BA, &sp60);
            p58 = _subaddiefind_entrypoint_3(0x3BA, &sp60);
            func_80801F30_chfactoryempspell(arg0);
            func_80101FDC(arg0, 9);
            func_80101FDC(p5C, 5);
            func_80101FDC(p58, 5);
            mem2 = actor_getAdditionalMem(arg0, 0);
            _sumumbofx_entrypoint_17(mem2, 5.0f);
            _sumumbofx_entrypoint_4(mem2);
            _sumumbofx_entrypoint_3(mem2, 10.0f);
            *(f32*)((u8*)p5C + 0x34) = 0.0f;
            *(f32*)((u8*)p58 + 0x34) = 0.0f;
            *(u8*)((u8*)arg0 + 0x28) = 0;
            for (i = 0; i < 3; i++) {
                mem[i * 0x14 + 8] = 0;
            }
            *(u8*)((u8*)arg0 + 0x65) |= 8;
            *(u8*)((u8*)arg0 + 0x5F) = 0;
            *(f32*)((u8*)arg0 + 0x2C) = 2.0f;
        } else {
            *(u8*)((u8*)arg0 + 0x65) &= 0xFFF7;
            *(f32*)((u8*)arg0 + 0x2C) = -2.0f;
            func_80101FDC(arg0, 1);
        }
        *(f32*)((u8*)arg0 + 0x24) = 0.0f;
        for (sp60 = 0; sp60 < 15; sp60++) {
            *(s16*)(mem + 0x50 + sp60 * 2) = 0;
        }
        return 1;
    case 0x29:
        x = arg2;
        for (i = 0; i < 15; i++) {
            *(s16*)(mem + 0x50 + i * 2) = func_80100D24((void*)x, arg0->unk0->unk14, 1, 1, arg0->unk0->unk16, 0);
        }
        return 1;
    case 0x2A:
        for (i = 0; i < 15; i++) {
            if (*(s16*)(mem + 0x50 + i * 2) != 0) {
                func_80100E18(*(s16*)(mem + 0x50 + i * 2));
                *(s16*)(mem + 0x50 + i * 2) = 0;
            }
        }
        return 1;
    case 0x1F:
        sp3E = *(s16*)(mem + 0x50 + *(s32*)(mem + 0x4C) * 2);
        func_800DF818(func_80100A74(sp3E, 0));
        func_800DF660(2, -1, 0, arg0->alpha);
        func_800DF720(func_80100AC4(sp3E));
        return 1;
    case 0xB9:
        *(f32*)((u8*)arg0 + 0x2C) = 0.0f;
        *(f32*)((u8*)arg0 + 0x30) = 1.0f;
        return 1;
    case 0xBA:
        *(f32*)((u8*)arg0 + 0x30) = 0.0f;
        return 1;
    case 0xC: case 0xD: case 0xE: case 0xF: case 0x10: case 0x11: case 0x12: case 0x13:
    case 0x14: case 0x15: case 0x16: case 0x17: case 0x18: case 0x19: case 0x1A: case 0x1B:
    case 0x1C: case 0x1D: case 0x1E: case 0x20: case 0x21: case 0x22: case 0x23: case 0x24:
    case 0x25: case 0x26: case 0x27: case 0x28: case 0x2B: case 0x2C: case 0x2D: case 0x2F:
    default:
        return 0;
    }
}
#endif

typedef struct {
    /* 0x00 */ u8 pad0[0x24];
    /* 0x24 */ f32 unk24;
    /* 0x28 */ f32 unk28;
    /* 0x2C */ f32 unk2C;
    /* 0x30 */ f32 unk30;
} EmpSpellA;
extern u32 D_80802170_chfactoryempspell;
f32 time_getDelta(void);
s32 timer_reachedValueDec(f32*, f32);
s32 timer_reachedValueInc(f32*, f32);
f32 ml_clamp_f(f32 value, f32 min, f32 max);
f32 ml_map_f(f32 value, f32 in_min, f32 in_max, f32 out_min, f32 out_max);
f32 func_800138D0(f32);
f32 mlAbsF(f32);
void func_800F48BC(s32, f32*);
u32 character_getActiveIndex(void);
void character_getCoords(s32, f32[3]);
s32 character_isStable(s32);
void ml_vec3f_assign_value(f32[3], f32, f32, f32);
s32 _subaddieaudioloop_entrypoint_4(Actor*, f32*, u32, u32*);
void _subaddieaudioloop_entrypoint_0(Actor*, f32);

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/factory/empspell/func_80800A08_chfactoryempspell.s")
#else
// NONMATCHING: frame 80 vs 72 (one extra stack temp), float literals vs R_ labels; same logic
void func_80800A08_chfactoryempspell(Actor* arg0)
{
    EmpSpellA* a = (EmpSpellA*)arg0;
    f32 pos[3];
    f32 sp38;
    f32 limit;

    if (a->unk30 == 0.0f) {
        character_getCoords(character_getActiveIndex(), pos);
        if (arg0->unk64_19) {
            timer_reachedValueInc(&a->unk2C, 2.0f);
        } else {
            timer_reachedValueDec(&a->unk2C, -2.0f);
        }
        a->unk24 += time_getDelta() * a->unk2C;
        if (a->unk24 >= 2.6666667f) {
            a->unk24 = a->unk24 - 2.6666667f;
        } else if (a->unk24 < 0.0f) {
            a->unk24 = a->unk24 + 2.6666667f;
        }
        if (3700.0f <= pos[2] && pos[2] <= 4300.0f && pos[1] < 0.0f && character_isStable(character_getActiveIndex())) {
            sp38 = a->unk2C * 297.49997f;
            ml_vec3f_assign_value(pos, sp38,
                func_800138D0(ml_map_f(pos[0], -5950.0f, 5950.0f, 0.0f, 1.5f) * 360.0f * 15.0f) * 1.5f * 5.0f, 0.0f);
            func_800F48BC(character_getActiveIndex(), pos);
        }
        pos[0] = ml_clamp_f(pos[0], -5950.0f, 5950.0f);
        pos[1] = -20.0f;
        pos[2] = 1000.0f;
        _subaddieaudioloop_entrypoint_4(arg0, pos, 1, &D_80802170_chfactoryempspell);
        _subaddieaudioloop_entrypoint_0(arg0, ml_map_f(mlAbsF(a->unk2C), 2.0f, 0.0f, 0.55f, 0.4f));
    }
}
#endif

typedef struct {
    /* 0x00 */ f32 unk0;
    /* 0x04 */ f32 unk4;
    /* 0x08 */ u8 pad8[8];
    /* 0x10 */ u32 unk10_25 : 7;
    /* 0x10 */ u32 unk10_18 : 7;
    /* 0x10 */ u32 unk10_17 : 1;
    /* 0x10 */ u32 unk10_0 : 17;
} EmpItem;
typedef struct {
    /* 0x00 */ EmpItem items[3];
    /* 0x3C */ u8 pad3C[0x10];
    /* 0x4C */ s32 unk4C;
} EmpSpellMem;
extern Vec3f D_80802180_chfactoryempspell;
extern Vec3f D_8080218C_chfactoryempspell;
extern Vec3f D_80802198_chfactoryempspell;
extern Vec3f D_808021A4_chfactoryempspell;
extern Vec3f D_808021B0_chfactoryempspell;
int func_800EFED0(f32*, f32*, f32*);
s32 func_801039E4(Unk80132ED0*);
void func_800DF830(s32);
void func_800DF744(s32, s32);
void func_800DF47C(s32 (*)(Actor*), Actor*);
s32 func_801017D0(Actor*);
void* func_800DE498(void*, f32*, f32*, f32, f32*, s32);
void _sumumbofx_entrypoint_8(void*, void*);
void _sumumbofx_entrypoint_9(void*, void*);
void* asset_load(s32);
s32 rand_iBounded(s32, s32);
f32 ml_map_f(f32 value, f32 in_min, f32 in_max, f32 out_min, f32 out_max);
f32 func_800138D0(f32);
void ml_vec3f_assign_value(f32[3], f32, f32, f32);
u32 character_getActiveIndex(void);
void character_getCoords(s32, f32[3]);

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/factory/empspell/func_80800C7C_chfactoryempspell.s")
#else
// NONMATCHING: stack slot layout/frame (240 vs 232), float literals vs R_ labels; same logic
void func_80800C7C_chfactoryempspell(Actor* arg0, void* arg1)
{
    Vec3f c;
    Vec3f a = D_80802180_chfactoryempspell;
    Vec3f b = D_8080218C_chfactoryempspell;
    void* gm;
    Vec3f d;
    Vec3f e;
    Vec3f g;
    Vec3f h;
    EmpSpellMem* mem;
    s32 handle;
    s32 i;
    EmpItem* it;
    f32 t;

    character_getCoords(character_getActiveIndex(), (f32*)&c);
    if (func_800EFED0((f32*)&a, (f32*)&b, (f32*)&c)) {
        mem = actor_getAdditionalMem(arg0, 1);
        gm = actor_getAdditionalMem(arg0, 0);
        d = D_80802198_chfactoryempspell;
        handle = func_801039E4(arg0->unk0);
        d.f[0] += ml_map_f(((EmpSpellA*)arg0)->unk24, 0.0f, 2.6666667f, 0.0f, 793.33331f);
        for (i = 0; i < 15; i++) {
            t = ml_map_f(d.f[0], -5950.0f, 5950.0f, 0.0f, 1.5f);
            e = D_808021A4_chfactoryempspell;
            d.f[1] = func_800138D0(t * 360.0f * 15.0f) * 1.5f + -20.0f;
            e.f[0] = func_800138D0(t * 360.0f * 15.0f);
            mem->unk4C = i;
            func_800DF830(1);
            func_800DF47C(func_801017D0, arg0);
            func_800DE498(arg1, (f32*)&d, (f32*)&e, 1.0f, 0, handle);
            d.f[0] += 793.33331f;
        }
        if (gm != 0) {
            _sumumbofx_entrypoint_9(gm, arg1);
            _sumumbofx_entrypoint_8(gm, arg1);
        }
        if (arg0->unk70_10 == 9) {
            g = D_808021B0_chfactoryempspell;
            handle = (s32)asset_load(0x8D3);
            for (i = 0; i < 3; i++) {
                it = &mem->items[i];
                ml_vec3f_assign_value((f32*)&h, it->unk0,
                    ml_map_f((f32)it->unk10_25, (f32)it->unk10_18, 0.0f, it->unk4, 1600.0f), 4000.0f);
                g.f[2] = it->unk10_17 ? 180.0f : 0.0f;
                func_800DF744(1, rand_iBounded(1, 4));
                func_800DF830(2);
                func_800DE498(arg1, (f32*)&h, (f32*)&g, 1.5f, 0, handle);
            }
        }
    }
}
#endif

extern void _chfactoryempspell_entrypoint_0(void);

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/factory/empspell/func_80801038_chfactoryempspell.s")
#else
// NONMATCHING: register numbers only in the 0x65 byte RMW (t9/t0 vs t0/t1)
void func_80801038_chfactoryempspell(Actor* arg0)
{
    if (arg0->unk64_20) {
        func_800CE8D8(0, 45.0f, 45);
        func_800CE928(0, (s32)_chfactoryempspell_entrypoint_0, (s32)arg0->unk0);
        func_800CE88C(0, 1);
    } else {
        *(u8*)((u8*)arg0 + 0x65) |= 0x10;
    }
}
#endif

void chfactoryempspell_entrypoint_0(s32 arg0, s32 arg1)
{
    if (!flag_getValue(0x329)) {
        _chmrtannoy_entrypoint_0();
        func_800C0534(0x133A, 4, 0, 0, 0, 0, 0, 0xA3);
    }
    if (map_getCurrent() != 0x10B) {
        flag_setValueFalse(0x9DE);
    }
    flag_setValueFalse(0xA05);
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/factory/empspell/func_80801130_chfactoryempspell.s")
#else
// NONMATCHING: the sp44 temp lands at sp+0x4C instead of sp+0x44 (same 0x50 frame)
extern void func_800E3980(f32*);
extern void _sumumbofx_entrypoint_6(void*, f32, f32, s32, s32, Vec3f*, Vec3f*, Vec3f*);
extern void _sumumbofx_entrypoint_14(void*);
extern Vec3f D_808021BC_chfactoryempspell[];
extern Vec3f D_808021D4_chfactoryempspell[];
extern Vec3f D_808021EC_chfactoryempspell[];
extern Vec3f D_80802204_chfactoryempspell[];
extern Vec3f D_8080221C_chfactoryempspell;
extern Vec3f D_80802228_chfactoryempspell;
extern Vec3f D_80802234_chfactoryempspell;

void func_80801130_chfactoryempspell(s32 arg0, void* arg1, f32 arg2)
{
    f32 sp44;
    f32 dist;
    s32 idx;

    func_800E3980(&sp44);
    idx = (sp44 < 0.0f) ? 0 : 1;
    dist = 500.0f * arg2;
    _sumumbofx_entrypoint_6(arg1, dist, 300.0f, 0, 10,
        &D_8080221C_chfactoryempspell, &D_808021BC_chfactoryempspell[idx], &D_80802228_chfactoryempspell);
    _sumumbofx_entrypoint_6(arg1, dist, 300.0f, 10, 20,
        &D_8080221C_chfactoryempspell, &D_808021D4_chfactoryempspell[idx], &D_80802228_chfactoryempspell);
    _sumumbofx_entrypoint_6(arg1, dist, 300.0f, 20, 30,
        &D_8080221C_chfactoryempspell, &D_808021EC_chfactoryempspell[idx], &D_80802234_chfactoryempspell);
    _sumumbofx_entrypoint_6(arg1, dist, 300.0f, 30, 40,
        &D_8080221C_chfactoryempspell, &D_80802204_chfactoryempspell[idx], &D_80802234_chfactoryempspell);
    _sumumbofx_entrypoint_14(arg1);
}
#endif

extern void func_800E3980(f32*);
extern s32 D_80802240_chfactoryempspell;
extern s32 D_8080227C_chfactoryempspell;
extern Vec3f D_808022C8_chfactoryempspell[];
extern Vec3f D_808022E0_chfactoryempspell[];
extern Vec3f D_808022F8_chfactoryempspell[];
extern Vec3f D_80802310_chfactoryempspell[];
s32 func_800BBCB8(f32[3], f32[3], f32, s32, s32*);
void ml_vec3f_assign_value(f32[3], f32, f32, f32);

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/factory/empspell/func_808012C0_chfactoryempspell.s")
#else
// NONMATCHING: frame 72 vs 64 (stack slot layout only); same instructions otherwise
void func_808012C0_chfactoryempspell(f32 arg0, f32 arg1)
{
    s32 idx;
    Vec3f* p;
    f32 r;
    f32 pos[3];

    func_800E3980(pos);
    idx = (pos[0] < 0.0f) ? 0 : 1;
    r = rand_f();
    if (r < arg0) {
        func_800BBCB8(D_808022C8_chfactoryempspell[idx].f, 0, 1.0f, 1, &D_80802240_chfactoryempspell);
    }
    if (r < arg1) {
        p = &D_808022C8_chfactoryempspell[idx];
        ml_vec3f_assign_value(pos, p->f[0] + 100.0f, p->f[1] - 30.0f, p->f[2] - 50.0f);
        func_800BBCB8(p->f, pos, 1.0f, 2, &D_8080227C_chfactoryempspell);
    }
    r = rand_f();
    if (r < arg0) {
        func_800BBCB8(D_808022E0_chfactoryempspell[idx].f, 0, 1.0f, 1, &D_80802240_chfactoryempspell);
    }
    if (r < arg1) {
        p = &D_808022E0_chfactoryempspell[idx];
        ml_vec3f_assign_value(pos, p->f[0] + 100.0f, p->f[1] - 30.0f, p->f[2] - 50.0f);
        func_800BBCB8(p->f, pos, 1.0f, 2, &D_8080227C_chfactoryempspell);
    }
    r = rand_f();
    if (r < arg0) {
        func_800BBCB8(D_808022F8_chfactoryempspell[idx].f, 0, 1.0f, 1, &D_80802240_chfactoryempspell);
    }
    if (r < arg1) {
        p = &D_808022F8_chfactoryempspell[idx];
        ml_vec3f_assign_value(pos, p->f[0] + 100.0f, p->f[1] - 30.0f, p->f[2] + 50.0f);
        func_800BBCB8(p->f, pos, 1.0f, 2, &D_8080227C_chfactoryempspell);
    }
    r = rand_f();
    if (r < arg0) {
        func_800BBCB8(D_80802310_chfactoryempspell[idx].f, 0, 1.0f, 1, &D_80802240_chfactoryempspell);
    }
    if (r < arg1) {
        p = &D_80802310_chfactoryempspell[idx];
        ml_vec3f_assign_value(pos, p->f[0] + 100.0f, p->f[1] - 30.0f, p->f[2] + 50.0f);
        func_800BBCB8(p->f, pos, 1.0f, 2, &D_8080227C_chfactoryempspell);
    }
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/factory/empspell/func_808016AC_chfactoryempspell.s")
#else
// NONMATCHING: frame 0x78 vs 0x80 (local array slot), s0 move order, temp register numbers
f32 rand_fBounded(f32, f32);
extern s32 func_800C8A98(void);
extern void func_800C8E54(s32, f32, f32);
extern void func_800C8FB0(s32, u32, u32, u32);
extern void func_800C8F64(s32, s32);
extern void func_800C8CB8(s32, f32*);

typedef struct {
    /* 0x0 */ f32 unk0;
    /* 0x4 */ f32 unk4;
    /* 0x8 */ u8 unk8;
    /* 0x9 */ u8 pad9[3];
    /* 0xC */ s32 unkC;
    /* 0x10 */ u16 unk10;
    /* 0x12 */ u8 pad12[2];
} EmpSpell3b;

void func_808016AC_chfactoryempspell(Actor* arg0)
{
    EmpSpell3b* mem;
    s32 i;
    s32 r;
    f32 f;
    f32 sp6C[3];

    mem = actor_getAdditionalMem(arg0, 1);
    i = 0;
    do
    {
        r = rand_iBounded(0, 9);
        mem->unk10 = (u16)(((r << 2) & 0x1FC) | (mem->unk10 & 0xFE03));
        *(u8*)((u8*)mem + 0x10) = (u8)((*(u8*)((u8*)mem + 0x10) & 0xFF01) | (r << 1));
        mem->unk8 = _subaddieaudioloop_entrypoint_3(mem->unk8);
        f = rand_fBounded(-2400.0f, 3600.0f);
        sp6C[0] = f;
        mem->unk0 = f;
        f = rand_fBounded(200.0f, 1400.0f);
        sp6C[1] = f;
        mem->unk4 = f;
        r = rand_iBounded(0, 2);
        *(u8*)((u8*)mem + 0x11) = (u8)((*(u8*)((u8*)mem + 0x11) & 0xFFFD) | ((r << 1) & 0x2));
        mem->unkC = func_800C8A98();
        func_800C8E54(mem->unkC, 400.0f, 500.0f);
        func_800C8FB0(mem->unkC, 200, 200, 0xFF);
        func_800C8F64(mem->unkC, 1);
        sp6C[2] = 4000.0f;
        func_800C8CB8(mem->unkC, sp6C);
        i += 0x14;
        mem = (EmpSpell3b*)((u8*)mem + 0x14);
    } while (i != 0x3C);
}
#endif

typedef struct {
    /* 0x00 */ f32 unk0;
    /* 0x04 */ f32 unk4;
    /* 0x08 */ u8 unk8;
    /* 0x09 */ u8 pad9[3];
    /* 0x0C */ s32 unkC;
    /* 0x10 */ u32 unk10_25 : 7;
    /* 0x10 */ u32 unk10_18 : 7;
    /* 0x10 */ u32 unk10_17 : 1;
    /* 0x10 */ u32 unk10_0 : 17;
} EmpItem2;
extern Vec3f D_80802384_chfactoryempspell;
extern Vec3f D_80802390_chfactoryempspell;
extern Vec3f D_8080239C_chfactoryempspell;
extern Vec3f D_808023A8_chfactoryempspell;
extern Vec3f D_808023B4_chfactoryempspell;
extern s32 D_80802328_chfactoryempspell;
extern s32 D_80802374_chfactoryempspell;
extern void func_800C8CB8(s32, f32*);
f32 rand_fBounded(f32, f32);
s32 rand_iBounded(s32, s32);
s32 func_800BBCB8(f32[3], f32[3], f32, s32, s32*);
void ml_vec3f_assign_value(f32[3], f32, f32, f32);

void func_80801844_chfactoryempspell(Actor* arg0)
{
    EmpItem2* mem;
    EmpItem2* it;
    s32 i;
    f32 v;

    mem = actor_getAdditionalMem(arg0, 1);
    for (i = 0; i < 3; i++) {
        it = &mem[i];
        if (it->unk10_25-- == 0) {
            it->unk10_25 = it->unk10_18 = rand_iBounded(0, 9);
            it->unk8 = _subaddieaudioloop_entrypoint_3(it->unk8);
            v = rand_fBounded(-2400.0f, 3600.0f);
            D_808023A8_chfactoryempspell.f[0] = v;
            D_8080239C_chfactoryempspell.f[0] = v;
            D_80802390_chfactoryempspell.f[0] = v;
            D_80802384_chfactoryempspell.f[0] = v;
            it->unk0 = v;
            v = rand_fBounded(200.0f, 1400.0f);
            D_808023A8_chfactoryempspell.f[1] = v;
            D_8080239C_chfactoryempspell.f[1] = v;
            D_80802390_chfactoryempspell.f[1] = v;
            D_80802384_chfactoryempspell.f[1] = v;
            it->unk4 = v;
            it->unk10_17 = rand_iBounded(0, 2);
            func_800BBCB8(D_80802384_chfactoryempspell.f, D_80802390_chfactoryempspell.f, 1.0f, 2, &D_80802328_chfactoryempspell);
            func_800BBCB8(D_8080239C_chfactoryempspell.f, D_808023A8_chfactoryempspell.f, 1.0f, 2, &D_80802328_chfactoryempspell);
            D_80802384_chfactoryempspell.f[2] = 4000.0f;
            func_800C8CB8(it->unkC, D_80802384_chfactoryempspell.f);
        } else {
            ml_vec3f_assign_value(D_808023B4_chfactoryempspell.f, it->unk0, it->unk4, 4000.0f);
            func_800C8CB8(it->unkC, D_808023B4_chfactoryempspell.f);
            it->unk8 = _subaddieaudioloop_entrypoint_7(it->unk8, D_808023B4_chfactoryempspell.f, 1, &D_80802374_chfactoryempspell, arg0->unk70_0);
        }
    }
}

typedef struct {
    /* 0x0 */ u8 pad0[8];
    /* 0x8 */ u8 unk8;
    /* 0x9 */ u8 pad9[3];
    /* 0xC */ s32 unkC;
    /* 0x10 */ u8 unk10;
    /* 0x11 */ u8 pad11[3];
} EmpSpell3;

void func_80801AB4_chfactoryempspell(Actor* arg0)
{
    EmpSpell3* mem;
    s32 i;

    mem = actor_getAdditionalMem(arg0, 1);
    for (i = 0; i < 3; i++)
    {
        if (mem[i].unkC != 0) {
            func_800C8B84(mem[i].unkC);
        }
        mem[i].unk8 = _subaddieaudioloop_entrypoint_3(mem[i].unk8);
        mem[i].unk10 &= 0xFF01;
    }
}

extern s32 func_800C8A98(void);
extern void func_800C8E54(s32, f32, f32);
extern void func_800C8FB0(s32, u32, u32, u32);
extern void func_800C8F64(s32, s32);
extern void func_800C8CB8(s32, f32*);
extern u32 character_getActiveIndex(void);
extern void character_getCoords(s32, f32*);

typedef struct {
    /* 0x0 */ s32 unk0[15];
    /* 0x3C */ s32 unk3C;
} EmpSpell4;

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/factory/empspell/func_80801B2C_chfactoryempspell.s")
#else
// NONMATCHING: coord array at sp+0x3C not sp+0x44; two initial moves swapped
void func_80801B2C_chfactoryempspell(Actor* arg0)
{
    EmpSpell4* s0;
    s32 s1;
    f32 sp44[3];

    s0 = actor_getAdditionalMem(arg0, 1);
    s1 = 0;
    do
    {
        character_getCoords(character_getActiveIndex(), sp44);
        s0->unk3C = func_800C8A98();
        func_800C8E54(s0->unk3C, 300.0f, 400.0f);
        func_800C8FB0(s0->unk3C, 0x50, 0xFF, 0xFF);
        func_800C8F64(s0->unk3C, 1);
        func_800C8CB8(s0->unk3C, sp44);
        s1 += 4;
        s0 = (EmpSpell4*)((u8*)s0 + 4);
    } while (s1 != 0x10);
}
#endif

extern f32 D_808023C0_chfactoryempspell[3];
extern f32 D_808023CC_chfactoryempspell[3];
extern f32 D_808023D8_chfactoryempspell[3];
extern f32 D_808023E4_chfactoryempspell[3];
extern f32 D_808023F0_chfactoryempspell[3];
extern f32 D_808023FC_chfactoryempspell[3];
extern void func_800EFE50(f32*, f32*, f32*, f32);
extern void func_800F3214(f32*, f32*, f32*, f32);
extern void func_800C8D4C(s32, f32*);
extern void func_800C8E84(s32, u32*);

typedef struct {
    /* 0x00 */ s32 pad0[15];
    /* 0x3C */ s32 unk3C[4];
} EmpSpell5;

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/factory/empspell/func_80801C00_chfactoryempspell.s")
#else
// NONMATCHING: stack slots of the locals, s-register use, loop counter/pointer form
void func_80801C00_chfactoryempspell(Actor* arg0, f32 arg1)
{
    EmpSpell5* mem;
    f32 sp68[3];
    f32 sp58[3];
    f32 sp4C[3];
    f32 sp40[3];
    f32 sp34[2];
    s32 i;

    mem = actor_getAdditionalMem(arg0, 1);
    switch (arg0->unk70_10) {
    case 3:
        character_getCoords(character_getActiveIndex(), sp68);
        sp68[1] += 200.0f;
        for (i = 0; i < 4; i++) {
            func_800C8CB8(mem->unk3C[i], sp68);
        }
        break;
    case 4:
        character_getCoords(character_getActiveIndex(), sp58);
        func_800EFE50(sp4C, sp58, D_808023C0_chfactoryempspell, arg1);
        func_800C8CB8(mem->unk3C[0], sp4C);
        func_800EFE50(sp4C, sp58, D_808023CC_chfactoryempspell, arg1);
        func_800C8CB8(mem->unk3C[1], sp4C);
        func_800EFE50(sp4C, sp58, D_808023D8_chfactoryempspell, arg1);
        func_800C8CB8(mem->unk3C[2], sp4C);
        func_800EFE50(sp4C, sp58, D_808023E4_chfactoryempspell, arg1);
        func_800C8CB8(mem->unk3C[3], sp4C);
        break;
    case 5:
        func_800C8CB8(mem->unk3C[0], D_808023C0_chfactoryempspell);
        func_800C8CB8(mem->unk3C[1], D_808023CC_chfactoryempspell);
        func_800C8CB8(mem->unk3C[2], D_808023D8_chfactoryempspell);
        func_800C8CB8(mem->unk3C[3], D_808023E4_chfactoryempspell);
        break;
    case 10:
        func_800F3214(sp40, D_808023F0_chfactoryempspell, D_808023FC_chfactoryempspell, arg1);
        sp34[0] = ml_mapNormal_f(arg1, 300.0f, 0.0f);
        sp34[1] = ml_mapNormal_f(arg1, 400.0f, 0.0f);
        for (i = 0; i < 4; i++) {
            func_800C8D4C(mem->unk3C[i], sp34);
            func_800C8E84(mem->unk3C[i], (u32*)sp40);
        }
        break;
    case 6:
    case 7:
    case 8:
    case 9:
    case 11:
        break;
    }
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/factory/empspell/func_80801E48_chfactoryempspell.s")
#else
// NONMATCHING: $s0/$s1 swapped for counter/pointer, prologue save order
typedef struct {
    /* 0x0 */ u8 pad0[0x3C];
    /* 0x3C */ s32 unk3C;
} EmpSpell1;

void func_80801E48_chfactoryempspell(Actor* arg0)
{
    s32 s0;
    EmpSpell1* s1;

    s0 = 0;
    s1 = actor_getAdditionalMem(arg0, 1);
    do
    {
        func_800C8B84(s1->unk3C);
        s0 += 4;
        s1 = (EmpSpell1*)((u8*)s1 + 4);
    } while (s0 != 0x10);
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/factory/empspell/func_80801E9C_chfactoryempspell.s")
#else
// NONMATCHING: f32 temp at sp+0x2C not sp+0x28; 0.1f as .rodata not R_80802168
void func_80801E9C_chfactoryempspell(Actor* arg0, s32 arg1)
{
    f32 sp28;

    *(u8*)((u8*)arg0 + 0x28) = _subaddieaudioloop_entrypoint_7(*(u8*)((u8*)arg0 + 0x28), arg0->position, 1, &D_80802408_chfactoryempspell, arg0->unk70_0);
    sp28 = ml_mapNormal_f(*(f32*)&arg1, 1.0f, 0.8f);
    func_800C31DC(*(u8*)((u8*)arg0 + 0x28), sp28 + rand_f() * 0.1f);
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/factory/empspell/func_80801F30_chfactoryempspell.s")
#else
// NONMATCHING: stack slots only (zero array at sp+0x2C, mem ptr at sp+0x24)
void func_80801F30_chfactoryempspell(Actor* arg0)
{
    void* mem;
    s32 sp2C[3];

    sp2C[0] = 0;
    sp2C[1] = 0;
    sp2C[2] = 0;
    _sumumbofx_entrypoint_0(arg0, 0, 0x28, (s16)_chmumbopad_entrypoint_0(0xB));
    mem = actor_getAdditionalMem(arg0, 0);
    _sumumbofx_entrypoint_2(mem);
    _sumumbofx_entrypoint_24(mem, 0x3F000000);
    _sumumbofx_entrypoint_25(mem, 0x8C, sp2C);
    func_80801B2C_chfactoryempspell(arg0);
    func_808016AC_chfactoryempspell(arg0);
    _sumumbofx_entrypoint_28(mem, arg0->position, 0x457A0000, 0x459C4000);
}
#endif

void func_80801FE0_chfactoryempspell(Actor* arg0)
{
    _subaddieaudioloop_entrypoint_2(arg0);
    *(u8*)((u8*)arg0 + 0x28) = _subaddieaudioloop_entrypoint_3(*(u8*)((u8*)arg0 + 0x28));
    func_80801AB4_chfactoryempspell(arg0);
    if (*(s16*)((u8*)arg0 + 0x82) != 0) {
        _sumumbofx_entrypoint_1(arg0, 0);
    }
}

extern ActorData D_80802414_chfactoryempspell;
ActorData* chfactoryempspell_entrypoint_1()
{
    return &D_80802414_chfactoryempspell;
}
