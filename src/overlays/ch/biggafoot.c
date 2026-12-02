#include "ch/biggafoot.h"

void func_80102FDC(Actor*, f32);
s32 _subaddiedialog_entrypoint_7(Actor*, s32, s32*);
s32 func_800BBCB8(f32[3], f32[3], f32, s32, s32*);
u8 func_800C4350(u8, f32*, s16*);
void func_800C32C4(u8 id, s32);
void func_800C3BDC(u8 id);
void func_80102424(Actor*, s32);
void _capod_entrypoint_20(Unk80132ED0 *, s32, s32);
u32 character_getActiveIndex(void);
s32 func_800F6438(u32);
void character_getCoords(s32, f32[3]);
f32 func_80102D78(Actor*, f32*);
void func_80102BF8(Actor*, f32, f32, f32);
void* func_80101080(void);
Actor* func_80106790(Unk80132ED0 *);
void _chexploder_entrypoint_9(Actor*, s32, s32);
void _chexploder_entrypoint_6(Actor*, f32, f32);

extern s32 D_80801198_chbiggafoot[];
extern s32 D_80801244_chbiggafoot[];
extern s16 D_80801224_chbiggafoot[];
extern u8 D_80801038_chbiggafoot[];
extern s16 D_80801030_chbiggafoot;

void func_80800CDC_chbiggafoot(Actor *arg0);

extern ActorData D_80801094_chbiggafoot;
ActorData* chbiggafoot_entrypoint_0()
{
    return &D_80801094_chbiggafoot;
}
extern ActorData D_808010DC_chbiggafoot;
ActorData* chbiggafoot_entrypoint_1()
{
    return &D_808010DC_chbiggafoot;
}
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/biggafoot/func_80800018_chbiggafoot.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/biggafoot/func_80800100_chbiggafoot.s")

void func_808004B0_chbiggafoot(s32 arg0)
{
    flag_setValueFalse(FLAG2_6CD_UNK);
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/biggafoot/func_808004D4_chbiggafoot.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/biggafoot/func_80800840_chbiggafoot.s")

void func_808008D4_chbiggafoot(Actor *arg0) {
    _subaddiedialog_entrypoint_7(arg0, (s32)arg0->position, D_80801198_chbiggafoot);
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/biggafoot/func_808008FC_chbiggafoot.s")

void func_80800980_chbiggafoot(Actor *arg0) {
    f32 sp1C[3];

    if (func_800F6438(character_getActiveIndex())) {
        character_getCoords(character_getActiveIndex(), sp1C);
        arg0->unk54 = func_80102D78(arg0, sp1C);
        func_80102BF8(arg0, 0.15f, 5.0f, 120.0f);
    }
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/biggafoot/func_808009EC_chbiggafoot.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/biggafoot/func_80800A9C_chbiggafoot.s")

void func_80800BA4_chbiggafoot(Actor *arg0) {
    func_80102424(arg0, 6);
    arg0->unk3C = NULL;
    arg0->unk6C_0 = 0;
    *(f32 *)&arg0->actorData[3] = 1.0f;
    _capod_entrypoint_20(arg0->unk0, D_80801030_chbiggafoot, 0x10);
    func_80800CDC_chbiggafoot(arg0);
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/biggafoot/func_80800C04_chbiggafoot.s")

void func_80800CDC_chbiggafoot(Actor *arg0) {
    u8 id;

    id = func_800C4350(0, NULL, D_80801224_chbiggafoot);
    func_800C32C4(id, D_80801038_chbiggafoot[arg0->unk6C_0]);
    func_800C3BDC(id);
}

void func_80800D38_chbiggafoot(Actor *arg0) {
    func_80102FDC(arg0, 1.4f);
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/biggafoot/func_80800D5C_chbiggafoot.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/biggafoot/func_80800E2C_chbiggafoot.s")

void func_80800E98_chbiggafoot(Actor *arg0) {
    func_800BBCB8(arg0->position, NULL, arg0->scale, 1, D_80801244_chbiggafoot);
}
