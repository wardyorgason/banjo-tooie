#include "common.h"
#include "ch/exploder.h"
#include "su/baddieDll.h"
#include "su/baddieaudioquick.h"
#include "core2/1E93440.h"
#include "core2/1EB3750.h"
#include "core2/1EC8070.h"
#include "core2/1ED8C80.h"
#include "core2/1EE1510.h"
#include "core2/1EE27C0.h"

void func_8080024C_chlagoonbilldrillcover(Actor *);

extern s32 D_80800378_chlagoonbilldrillcover;
extern s32 D_808003B0_chlagoonbilldrillcover;

extern ActorData D_80800330_chlagoonbilldrillcover;
ActorData* chlagoonbilldrillcover_entrypoint_0()
{
    return &D_80800330_chlagoonbilldrillcover;
}
void func_8080000C_chlagoonbilldrillcover(Actor *arg0)
{
    if (flag_getValue(arg0->unk74_7 + 0x3C2))
    {
        if ((s32)arg0->unk74_7 >= 0x35)
        {
            actor_disableCollision(arg0);
            func_8010A624(arg0);
            arg0->unk64_16 = 0;
            func_80108B04(arg0, 0);
        }
        else
        {
            actor_mark_delete(arg0);
        }
    }
}

void func_80800094_chlagoonbilldrillcover(Actor *arg0)
{
    if (arg0->unk70_10 == 2)
    {
        if (_subaddieDll_entrypoint_6(arg0, 0xB))
        {
            func_8080024C_chlagoonbilldrillcover(arg0);
        }
    }
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/lagoon/billdrillcover/func_808000DC_chlagoonbilldrillcover.s")

void func_8080024C_chlagoonbilldrillcover(Actor *arg0)
{
    f32 sp2C[3];

    ml_vec3f_copy(sp2C, arg0->position);
    sp2C[1] -= 200.0f;
    _chexploder_entrypoint_3(arg0, sp2C, 5);
    func_800BBCB8(arg0->position, sp2C, 1.0f, 3, &D_80800378_chlagoonbilldrillcover);
    _subaddieaudioquick_entrypoint_2(arg0, arg0->position, &D_808003B0_chlagoonbilldrillcover);
    func_8010A624(arg0);
    arg0->unk64_16 = 0;
    func_80108B04(arg0, 0);
    flag_setValueTrue(arg0->unk74_7 + 0x3C2);
}
