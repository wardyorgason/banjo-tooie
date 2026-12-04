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

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/lava/hand/func_80800124_chlavahand.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/lava/hand/func_80800910_chlavahand.s")

void func_80800A30_chlavahand(Actor* arg0)
{
    f32 sp24[3];

    if (arg0->unk7C_12) {
        if (_subaddieskeleton_entrypoint_0(arg0, D_808013A0_chlavahand[rand_iBounded(0, 13)], sp24) != 0) {
            func_800BABB8(0, sp24, 0, arg0->scale, &D_80801330_chlavahand);
        }
    }
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/lava/hand/func_80800AAC_chlavahand.s")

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
