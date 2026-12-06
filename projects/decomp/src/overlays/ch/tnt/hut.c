#include "common.h"
#include "core2/1EB2840.h"
#include "core2/1EB3750.h"
#include "core2/1E93440.h"
#include "core2/1E9A960.h"
#include "core2/1EC8070.h"
#include "core2/1ED8C80.h"
#include "core2/1EDA900.h"
#include "core2/1EDB4D0.h"
#include "core2/1EDC7B0.h"
#include "core2/1EDFED0.h"
#include "ch/exploder.h"

extern ActorData D_80800220_chtnthut;
extern ActorData D_80800268_chtnthut;
extern ActorData D_808002D8_chtnthut;
extern s32 D_808002D8_chtnthut_unused;

void func_80800170_chtnthut(Actor *arg0);
void _chexploder_entrypoint_10(Actor *, void *);
void _chtntdetonator_entrypoint_1(Actor *, s32);

ActorData* chtnthut_entrypoint_0()
{
    return &D_80800220_chtnthut;
}
void func_8080000C_chtnthut(s32 arg0) 
{
}

void func_80800014_chtnthut(Actor *arg0)
{
    if (((u32)(*(u16 *)((u8 *)arg0 + 0x72)) >> 10) != 2) {
        return;
    }
    arg0->unk58 += time_getDelta();
    if (arg0->unk58 > 0.5f) {
        func_800C4104(0x43F, 0.9f, 0x6D60, arg0->position, 1250.0f, 2500.0f);
        actor_mark_delete(arg0);
    }
}

s32 func_808000B0_chtnthut(Actor *arg0, s32 arg1, s32 arg2)
{
    f32 sp1C[3];

    switch (arg1) {
    case 5:
        ml_vec3f_copy(sp1C, arg0->position);
        ml_translateAngleDist(sp1C, arg0->rotation[1], -100.0f);
        sp1C[1] += 75.0f;
        _chexploder_entrypoint_3(arg0, sp1C, 0);
        break;
    case 0x90:
        func_80800170_chtnthut(arg0);
        break;
    case 0x95:
        _chtntdetonator_entrypoint_1(arg0, 0x84);
        break;
    default:
        return 0;
    }
    return 1;
}

void func_80800170_chtnthut(Actor *arg0)
{
    Actor *a;

    a = func_80106790(func_80101080());
    _chexploder_entrypoint_12(a, 0x3C);
    _chexploder_entrypoint_13((s32)a, 4);
    _chexploder_entrypoint_10(a, &D_808002D8_chtnthut);
    func_800BABB8(0, arg0->position, (f32 *)((u8 *)a + 0x18), arg0->scale, (s32 *)&D_80800268_chtnthut);
    func_80101FDC(arg0, 2);
    func_80103110(arg0, 1);
    flag_setValueTrue(0x84);
}
