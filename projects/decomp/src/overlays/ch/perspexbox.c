#include "common.h"

extern s32 D_80800090_chperspexbox[];
extern s32 D_80800124_chperspexbox[];

s32 func_800BABB8(s32, f32[3], f32[3], f32, s32[]);
void _subaddieaudioquick_entrypoint_2(Actor *, f32[3], s32 *);
void func_800FC6B0(u32);
void actor_mark_delete(Actor *);

s32 func_80800000_chperspexbox(Actor *this, s32 arg1, s32 arg2) {
    if (arg1 == 7) {
        func_800BABB8(0, this->position, this->position, this->scale, D_80800090_chperspexbox);
        _subaddieaudioquick_entrypoint_2(this, this->position, D_80800124_chperspexbox);
        func_800FC6B0(0x18);
        actor_mark_delete(this);
        return 1;
    }
    return 0;
}

extern ActorData D_80800138_chperspexbox;
ActorData* chperspexbox_entrypoint_0()
{
    return &D_80800138_chperspexbox;
}
