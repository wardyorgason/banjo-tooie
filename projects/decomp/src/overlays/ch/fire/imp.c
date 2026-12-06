#include "common.h"

extern ActorData D_808001F8_chfireimp;
ActorData* chfireimp_entrypoint_0()
{
    return &D_808001F8_chfireimp;
}
s32 _sucoasterfly_entrypoint_1(Actor *, s32);
f32 *_sucoasterfly_entrypoint_5(Actor *);
void func_8010A3E8(Actor *, f32);

void func_8080000C_chfireimp(Actor *arg0)
{
    if (_sucoasterfly_entrypoint_1(arg0, 4)) {
        *_sucoasterfly_entrypoint_5(arg0) = 3.4f;
    }
    func_8010A3E8(arg0, 0.65f);
}

void _sucoasterfly_entrypoint_3(Actor *);
s32 timer_reachedZero_dupe(f32 *);
void func_8010D640(f32 *);
int position_isWithinRangeOf(f32 *, f32, f32[3]);
f32 rand_fBounded(f32, f32);
void _subaddieaudioquick_entrypoint_2(Actor *, f32[3], s32 *);
extern s32 D_80800240_chfireimp[];

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/fire/imp/func_8080005C_chfireimp.s")
#else
// NONMATCHING: stack slot layout/frame size (56 vs 48), jump table label, float constant labels
void func_8080005C_chfireimp(Actor *arg0)
{
    f32 sp1C[3];
    f32 *pos;
    f32 *timer;
    s32 active;

    timer = _sucoasterfly_entrypoint_5(arg0);
    active = 1;
    _sucoasterfly_entrypoint_3(arg0);
    switch (arg0->unk70_10) {
    case 10:
    case 11:
    case 12:
    case 13:
    case 14:
    case 15:
    case 16:
        active = 0;
        break;
    }
    if (active) {
        if (timer_reachedZero_dupe(timer)) {
            func_8010D640(sp1C);
            pos = arg0->position;
            if (position_isWithinRangeOf(pos, 1800.0f, sp1C)) {
                *timer = rand_fBounded(2.4f, 3.4f);
                _subaddieaudioquick_entrypoint_2(arg0, pos, D_80800240_chfireimp);
            }
        }
    }
}
#endif
