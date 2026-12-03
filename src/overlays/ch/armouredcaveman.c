#include "common.h"
#include "core2/1E93440.h"
#include "core1/1E2F380.h"
#include "core2/1EBAA10.h"
#include "core2/1E9A960.h"
#include "core2/1EA9160.h"
#include "core2/1EB3750.h"
#include "core2/1EB5980.h"
#include "core2/1EC8070.h"
#include "core2/1ED8C80.h"
#include "core2/1EDB4D0.h"
#include "core2/1EE27C0.h"
#include "gl/cutDll.h"
#include "su/baddieaudioquick.h"
#include "su/baddiedialog.h"

extern ActorData D_80800B20_charmouredcaveman;
extern u32 D_80800C08_charmouredcaveman;
extern u32 D_80800C14_charmouredcaveman;
extern u32 D_80800C20_charmouredcaveman;

void func_8080092C_charmouredcaveman(Actor* arg0);
void func_8080095C_charmouredcaveman(Actor* arg0);

ActorData* charmouredcaveman_entrypoint_0()
{
    return &D_80800B20_charmouredcaveman;
}
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/armouredcaveman/func_8080000C_charmouredcaveman.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/armouredcaveman/func_808000EC_charmouredcaveman.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/armouredcaveman/func_80800370_charmouredcaveman.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/armouredcaveman/func_80800640_charmouredcaveman.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/armouredcaveman/func_8080072C_charmouredcaveman.s")

void func_808008B0_charmouredcaveman(Actor* arg0)
{
    _subaddieaudioquick_entrypoint_3(arg0, arg0->position, &D_80800C08_charmouredcaveman, 0.3f);
    if (_subaddieaudioquick_entrypoint_3(arg0, arg0->position, &D_80800C14_charmouredcaveman, 0.5f) != 0)
    {
        func_80018820(0, 1.0f, 0.4f);
        func_800E15CC(0, 20.0f, 0.85f);
    }
}

void func_8080092C_charmouredcaveman(Actor* arg0)
{
    _subaddieaudioquick_entrypoint_3(arg0, arg0->position, &D_80800C20_charmouredcaveman, 0.1f);
}

void func_8080095C_charmouredcaveman(Actor* arg0)
{
    arg0->unk64_19 = 0;
    if (flag_getValue(0x66C) == 0)
    {
        _subaddiedialog_entrypoint_11(arg0->unk0, 0x17E2, 0xE, arg0->position, 0xA6);
        arg0->unk64_20 = 1;
        actor_disableCollision(arg0);
    }
    func_80102424(arg0, 3);
}

void func_808009D4_charmouredcaveman(Actor* arg0)
{
    switch (arg0->unk70_10)
    {
        case 3:
            break;
        case 4:
            arg0->unk64_19 = 1;
            break;
        default:
            func_8080095C_charmouredcaveman(arg0);
            break;
    }
}
