#include "common.h"

typedef struct {
    /* 0x00 */ Unk80132ED0* unk0;
    /* 0x04 */ f32 position[3];
    /* 0x10 */ u8 pad10[0x60];
    /* 0x70 */ u16 unk70;
    /* 0x72 */ u16 unk72;
    union {
        struct {
            /* 0x74 */ u32 unk74_31 : 1;
            /* 0x74 */ u32 unk74_30 : 1;
            /* 0x74 */ u32 pad74 : 30;
        };
        struct {
            /* 0x74 */ u16 unk74lo;
            /* 0x76 */ u16 unk76;
        };
    };
} ChDodgemDoors;

s32 flag_getValue(s32);
void flag_setValueTrue(s32);
void func_80103140(ChDodgemDoors*, u32, u16);
void func_80101FDC(ChDodgemDoors*, u32);
void func_8010A63C(ChDodgemDoors*);
void _subaddieaudioquick_entrypoint_2(ChDodgemDoors*, f32[3], s32*);
f32 time_getDelta(void);
Unk80132ED0* func_800D10D4(s32, s32, f32*, s32, Unk80132ED0*);
void _capod_entrypoint_13(Unk80132ED0*, Unk80132ED0*, u32, u32);
void _gcfrontend_entrypoint_9(s32);
s32 collectable_isSpawned(s32, s32);
extern s32 D_80800360_chdodgemdoors;

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/dodgemdoors/func_80800000_chdodgemdoors.s")
#else
// NONMATCHING: floats load from .rodata instead of R_80800350/R_80800354; t-register order differs
void func_80800000_chdodgemdoors(ChDodgemDoors* arg0)
{
    u32 temp_v0;

    temp_v0 = arg0->unk76;
    arg0->unk76 = ((temp_v0 >> 7) - 0x32) << 7 | (temp_v0 & 0x7F);
    arg0->position[2] = -645.0f;
    func_80103140(arg0, (((u32)arg0->unk76 >> 7) + 0x767) & 0xFFFF, arg0->unk0->unk16);
    func_8010A63C(arg0);
    if (flag_getValue(((u32)arg0->unk76 >> 7) + 0xAB) != 0) {
        func_80101FDC(arg0, 3);
        arg0->position[1] = 275.0f;
    }
}
#endif

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/dodgemdoors/func_808000A0_chdodgemdoors.s")

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/dodgemdoors/func_8080026C_chdodgemdoors.s")
#else
// NONMATCHING: 275.0f loads from .rodata not R_80800358; $f8/$f10/$f16 swapped in the add
void func_8080026C_chdodgemdoors(ChDodgemDoors* arg0)
{
    switch ((u32)arg0->unk72 >> 10) {
    case 1:
        break;
    case 2:
        if (!arg0->unk74_30) {
            _subaddieaudioquick_entrypoint_2(arg0, arg0->position, &D_80800360_chdodgemdoors);
            arg0->unk74_30 = 1;
        }
        if (arg0->position[1] < 275.0f) {
            arg0->position[1] = arg0->position[1] + 175.0f * time_getDelta();
        } else {
            func_80101FDC(arg0, 3);
            flag_setValueTrue(((u32)arg0->unk76 >> 7) + 0xAB);
        }
        break;
    case 3:
        break;
    }
}
#endif

extern ActorData D_80800374_chdodgemdoors;
ActorData* chdodgemdoors_entrypoint_0()
{
    return &D_80800374_chdodgemdoors;
}
