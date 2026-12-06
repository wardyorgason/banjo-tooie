#include "common.h"
#include "ca/pod.h"
#include "ch/exploder.h"
#include "core2/1EC8070.h"
#include "core2/1EDA900.h"
#include "core2/1EDFED0.h"
#include "core2/1EE27C0.h"
#include "core2/1EE4020.h"
#include "su/baddieaudioquick.h"
#include "su/baddiefind.h"

extern ActorData D_80800180_chspiralgrill;
ActorData* chspiralgrill_entrypoint_0()
{
    return &D_80800180_chspiralgrill;
}

void func_8080000C_chspiralgrill(Actor *arg0)
{
    func_8010A800(arg0, 0);
    func_80109EEC(arg0, 0x40);
}

void _chexploder_entrypoint_14(Actor*, s32);

extern s32 D_808001C8_chspiralgrill[];

s32 func_8080003C_chspiralgrill(Actor *arg0, s32 arg1, f32 arg2)
{
    f32 sp34[3];
    s32 sp30;
    Actor* found;
    Actor* sp28;

    switch (arg1) {
    case 0x40:
        sp30 = 0x10;
        ml_vec3f_copy(sp34, arg0->position);
        ml_translateAngleDist(sp34, arg0->rotation[1], 300.0f);
        sp34[1] += 120.0f;
        _chexploder_entrypoint_3(arg0, sp34, 0xC);
        found = _subaddiefind_entrypoint_2(0x51A, 0);
        if (found != NULL) {
            sp30 = 0x11;
        }
        _capod_entrypoint_13((found != NULL) ? found->unk0 : arg0->unk0, arg0->unk0, 0x1A, sp30);
        flag_setValueTrue(0x33);
        break;
    case 0x90:
        sp28 = func_80106790(func_80101080());
        _subaddieaudioquick_entrypoint_2(arg0, arg0->position, D_808001C8_chspiralgrill);
        _chexploder_entrypoint_6(sp28, 600.0f, 800.0f);
        _chexploder_entrypoint_14(sp28, 3);
        break;
    default:
        return 0;
    }
    return 1;
}
