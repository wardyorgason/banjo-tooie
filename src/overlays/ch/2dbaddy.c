#include "common.h"
#include "su/baddieaudioquick.h"
#include "su/baddiejoy.h"
#include "su/baddieDll.h"
#include "core2/1EB5980.h"
#include "core2/1EC8070.h"

typedef struct {
    s16 pos[3];
    s16 unk6;
} Ch2dBaddyNode;

Ch2dBaddyNode *_sucoaster_entrypoint_3(Actor *);
void _sucoaster_entrypoint_10(Actor *, s32);
s32 _sucoaster_entrypoint_13(Actor *);
void func_80800700_ch2dbaddy(Actor *, s32);

extern u32 D_80800AF4_ch2dbaddy;
extern s16 D_80800B00_ch2dbaddy[];

extern ActorData D_80800A9C_ch2dbaddy;
ActorData* ch2dbaddy_entrypoint_0()
{
    return &D_80800A9C_ch2dbaddy;
}
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/2dbaddy/func_8080000C_ch2dbaddy.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/2dbaddy/func_808000A0_ch2dbaddy.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/2dbaddy/func_808002A8_ch2dbaddy.s")

s32 func_808003C4_ch2dbaddy(Actor *arg0)
{
    f32 sp1C[3];

    ml_vec3s_to_vec3f(sp1C, _sucoaster_entrypoint_3(arg0)->pos);
    return func_800EFC7C(arg0->position, sp1C) < 10000.0f;
}

s32 func_8080041C_ch2dbaddy(Actor *arg0)
{
    if (arg0->unk64_29)
    {
        return _subaddiejoy_entrypoint_6(arg0, 0) == 1;
    }
    return _sucoaster_entrypoint_13(arg0) == 1;
}

s32 func_80800468_ch2dbaddy(Actor *arg0)
{
    if (arg0->unk64_29)
    {
        return _subaddiejoy_entrypoint_6(arg0, 0) == 1;
    }
    return 0;
}

void func_808004A8_ch2dbaddy(Actor *arg0)
{
    switch (arg0->unk70_10)
    {
        case 0x15:
            _sucoaster_entrypoint_10(arg0, 3);
            break;
        case 0x13:
            func_80800700_ch2dbaddy(arg0, 0x14);
            break;
    }
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/2dbaddy/func_808004F4_ch2dbaddy.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/2dbaddy/func_80800564_ch2dbaddy.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/2dbaddy/func_80800700_ch2dbaddy.s")

void func_80800820_ch2dbaddy(Actor *arg0)
{
    _subaddieaudioquick_entrypoint_3(arg0, arg0->position, &D_80800AF4_ch2dbaddy, 0.1f);
}

void func_80800850_ch2dbaddy(Actor *arg0)
{
    Ch2dBaddyNode *node = _sucoaster_entrypoint_3(arg0);

    node->unk6 = D_80800B00_ch2dbaddy[rand_iBounded(0, 3)];
}
