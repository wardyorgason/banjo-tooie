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
#include "su/baddieDll.h"
#include "gc/dialogcamera.h"
#include "core2/1EC3810.h"
#include "ca/pod.h"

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

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/mricecube/func_8080050C_chmricecube.s")
#else
// NONMATCHING: branch-likely vs plain branches, instruction order (default-case return block placed at the end in the original) and 4-byte stack slot offsets
s32 func_8080050C_chmricecube(Actor* arg0, s32 arg1, s32 arg2)
{
    ChmricecubeActor* a = (ChmricecubeActor*)arg0;
    f32 sp38[3];
    s32* ptr;
    u32 temp;

    switch (arg1)
    {
        case 0x2E:
            if (_subaddiedialog_entrypoint_9(arg0, ((s16*)&arg2)[0], &D_808008B0_chmricecube, 5) == 1)
            {
                actor_enableCollision(arg0);
            }
            temp = arg0->unk70_10;
            if ((temp != 3) && (temp != 2))
            {
                return 1;
            }
            func_80102424(arg0, 4);
            return 1;
        case 0x40:
            ptr = (s32*)arg2;
            func_8010A624(arg0);
            ml_vec3f_copy(sp38, arg0->position);
            ml_translateAngleDist(sp38, a->unk48, 300.0f);
            func_800F77E8((u32)((u16*)ptr)[0xD] >> 5, sp38);
            _capod_entrypoint_13(arg0->unk0, NULL, 0, 0x831);
            func_80102424(arg0, 5);
            _subaddieDll_entrypoint_4(arg0, 1);
            actor_disableCollision(arg0);
            func_800FC660(0xE);
            return 1;
        case 0x49:
            if ((map_getCurrent() == 0x127) && (_glcutDll_entrypoint_19(0x49) != 0))
            {
                _subaddiedialog_entrypoint_11(arg0->unk0, 0x13CC, 4, NULL, 0xA9);
                func_80102424(arg0, 8);
                _subaddieDll_entrypoint_4(arg0, 1);
                a->unk30 = 100.0f;
                a->unk2C = 1200.0f;
                _capod_entrypoint_13(arg0->unk0, NULL, 0x13, 0x2831);
                return 1;
            }
            return 0;
        case 0x52:
            _gcdialogcamera_entrypoint_3(&D_808009A8_chmricecube, arg0->scale);
            return 1;
        case 0x95:
            if ((map_getCurrent() != 0x127) || (_glcutDll_entrypoint_19(0x49) != 0))
            {
                return 1;
            }
            actor_mark_delete(arg0);
            return 1;
        default:
            return 0;
    }
}
#endif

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

