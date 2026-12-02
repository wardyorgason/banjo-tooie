#include "common.h"
#include "core2/1E93440.h"
#include "core2/1EB2840.h"
#include "core2/1EB3750.h"
#include "core2/1EB5980.h"
#include "core2/1EBCFC0.h"
#include "core2/1EC8070.h"
#include "core2/1ED8C80.h"
#include "core2/1EDB4D0.h"

extern s32 D_80800288_chhotwatersteam[];

void func_800CD08C(s32, f32 *);
s32 func_808001E8_chhotwatersteam(Actor *arg0);
void func_808000D8_chhotwatersteam(Actor *arg0);
s32 func_8080014C_chhotwatersteam(Actor *arg0, f32 *arg1);

extern ActorData D_80800240_chhotwatersteam;
ActorData* chhotwatersteam_entrypoint_0()
{
    return &D_80800240_chhotwatersteam;
}
void func_8080000C_chhotwatersteam(Actor *arg0)
{
    if (!func_808001E8_chhotwatersteam(arg0)) {
        func_800FFA88(arg0->unk0);
    }
}

void func_8080003C_chhotwatersteam(Actor *arg0)
{
    if (!func_808001E8_chhotwatersteam(arg0)) {
        func_800FFA88(arg0->unk0);
        return;
    }
    switch (arg0->unk70_10) {
    case 1:
        func_808000D8_chhotwatersteam(arg0);
        break;
    case 2:
        if (timer_reachedZero(&arg0->unk58)) {
            func_80101FDC(arg0, 1);
        }
        break;
    }
}

s32 func_808000C4_chhotwatersteam(s32 arg0, s32 arg1, s32 arg2) 
{
    return 0;
}
void func_808000D8_chhotwatersteam(Actor *arg0)
{
    f32 sp24[3];

    func_800CD08C(arg0->unk70_25 - 1, sp24);
    sp24[1] = arg0->position[1];
    if (func_8080014C_chhotwatersteam(arg0, sp24)) {
        func_80101FDC(arg0, 2);
        arg0->unk58 = rand_fBounded(0.3f, 0.4f);
    }
}

s32 func_8080014C_chhotwatersteam(Actor *arg0, f32 *arg1)
{
    f32 sp2C[3];
    f32 sp20[3];

    if (func_800E3E8C((s32)arg1, 500.0f)) {
        ml_vec3f_copy(sp2C, arg1);
        sp2C[1] -= 400.0f;
        ml_vec3f_copy(sp20, arg1);
        sp20[1] -= 20.0f;
        func_800BBCB8(sp20, sp2C, 1.0f, 1, D_80800288_chhotwatersteam);
        return 1;
    }
    return 0;
}

s32 func_808001E8_chhotwatersteam(Actor *arg0)
{
    if (arg0->unk74_7 == 0x33) {
        return !flag_getValue(0x31B);
    }
    return 1;
}
