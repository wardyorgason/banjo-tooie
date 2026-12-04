#include "common.h"
#include "core1/1E29B60.h"
#include "core2/1E93440.h"
#include "core2/1E97EF0.h"
#include "core2/1EB3750.h"
#include "core2/1EB5E70.h"
#include "core2/1EC8070.h"
#include "core2/1ED4E30.h"
#include "core2/1ED8C80.h"
#include "core2/1EDAEA0.h"
#include "core2/1EDFED0.h"
#include "core2/1EE27C0.h"
#include "gl/id.h"
#include "gl/cutDll.h"
#include "core1/1E2F380.h"
#include "core2/1E9A960.h"
#include "core2/1EA1DA0.h"
#include "core2/1EBAA10.h"
#include "core2/1EC8070.h"
#include "core2/1ECA640.h"
#include "core2/1EDC7B0.h"
#include "su/baddiedialog.h"

typedef struct {
    u8 pad0[0xC];
    s32 unkC;
} StarSpinnerCtrlElem;

extern s32 D_80800918_chstarspinnerctrl;
extern s32 D_808009BC_chstarspinnerctrl[];

void _chpowerhut_entrypoint_0(Actor *, s32 *);
void _chstarspinnerctrl_entrypoint_2();
void func_800F2FD0(s32 *, s32 *, f32);
void func_80800554_chstarspinnerctrl(Actor *);
void func_808002B4_chstarspinnerctrl(Actor *);
void func_8080069C_chstarspinnerctrl(Actor *);
void _chpowerhut_entrypoint_1(Actor *, s32 *);
s32 _chpowerhut_entrypoint_3(Actor *, s32, s32, s32 *);
s32 _chpowerhut_entrypoint_4(Actor *, f32, s32 *);
void func_800C8F08(f32 *, s32);
void func_800F3214(f32 *, s32 *, s32 *, f32);

typedef struct {
    u8 pad0[0xC];
    s16 unkC;
    u8 padE[6];
    f32 unk14;
    f32 unk18;
} StarSpinnerCtrlMem;

extern s32 D_808008E0_chstarspinnerctrl[];
extern s32 D_808008F4_chstarspinnerctrl[];
extern s32 D_80800900_chstarspinnerctrl[];
extern s32 D_8080090C_chstarspinnerctrl[];
extern s32 D_80800A00_chstarspinnerctrl[];
extern s32 D_80800A50_chstarspinnerctrl[];
extern s32 D_80800A98_chstarspinnerctrl[];
extern s32 D_80800AA8_chstarspinnerctrl[];

