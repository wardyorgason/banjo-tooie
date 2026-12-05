#include "common.h"

/* prototypes for this unit */
void func_80800000_chtoxicroomprops(Actor*);
s32 func_8080030C_chtoxicroomprops(Actor*, s32, s32);
void func_80800390_chtoxicroomprops(Actor*, f32);
void func_80800650_chtoxicroomprops(Actor*);
void func_80800670_chtoxicroomprops(Actor*);
void func_80800700_chtoxicroomprops(Actor*);
void func_80800758_chtoxicroomprops(Actor*);
void func_80103110(Actor*, u32);
void func_80101FDC(Actor*, u32);
void func_800FFA88(Unk80132ED0*);
s32 func_800B53A4(s32);
s32 func_800BABB8(s32, f32[3], f32[3], f32, s32[]);
void func_800BA450(s32, s32, s32, s32, s32, s32, s32);
void func_800BA22C(s32, s32);
void func_800C4140(u32, f32*, u32);
s32 func_800E1610(s32, f32, f32, f32*);
void func_800E148C(s32, f32, f32);
Actor* _subaddiefind_entrypoint_2(s32, s32);
s32 _subaddiedialog_entrypoint_11(Unk80132ED0*, u32, u32, f32*, u32);
s32 _subaddiefade_entrypoint_0(Actor*);
void _subaddiefade_entrypoint_6(Actor*, s32);
void _subaddieaudioloop_entrypoint_0(Actor*, f32);
void _subaddieaudioloop_entrypoint_1(Actor*, s32);
void _subaddieaudioloop_entrypoint_2(Actor*);
s32 _subaddieaudioloop_entrypoint_4(Actor*, f32*, u32, u32*);
void _subaddieaudioquick_entrypoint_2(Actor*, f32[3], s32*);
void _chmrtannoy_entrypoint_0();
void _glcutDll_entrypoint_17();
void _capod_entrypoint_13(Unk80132ED0*, Unk80132ED0*, u32, u32);
s32 flag_getValue(s32);
void flag_setValueTrue(s32);
void flag_setValueFalse(s32);
f32 rand_f(void);
f32 rand_fBounded(f32, f32);
f32 time_getDelta(void);
f32 ml_map_f(f32, f32, f32, f32, f32);
f32 ml_mapNormal_f(f32, f32, f32);
f32 ml_remainder_f(f32, f32);
f32 ml_normalizeAngle_f(f32);
s32 timer_reachedZero_dupe(f32*);
f32 func_80103EF4(Actor*);
extern Vec3f D_808009A0_chtoxicroomprops;
extern s32 D_808009AC_chtoxicroomprops[];
extern s32 D_808009E0_chtoxicroomprops[];
extern s32 D_80800A78_chtoxicroomprops[];

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/toxicroomprops/func_80800000_chtoxicroomprops.s")
#else
// NONMATCHING: register allocation, one stack slot, and the order of the two ml_mapNormal_f blocks
void func_80800000_chtoxicroomprops(Actor* arg0) {
    Actor* actor;
    Vec3f pos;
    s32 effect;
    s32 a;
    s32 b;

    switch ((u32)*(u16*)((u8*)arg0 + 0x72) >> 10) {
    case 1:
        func_80103110(arg0, 0);
        break;
    case 2:
        actor = _subaddiefind_entrypoint_2(0x178, 0);
        if (!arg0->unk74_30 && arg0->rotation[1] == 193.0f) {
            *(u8*)((u8*)arg0 + 0x74) |= 0x40;
            _chmrtannoy_entrypoint_0();
            _subaddiedialog_entrypoint_11(arg0->unk0, 0x133D, 7, arg0->position, 0xA3);
        }
        if (rand_f() < 0.1f && _subaddiefade_entrypoint_0(actor) >= 0x51) {
            pos = D_808009A0_chtoxicroomprops;
            effect = func_800B53A4(1);
            func_800BABB8(effect, pos.f, 0, 10.0f, D_808009AC_chtoxicroomprops);
            if (arg0->rotation[1] == 193.0f) {
                a = (s32)ml_mapNormal_f(*(f32*)((u8*)arg0 + 0x24), 0.0f, 450.0f) * 10;
            } else {
                a = -((s32)ml_mapNormal_f(*(f32*)((u8*)arg0 + 0x24), 0.0f, 450.0f) * 10);
            }
            if (arg0->rotation[1] == 193.0f) {
                b = (s32)ml_mapNormal_f(*(f32*)((u8*)arg0 + 0x24), 0.0f, 450.0f) * 10;
            } else {
                b = -((s32)ml_mapNormal_f(*(f32*)((u8*)arg0 + 0x24), 0.0f, 450.0f) * 10);
            }
            func_800BA450(effect, 0, 0, (s16)a, 0, 0, b);
            func_800BA22C(effect, 1);
        }
        if (flag_getValue(0x1BC) == 0 && arg0->rotation[1] == 193.0f) {
            flag_setValueTrue(0x1BC);
            _capod_entrypoint_13(arg0->unk0, 0, 0, 0x800);
        }
        func_80800390_chtoxicroomprops(arg0, 2.0f);
        if (450.0f <= *(f32*)((u8*)arg0 + 0x24)) {
            if (_subaddiefade_entrypoint_0(actor) != 0 && arg0->rotation[1] == 193.0f) {
                _subaddiefade_entrypoint_6(actor, -1);
            }
        }
        break;
    }
}
#endif

