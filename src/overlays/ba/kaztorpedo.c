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

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ba/kaztorpedo/bakaztorpedo_entrypoint_8.s")
