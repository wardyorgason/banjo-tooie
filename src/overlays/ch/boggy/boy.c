#include "common.h"
#include "core2/1EC8070.h"
#include "core2/1ED8C80.h"
#include "core2/1EB3750.h"
#include "core2/1EDB4D0.h"
#include "core2/1EE27C0.h"
#include "su/expression.h"
#include "su/baddiedialog.h"
#include "gl/splinefind.h"
#include "gameflags.h"

typedef struct {
    /* 0x00 */ u8 pad0[0x6];
    /* 0x06 */ s16 unk6;
    /* 0x08 */ u8 pad8[0xE];
    /* 0x16 */ u8 unk16_7 : 1;
    /* 0x16 */ u8 unk16_6 : 1;
    /* 0x16 */ u8 unk16_5 : 1;
    /* 0x16 */ u8 unk16_0 : 5;
} BoggyBoyExtra;

extern void _subaddiefx_entrypoint_1(Actor*, void*);

extern ActorData D_80800CB8_chboggyboy;
ActorData* chboggyboy_entrypoint_0()
{
    return &D_80800CB8_chboggyboy;
}
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/boggy/boy/func_8080000C_chboggyboy.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/boggy/boy/func_808000B8_chboggyboy.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/boggy/boy/func_80800570_chboggyboy.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/boggy/boy/func_808006C4_chboggyboy.s")

void func_80800AD0_chboggyboy(Actor* arg0);

void func_808007F4_chboggyboy(Actor* arg0)
{
    void* mem;

    mem = actor_getAdditionalMem(arg0, 0);
    _subaddiefx_entrypoint_1(arg0, (u8*)mem + 0x18);
    func_80800AD0_chboggyboy(arg0);
}

void func_8080082C_chboggyboy(Actor* arg0)
{
    BoggyBoyExtra* mem;
    f32 sp18[3];

    mem = actor_getAdditionalMem(arg0, 0);
    mem->unk6 = _glsplinefind_entrypoint_0(0x3A1, sp18);
    ml_vec3f_to_vec3s((s16*)mem, sp18);
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/boggy/boy/func_8080086C_chboggyboy.s")

void func_80800978_chboggyboy(Actor* arg0, s32 arg1)
{
    BoggyBoyExtra* mem;

    mem = actor_getAdditionalMem(arg0, 0);
    _subaddiedialog_entrypoint_11(arg0->unk0, 0x108A, 0xE, arg0->position, 0x3B);
    func_80102424(arg0, 0xE);
    actor_disableCollision(arg0);
    mem->unk16_7 = 1;
    mem->unk16_6 = 0;
}

void func_808009F4_chboggyboy(Actor* arg0)
{
    s32 arg1;

    arg1 = (func_800DA980(FLAG_08C_PROGRESS_WW_MOGGY_RETURNED, 3) == 3) ? 0x1099 : 0x1098;
    _subaddiedialog_entrypoint_11(arg0->unk0, arg1, 0xF, arg0->position, 0x3B);
    ((BoggyBoyExtra*)actor_getAdditionalMem(arg0, 0))->unk16_5 = 1;
}

void func_80800A64_chboggyboy(Actor* arg0)
{
    if (actor_getAdditionalMem(arg0, 1) == 0) {
        _suexpression_entrypoint_7(arg0, 1, 0x3B);
        _suexpression_entrypoint_12(actor_getAdditionalMem(arg0, 1), 60.0f, 20.0f);
        _suexpression_entrypoint_17(actor_getAdditionalMem(arg0, 1), 0x3E8);
    }
}

void func_80800AD0_chboggyboy(Actor* arg0)
{
    if (actor_getAdditionalMem(arg0, 1) != 0) {
        _suexpression_entrypoint_8(arg0, 1);
    }
}
