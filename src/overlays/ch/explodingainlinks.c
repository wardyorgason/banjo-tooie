#include "common.h"
#include "ch/exploder.h"
#include "core2/1E93440.h"
#include "core2/1E9A960.h"
#include "core2/1EC8070.h"
#include "core2/1EDA900.h"
#include "core2/1EDAEA0.h"
#include "core2/1EDFED0.h"

extern s32 D_808001B8_chexplodingchainlinks[];

void func_8080010C_chexplodingchainlinks(Actor *arg0, f32 *arg1);

extern ActorData D_80800170_chexplodingchainlinks;
ActorData* chexplodingchainlinks_entrypoint_0()
{
    return &D_80800170_chexplodingchainlinks;
}
void func_8080000C_chexplodingchainlinks(s32 arg0) 
{
}
void func_80800014_chexplodingchainlinks(s32 arg0)
{
    _subaddieDll_entrypoint_7(arg0,0xB);
}

void func_80800034_chexplodingchainlinks(Actor *arg0, void *arg1)
{
    f32 sp1C[3];

    func_800E3A58((Vec3f *)sp1C);
    arg0->rotation[1] = sp1C[1];
    func_80101870(arg0, arg1);
}

s32 func_80800070_chexplodingchainlinks(Actor *arg0, s32 arg1, s32 arg2)
{
    f32 sp24[3];

    switch (arg1) {
    case 5:
        func_80101038(sp24);
        func_8080010C_chexplodingchainlinks(arg0, sp24);
        _chexploder_entrypoint_3(arg0, sp24, 8);
        break;
    case 0x90:
        _chexploder_entrypoint_6(func_80106790(func_80101080()), 300.0f, 400.0f);
        break;
    default:
        return 0;
    }
    return 1;
}

void func_8080010C_chexplodingchainlinks(Actor *arg0, f32 *arg1)
{
    f32 sp24[3];

    ml_vec3f_copy(sp24, arg0->position);
    sp24[1] = arg1[1];
    func_800BBCB8(sp24, sp24, 0.8f, 4, D_808001B8_chexplodingchainlinks);
}
