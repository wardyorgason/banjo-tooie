#include "common.h"

typedef struct {
    s16 unk0;
    u8 pad2[0xE];
} BitContFlagEntry;

extern BitContFlagEntry D_808009B4_chjigsawbitcont[];

void func_80800000_chjigsawbitcont(Actor *arg0, s32 arg1)
{
    func_80101FDC(arg0, arg1);
    if (arg1 == 2) {
        if (!flag_getValue(D_808009B4_chjigsawbitcont[arg0->unk74_7].unk0)) {
            flag_setValueTrue(D_808009B4_chjigsawbitcont[arg0->unk74_7].unk0);
            func_80108B04(arg0, 0);
        }
    }
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/jigsaw/bitcont/func_80800084_chjigsawbitcont.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/jigsaw/bitcont/func_80800214_chjigsawbitcont.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/jigsaw/bitcont/func_808002E4_chjigsawbitcont.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/jigsaw/bitcont/func_8080040C_chjigsawbitcont.s")

extern ActorData D_808009B8_chjigsawbitcont;
ActorData* chjigsawbitcont_entrypoint_0()
{
    return &D_808009B8_chjigsawbitcont;
}
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/jigsaw/bitcont/func_80800570_chjigsawbitcont.s")

extern s32 D_80800A00_chjigsawbitcont[];
void func_8080040C_chjigsawbitcont(Actor *);
s32 func_800E3E8C(s32, f32);
s32 func_8001211C(void);
f32 rand_f(void);
s32 func_800BBCB8(f32[3], f32[3], f32, s32, s32*);
s32 func_8010C9B0(f32[3], u32);
void actor_mark_delete(Actor*);

void func_80800634_chjigsawbitcont(Actor *arg0)
{
    if (func_800E3E8C((s32)arg0->position, 50.0f) && !(func_8001211C() & 3)) {
        if (rand_f() < 0.1f) {
            func_800BBCB8(arg0->position, NULL, 1.0f, 2, D_80800A00_chjigsawbitcont);
        }
    }
    if (func_8010C9B0(arg0->position, 50)) {
        func_8080040C_chjigsawbitcont(arg0);
        actor_mark_delete(arg0);
    }
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/jigsaw/bitcont/func_808006D8_chjigsawbitcont.s")

typedef struct {
    u8 pad0[0x24];
    f32 unk24;
    u8 pad28[0xC];
    f32 unk34;
    f32 unk38;
} BitContUnk868;

void func_80800868_chjigsawbitcont(BitContUnk868 *arg0)
{
    arg0->unk38 = 0.2f;
    arg0->unk34 = -1500.0f;
    arg0->unk24 = 840.0f;
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/jigsaw/bitcont/func_80800890_chjigsawbitcont.s")

extern ActorData D_80800A28_chjigsawbitcont;
ActorData* chjigsawbitcont_entrypoint_1()
{
    return &D_80800A28_chjigsawbitcont;
}
