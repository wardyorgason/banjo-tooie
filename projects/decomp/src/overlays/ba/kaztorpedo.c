#include "common.h"

#include "ba/playerstate.h"

typedef struct {
    f32 unk0;
    f32 unk4;
    f32 unk8;
    u8 unkC;
    u8 padD[3];
    f32 unk10;
    f32 unk14;
    f32 unk18;
    u8 unk1C;
} KazTorpedo;

/* PlayerState field 0xB0 (padding in playerstate.h) */
typedef struct {
    u8 pad0[0xB0];
    KazTorpedo *unkB0;
} KazTorpedoPlayer;

#define KAZ(self) (((KazTorpedoPlayer *)(self))->unkB0)

void func_8009EA08(f32);
s32 func_800C2FDC(u8 id);

s32 bakaztorpedo_entrypoint_0() 
{
    return 0x20;
}

f32 bakaztorpedo_entrypoint_1(PlayerState *self) {
    return KAZ(self)->unk10;
}

void bakaztorpedo_entrypoint_2(PlayerState *self) {
    func_8009EA08(KAZ(self)->unk10);
    func_800C2FDC(KAZ(self)->unk1C);
}

void bakaztorpedo_entrypoint_3(PlayerState *self) {
    KAZ(self)->unk10 = 20.0f;
}

f32 func_8009EA88(void);
s32 func_8009D454(PlayerState *, u8, s32 *);
extern s32 D_80800420_bakaztorpedo;

void bakaztorpedo_entrypoint_4(PlayerState *self) {
    KAZ(self)->unk0 = KAZ(self)->unk4 = KAZ(self)->unk8 = 0.0f;
    KAZ(self)->unk10 = func_8009EA88();
    KAZ(self)->unkC = 1;
    KAZ(self)->unk14 = KAZ(self)->unk18 = 0.0f;
    KAZ(self)->unk1C = func_8009D454(self, 0, &D_80800420_bakaztorpedo);
}

void bakaztorpedo_entrypoint_5(PlayerState *self, f32 arg1, f32 arg2) {
    KAZ(self)->unk4 = arg1;
    KAZ(self)->unk8 = arg2;
}

void bakaztorpedo_entrypoint_6(PlayerState *self, s32 arg1) {
    KAZ(self)->unkC = arg1;
}

void bakaztorpedo_entrypoint_7(PlayerState *self, f32 arg1) {
    KAZ(self)->unk18 = arg1;
}

#include "player.h"
#include "core2/1ECA640.h"
#include "core2/1EBA250.h"
#include "core2/1E6B900.h"


typedef struct {
    u8 pad0[0xB0];
    KazTorpedo *unkB0;
    u8 padB4[0x184 - 0xB4];
    s32 unk184;
} KazTorpedoPlayerFull;

#define KAZ2(self) (((KazTorpedoPlayerFull *)(self))->unkB0)

typedef struct {
    u8 pad0[0x14];
    f32 unk14;
} KazPlayerLocal;

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ba/kaztorpedo/bakaztorpedo_entrypoint_8.s")
#else
// NONMATCHING: frame 0x60 vs 0x68 and every spill slot shifted, the three call results kept as sltiu flags vs re-loaded and tested, the R_80800410/R_80800414 constants land in .rodata, register allocation and scheduling differ; same calls in the same order
void bakaztorpedo_entrypoint_8(PlayerState *self) {
    f32 dt;
    f32 max;
    f32 pos[3];
    f32 scale;
    Unkfunc_800E0960_1 *handler;
    s32 v0;
    s32 v1;
    s32 v2;
    s32 amt;

    dt = time_getDelta();
    switch (KAZ2(self)->unkC) {
    case 2:
    case 3:
        max = 1.0f;
        break;
    case 4:
        max = 3.0f;
        break;
    default:
        max = 0.0f;
        break;
    }
    v0 = func_8008E124(self);
    v1 = func_800C954C();
    v2 = func_800F8004(((KazTorpedoPlayerFull *)self)->unk184);
    if (v0 == 0 && v1 == 0 && v2 == 0) {
        ml_timer_update(&KAZ2(self)->unk10, dt * max);
    }
    if (0.1f < KAZ2(self)->unk10) {
        if (KAZ2(self)->unk10 <= 0.1f) {
            func_800FC660(0x19);
        }
    }
    if (0.0f < KAZ2(self)->unk10) {
        amt = ml_map_f(KAZ2(self)->unk10, 0.0f, 20.0f, 1.0f, 20.99f);
    } else {
        amt = 0;
    }
    func_800D2498(0xCB, amt, 0);
    KAZ2(self)->unk14 = ml_normalizeAngle_f(KAZ2(self)->unk14 + KAZ2(self)->unk18 * dt);
    handler = func_80092AD8(self);
    func_800E0AF0(handler, 1.0f);
    func_800E0AFC(handler, 0x5D, 1.0f, 0.0f, 0.0f, KAZ2(self)->unk14);
    if (player_inWater(self)) {
        player_getCoords(self, pos);
        scale = ml_map_f(KAZ2(self)->unk18, 300.0f, 1200.0f, 0.7f, 1.5f);
        func_800C35E8(KAZ2(self)->unk1C, (s32)pos);
        func_800C31DC(KAZ2(self)->unk1C, scale);
        func_800C3BDC(KAZ2(self)->unk1C);
    }
    KAZ2(self)->unk0 = func_800F15F8(KAZ2(self)->unk0, KAZ2(self)->unk4, dt * 100.0f);
    func_800E0AFC(handler, 0x6C, 1.0f, KAZ2(self)->unk0, 0.0f, 0.0f);
    func_800E0AFC(handler, 0x6C, 1.0f, 0.0f, KAZ2(self)->unk8, 0.0f);
}
#endif
