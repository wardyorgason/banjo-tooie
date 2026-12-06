#include "ba/flamethrower.h"

typedef struct {
    void *unk0;
    f32 unk4;
    f32 unk8;
    u8 unkC;
} BaFlamethrowerData;

typedef struct {
    u8 pad0[0x88];
    BaFlamethrowerData *unk88;
} BaFlamethrowerPlayer;

#define FTD(s) (((BaFlamethrowerPlayer *)(s))->unk88)

f32 func_800F15F8(f32, f32, f32);
void _baflameline_entrypoint_6(PlayerState *, f32);

s32 baflamethrower_entrypoint_0(void) 
{
    return 0x10;
}

void func_80800008_baflamethrower(PlayerState *self)
{
    f32 sp2C[3];
    f32 sp20[3];

    ((void (*)(PlayerState *, f32 *, f32 *))FTD(self)->unk0)(self, sp2C, sp20);
    _baflameline_entrypoint_4(self, sp2C);
    _baflameline_entrypoint_5(self, sp20);
    _baflameline_entrypoint_6(self, FTD(self)->unk4);
    FTD(self)->unk4 = func_800F15F8(FTD(self)->unk4, FTD(self)->unk8, 20.0f);
}

void func_80800088_baflamethrower(PlayerState *self, s32 arg1)
{
    BaFlamethrowerData *d = FTD(self);
    s32 state = d->unkC;

    if ((state == 1 || state == 3) && arg1 == 3) {
        return;
    }
    d->unkC = arg1;
    if (arg1 == 0) {
        return;
    }
    switch (arg1) {
    case 1:
        FTD(self)->unk8 = 0.0f;
        FTD(self)->unk4 = FTD(self)->unk8;
        func_80800008_baflamethrower(self);
        break;
    case 2:
        FTD(self)->unk4 = 150.0f;
        FTD(self)->unk8 = 300.0f;
        func_80800008_baflamethrower(self);
        break;
    case 3:
        FTD(self)->unk8 = 150.0f;
        _baflameline_entrypoint_1(self);
        break;
    }
}

void baflamethrower_entrypoint_1(PlayerState* self)
{
    func_80800088_baflamethrower(self, 0);
    _baflameline_entrypoint_2(self);
}

void baflamethrower_entrypoint_2(PlayerState *self, s32 *arg1)
{
    _baflameline_entrypoint_3(self);
    FTD(self)->unk0 = arg1;
    FTD(self)->unkC = 0;
    func_80800088_baflamethrower(self, 1);
}

void baflamethrower_entrypoint_3(PlayerState* self)
{
    func_80800088_baflamethrower(self, 0x2);
}

void baflamethrower_entrypoint_4(PlayerState* self)
{
    func_80800088_baflamethrower(self, 0x3);
}

void baflamethrower_entrypoint_5(PlayerState *self)
{
    switch (FTD(self)->unkC) {
    case 1:
        break;
    case 2:
        func_80800008_baflamethrower(self);
        break;
    case 3:
        func_80800008_baflamethrower(self);
        if (FTD(self)->unk4 == FTD(self)->unk8) {
            func_80800088_baflamethrower(self, 1);
        }
        break;
    }
    _baflameline_entrypoint_7(self);
}
