#include "common.h"

/* prototypes for this unit */
s32 func_80800000_chtoxicroombits(Actor*, s32, s32);
u8 func_80800410_chtoxicroombits(void);
f32 func_80800458_chtoxicroombits(void);
void func_808004C8_chtoxicroombits(s32);
s32 func_808004F0_chtoxicroombits(void);
void func_80800540_chtoxicroombits(Actor*);
void func_80800960_chtoxicroombits(Actor*, s32);
void func_80800A2C_chtoxicroombits(Actor*, GraphicsBuffers*);
s32 func_80800BE4_chtoxicroombits(Actor*);
s32 func_80800CB0_chtoxicroombits(Actor*, s32, s32);
void flag_setMultipleValue(s32, s32, s32);
s32 flag_getMultipleValue(s32, s32);
s32 flag_getValue(s32);
void flag_setValueTrue(s32);
s32 collectable_isSpawned(s32, s32);
void collectable_spawnItem(s32, s32, f32*, s32, void*);
void _subaddieaudioquick_entrypoint_2(Actor*, f32*, s32*);
s32 _glcutDll_entrypoint_19(s32);
void _chskeletonexplode_entrypoint_7(Actor*, f32*);
void func_800FC6B0(s32);
void func_800FFA88(Unk80132ED0*);
s32 func_800BBCB8(f32*, f32*, f32, s32, s32*);
void func_80108B04(Actor*, s32);
s32 event_sendToActorsOfType(s32, s32, s32);
Actor* func_80108474(s32, f32*, s32);
int func_800DB9B0(void);
void func_80101870(Actor*, void*);
void func_800E3980(f32*);
void func_800E2588(u32);
void* asset_load(s32);
void func_800DF830(s32);
void* func_800DE498(GraphicsBuffers*, f32*, f32*, f32, f32*, s32);
f32 func_800138D0(f32);
f32 ml_map_f(f32, f32, f32, f32, f32);
f32 mlAbsF(f32);
void ml_vec3f_assign_value(f32*, f32, f32, f32);
void ml_vec3f_copy(f32*, f32*);
u32 character_getActiveIndex(void);
void character_getCoords(s32, f32*);
s32 character_isStable(s32);
void func_800F48BC(s32, f32*);
void actor_mark_delete(Actor*);
void timer_countUp(f32*);
s32 timer_reachedZero_dupe(f32*);
f32 time_getDelta(void);
void _subaddieskeleton_entrypoint_2(Unk80132ED0*, s32, f32*);
Actor* func_80106790(Unk80132ED0*);
s32 func_800D0634(s32, s32);
void func_80109F08(Actor*, s32);
void func_80103140(Actor*, u32, u16);
f32 func_80103EF4(Actor*);
f32 func_80103EAC(Actor*);
void _sudeflect_entrypoint_1(f32*, f32, f32, f32, s32);
s32 _subaddiefind_entrypoint_4(s32, f32*, s32);
void _subaddieaudioloop_entrypoint_0(Actor*, f32);
void _subaddieaudioloop_entrypoint_1(Actor*, s32);
s32 _subaddieaudioloop_entrypoint_4(Actor*, f32*, u32, u32*);
void _chmrtannoy_entrypoint_0();
s32 _subaddiedialog_entrypoint_11(Unk80132ED0*, u32, u32, f32*, u32);
void _capod_entrypoint_19(f32*);
void _capod_entrypoint_13(Unk80132ED0*, Unk80132ED0*, u32, u32);
extern Vec3f D_80800F00_chtoxicroombits;
extern s32 D_80800F0C_chtoxicroombits[];
extern s32 D_80800F54_chtoxicroombits[];
extern s32 D_80800FA0_chtoxicroombits[];
extern u8 D_80801004_chtoxicroombits[];
extern u8 D_80801005_chtoxicroombits[];
extern Vec3f D_80801010_chtoxicroombits;
extern Vec3f D_8080101C_chtoxicroombits;
extern f32 D_80801028_chtoxicroombits[];

