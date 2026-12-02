#include "common.h"

void ml_vec3f_copy(f32 *, f32 *);
void ml_translateAngleDist(f32 *, f32, f32);
void _chexploder_entrypoint_3(void *, void *, u32);
void _chexploder_entrypoint_12(Actor *, s32);
void _chexploder_entrypoint_13(s32, u32);
void *func_80101080(void);
Actor *func_80106790(void *);
void flag_setValueTrue(s32);
void _chtntdetonator_entrypoint_1(Actor *, s32);
void func_808000F4_chtntminecelldoor(Actor *arg0);

extern ActorData D_80800140_chtntminecelldoor;
ActorData* chtntminecelldoor_entrypoint_0()
{
    return &D_80800140_chtntminecelldoor;
}
void func_8080000C_chtntminecelldoor(s32 arg0)
{
    _subaddiefade_entrypoint_14();
    func_8010A63C(arg0);
}
s32 func_80800034_chtntminecelldoor(Actor *arg0, s32 arg1, s32 arg2)
{
    f32 sp1C[3];

    switch (arg1)
    {
    case 5:
        ml_vec3f_copy(sp1C, arg0->position);
        ml_translateAngleDist(sp1C, arg0->rotation[1], 100.0f);
        sp1C[1] += 25.0f;
        _chexploder_entrypoint_3(arg0, sp1C, 0x28);
        break;
    case 0x90:
        func_808000F4_chtntminecelldoor(arg0);
        break;
    case 0x95:
        _chtntdetonator_entrypoint_1(arg0, 0x85);
        break;
    default:
        return 0;
    }
    return 1;
}

void func_808000F4_chtntminecelldoor(Actor *arg0)
{
    Actor *sp1C;

    sp1C = func_80106790(func_80101080());
    _chexploder_entrypoint_13((s32)sp1C, 1);
    _chexploder_entrypoint_12(sp1C, 0x3C);
    flag_setValueTrue(0x85);
}