extern ActorData D_8080092C_chstarspinnerctrl;
ActorData* chstarspinnerctrl_entrypoint_0()
{
    return &D_8080092C_chstarspinnerctrl;
}
extern ActorData D_80800974_chstarspinnerctrl;
ActorData* chstarspinnerctrl_entrypoint_1()
{
    return &D_80800974_chstarspinnerctrl;
}
void func_80800018_chstarspinnerctrl(Actor *arg0) {
    _chpowerhut_entrypoint_0(arg0, &D_80800918_chstarspinnerctrl);
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/starspinner/ctrl/func_8080003C_chstarspinnerctrl.s")
#else
// NONMATCHING: the unk70_10 halfword is loaded into v0 instead of v1
void func_8080003C_chstarspinnerctrl(Actor *arg0) {
    f32 sp34[3];
    s32 state;
    StarSpinnerCtrlMem *mem;

    _chpowerhut_entrypoint_1(arg0, &D_80800918_chstarspinnerctrl);
    state = arg0->unk70_10;
    switch (state) {
    case 1:
        break;
    case 3:
        if (((StarSpinnerCtrlMem *)actor_getAdditionalMem(arg0, 0))->unkC == 2) {
            func_800BF744(2, 0);
            func_800BF744(1, 1);
        }
        if (((StarSpinnerCtrlMem *)actor_getAdditionalMem(arg0, 0))->unkC == 3) {
            mem = actor_getAdditionalMem(arg0, 0);
            mem->unk18 = ml_map_f(((StarSpinnerCtrlMem *)actor_getAdditionalMem(arg0, 0))->unk14, 0.0f, 1.0f, 0.3f, 1.0f);
            func_800F3214(sp34, D_80800900_chstarspinnerctrl, D_8080090C_chstarspinnerctrl, ((StarSpinnerCtrlMem *)actor_getAdditionalMem(arg0, 0))->unk18);
            func_800C8F08(sp34, 0);
            func_808002B4_chstarspinnerctrl(arg0);
        }
        if (_chpowerhut_entrypoint_4(arg0, 10.75f, &D_80800918_chstarspinnerctrl)) {
            flag_setValueTrue(0);
        }
        break;
    default:
        break;
    }
    func_8080069C_chstarspinnerctrl(arg0);
}
#endif

s32 func_80800184_chstarspinnerctrl(Actor *arg0, s32 arg1, s32 arg2) {
    s32 done;
    u8 pad[4];
    StarSpinnerCtrlMem *mem;

    if (arg1 == 0x95) {
        done = flag_getValue(0xEA) || _glcutDll_entrypoint_20();
        func_800BF744(2, !done);
        func_800BF744(1, done);
        mem = actor_getAdditionalMem(arg0, 0);
        mem->unk18 = ml_map_f(((StarSpinnerCtrlMem *)actor_getAdditionalMem(arg0, 0))->unk14, 0.0f, 1.0f, 0.3f, 1.0f);
        if (!done) {
            func_808002B4_chstarspinnerctrl(arg0);
            func_800C8F08((f32 *)D_80800900_chstarspinnerctrl, 0);
        } else {
            flag_setValueTrue(0);
        }
        _chpowerhut_entrypoint_3(arg0, arg1, arg2, &D_80800918_chstarspinnerctrl);
        func_80103110(arg0, 1);
        return 1;
    }
    return _chpowerhut_entrypoint_3(arg0, arg1, arg2, &D_80800918_chstarspinnerctrl);
}

void func_808002B4_chstarspinnerctrl(Actor *arg0) {
    _glid_entrypoint_0(func_800BEA88(0), 1, _chstarspinnerctrl_entrypoint_2, arg0->unk0);
}

void chstarspinnerctrl_entrypoint_2(s32 arg0, StarSpinnerCtrlElem *arg1, StarSpinnerCtrlElem *arg2, s32 arg3, Unk80132ED0 *arg4) {
    f32 temp_f20;

    temp_f20 = ((f32 *)actor_getAdditionalMem(func_80106790(arg4), 0))[6];
    for (; arg3 > 0; arg3--) {
        func_800F2FD0(&arg2->unkC, &arg1->unkC, temp_f20);
        arg1++;
        arg2++;
    }
}

void func_80800374_chstarspinnerctrl(Actor *arg0) {
    if (flag_getValue(0x679)) {
        actor_disableCollision(arg0);
        arg0->unk64_20 = 1;
    }
}

void func_808003B8_chstarspinnerctrl(Actor *arg0) {
    f32 sp24[3];

    if (arg0->unk64_20) {
        if (func_8001210C(3) == 0) {
            ml_vec3f_copy(sp24, arg0->position);
            ml_translateAngleDist(sp24, arg0->rotation[1], 40.0f);
            sp24[1] += 30.0f;
            func_800BBCB8(sp24, sp24, 0.8f, 1, D_808009BC_chstarspinnerctrl);
        }
    }
}

void func_8080044C_chstarspinnerctrl(Actor *arg0, s32 arg1) {
    func_800DF744(1, arg0->unk64_20 ? 0 : 1);
    func_800DF744(2, arg0->unk64_20 ? 1 : 0);
    func_80101808(arg0, func_801015D0);
}

s32 func_808004CC_chstarspinnerctrl(Actor *arg0, s32 arg1, s32 arg2) {
    switch (arg1) {
    case 0x40:
        actor_disableCollision(arg0);
        arg0->unk64_20 = 1;
        flag_setValueTrue(0x679);
        func_80800554_chstarspinnerctrl(arg0);
        func_800FC660(0xE);
        _subaddiedialog_entrypoint_11(arg0->unk0, 0x10F4, 4, arg0->position, 0x22);
        break;
    default:
        return 0;
    }
    return 1;
}

void func_80800554_chstarspinnerctrl(Actor *arg0) {
    func_800BBCB8(arg0->position, NULL, 1.0f, 8, D_80800A50_chstarspinnerctrl);
    func_800BBCB8(arg0->position, NULL, 1.0f, 0xC, D_80800A00_chstarspinnerctrl);
    func_800C4AF0(arg0->position, D_80800A98_chstarspinnerctrl);
    func_800C4AF0(arg0->position, D_80800AA8_chstarspinnerctrl);
    func_800E1610(0, 10.0f, 0.9f, arg0->position);
    func_80018820(0, 2.0f, 0.25f);
}

s32 chstarspinnerctrl_entrypoint_3(s32 arg0, f32 *arg1) {
    s32 temp_s0;

    if (!flag_getValue(0xEA) && !_glcutDll_entrypoint_20()) {
        return 0;
    }
    temp_s0 = func_800C8A98();
    func_800C8D4C(temp_s0, (f32 *)D_808008E0_chstarspinnerctrl);
    func_800C8E84(temp_s0, (u32 *)D_808008F4_chstarspinnerctrl);
    func_800C8CB8(temp_s0, arg1);
    func_800C8F64(temp_s0, 9);
    return temp_s0;
}

extern s32 D_808008E8_chstarspinnerctrl[];
void ml_vec3i_copy_dupe(s32[3], s32[3]);
Actor* _subaddiefind_entrypoint_2(s32 propId, s32);
Actor* _subaddiefind_entrypoint_3(s32 propId, s32*);
void _subaddiefade_entrypoint_11(Actor*, s32*);

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/starspinner/ctrl/func_8080069C_chstarspinnerctrl.s")
#else
// NONMATCHING: stack layout/frame size, s1 hoisting, jtbl label
void func_8080069C_chstarspinnerctrl(Actor *arg0) {
    s32 sp30[3];
    s32 sp24[3];
    Actor* found;

    switch (arg0->unk70_10) {
    case 1:
    case 2:
        ml_vec3i_copy_dupe(sp24, D_808008E8_chstarspinnerctrl);
        break;
    case 3:
        func_800F3214((f32 *)sp24, D_808008E8_chstarspinnerctrl, D_808008F4_chstarspinnerctrl, ((StarSpinnerCtrlMem *)actor_getAdditionalMem(arg0, 0))->unk14);
        break;
    case 4:
    case 5:
        ml_vec3i_copy_dupe(sp24, D_808008F4_chstarspinnerctrl);
        break;
    default:
        break;
    }
    found = _subaddiefind_entrypoint_2(0x336, (s32)sp30);
    while (found != NULL) {
        _subaddiefade_entrypoint_11(found, sp24);
        found = _subaddiefind_entrypoint_3(0x336, sp30);
    }
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/starspinner/ctrl/chstarspinnerctrl_entrypoint_4.s")
#else
// NONMATCHING: stack slot of child 40 vs 44, jtbl label
s32 chstarspinnerctrl_entrypoint_4(Actor *arg0, f32 *arg1, s32 arg2) {
    s32 done;
    Actor *child;
    done = flag_getValue(0xEA) || _glcutDll_entrypoint_20();
    if (arg0->unk3C == NULL) {
        return 0;
    }
    child = func_80106790(arg0->unk3C);
    if (done && arg2 == 0) {
        arg2 = chstarspinnerctrl_entrypoint_3((s32)arg0, arg1);
        if (arg2 != 0) {
            func_800C8E84(arg2, (u32 *)D_808008E8_chstarspinnerctrl);
        }
    }
    if (arg2 == 0) {
        return 0;
    }
    func_800C8CB8(arg2, arg1);
    switch (child->unk70_10) {
    case 1:
    case 2:
        func_800C8B84(arg2);
        arg2 = 0;
        break;
    case 3:
        func_800C8E84(arg2, (u32 *)D_808008F4_chstarspinnerctrl);
        return arg2;
    case 4:
    case 5:
        func_800C8E84(arg2, (u32 *)D_808008F4_chstarspinnerctrl);
        break;
    default:
        break;
    }
    return arg2;
}
#endif
