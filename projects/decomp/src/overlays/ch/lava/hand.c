#include "common.h"

/* prototypes for this unit */
s32 flag_getValue(s32);
u32 character_getActiveIndex(void);
void character_getCoords(s32, f32[3]);
f32 func_800F1F0C(f32*, f32*, f32);
void func_80103140(Actor*, u32, u16);
void func_80102424(Actor*, s32);
s32 actor_enableCollision(Actor*);
s32 rand_iBounded(s32, s32);
s32 _subaddieskeleton_entrypoint_0(Actor*, s32, f32*);
s32 func_800BABB8(s32, f32[3], f32[3], f32, s32[]);
void func_80101870(Actor*, void*);
Actor* func_80106790(Unk80132ED0*);
void func_800DF410(s32);
void func_800DF830(s32);
void* func_800DE498(GraphicsBuffers*, f32*, f32*, f32, f32*, s32);
s32 func_800C8A98(void);
void func_800C8B84(s32);
void func_800C8CB8(s32, f32[3]);
void func_800C8E54(s32, f32, f32);
void func_800C8F64(s32, s32);
void func_800C8FB0(s32, u32, u32, u32);
void func_800C8FE0(s32, s32);
void func_80800FB4_chlavahand(Actor*, void*);
extern s32 D_808013A0_chlavahand[];
extern s32 D_80801330_chlavahand;
void* asset_load(s32);
void func_808011BC_chlavahand(Actor*, GraphicsBuffers*, s32, s32, f32, s32, s32);

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/lava/hand/func_80800000_chlavahand.s")
#else
// NONMATCHING: register numbers only (each temp one register lower)
void func_80800000_chlavahand(Actor* arg0)
{
    *(u8*)((u8*)arg0 + 0x64) |= 1;
    *(u8*)((u8*)arg0 + 0x65) &= 0xFFFE;
    arg0->unk54 = arg0->scale;
}
#endif

void func_80800024_chlavahand(Actor* arg0)
{
    f32 sp2C[3];
    f32 f;

    *(u8*)((u8*)arg0 + 0x7A) = (*(u8*)((u8*)arg0 + 0x7A) & 0xFF3F) | 0x40;
    character_getCoords(character_getActiveIndex(), sp2C);
    f = func_800F1F0C(arg0->position, sp2C, *(f32*)((u8*)arg0 + 0x48));
    if (f >= -90.0f) {
        if (f <= 0.0f) {
            func_80103140(arg0, 0x925, arg0->unk0->unk16);
            func_80102424(arg0, 2);
            goto done;
        }
    }
    if (f <= 90.0f && f > 0.0f) {
        func_80103140(arg0, 0x92C, arg0->unk0->unk16);
        func_80102424(arg0, 3);
    }
done:
    actor_enableCollision(arg0);
}

