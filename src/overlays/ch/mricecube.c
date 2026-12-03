#include "common.h"
#include "core2/1E93440.h"
#include "core2/1EB3750.h"
#include "core2/1EB5980.h"
#include "core2/1EC8070.h"
#include "core2/1ECE0B0.h"
#include "core2/1ED8C80.h"
#include "core2/1EDB4D0.h"
#include "core2/1EE27C0.h"
#include "core2/1EE4270.h"
#include "core2/1EB2840.h"
#include "gl/cutDll.h"
#include "su/baddieaudioquick.h"
#include "su/baddiedialog.h"

typedef struct {
    u8 pad0[0x18];
    f32 unk18[3];
    u8 pad24[0x4];
    f32 unk28;
    f32 unk2C;
    f32 unk30;
    u8 pad34[0x4];
    f32 unk38;
    u8 pad3C[0xC];
    f32 unk48;
    u8 pad4C[0x4];
    f32 unk50;
    f32 unk54;
} ChmricecubeActor;

typedef struct {
    f32 unk0;
    f32 unk4;
    f32 unk8;
} ChmricecubeVec3;

extern ActorData D_80800928_chmricecube;
extern s32 D_808009A8_chmricecube;
extern u32 D_808009B8_chmricecube;
extern s32 D_808009C8_chmricecube;
extern u32 D_80800A00_chmricecube;
extern u32 D_808008B0_chmricecube;

void func_8080050C_chmricecube(Actor*, s32, s32);
void func_80800734_chmricecube(Actor*, void*);
void func_80800778_chmricecube(Actor*);
void func_808007B0_chmricecube(Actor*);

ActorData* chmricecube_entrypoint_0()
{
    return &D_80800928_chmricecube;
}

void func_8080000C_chmricecube(Actor* arg0)
{
    ChmricecubeActor* a = (ChmricecubeActor*)arg0;

    ml_vec3f_copy(a->unk18, arg0->position);
    a->unk2C = 0.0f;
    a->unk54 = a->unk48;
    actor_setCollision(arg0, flag_getValue(0x1C9));
    if (_glcutDll_entrypoint_20() != 0)
    {
        a->unk48 -= 180.0f;
        func_80102424(arg0, 6);
        return;
    }
    if (flag_getValue(0x31B) != 0)
    {
        actor_mark_delete(arg0);
    }
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/mricecube/func_808000AC_chmricecube.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/mricecube/func_8080050C_chmricecube.s")

void func_80800734_chmricecube(Actor* arg0, void* arg1)
{
    func_800DF744(3, arg0->unk64_19);
    func_80101870(arg0, arg1);
}
void func_80800778_chmricecube(Actor* arg0)
{
    _subaddiedialog_entrypoint_8(arg0, arg0->position, &D_808009B8_chmricecube, &D_808008B0_chmricecube, 5);
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/mricecube/func_808007B0_chmricecube.s")
#else
// NONMATCHING: stack slot offsets 4 bytes higher, and the two float constants come from .rodata instead of R_808008A8/R_808008AC
void func_808007B0_chmricecube(Actor* arg0)
{
    ChmricecubeActor* a = (ChmricecubeActor*)arg0;
    f32 sp34[3];
    f32 sp28[3];

    if (timer_reachedZero_dupe(&a->unk28) != 0)
    {
        ml_vec3f_copy(sp34, arg0->position);
        sp34[1] = 200.0f;
        ml_vec3f_copy(sp28, arg0->position);
        sp28[1] = 600.0f;
        func_800BBCB8(sp28, sp34, arg0->scale, 5, &D_808009C8_chmricecube);
        a->unk28 = rand_fBounded(0.1f, 0.15f);
    }
}
#endif

void func_80800850_chmricecube(Actor* arg0)
{
    _subaddieaudioquick_entrypoint_3(arg0, arg0->position, &D_80800A00_chmricecube, 0.1f);
}

