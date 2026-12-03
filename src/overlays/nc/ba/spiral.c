#include "nc/ba/spiral.h"
#include "core2/1EC8070.h"

typedef struct {
    u8 pad0[0x48];
    u8 *unk48;
} SpiralPlayer;

void func_80111B8C(PlayerState *, f32, f32);
void func_80115858(PlayerState *, s32);
void func_80115870(PlayerState *, f32);
void func_801107F0(PlayerState *, f32 *);
void func_801107B0(PlayerState *, f32 *);
void func_80110790(PlayerState *, f32 *);
void func_80110A68(PlayerState *, f32 *, f32 *);
void func_80110F44(PlayerState *);
s32 func_80111CC8(PlayerState *, f32 *);
s32 func_801138A0(PlayerState *);
s32 func_801138F4(PlayerState *);
s32 func_80115580(PlayerState *, f32 *);
void func_80112D08(PlayerState *, s32, f32, f32);
f32 func_80112C3C(PlayerState *, f32);
f32 func_80115358(PlayerState *, f32);
f32 func_80115750(PlayerState *, f32);

s32 ncbaspiral_entrypoint_0() 
{
    return 0x10;
}

void func_80800008_ncbaspiral(PlayerState* arg0, f32* arg1)
{
    func_80112524(arg0,arg1);
}

void func_80800028_ncbaspiral(PlayerState* arg0, f32* arg1)
{
    func_80112524(arg0,arg1);
}

void ncbaspiral_entrypoint_1(PlayerState *arg0)
{
    func_80111B8C(arg0, 4.0f, 8.0f);
    func_801124D0(arg0, 1);
    func_80115858(arg0, 1);
    func_80115870(arg0, 5.0f);
    ml_vec3f_clear(((SpiralPlayer *)arg0)->unk48 + 4);
    *(s32 *)((SpiralPlayer *)arg0)->unk48 = -1;
}

void ncbaspiral_entrypoint_2(s32 arg0) 
{
}
void ncbaspiral_entrypoint_3(PlayerState *arg0)
{
    f32 sp54[3];
    f32 sp48[3];
    f32 sp3C[3];
    f32 sp30[3];
    f32 sp2C;
    f32 sp24[2];
    f32 sp20;

    func_80800028_ncbaspiral(arg0, sp54);
    func_801107F0(arg0, sp3C);
    ml_getdiff_vec3f(sp48, sp3C, sp54);
    sp2C = ml_vec3f_magnitude(sp48);
    func_800F1A88(sp48, sp24);
    sp2C = func_80115358(arg0, sp2C);
    sp24[0] = func_80115750(arg0, sp24[0]);
    func_800F1E6C(((SpiralPlayer *)arg0)->unk48 + 4, sp54, &sp20);
    func_80112D08(arg0, 5, sp20 - 10.0f, sp20 + 10.0f);
    sp24[1] = func_80112C3C(arg0, sp24[1]);
    func_800EEBF0(sp48, sp24, sp2C);
    ml_vec3f_sum(sp3C, sp54, sp48);
    if (func_80111CC8(arg0, sp3C)) {
        if (func_801138A0(arg0) || func_80115580(arg0, sp54)) {
            if (func_801138F4(arg0)) {
                func_80110F44(arg0);
            }
        }
    }
    func_80800008_ncbaspiral(arg0, sp54);
    func_80110A68(arg0, sp30, sp54);
    func_80110790(arg0, sp30);
}

void ncbaspiral_entrypoint_4(PlayerState *arg0, f32 *arg1)
{
    ml_vec3f_copy(((SpiralPlayer *)arg0)->unk48 + 4, arg1);
    *(s32 *)((SpiralPlayer *)arg0)->unk48 = -1;
}

void ncbaspiral_entrypoint_5(PlayerState *arg0, s32 arg1)
{
    s32 sp2C;
    f32 sp1C[4];

    if (arg1 == *(s32 *)((SpiralPlayer *)arg0)->unk48) {
        return;
    }
    func_800A5800(arg1);
    _cadbfunc_entrypoint_24(&sp2C);
    func_801107B0(arg0, sp1C);
    _gspropctrl_entrypoint_11(_gccubesearch_entrypoint_1(sp2C + 0x1D1, sp1C), ((SpiralPlayer *)arg0)->unk48 + 4);
    *(s32 *)((SpiralPlayer *)arg0)->unk48 = arg1;
}
