#include "common.h"

extern void ml_vec3f_clear(f32*);
extern void func_80103014(Actor*);
extern s32 _chdoormake_entrypoint_3(Actor*, f32, f32, f32, s32, s32);
extern void _chdoormake_entrypoint_5(Actor*, f32);
extern void _chdoormake_entrypoint_6(Actor*, f32);
extern void _chdoormake_entrypoint_8(Actor*, u32);
extern void _chdoormake_entrypoint_9(Actor*, s32, s32, s32);

void func_80800000_chhagstraindoor(Actor* arg0)
{
    f32 temp_f0;

    temp_f0 = 0.0f;
    ml_vec3f_clear(arg0->position);
    func_80103014(arg0);
    if (arg0->unk74_7 == 0x32) {
        temp_f0 = 180.0f;
    }
    if (_chdoormake_entrypoint_3(arg0, temp_f0, 0.0f, 600.0f, 0x21, 0x403) != 0) {
        _chdoormake_entrypoint_6(arg0, 4.4f);
        _chdoormake_entrypoint_5(arg0, 3.0f);
        if (arg0->unk74_7 == 0x32) {
            _chdoormake_entrypoint_8(arg0, 0xD);
            _chdoormake_entrypoint_9(arg0, 0, 1, 0x10);
        }
    }
}

void func_80103140(Actor*, u16, u16);
s32 _chdoor_entrypoint_1(Actor*, s32, s32);

void func_808000D4_chhagstraindoor(Actor* arg0, s32 arg1, s32 arg2)
{
    if (arg1 == 0x95) {
        func_80103140(arg0, (arg0->unk74_7 == 0x32) ? 0x94F : 0x950, 0);
    }
    _chdoor_entrypoint_1(arg0, arg1, arg2);
}

extern ActorData D_80800150_chhagstraindoor;
ActorData* chhagstraindoor_entrypoint_0()
{
    return &D_80800150_chhagstraindoor;
}