s32 func_8080030C_chtoxicroomprops(Actor* arg0, s32 arg1, s32 arg2) {
    switch (arg1) {
    case 0xB:
        flag_setValueFalse(0xA04);
        flag_setValueFalse(0x1BD);
        _subaddieaudioloop_entrypoint_2(arg0);
        _glcutDll_entrypoint_17();
        return 3;
    case 0x49:
        if (arg2 == 0x41) {
            func_80101FDC(arg0, 2);
            return 1;
        }
        return 0;
    }
    return 0;
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/toxicroomprops/func_80800390_chtoxicroomprops.s")
#else
// NONMATCHING: frame size, register allocation and float-constant load scheduling
void func_80800390_chtoxicroomprops(Actor* arg0, f32 arg1) {
    f32 d;
    f32 a;
    f32 b;
    f32* p;
    s32 i;
    s32 j;

    *(f32*)((u8*)arg0 + 0x24) += arg1;
    if (*(f32*)((u8*)arg0 + 0x24) > 450.0f) {
        *(f32*)((u8*)arg0 + 0x24) = 450.0f;
    }
    *(f32*)((u8*)arg0 + 0x54) = *(f32*)((u8*)arg0 + 0x4C);
    *(f32*)((u8*)arg0 + 0x4C) = ml_normalizeAngle_f(time_getDelta() * *(f32*)((u8*)arg0 + 0x24) + *(f32*)((u8*)arg0 + 0x4C));
    if (45.0f < *(f32*)((u8*)arg0 + 0x24)) {
        d = ml_remainder_f(*(f32*)((u8*)arg0 + 0x54), 90.0f);
        if (ml_remainder_f(*(f32*)((u8*)arg0 + 0x4C), 90.0f) < d) {
            a = ml_map_f(*(f32*)((u8*)arg0 + 0x24), 45.0f, 450.0f, 18000.0f, 24000.0f);
            b = ml_map_f(*(f32*)((u8*)arg0 + 0x24), 45.0f, 450.0f, 0.3f, 0.6f);
            i = (s32)((rand_fBounded(-0.02f, 0.02f) + b) * 1023.0f);
            j = (s32)((f32)(s32)a * 0.5f);
            func_800C4140(((i << 21) + (((j >> 5) & 0x3FF) << 11)) + 0x3FF, arg0->position, 0xBB800C8);
        }
        p = arg0->position;
        _subaddieaudioloop_entrypoint_0(arg0, ml_map_f(*(f32*)((u8*)arg0 + 0x24), 45.0f, 450.0f, 0.2f, 0.5f));
        _subaddieaudioloop_entrypoint_1(arg0, (s32)ml_map_f(*(f32*)((u8*)arg0 + 0x24), 45.0f, 450.0f, 18000.0f, 24000.0f));
        _subaddieaudioloop_entrypoint_4(arg0, p, 1, D_808009E0_chtoxicroomprops);
    }
}
#endif

extern ActorData D_808009E8_chtoxicroomprops;
ActorData* chtoxicroomprops_entrypoint_0()
{
    return &D_808009E8_chtoxicroomprops;
}

void func_80800650_chtoxicroomprops(Actor* arg0) {
    *(f32*)((u8*)arg0 + 0x24) = 0.0f;
    *(f32*)((u8*)arg0 + 0x4C) = 0.0f;
    arg0->unk54 = 0.0f;
    arg0->unk58 = 10.0f;
}

void func_80800670_chtoxicroomprops(Actor* arg0) {
    if (timer_reachedZero_dupe(&arg0->unk58)) {
        func_80800390_chtoxicroomprops(arg0, -2.0f);
        if (*(f32*)((u8*)arg0 + 0x24) < 45.0f) {
            _subaddieaudioloop_entrypoint_2(arg0);
            *(f32*)((u8*)arg0 + 0x24) = 0.0f;
            func_800FFA88(arg0->unk0);
        }
    } else {
        func_80800390_chtoxicroomprops(arg0, 4.0f);
    }
}

extern ActorData D_80800A30_chtoxicroomprops;
ActorData* chtoxicroomprops_entrypoint_1()
{
    return &D_80800A30_chtoxicroomprops;
}
void func_80800700_chtoxicroomprops(Actor* arg0) {
    *(f32*)((u8*)arg0 + 0x30) = arg0->position[1];
    if (flag_getValue(0x1BD) == 0) {
        func_80101FDC(arg0, 3);
    } else {
        func_80101FDC(arg0, 1);
    }
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/toxicroomprops/func_80800758_chtoxicroomprops.s")
#else
// NONMATCHING: register allocation, one stack slot, delay-slot order, float-literal reloc name
void func_80800758_chtoxicroomprops(Actor* arg0) {
    switch ((u32)*(u16*)((u8*)arg0 + 0x72) >> 10) {
    case 1:
        if (flag_getValue(0xA04) != 0 || flag_getValue(0x1BD) == 0) {
            func_80101FDC(arg0, 2);
            *(f32*)((u8*)arg0 + 0x28) = 8.0f;
        }
        arg0->position[1] = *(f32*)((u8*)arg0 + 0x30);
        break;
    case 2:
        if (timer_reachedZero_dupe((f32*)((u8*)arg0 + 0x28))) {
            func_80101FDC(arg0, 3);
        }
        arg0->position[1] = *(f32*)((u8*)arg0 + 0x30) +
            ml_map_f(*(f32*)((u8*)arg0 + 0x28), 8.0f, 0.0f, 0.0f, func_80103EF4(arg0) * 0.9f);
        break;
    case 3:
        if (flag_getValue(0x1BD) != 0 && flag_getValue(0xA04) == 0) {
            func_80101FDC(arg0, 4);
            *(f32*)((u8*)arg0 + 0x28) = 0.5f;
            _subaddieaudioquick_entrypoint_2(arg0, arg0->position, D_80800A78_chtoxicroomprops);
        }
        arg0->position[1] = *(f32*)((u8*)arg0 + 0x30) + func_80103EF4(arg0) * 0.9f;
        break;
    case 4:
        if (timer_reachedZero_dupe((f32*)((u8*)arg0 + 0x28))) {
            func_800E148C(func_800E1610(2, 200.0f, 0.85f, arg0->position), 1000.0f, 4000.0f);
            func_80101FDC(arg0, 1);
            _subaddieaudioquick_entrypoint_2(arg0, arg0->position, D_80800A78_chtoxicroomprops);
        }
        arg0->position[1] = *(f32*)((u8*)arg0 + 0x30) +
            ml_map_f(*(f32*)((u8*)arg0 + 0x28), 0.5f, 0.0f, func_80103EF4(arg0) * 0.9f, 0.0f);
        break;
    }
}
#endif

extern ActorData D_80800A84_chtoxicroomprops;
ActorData* chtoxicroomprops_entrypoint_2()
{
    return &D_80800A84_chtoxicroomprops;
}
