#include "common.h"

#include "su/baddieaudioloop.h"

extern s32 D_808000A0_chsounder;
extern s32 D_808000AC_chsounder;

void func_80800000_chsounder(Actor* arg0)
{
    switch (arg0->unk74_7) {
    case 0x32:
        _subaddieaudioloop_entrypoint_5(arg0, arg0->position, 1, -1, &D_808000A0_chsounder);
        break;
    case 0x33:
        _subaddieaudioloop_entrypoint_5(arg0, arg0->position, 1, -1, &D_808000AC_chsounder);
        break;
    }
}

void func_80800078_chsounder(s32 arg0) 
{
}
void func_80800080_chsounder(s32 arg0) 
{
}
extern ActorData D_808000BC_chsounder;
ActorData* chsounder_entrypoint_0()
{
    return &D_808000BC_chsounder;
}
