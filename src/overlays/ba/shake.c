#include "ba/shake.h"

typedef struct {
    f32 unk0;
    f32 unk4;
    f32 unk8;
} BaShakeStruct1;

typedef struct {
    f32 unk0;
    f32 unk4;
} BaShakeStruct2;

extern BaShakeStruct1 D_80800100_bashake[];
extern BaShakeStruct2 D_8080013C_bashake[];

void player_getCoords(PlayerState *, f32[3]);
s32 func_800E1610(s32, f32, f32, f32 *);
void _bamotor_entrypoint_1(PlayerState *, f32, f32, f32);

void bashake_entrypoint_0(PlayerState *self, s32 arg1, s32 arg2) {
    f32 sp24[3];

    player_getCoords(self, sp24);
    func_800E1610(0, D_80800100_bashake[arg1].unk0, D_8080013C_bashake[arg2].unk0, sp24);
    _bamotor_entrypoint_1(self, D_80800100_bashake[arg1].unk4, D_80800100_bashake[arg1].unk8, D_8080013C_bashake[arg2].unk4);
}

void bashake_entrypoint_1(PlayerState *self, s32 arg1, s32 arg2) {
    f32 sp1C[3];

    player_getCoords(self, sp1C);
    func_800E1610(0, D_80800100_bashake[arg1].unk0, D_8080013C_bashake[arg2].unk0, sp1C);
}
