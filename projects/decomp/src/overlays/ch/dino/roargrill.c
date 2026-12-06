#include "common.h"
#include "core2/1ED4E30.h"
#include "core2/1ED8C80.h"
#include "core2/1EB3750.h"
#include "core2/1EE4020.h"

void func_80800000_chdinoroargrill(Actor *arg0)
{
    ((f32 *)arg0->actorData)[4] = 0.0f;
    func_8010A800(arg0, 0);
}

extern u8 D_80800250_chdinoroargrill[];
void _chdoor_entrypoint_0(Actor *);
s32 func_80102F44(Actor *);
void _capod_entrypoint_13(Unk80132ED0 *, Unk80132ED0 *, u32, u32);
s32 _chdoormake_entrypoint_3(Actor *, f32, f32, f32, s32, s32);
void _chdoormake_entrypoint_8(Actor *, u32);
s32 func_8010C710(Actor *);

void func_80800028_chdinoroargrill(Actor *arg0) {
    if (D_80800250_chdinoroargrill[(s32)((f32 *)arg0->actorData)[4]] == 0) {
        if (func_80102F44(arg0) == 0) {
            func_80101FDC(arg0, 3);
            arg0->unk58 = 1.9f;
            _capod_entrypoint_13(arg0->unk0, arg0->unk0, 0x4C, 0x810);
            if (_chdoormake_entrypoint_3(arg0, 0.0f, 90.0f, arg0->scale * 170.0f, 0, -1) != 0) {
                _chdoormake_entrypoint_8(arg0, 0xE);
            }
        }
        _chdoor_entrypoint_0(arg0);
    } else if (func_8010C710(arg0) >= 0xC5C11) {
        ((f32 *)arg0->actorData)[4] = 0.0f;
    }
}


s32 func_80800124_chdinoroargrill(Actor *arg0, s32 arg1, s32 arg2)
{
    s32 ret;

    ret = 0;
    switch (arg1)
    {
    case 0xB:
        if (arg2 == 0x4C)
        {
            flag_setValueTrue(0xA22);
            actor_mark_delete(arg0);
        }
        return 3;
    case 0x1D:
    case 0x1E:
        if (D_80800250_chdinoroargrill[(s32)((f32 *)arg0->actorData)[4]] != 0)
        {
            if (arg1 == D_80800250_chdinoroargrill[(s32)((f32 *)arg0->actorData)[4]])
            {
                ((f32 *)arg0->actorData)[4] += 1.0f;
                if (D_80800250_chdinoroargrill[(s32)((f32 *)arg0->actorData)[4]] == 0)
                {
                    func_800FC63C(0x10, -1);
                }
            }
            else
            {
                ((f32 *)arg0->actorData)[4] = 0.0f;
            }
        }
        return 1;
    case 0x95:
        arg0->unk79_2 = 0;
        return 1;
    }
    return ret;
}

extern ActorData D_80800258_chdinoroargrill;
ActorData* chdinoroargrill_entrypoint_0()
{
    return &D_80800258_chdinoroargrill;
}