extern s32 _subaddiejoy_entrypoint_6(Actor*, s32);
extern s32 timer_reachedZero_dupe(f32*);
extern s32 func_8010C9FC(void*, s32, s32, s32);
extern f32 func_80101F24(Actor*);
extern s32 func_8010C754(Actor*);
extern f32 ml_map_f(f32, f32, f32, f32, f32);
extern f32 ml_mapNormal_f(f32, f32, f32);
extern f32 func_800F15F8(f32, f32, f32);
extern f32 func_80013970(f32);
extern f32 rand_f(void);
extern f32 rand_fBounded(f32, f32);
extern s32 _subaddieaudioloop_entrypoint_4(Actor*, f32*, u32, u32*);
extern void _subaddieaudioloop_entrypoint_0(Actor*, f32);
extern void _subaddieaudioloop_entrypoint_1(Actor*, s32);
extern void _subaddieaudioloop_entrypoint_2(Actor*);
extern s32 func_80101E14(Actor*, f32);
extern s32 func_80101DDC(Actor*);
extern void func_8010A800(Actor*, s32);
extern s32 func_80107070(Actor*, s32);
extern void func_800C4140(u32, f32*, u32);
extern u32 D_80801324_chlavahand;
void func_80800024_chlavahand(Actor*);
void func_80800A30_chlavahand(Actor*);
void func_80800910_chlavahand(Actor*);
#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/lava/hand/func_80800124_chlavahand.s")
#else
// NONMATCHING: frame size (88 vs 80), register choice, one float constant loaded via lui/lwc1 vs mtc1, .rodata labels
void func_80800124_chlavahand(Actor* arg0)
{
    f32 f4C;
    s32 v48;
    f32 f44;
    f32 f3C;
    s32 st;
    f32 f2;
    f32 f12;

    switch (((u32)*(u16*)((u8*)arg0 + 0x72)) >> 10) {
    case 1:
        if (arg0->unk64_29 != 0) {
            if (_subaddiejoy_entrypoint_6(arg0, 1) != 0) {
                func_80800024_chlavahand(arg0);
            }
        } else if (timer_reachedZero_dupe(&arg0->unk58) != 0) {
            if (func_8010C9FC(arg0->position, (s32)((f32)((u32)*(u16*)((u8*)arg0 + 0x76) >> 7) * 10.0f), 0xC8, -0xC8) != 0) {
                func_80800024_chlavahand(arg0);
            }
        }
        arg0->scale = 0.1f;
        break;
    case 2:
    case 3:
        f4C = func_80101F24(arg0);
        v48 = func_8010C754(arg0);
        if (f4C <= 0.09f) {
            arg0->scale = ml_map_f(f4C, 0.0f, 0.09f, 0.1f, arg0->unk54);
        } else if (0.8f <= f4C) {
            arg0->scale = ml_map_f(f4C, 0.8f, 1.0f, arg0->unk54, 0.1f);
        } else {
            arg0->scale = arg0->unk54;
        }
        _subaddieaudioloop_entrypoint_4(arg0, arg0->position, v48 < 0x3E8, &D_80801324_chlavahand);
        _subaddieaudioloop_entrypoint_0(arg0, ml_map_f((f32)v48, 1000.0f, 0.0f, 0.8f, 1.2f));
        _subaddieaudioloop_entrypoint_1(arg0, (s32)(func_80013970(func_80101F24(arg0) * 180.0f) * 16000.0f));
        if (func_80101E14(arg0, 0.2f) != 0) {
            func_800C4140((((u32)(rand_fBounded(0.95f, 1.05f) * 1023.0f)) << 21) + 0x1B5E01, arg0->position, 0x4B000FA);
        } else if (func_80101E14(arg0, 0.52f) != 0) {
            func_800C4140((((u32)(rand_fBounded(1.15f, 1.25f) * 1023.0f)) << 21) + 0x1B5E01, arg0->position, 0x4B000FA);
        } else if (func_80101DDC(arg0) != 0) {
            if (arg0->unk64_29 != 0) {
                arg0->unk58 = 1.0f;
            } else {
                arg0->unk58 = 2.0f;
            }
            func_80102424(arg0, 1);
            _subaddieaudioloop_entrypoint_2(arg0);
        }
        *(f32*)((u8*)arg0 + 0x2C) = arg0->scale * 150.0f;
        *(f32*)((u8*)arg0 + 0x30) = arg0->scale * 300.0f;
        break;
    case 4:
    case 5:
        f44 = func_80101F24(arg0);
        if (rand_f() < 0.1f) {
            func_80800A30_chlavahand(arg0);
        }
        _subaddieaudioloop_entrypoint_4(arg0, arg0->position, 1, &D_80801324_chlavahand);
        _subaddieaudioloop_entrypoint_0(arg0, ml_mapNormal_f(f44, 0.8f, 1.2f));
        _subaddieaudioloop_entrypoint_1(arg0, (s32)(f44 * 16000.0f));
        arg0->scale = func_800F15F8(arg0->scale, arg0->unk54, 0.1f);
        if (func_80101E14(arg0, 0.02f) != 0) {
            func_800C4140((((u32)(rand_fBounded(1.4f, 1.5f) * 1023.0f)) << 21) + 0x1D4E05, arg0->position, 0x4B000FA);
        } else if (func_80101E14(arg0, 0.7f) != 0) {
            func_800C4140(0x665F4601, arg0->position, 0x4B000FA);
        }
        if (func_80101DDC(arg0) != 0) {
            st = ((u32)*(u16*)((u8*)arg0 + 0x72)) >> 10;
            func_8010A800(arg0, 2);
            func_80107070(arg0, 2);
            func_80102424(arg0, (st == 4) ? 6 : 7);
        } else {
            f2 = 1.0f + f44;
            *(f32*)((u8*)arg0 + 0x2C) = arg0->unk54 * 150.0f * f2;
            *(f32*)((u8*)arg0 + 0x30) = arg0->unk54 * 300.0f * f2;
        }
        break;
    case 6:
    case 7:
        f3C = (f32)(u32)*(u8*)((u8*)arg0 + 0x9B) / 255.0f;
        _subaddieaudioloop_entrypoint_4(arg0, arg0->position, 1, &D_80801324_chlavahand);
        _subaddieaudioloop_entrypoint_0(arg0, ml_mapNormal_f(f3C, 0.8f, 1.2f));
        _subaddieaudioloop_entrypoint_1(arg0, (s32)(f3C * 16000.0f));
        if (rand_f() < f3C) {
            func_80800A30_chlavahand(arg0);
        }
        f2 = arg0->unk54 * 150.0f;
        *(f32*)((u8*)arg0 + 0x2C) = (f2 + f2) * f3C;
        f12 = arg0->unk54 * 300.0f;
        *(f32*)((u8*)arg0 + 0x30) = (f12 + f12) * f3C;
        break;
    case 8:
        if (*(u8*)((u8*)arg0 + 0x5F) != 0) {
            _subaddieaudioloop_entrypoint_2(arg0);
        }
        break;
    case 9:
        break;
    }
    func_80800910_chlavahand(arg0);
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/lava/hand/func_80800910_chlavahand.s")
#else
// NONMATCHING: original re-tests the handle (bnez a0) at the start of the create block; that dead compare is dropped
void func_80800910_chlavahand(Actor* arg0)
{
    f32 sp2C[3];

    arg0->unk64_16 = ((s32)arg0->unk70_10 >= 2 && (s32)arg0->unk70_10 < 8);
    if (*(s32*)((u8*)arg0 + 0x28) != 0) {
        if (!arg0->unk64_16) {
            func_800C8B84(*(s32*)((u8*)arg0 + 0x28));
            *(s32*)((u8*)arg0 + 0x28) = 0;
        }
    } else if (arg0->unk64_16) {
        *(s32*)((u8*)arg0 + 0x28) = func_800C8A98();
        func_800C8CB8(*(s32*)((u8*)arg0 + 0x28), arg0->position);
        func_800C8FB0(*(s32*)((u8*)arg0 + 0x28), 0xFF, 0xE1, 0xF);
        func_800C8F64(*(s32*)((u8*)arg0 + 0x28), 1);
        func_800C8E54(*(s32*)((u8*)arg0 + 0x28), *(f32*)((u8*)arg0 + 0x2C), *(f32*)((u8*)arg0 + 0x30));
        func_800C8FE0(*(s32*)((u8*)arg0 + 0x28), 1);
    }
    if (*(s32*)((u8*)arg0 + 0x28) != 0) {
        _subaddieskeleton_entrypoint_0(arg0, 0x2D, sp2C);
        func_800C8CB8(*(s32*)((u8*)arg0 + 0x28), sp2C);
        func_800C8E54(*(s32*)((u8*)arg0 + 0x28), *(f32*)((u8*)arg0 + 0x2C), *(f32*)((u8*)arg0 + 0x30));
    }
}
#endif

void func_80800A30_chlavahand(Actor* arg0)
{
    f32 sp24[3];

    if (arg0->unk7C_12) {
        if (_subaddieskeleton_entrypoint_0(arg0, D_808013A0_chlavahand[rand_iBounded(0, 13)], sp24) != 0) {
            func_800BABB8(0, sp24, 0, arg0->scale, &D_80801330_chlavahand);
        }
    }
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/lava/hand/func_80800AAC_chlavahand.s")
#else
// NONMATCHING: li at/v1 hoisting and lw t8 / lui at scheduling, .rodata vs R_80801290 label
Actor* func_80108528(s32, f32*, s32, Actor**);
void actor_disableCollision(Actor*);
void func_80108B04(Actor*, s32);
void ml_vec3f_getVecFromYaw(f32*, f32, f32);
void func_80101010(f32*);
s32 func_80800AAC_chlavahand(Actor* arg0, s32 arg1, s32 arg2)
{
    Actor* sp34;
    f32 sp28[3];
    f32 f;

    switch (arg1) {
    case 0x3D:
        sp34 = func_80108528(0x400, arg0->position, 0, &arg0);
        func_80103140(sp34, 0x927, 0);
        sp34->unk3C = arg0->unk0;
        arg0->unk3C = sp34->unk0;
        *(u32*)((u8*)sp34 + 0x50) = (u32)*(u16*)((u8*)arg0->unk0 + 0x12) >> 1;
        sp34 = func_80108528(0x400, arg0->position, 0, &arg0);
        func_80103140(sp34, 0x926, 0);
        sp34->unk3C = arg0->unk0;
        *(u32*)((u8*)sp34 + 0x50) = (u32)*(u16*)((u8*)arg0->unk0 + 0x12) >> 1;
        *(u16*)((u8*)sp34 + 0x7C) = *(u16*)((u8*)arg0 + 0x7C);
        return 1;
    case 0x40:
        if (((u32)*(u16*)((u8*)arg0 + 0x72) >> 10) == 2) {
            func_80102424(arg0, 4);
        } else if (((u32)*(u16*)((u8*)arg0 + 0x72) >> 10) == 3) {
            func_80102424(arg0, 5);
        }
        *(u8*)((u8*)arg0 + 0x7A) = (*(u8*)((u8*)arg0 + 0x7A) & 0xFF3F) | 0x80;
        actor_disableCollision(arg0);
        return 1;
    case 1:
        func_80102424(arg0, 1);
        return 1;
    case 2:
        arg0->unk58 = 2.0f;
        func_80102424(arg0, 1);
        return 1;
    case 0x95:
        func_80108B04(arg0, 0);
        *(u16*)((u8*)arg0 + 0x7C) = (u32)((f32)((u32)*(u16*)((u8*)arg0 + 0x76) >> 7) * 10.0f * 1.2f);
        return 1;
    case 0x97:
        f = (1.0f / arg0->scale) * 200.0f;
        ml_vec3f_getVecFromYaw(sp28, arg0->rotation[1], f);
        sp28[1] = sp28[1] + f;
        func_80101010(sp28);
        return 1;
    }
    return 0;
}
#endif

void func_80800D8C_chlavahand(Actor* arg0, void* arg1)
{
    Actor* child;
    s32 state;

    func_80101870(arg0, arg1);
    child = arg0->unk3C;
    if (child != NULL) {
        if (arg0->unk7C_12) {
            state = ((u32)*(u16*)((u8*)arg0 + 0x72)) >> 10;
            if (state >= 2 && state < 8) {
                func_80800FB4_chlavahand(func_80106790((Unk80132ED0*)child), arg1);
            }
        }
    }
}

extern ActorData D_808013D0_chlavahand;
ActorData* chlavahand_entrypoint_0()
{
    return &D_808013D0_chlavahand;
}
f32 func_80101F24(Actor*);
f32 func_80013970(f32);
f32 ml_map_f(f32, f32, f32, f32, f32);
void func_800FFA88(Unk80132ED0*);
#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/lava/hand/func_80800E0C_chlavahand.s")
#else
// NONMATCHING: rodata labels, mul.s operand order, lwc1/sb scheduling, t8/t9 registers
void func_80800E0C_chlavahand(Actor* arg0)
{
    Unk80132ED0* child;
    Actor* a;
    f32 f;

    child = arg0->unk3C;
    if (child->unk12_1 == *(u32*)&arg0->unk50) {
    a = func_80106790(child);
    if (a->unk7A_2 == 0 && 0.2f < a->scale) {
        switch (((u32)*(u16*)((u8*)a + 0x72)) >> 10) {
        case 2:
        case 3:
            f = func_80101F24(arg0);
            f = func_80013970(f * 180.0f);
            *(u8*)((u8*)arg0 + 0x9B) = 0xFF;
            arg0->scale = a->scale * f + a->scale;
            break;
        case 4:
        case 5:
            f = func_80101F24(a);
            if (f < 0.99f) {
                arg0->scale = ml_map_f(f, 0.0f, 1.0f, 1.0f, 2.0f) * a->scale;
            }
            *(u8*)((u8*)arg0 + 0x9B) = 0xFF;
            break;
        case 6:
        case 7:
            arg0->scale = ml_map_f((f32)(u32) * (u8*)((u8*)a + 0x9B), 255.0f, 0.0f, 2.0f, 0.0f) * a->scale;
            *(u8*)((u8*)arg0 + 0x9B) = *(u8*)((u8*)a + 0x9B);
            break;
        default:
            return;
        }
        *(u8*)((u8*)arg0 + 0x65) |= 1;
    }
    } else {
        func_800FFA88(arg0->unk0);
    }
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/lava/hand/func_80800FB4_chlavahand.s")
#else
// NONMATCHING: register numbers only (t3/t4 vs t4/t5 in the closing |= 0x10)
void func_80800FB4_chlavahand(Actor* arg0, void* arg1)
{
    s32 asset;
    Actor* child;

    asset = (s32)asset_load(arg0->unk0->unk14);
    child = func_80106790(arg0->unk3C);
    func_801015D0(arg0);
    if (arg0->unk0->unk14 == 0x927) {
        func_808011BC_chlavahand(child, arg1, asset, 0x2A, arg0->scale, *(u8*)((u8*)arg0 + 0x9B), (u32)*(u16*)((u8*)arg0 + 0x7A) >> 14);
        func_808011BC_chlavahand(child, arg1, asset, 0x2C, arg0->scale, *(u8*)((u8*)arg0 + 0x9B), (u32)*(u16*)((u8*)arg0 + 0x7A) >> 14);
        func_808011BC_chlavahand(child, arg1, asset, 0x2D, arg0->scale, *(u8*)((u8*)arg0 + 0x9B), (u32)*(u16*)((u8*)arg0 + 0x7A) >> 14);
        func_808011BC_chlavahand(child, arg1, asset, 0x2F, arg0->scale, *(u8*)((u8*)arg0 + 0x9B), (u32)*(u16*)((u8*)arg0 + 0x7A) >> 14);
        func_808011BC_chlavahand(child, arg1, asset, 0x30, arg0->scale, *(u8*)((u8*)arg0 + 0x9B), (u32)*(u16*)((u8*)arg0 + 0x7A) >> 14);
        func_808011BC_chlavahand(child, arg1, asset, 0x32, arg0->scale, *(u8*)((u8*)arg0 + 0x9B), (u32)*(u16*)((u8*)arg0 + 0x7A) >> 14);
    } else {
        func_808011BC_chlavahand(child, arg1, asset, 0x33, arg0->scale, *(u8*)((u8*)arg0 + 0x9B), (u32)*(u16*)((u8*)arg0 + 0x7A) >> 14);
        func_808011BC_chlavahand(child, arg1, asset, 0x35, arg0->scale, *(u8*)((u8*)arg0 + 0x9B), (u32)*(u16*)((u8*)arg0 + 0x7A) >> 14);
    }
    *(u8*)((u8*)arg0 + 0x7E) |= 0x10;
}
#endif

void func_808011BC_chlavahand(Actor* arg0, GraphicsBuffers* arg1, s32 arg2, s32 arg3, f32 arg4, s32 arg5, s32 arg6)
{
    f32 sp24[3];

    _subaddieskeleton_entrypoint_0(arg0, arg3, sp24);
    func_800DF410(arg5);
    func_800DF830(2);
    func_800DE498(arg1, sp24, 0, arg4, 0, arg2);
}

extern ActorData D_80801418_chlavahand;
ActorData* chlavahand_entrypoint_1()
{
    return &D_80801418_chlavahand;
}
