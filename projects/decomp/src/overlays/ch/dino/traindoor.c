#include "common.h"

void actor_mark_delete(Actor *);
s32 func_80103140(Actor *, u16, u16);
void ml_vec3f_clear(f32 *);
void func_80103014(Actor *);
s32 _chdoormake_entrypoint_3(Actor *, f32, f32, f32, s32, s32);
void _chdoormake_entrypoint_5(Actor *, f32);
void _chdoormake_entrypoint_6(Actor *, f32);
void _chdoormake_entrypoint_8(Actor *, u32);
void _chdoormake_entrypoint_9(Actor *, s32, s32, s32);
void _chdoormake_entrypoint_12(Actor *, s32, s32);
s32 flag_getValue(s32);
s32 _glcutDll_entrypoint_19(u32);
s32 _chdoor_entrypoint_1(Actor *, s32, s32);

void func_80800000_chdinotraindoor(Actor *arg0)
{
    f32 angle;

    angle = arg0->rotation[1];
    if (arg0->unk74_7 == 0x32) {
        angle += 180.0f;
    }
    ml_vec3f_clear(arg0->position);
    func_80103014(arg0);
    if (_chdoormake_entrypoint_3(arg0, angle, 0.0f, arg0->scale * 600.0f, 0x20, 0x164) != 0) {
        _chdoormake_entrypoint_5(arg0, 3.5f);
        _chdoormake_entrypoint_6(arg0, 4.0f);
        _chdoormake_entrypoint_12(arg0, 0, 0x3C);
        if (arg0->unk74_7 == 0x32) {
            _chdoormake_entrypoint_8(arg0, 5);
            _chdoormake_entrypoint_9(arg0, 0, 0xA, 0x910);
        }
    }
    if (flag_getValue(0x164) != 0) {
        if (_glcutDll_entrypoint_19(0x3C) == 0) {
            actor_mark_delete(arg0);
        }
    }
}

s32 func_80800120_chdinotraindoor(Actor *arg0, s32 arg1, s32 arg2)
{
    switch (arg1) {
    case 0x95:
        func_80103140(arg0, (u16)((arg0->unk74_7 == 0x32) ? 0x949 : 0x94A), 0);
        break;
    case 0x9D:
        actor_mark_delete(arg0);
        break;
    }
    return _chdoor_entrypoint_1(arg0, arg1, arg2);
}

extern ActorData D_808001D0_chdinotraindoor;
ActorData* chdinotraindoor_entrypoint_0()
{
    return &D_808001D0_chdinotraindoor;
}