s32 func_80800000_chtoxicroombits(Actor* arg0, s32 arg1, s32 arg2) {
    Vec3f sp2C;
    f32* pos;

    pos = arg0->position;
    switch (arg1) {
    case 0x40:
        _subaddieaudioquick_entrypoint_2(arg0, pos, D_80800FA0_chtoxicroombits);
        if (arg0->unk0->unk14 == 0x884) {
            func_800BBCB8(pos, NULL, 1.0f, 5, D_80800F54_chtoxicroombits);
            if (flag_getValue(0x1BD) == 0) {
                flag_setValueTrue(0x1BD);
                func_80108B04(arg0, 0);
                event_sendToActorsOfType(0x3A7, 0xA, 1);
                event_sendToActorsOfType(0x3EB, 0x34, 0);
            }
        } else {
            func_800BBCB8(pos, NULL, 1.0f, 5, D_80800F0C_chtoxicroombits);
            if (collectable_isSpawned(0x38, 1) == 0) {
                func_808004C8_chtoxicroombits(func_808004F0_chtoxicroombits() - 1);
                if (func_808004F0_chtoxicroombits() == 0) {
                    func_800FC6B0(0x10);
                    collectable_spawnItem(0x38, 1, pos, 5, NULL);
                    event_sendToActorsOfType(0x3EB, 0x34, 1);
                } else {
                    func_800FC6B0(0xE);
                }
            }
        }
        _chskeletonexplode_entrypoint_7(arg0, pos);
        return 1;
    case 0xF:
        func_800FFA88(arg0->unk0);
        return 1;
    case 0x3D:
        sp2C = D_80800F00_chtoxicroombits;
        *(f32*)((u8*)func_80108474(0x178, sp2C.f, 0) + 0x34) = 8.0f;
        return 1;
    }
    return 0;
}
#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/toxicroombits/func_808001D4_chtoxicroombits.s")
#else
// NONMATCHING: frame 0x58 vs 0x50 (stack slots), registers, extra mov.s, .rodata vs R_ labels
void func_800E2AA4(GraphicsBuffers*, void*, s32, s32, f32*, f32*);

void func_808001D4_chtoxicroombits(Actor* arg0, GraphicsBuffers* arg1) {
    f32 sp40[3];
    f32 sp34[3];
    f32 t;
    f32 v;
    f32 s;

    t = ml_map_f(arg0->position[2], 2000.0f, -2000.0f, 0.0f, 1.0f);
    arg0->position[1] = func_800138D0(t * 360.0f * 18.0f) * 3.0f + 395.0f;
    arg0->rotation[0] = func_800138D0(t * 360.0f * 18.0f);
    func_80101870(arg0, arg1);
    if (arg0->unk7C_12 == 0) {
        return;
    }
    if (arg0->unk0->unk14 != 0x885) {
        return;
    }
    func_800E3980(sp34);
    if (sp34[0] < -400.0f) {
        _subaddieskeleton_entrypoint_2(arg0->unk0, 5, sp40);
    } else {
        _subaddieskeleton_entrypoint_2(arg0->unk0, 4, sp40);
    }
    v = sp40[2];
    if (v < 650.0f && 550.0f < v) {
        s = mlAbsF(v - 600.0f) / 50.0f;
    } else if (v < -550.0f && -650.0f < v) {
        s = mlAbsF(v + 600.0f) / 100.0f;
    } else {
        return;
    }
    ml_vec3f_assign_value(sp34, 1.0f - s, 1.0f - s, 1.0f);
    func_800E2588(1);
    func_800E2AA4(arg1, asset_load(0x9DE), 0, 0, sp40, sp34);
}
#endif

extern ActorData D_80800FB0_chtoxicroombits;
ActorData* chtoxicroombits_entrypoint_0()
{
    return &D_80800FB0_chtoxicroombits;
}
u8 func_80800410_chtoxicroombits(void) {
    s32 i;

    if (func_808004F0_chtoxicroombits()) {
        i = func_808004F0_chtoxicroombits();
    } else {
        i = 6;
    }
    return D_80801004_chtoxicroombits[-(i * 2)];
}

f32 func_80800458_chtoxicroombits(void) {
    s32 i;

    if (func_808004F0_chtoxicroombits()) {
        i = func_808004F0_chtoxicroombits();
    } else {
        i = 6;
    }
    return D_80801005_chtoxicroombits[-(i * 2)] / 10.0f;
}

void func_808004C8_chtoxicroombits(s32 arg0) {
    flag_setMultipleValue(0x6DF, arg0, 3);
}

s32 func_808004F0_chtoxicroombits(void) {
    if (!collectable_isSpawned(0x38, 1) && !_glcutDll_entrypoint_19(0x41)) {
        return flag_getMultipleValue(0x6DF, 3);
    }
    return 6;
}

