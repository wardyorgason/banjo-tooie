#include "common.h"

void func_80800000_chtemplebrokendoorpiece(s32 arg0) 
{
}
extern s32 D_80800100_chtemplebrokendoorpiece[];
extern s32 D_80800114_chtemplebrokendoorpiece[];

s32 func_800BABB8(s32, f32[3], f32[3], f32, s32[]);
void _subaddieaudioquick_entrypoint_2(Actor*, f32[3], s32*);
void flag_setValueTrue(s32);
void ml_vec3f_copy(f32 dst[3], f32 src[3]);
void ml_translateAngleDist(f32*, f32, f32);
void _chexploder_entrypoint_3(void*, void*, u32);

void func_80800008_chtemplebrokendoorpiece(Actor* arg0)
{
    func_800BABB8(0, arg0->position, arg0->position, arg0->scale, D_80800114_chtemplebrokendoorpiece);
    _subaddieaudioquick_entrypoint_2(arg0, arg0->position, D_80800100_chtemplebrokendoorpiece);
    flag_setValueTrue(0xC9);
}

s32 func_80800068_chtemplebrokendoorpiece(Actor* arg0, s32 arg1, s32 arg2)
{
    f32 sp1C[3];

    if (arg1 == 0x40)
    {
        ml_vec3f_copy(sp1C, arg0->position);
        ml_translateAngleDist(sp1C, arg0->rotation[1], 400.0f);
        sp1C[1] -= 100.0f;
        _chexploder_entrypoint_3(arg0, sp1C, 0xC);
        func_80800008_chtemplebrokendoorpiece(arg0);
    }
    else
    {
        return 0;
    }
    return 1;
}

extern ActorData D_8080015C_chtemplebrokendoorpiece;
ActorData* chtemplebrokendoorpiece_entrypoint_0()
{
    return &D_8080015C_chtemplebrokendoorpiece;
}
