#include "common.h"

#include "ch/exploder.h"
#include "core2/1EB3750.h"

void actor_mark_delete(Actor*);
s32 func_800BABB8(s32, f32*, f32*, f32, s32*);
void func_800C4AF0(f32 *, void*);
extern s32 D_808000F0_chcrackarchwall[];
extern s32 D_80800130_chcrackarchwall[];

s32 func_80800000_chcrackarchwall(Actor *arg0, s32 arg1, f32 arg2)
{
    switch (arg1) {
    case 0x95:
        if (flag_getValue(arg0->unk74_7)) {
            actor_mark_delete(arg0);
        }
        break;
    case 0x40:
        flag_setValueTrue(arg0->unk74_7);
        _chexploder_entrypoint_3(arg0, arg0->position, 0xC);
        break;
    case 0x90:
        func_800BABB8(0, arg0->position, arg0->position, arg0->scale, D_808000F0_chcrackarchwall);
        func_800C4AF0(arg0->position, D_80800130_chcrackarchwall);
        break;
    default:
        return 0;
    }
    return 1;
}

extern ActorData D_80800144_chcrackarchwall;
ActorData* chcrackarchwall_entrypoint_0()
{
    return &D_80800144_chcrackarchwall;
}
