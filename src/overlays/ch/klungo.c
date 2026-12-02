#include "common.h"

typedef struct {
    u8 pad0[0x1A];
    s16 unk1A;
    u8 pad1C[0x46 - 0x1C];
    s16 unk46;
    u8 unk48;
} KlungoMem;

typedef struct {
    u8 pad0[0x24];
    f32 unk24;
} Klungo24;

void *actor_getAdditionalMem(Actor *, u32);
void _subaddieaudioquick_entrypoint_2(Actor *, f32[3], s32 *);
void _subaddieaudioquick_entrypoint_3(Actor *, f32 *, u32 *, f32);
s8 _subaddieaudioloop_entrypoint_3(u8);
s32 _subaddiedialog_entrypoint_11(Unk80132ED0 *, u32, u32, f32 *, u32);
void _susubgame_entrypoint_4(Actor *, void *);
void func_80105230(Actor *, void *);
void _susubgame_entrypoint_3(Actor *, void *, s32, s32);
void _susubgame_entrypoint_5(Actor *, void *, s32, s32, s32);
void ml_vec3f_clear(f32 vec[3]);
f32 func_80102D78(Actor *, f32 *);
void func_80102BF8(Actor *, f32, f32, f32);
void func_8010D600(f32 *);
void func_800F4B20(s32);
u32 character_getActiveIndex(void);
void _suexpression_entrypoint_8(Actor *, u32);
void _sudeflect_entrypoint_0(f32 *, f32, f32, s32);
f32 func_8010203C(Actor *, s32);
void func_80101CDC(Actor *, f32);
void func_80802FCC_chklungo(Actor *arg0);
void func_80802558_chklungo(Actor *arg0);

typedef struct {
    s16 unk0;
    u8 pad2[0x82];
} KlungoMapEntry;
extern KlungoMapEntry D_808038A0_chklungo[];
extern s32 D_80803D18_chklungo[];
extern u32 D_80803C98_chklungo[];
extern u32 D_80803CA8_chklungo[];
extern u8 D_80803D38_chklungo[];

extern ActorData D_80803B6C_chklungo;
ActorData* chklungo_entrypoint_0()
{
    return &D_80803B6C_chklungo;
}
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/klungo/func_8080000C_chklungo.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/klungo/func_808002D0_chklungo.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/klungo/func_8080101C_chklungo.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/klungo/func_808010E0_chklungo.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/klungo/func_808011B4_chklungo.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/klungo/func_80801220_chklungo.s")

void func_8080162C_chklungo(Actor *arg0) {
    KlungoMem *mem = actor_getAdditionalMem(arg0, 0);

    func_80802FCC_chklungo(arg0);
    func_80802558_chklungo(arg0);
    if (mem->unk1A == 0) {
        _suexpression_entrypoint_8(arg0, 1);
    }
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/klungo/func_80801680_chklungo.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/klungo/func_80801744_chklungo.s")

void func_80801848_chklungo(Actor *arg0, s32 arg1, s32 arg2) {
    _susubgame_entrypoint_3(arg0, (u8 *)actor_getAdditionalMem(arg0, 0) + 0x88, arg1, arg2);
}

void func_80801888_chklungo(Actor *arg0) {
    f32 sp1C[3];

    func_8010D600(sp1C);
    arg0->unk54 = func_80102D78(arg0, sp1C);
    func_80102BF8(arg0, 0.15f, 4.0f, 200.0f);
}

void func_808018D4_chklungo(Actor *arg0) {
    f32 sp1C[3];

    ml_vec3f_clear(sp1C);
    arg0->rotation[1] = arg0->unk54 = func_80102D78(arg0, sp1C);
}

void func_80801910_chklungo(Actor *arg0) {
    _sudeflect_entrypoint_0(arg0->position, arg0->scale * 100.0f, arg0->scale * 130.0f, 2);
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/klungo/func_80801964_chklungo.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/klungo/func_808020F0_chklungo.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/klungo/func_8080220C_chklungo.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/klungo/func_8080231C_chklungo.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/klungo/func_808023A4_chklungo.s")

s32 func_8080242C_chklungo(void) {
    s32 map = map_getCurrent();
    s32 i;

    for (i = 0; i < 3; i++) {
        if (map == D_808038A0_chklungo[i].unk0) {
            return i;
        }
    }
    return -1;
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/klungo/func_80802480_chklungo.s")

void func_80802558_chklungo(Actor *arg0) {
    _susubgame_entrypoint_4(arg0, (u8 *)actor_getAdditionalMem(arg0, 0) + 0x88);
}

void func_80802588_chklungo(Actor *arg0, s32 arg1, s32 arg2) {
    _susubgame_entrypoint_5(arg0, (u8 *)actor_getAdditionalMem(arg0, 0) + 0x88, arg1, arg2, 0);
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/klungo/func_808025CC_chklungo.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/klungo/func_80802634_chklungo.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/klungo/func_808026CC_chklungo.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/klungo/func_80802798_chklungo.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/klungo/func_80802864_chklungo.s")

void func_808028E8_chklungo(Actor *arg0) {
    _subaddieaudioquick_entrypoint_3(arg0, arg0->position, D_80803C98_chklungo, 0.0f);
}

void func_80802914_chklungo(Actor *arg0) {
    _subaddieaudioquick_entrypoint_3(arg0, arg0->position, D_80803CA8_chklungo, 0.0f);
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/klungo/func_80802940_chklungo.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/klungo/func_8080299C_chklungo.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/klungo/func_80802B10_chklungo.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/klungo/func_80802B84_chklungo.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/klungo/func_80802DF4_chklungo.s")

void func_80802F30_chklungo(Actor *arg0) {
    _subaddieaudioquick_entrypoint_2(arg0, arg0->position, D_80803D18_chklungo);
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/klungo/func_80802F58_chklungo.s")

void func_80802FCC_chklungo(Actor *arg0) {
    KlungoMem *mem = actor_getAdditionalMem(arg0, 0);
    mem->unk48 = _subaddieaudioloop_entrypoint_3(mem->unk48);
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/klungo/func_80803000_chklungo.s")

void func_8080305C_chklungo(Actor *arg0) {
    KlungoMem *mem = actor_getAdditionalMem(arg0, 0);

    if (mem->unk46 != 0) {
        func_800F4B20(character_getActiveIndex());
        mem->unk46 = 0;
    }
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/klungo/func_808030A4_chklungo.s")

void func_80803158_chklungo(Actor *arg0, u32 arg1, u32 arg2) {
    _subaddiedialog_entrypoint_11(arg0->unk0, arg1, arg2, arg0->position, 0xAB);
}

void func_8080318C_chklungo(Actor *arg0) {
    f32 t = 300.0f / ((Klungo24 *)arg0)->unk24;

    func_80101CDC(arg0, func_8010203C(arg0, arg0->unk70_10) * t);
}

f32 func_808031E4_chklungo(Klungo24 *arg0) {
    f32 t = arg0->unk24 / 300.0f;
    return 400.0f * t;
}

void func_80803208_chklungo(Actor *arg0) {
    func_80105230(arg0, D_80803D38_chklungo);
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/klungo/func_8080322C_chklungo.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/klungo/func_80803304_chklungo.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/klungo/func_80803390_chklungo.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/klungo/func_80803464_chklungo.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/klungo/func_808034CC_chklungo.s")
