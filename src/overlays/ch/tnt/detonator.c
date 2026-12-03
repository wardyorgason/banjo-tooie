#include "common.h"
#include "core2/1E93440.h"
#include "core2/1E9A960.h"
#include "core2/1EB3750.h"
#include "core2/1EBAA10.h"
#include "core2/1ED8C80.h"
#include "core2/1EDC7B0.h"
#include "core2/1EDFED0.h"
#include "core2/1EE27C0.h"
#include "core2/1EE5DF0.h"
#include "core1/1E2F380.h"
#include "fx/genlist.h"
#include "su/baddiefade.h"

extern ActorData D_808006A8_chtntdetonator;
extern s32 D_808006F0_chtntdetonator;
extern s32 D_80800704_chtntdetonator;
extern s32 D_80800754_chtntdetonator;
extern s32 D_80800798_chtntdetonator;

s32 _subaddiefind_entrypoint_7(Actor *, s32, s32);
s32* _fxgenlist_entrypoint_2(void);
void func_80800380_chtntdetonator(Actor *);
void func_808003C0_chtntdetonator(Actor *);

typedef struct {
    u8 pad0[0x1C];
    f32 unk1C;
} DetonatorActor;

ActorData* chtntdetonator_entrypoint_0()
{
    return &D_808006A8_chtntdetonator;
}

void func_8080000C_chtntdetonator(Actor *arg0)
{
    func_80102FDC(arg0, arg0->scale * 0.5f);
    _subaddiefade_entrypoint_14(arg0);
    func_8010A63C(arg0);
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/tnt/detonator/func_80800054_chtntdetonator.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/tnt/detonator/func_80800148_chtntdetonator.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/tnt/detonator/func_8080021C_chtntdetonator.s")

void func_808002D8_chtntdetonator(Actor *arg0)
{
    f32 sp2C[3];

    ml_vec3f_copy(sp2C, arg0->position);
    sp2C[1] += 270.0f;
    func_800BBCB8(sp2C, 0, 1.5f, 1, _fxgenlist_entrypoint_2());
    func_808003C0_chtntdetonator(arg0);
    func_80800380_chtntdetonator(arg0);
    func_800C4AF0(arg0->position, &D_808006F0_chtntdetonator);
    func_800E1610(0, 30.0f, 0.9f, arg0->position);
    func_80018820(0, 3.0f, 0.25f);
}

void func_80800380_chtntdetonator(Actor *arg0)
{
    func_800BBCB8(arg0->position, 0, arg0->scale, 0xC, &D_80800704_chtntdetonator);
}

void func_808003C0_chtntdetonator(Actor *arg0)
{
    func_800BBCB8(arg0->position, 0, arg0->scale, 0xF, &D_80800754_chtntdetonator);
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/tnt/detonator/func_80800400_chtntdetonator.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/tnt/detonator/func_80800588_chtntdetonator.s")

s32 chtntdetonator_entrypoint_1(Actor *arg0, s32 arg1)
{
    Actor *actor;

    if (flag_getValue(arg1)) {
        if (_subaddiefind_entrypoint_7(arg0, 0x149, 0x320) != -1) {
            func_800FFA88(arg0->unk3C);
        }
        actor_mark_delete(arg0);
        return 0;
    }
    actor = _subaddiefind_entrypoint_7(arg0, 0x149, 0x320) ? func_80106790(arg0->unk3C) : 0;
    if (actor != 0) {
        actor->unk3C = arg0->unk0;
    }
    return 1;
}