void func_80800540_chtoxicroombits(Actor* arg0) {
    s32 i;

    if (flag_getValue(0x6E2) == 0) {
        func_808004C8_chtoxicroombits(6);
        flag_setValueTrue(0x6E2);
    }
    *(f32*)((u8*)arg0 + 0x34) = func_80800458_chtoxicroombits();
    arg0->unk79_4 = func_80800410_chtoxicroombits();
    if (func_800DB9B0()) {
        *(u16*)((u8*)arg0 + 0x6E) = *(u16*)((u8*)arg0 + 0x6E) & 0xFE00;
    } else {
        *(u16*)((u8*)arg0 + 0x6E) = (*(u16*)((u8*)arg0 + 0x6E) & 0xFE00) | 8;
    }
    *(f32*)((u8*)arg0 + 0x58) = *(f32*)((u8*)arg0 + 0x34) / 16;
    *(f32*)((u8*)arg0 + 0x18) = 0.0f;
    for (i = 16; i != 0; i--) {
        if (--arg0->unk79_4 == 0) {
            func_80800960_chtoxicroombits(arg0, i);
        }
    }
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/toxicroombits/func_80800630_chtoxicroombits.s")
#else
// NONMATCHING: frame 200 vs 192, stack slot offsets, register numbers, scheduling, .rodata vs R_ labels
void func_80800630_chtoxicroombits(Actor* arg0) {
    Actor* sp70[20];
    f32 sp60[3];
    f32 t;
    s32 r;
    f32 sixteen;
    s32 n;
    f32 f20;
    s32 i;

    sixteen = 16.0f;
    n = _subaddiefind_entrypoint_4(0x3EA, (f32*)sp70, 0x14);
    if (*(f32*)((u8*)arg0 + 0x34) + 0.05f < func_80800458_chtoxicroombits()) {
        *(f32*)((u8*)arg0 + 0x34) = *(f32*)((u8*)arg0 + 0x34) + 0.05f;
    } else if (func_80800458_chtoxicroombits() < *(f32*)((u8*)arg0 + 0x34) - 0.05f) {
        *(f32*)((u8*)arg0 + 0x34) = *(f32*)((u8*)arg0 + 0x34) - 0.05f;
    } else {
        *(f32*)((u8*)arg0 + 0x34) = func_80800458_chtoxicroombits();
    }
    _subaddieaudioloop_entrypoint_0(arg0, ml_map_f((f32)func_808004F0_chtoxicroombits(), 6.0f, 1.0f, 0.45f, 0.7f));
    func_800E3980(sp60);
    if (-200.0f < sp60[0] && flag_getValue(0xA04) == 0 && flag_getValue(0x1BD) != 0) {
        _subaddieaudioloop_entrypoint_1(arg0, 0x1F40);
    } else {
        _subaddieaudioloop_entrypoint_1(arg0, 0x55F0);
    }
    _subaddieaudioloop_entrypoint_4(arg0, arg0->position, 1, (u32*)D_80801004_chtoxicroombits);
    timer_countUp((f32*)((u8*)arg0 + 0x58));
    t = *(f32*)((u8*)arg0 + 0x34) / sixteen;
    if (t <= *(f32*)((u8*)arg0 + 0x58)) {
        *(f32*)((u8*)arg0 + 0x58) = *(f32*)((u8*)arg0 + 0x58) - t;
        if (--arg0->unk79_4 == 0) {
            func_80800960_chtoxicroombits(arg0, 0);
        }
    }
    r = func_80800BE4_chtoxicroombits(arg0);
    t = time_getDelta() / (*(f32*)((u8*)arg0 + 0x34) / sixteen) * 250.0f;
    for (i = 0; i < n; i++) {
        sp70[i]->position[2] = sp70[i]->position[2] - t;
        if (sp70[i]->position[2] < -2000.0f) {
            actor_mark_delete(sp70[i]);
        } else if (r != 0) {
            f20 = func_80103EF4(sp70[i]);
            _sudeflect_entrypoint_1(sp70[i]->position, f20, 0.0f, func_80103EAC(sp70[i]), 0x1E);
        }
    }
    if (*(f32*)((u8*)arg0 + 0x18) == 0.0f) {
        return;
    }
    if (timer_reachedZero_dupe((f32*)((u8*)arg0 + 0x18)) == 0) {
        return;
    }
    if (arg0->unk64_19) {
        _capod_entrypoint_13(arg0->unk0, 0, 5, 0x90);
        *(f32*)((u8*)arg0 + 0x1C) = func_80106790(func_800D0634(0x38, 1))->position[1];
    } else {
        if (flag_getValue(0x1BE) != 0) {
            return;
        }
        flag_setValueTrue(0x1BE);
        _capod_entrypoint_13(arg0->unk0, 0, 3, 0x10);
    }
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/toxicroombits/func_80800960_chtoxicroombits.s")
#else
// NONMATCHING: register numbers and instruction order only (addiu a1,100 vs sh ordering)
void func_80800960_chtoxicroombits(Actor* arg0, s32 arg1) {
    s32 v;

    if (_glcutDll_entrypoint_19(0x41)) {
        v = arg0->unk6C_0;
        if ((1 << v) & 0x410) {
            arg1 += 0x64;
        }
        arg0->unk6C_0 = v + 1;
    } else {
        v = (*(u32*)((u8*)arg0 + 0x6C) - 1) & 0x1FF;
        arg0->unk6C_0 = v;
        if (v == 0) {
            arg0->unk6C_0 = 8;
            arg1 += 0x64;
        }
    }
    func_80108B04(arg0, arg1);
    arg0->unk79_4 = func_80800410_chtoxicroombits();
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/toxicroombits/func_80800A2C_chtoxicroombits.s")
#else
// NONMATCHING: sp70 stack slot 8 bytes off (0x78 vs 0x70) and .rodata vs R_ label for 395.0f
void func_80800A2C_chtoxicroombits(Actor* arg0, GraphicsBuffers* arg1) {
    Vec3f sp84;
    Vec3f sp70;
    f32 f20;
    s32 i;

    sp84 = D_80801010_chtoxicroombits;
    sp84.f[2] += ml_map_f(*(f32*)((u8*)arg0 + 0x58), 0.0f, *(f32*)((u8*)arg0 + 0x34) / 16, 250.0f, 0.0f);
    for (i = 0; i != 16; i++) {
        f20 = ml_map_f(sp84.f[2], -2000.0f, 2000.0f, 0.0f, 1.0f);
        sp70 = D_8080101C_chtoxicroombits;
        sp84.f[1] = func_800138D0(f20 * 360.0f * 18.0f) * 3.0f + 395.0f;
        sp70.f[0] = func_800138D0(f20 * 360.0f * 18.0f);
        func_800DF830(1);
        func_800DE498(arg1, sp84.f, sp70.f, 1.0f, NULL, asset_load(0x882));
        sp84.f[2] += 250.0f;
    }
}
#endif

s32 func_80800BE4_chtoxicroombits(Actor* arg0)
{
    f32 sp1C[3];

    character_getCoords(character_getActiveIndex(), sp1C);
    if (sp1C[0] >= -600.0f && sp1C[0] <= -200.0f) {
        if (character_isStable(character_getActiveIndex())) {
            ml_vec3f_assign_value(sp1C, 0.0f, 0.0f, -(4000.0f / *(f32*)((u8*)arg0 + 0x34)));
            func_800F48BC(character_getActiveIndex(), sp1C);
        }
        return 1;
    }
    return 0;
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/toxicroombits/func_80800CB0_chtoxicroombits.s")
#else
// NONMATCHING: arg0 kept in a3 vs spilled to 0x40(sp), scheduling, registers
s32 func_800D0634(s32, s32);
void func_800CF2D4(s32);

s32 func_80800CB0_chtoxicroombits(Actor* arg0, s32 arg1, s32 arg2) {
    Vec3f sp34;
    Actor* a;
    f32 t;

    switch (arg1) {
    case 0x34:
        if (arg2 != 0) {
            arg0->unk64_19 = 1;
            *(f32*)((u8*)arg0 + 0x18) = 0.25f;
            return 1;
        }
        if (flag_getValue(0x6AB) == 0) {
            _chmrtannoy_entrypoint_0();
            _subaddiedialog_entrypoint_11(arg0->unk0, 0x133E, 7, arg0->position, 0xA3);
            flag_setValueTrue(0x6AB);
        } else {
            func_800CF2D4(4);
        }
        *(f32*)((u8*)arg0 + 0x18) = 1.5f;
        arg0->unk64_19 = 0;
        return 1;
    case 0xE:
        if (arg2 != 5) {
            return 3;
        }
        a = func_80106790(func_800D0634(0x38, 1));
        ml_vec3f_copy(sp34.f, a->position);
        if (*(f32*)((u8*)arg0 + 0x1C) < sp34.f[1]) {
            sp34.f[1] = *(f32*)((u8*)arg0 + 0x1C);
        } else {
            *(f32*)((u8*)arg0 + 0x1C) = sp34.f[1];
        }
        _capod_entrypoint_19(sp34.f);
        return 3;
    case 0x2E:
        if ((s16)arg2 == 0x133E) {
            func_800CF2D4(4);
        }
        return 1;
    case 0x3D:
        a = func_80108474(0x3EA, D_80801028_chtoxicroombits, 0xB4);
        func_80109F08(a, 0x40);
        if (arg2 >= 0x64) {
            func_80103140(a, 0x885, a->unk0->unk16);
            arg2 -= 0x64;
        } else {
            func_80103140(a, 0x884, a->unk0->unk16);
        }
        t = ml_map_f((f32)arg2, 0.0f, 16.0f, 0.0f, 4000.0f);
        a->position[2] -= t;
        return 1;
    }
    return 0;
}
#endif

extern ActorData D_80801034_chtoxicroombits;
ActorData* chtoxicroombits_entrypoint_1()
{
    return &D_80801034_chtoxicroombits;
}
