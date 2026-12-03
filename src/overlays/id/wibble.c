#include "common.h"
#include "gl/id.h"
#include "core2/1EB2840.h"

/* --- prototypes and data used by this overlay --- */
extern s16 D_8080077E_idwibble;
extern s16 D_8080078E_idwibble;
extern u8 D_80800770_idwibble[];
extern u8 D_80800780_idwibble[];

typedef struct {
    u8 pad0[0xC];   /* 0x00 */
    f32 unkC[3];    /* 0x0C */
    s16 unk18;      /* 0x18 */
    s16 unk1A;      /* 0x1A */
    f32 unk1C;      /* 0x1C */
    f32 unk20;      /* 0x20 */
    f32 unk24;      /* 0x24 */
    f32 unk28;      /* 0x28 */
    f32 unk2C;      /* 0x2C */
    u8 unk30;       /* 0x30 */
    u8 unk31;       /* 0x31 */
    u8 unk32;       /* 0x32 */
    u8 unk33;       /* 0x33 */
    s16 unk34;      /* 0x34 */
    u8 unk36;       /* 0x36 */
    u8 unk37;       /* 0x37 */
} IdWibble;

void _idwibble_entrypoint_0();
void idwibble_entrypoint_0(f32*, s16*, u8*, s32, u8*);
void idwibble_entrypoint_2(IdWibble*, s32, s32, s32, s32);
void idwibble_entrypoint_3(IdWibble*, s32, s32);
void idwibble_entrypoint_4(IdWibble*, s32, s32);
void idwibble_entrypoint_5(IdWibble*, s16);
IdWibble *func_80800324_idwibble(s32);
f32 func_80800000_idwibble(IdWibble*, s16*, f32*);

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/id/wibble/func_80800000_idwibble.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/id/wibble/idwibble_entrypoint_0.s")

void idwibble_entrypoint_1(s32 arg0) 
{
}
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/id/wibble/func_80800324_idwibble.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/id/wibble/idwibble_entrypoint_2.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/id/wibble/idwibble_entrypoint_3.s")

void idwibble_entrypoint_4(IdWibble *arg0, s32 arg1, s32 arg2)
{
    arg0->unk24 += time_getDelta() * arg0->unk2C;
    _glid_entrypoint_0(arg1, arg2, _idwibble_entrypoint_0, (Unk80132ED0 *)arg0);
}

void idwibble_entrypoint_5(IdWibble *arg0, s16 arg1)
{
    arg0->unk34 = arg1;
}
