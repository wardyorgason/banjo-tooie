#include "common.h"
#include "core2/1EC3810.h"
#include "core2/1ECE0B0.h"
#include "core2/1EC8070.h"
#include "core2/1ECA640.h"
#include "core2/1EDFED0.h"
#include "core2/1EA9160.h"
#include "core2/1EB3750.h"
#include "core2/1EB45C0.h"
#include "core2/1EE5DF0.h"

void func_80800744_chkingjinjobits(Actor*, s32, s32);
s32 func_8080029C_chkingjinjobits(Actor*, s32, s32);
void func_80800354_chkingjinjobits(Actor*);
void _capod_entrypoint_3(u32);
void actor_mark_delete(Actor*);
void _glcutDll_entrypoint_6(u32, u32);

extern ActorData D_80800A80_chkingjinjobits;
ActorData* chkingjinjobits_entrypoint_0()
{
    return &D_80800A80_chkingjinjobits;
}
void func_8080000C_chkingjinjobits(s32 arg0) 
{
}
s32 func_8010D23C();
s32 func_8010C500(Actor*);
void func_800BF744(s32, s32);
s32 func_800BEA88(s32);
void func_80101FDC(Actor*, u32);
s32 timer_reachedZero(f32*);
s32 flag_getValue(GameFlag);
void flag_setValueFalse(GameFlag);
void flag_setValueTrue(GameFlag);
s32 _subaddiedialog_entrypoint_11(Unk80132ED0*, u32, u32, f32*, u32);
void _capod_entrypoint_13(Unk80132ED0*, Unk80132ED0*, u32, u32);
void _capod_entrypoint_14(void);
void _glcutDll_entrypoint_0(void);
void _glcutDll_entrypoint_7(u32);
void _glcutDll_entrypoint_22(u32);
void _glcutDll_entrypoint_12(u32);
void _glcutDll_entrypoint_16(void);
void _glid_entrypoint_0(s32, s32, void*, Unk80132ED0*);
void _chkingjinjobits_entrypoint_1(Actor*, void*, void*, s32, Unk80132ED0*);

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/kingjinjobits/func_80800014_chkingjinjobits.s")
#else
// NONMATCHING: jump table label (.rodata vs jtbl_), and case 7 timer result spilled at sp+0x24 instead of sp+0x20
void func_80800014_chkingjinjobits(Actor *arg0) {
    s32 done;

    switch (arg0->unk70_10) {
    case 2:
        if (func_8010D23C() && func_8010C500(arg0)) {
            flag_setValueTrue(0x367);
            _subaddiedialog_entrypoint_11(arg0->unk0, 0x1537, 0x44, NULL, 0x97);
            _capod_entrypoint_13(arg0->unk0, NULL, 9, 0x10);
            func_80101FDC(arg0, 1);
        }
        break;
    case 3:
        if (arg0->unk64_19 && arg0->unk64_20) {
            func_800F82D4(character_getActiveIndex(), 0);
            _capod_entrypoint_14();
            _glcutDll_entrypoint_0();
            _glcutDll_entrypoint_7(0x18E);
            _glcutDll_entrypoint_22(0x68);
            _glcutDll_entrypoint_12(1);
            _glcutDll_entrypoint_16();
        }
        break;
    case 4:
        if (flag_getValue(0x67A)) {
            func_800BF744(3, 1);
            flag_setValueTrue(0x360);
            func_80101FDC(arg0, 5);
        }
        break;
    case 5:
        done = timer_reachedZero(&arg0->unk58);
        _glid_entrypoint_0(func_800BEA88(0), 1, _chkingjinjobits_entrypoint_1, arg0->unk0);
        if (done) {
            func_800BF744(3, 0);
            actor_mark_delete(arg0);
        }
        break;
    case 6:
        if (flag_getValue(0x67B)) {
            func_80101FDC(arg0, 7);
            func_800BF744(3, 1);
        }
        _glid_entrypoint_0(func_800BEA88(0), 1, _chkingjinjobits_entrypoint_1, arg0->unk0);
        break;
    case 7:
        done = timer_reachedZero(&arg0->unk58);
        _glid_entrypoint_0(func_800BEA88(0), 1, _chkingjinjobits_entrypoint_1, arg0->unk0);
        if (done) {
            func_800BF744(1, 1);
            func_800BF744(2, 0);
            func_800BF744(3, 0);
            flag_setValueFalse(0x360);
            flag_setValueTrue(0x3B);
            flag_setValueFalse(0x1A5);
            actor_mark_delete(arg0);
        }
        break;
    }
}
#endif

s32 func_8080029C_chkingjinjobits(Actor *arg0, s32 arg1, s32 arg2) {
    switch (arg1) {
    case 0x95:
        func_80800354_chkingjinjobits(arg0);
        break;
    case 0x2E:
        func_80800744_chkingjinjobits(arg0, ((s16 *)&arg2)[0], ((s16 *)&arg2)[1]);
        break;
    case 0x32:
        arg0->unk64_20 = 1;
        func_800F82D4(character_getActiveIndex(), 1);
        break;
    case 0xB:
        if (map_getCurrent() == 0x14F) {
            actor_mark_delete(arg0);
        }
        return 3;
    default:
        return 0;
    }
    return 1;
}

s32 _subaddiemarker_entrypoint_1(Actor*, s32, s32, f32*, s32);
s32 _subaddieDll_entrypoint_1(Actor*);
void _capod_entrypoint_2(Unk80132ED0*, u32, s32);
void _capod_entrypoint_7(s32, s32);
void _capod_entrypoint_8(s32);
void _gcdialogcamera_entrypoint_8(void);
s32 _glcutDll_entrypoint_19(u32);
u16 func_800EA364(void);
s32 func_800EA090(void);
s32 func_800DA9E4(GameFlag, s32);
void func_800F49A8(s32, s32);
void func_800F4A58(s32, s32, f32);

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/kingjinjobits/func_80800354_chkingjinjobits.s")
#else
// NONMATCHING: frame 72 vs 88 bytes (original has 12 more bytes of unused locals), every stack slot offset shifted, jump-table .rodata label
void func_80800354_chkingjinjobits(Actor *arg0) {
    s32 ret;
    s32 f360;
    s32 f3B;
    s32 collected;
    s32 idx;
    u32 a3;
    f32 vec[3];

    ret = 0;
    f360 = flag_getValue(0x360);
    f3B = flag_getValue(0x3B);
    collected = collectable_isCollected(0x5A, 1);
    switch (map_getCurrent()) {
    case 0x142:
        if (_glcutDll_entrypoint_19(0x66)) {
            a3 = 0x900;
            if (func_800EA364() == 0x143) {
                a3 = 0x2900;
            }
            _capod_entrypoint_13(arg0->unk0, NULL, 0x4B, a3);
            _subaddiedialog_entrypoint_11(arg0->unk0, 0x154D, 0x44, NULL, 0xAE);
            ret = 1;
        } else if (!func_800DB9B0() && !f360 && !f3B) {
            if (func_800EA090() == 1 && collected) {
                idx = character_getActiveIndex();
                _subaddiemarker_entrypoint_1(arg0, 0x154, 0x32, vec, 1);
                func_800F497C(idx);
                func_800F49A8(idx, 1);
                func_800F49D4(idx, func_8010D5DC, (s32)arg0->unk0);
                func_800F4A58(idx, (s32)vec, 200.0f);
                _subaddiedialog_entrypoint_11(arg0->unk0, 0x154C, 0x44, NULL, 0xAE);
                func_80101FDC(arg0, 3);
                _capod_entrypoint_13(arg0->unk0, NULL, 0x4C, 0x2030);
                ret = 1;
            }
        }
        func_800BF744(1, f360 == 0);
        func_800BF744(2, f360);
        func_800BF744(3, 0);
        break;
    case 0x145:
    case 0x146:
    case 0x147:
    case 0x148:
    case 0x149:
    case 0x14A:
    case 0x14B:
    case 0x14C:
    case 0x14D:
    case 0x14E:
        if (!collected && !func_800DB9B0() && !func_800DA9E4(0x67D, 1)) {
            ret = 1;
            _subaddiedialog_entrypoint_11(arg0->unk0, 0x1536, 0xE, NULL, 0xAE);
        }
        break;
    case 0x14F:
        ret = flag_getValue(0x367) == 0;
        func_80101FDC(arg0, 2);
        _subaddieDll_entrypoint_1(arg0);
        break;
    case 0x190:
        ret = 1;
        func_80101FDC(arg0, 4);
        arg0->unk58 = 12.0f;
        arg0->unk6C_0 = 0;
        func_800BF744(1, 0);
        func_800BF744(2, 1);
        func_800BF744(3, 1);
        break;
    case 0x198:
        ret = 1;
        func_80101FDC(arg0, 6);
        arg0->unk58 = 12.0f;
        arg0->unk6C_0 = 1;
        func_800BF744(1, 0);
        func_800BF744(2, 1);
        func_800BF744(3, 1);
        break;
    case 0x160:
        if (func_800EA090() == 4) {
            ret = 1;
            _capod_entrypoint_2(arg0->unk0, 0x15, 0x2000);
            _capod_entrypoint_8(1);
            _gcdialogcamera_entrypoint_8();
            _capod_entrypoint_7(5, 1);
            _subaddiedialog_entrypoint_11(arg0->unk0, 0x14D7, 0xC, NULL, 0x22);
            func_80101FDC(arg0, 8);
        }
        break;
    }
    if (!ret) {
        actor_mark_delete(arg0);
    }
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/kingjinjobits/func_80800744_chkingjinjobits.s")
#else
// NONMATCHING: register numbers only (t6/t7 vs t7/t8 in the 0x154C case)
void func_80800744_chkingjinjobits(Actor *arg0, s32 arg1, s32 arg2) {
    switch (arg1) {
    case 0x1536:
        _glcutDll_entrypoint_6(0x142, 0x66);
        break;
    case 0x154C:
        *(u8 *)((u8 *)arg0 + 0x65) |= 8;
        break;
    case 0x14D7:
        _capod_entrypoint_3(0);
        actor_mark_delete(arg0);
        break;
    }
}
#endif

typedef struct {
    s16 ob[3];
    u16 flag;
    s16 tc[2];
    u8 cn[4];
} KingjinjoVtx;

extern f32 D_80800AC8_chkingjinjobits[3];

void chkingjinjobits_entrypoint_1(Actor *arg0, KingjinjoVtx *arg1, KingjinjoVtx *arg2, s32 arg3, Unk80132ED0 *arg4) {
    Actor *actor;
    f32 lim;
    f32 dist;
    f32 sp70[3];
    KingjinjoVtx *end;
    s32 pad;

    actor = func_80106790(arg4);
    if (actor->unk6C_0 != 0) {
        lim = func_800F12D4(actor->unk58, 0.0f, 12.0f, 10.0f, 3000.0f);
    } else {
        lim = func_800F12D4(actor->unk58, 0.0f, 12.0f, 3000.0f, 10.0f);
    }
    for (end = arg1 + arg3; arg1 < end; arg1++, arg2++) {
        ml_vec3s_to_vec3f(sp70, arg1->ob);
        dist = ml_vec3f_distance(sp70, D_80800AC8_chkingjinjobits);
        if (dist < lim) {
            arg2->cn[3] = 0;
        } else if (lim + 200.0f < dist) {
            arg2->cn[3] = 0xFF;
        } else {
            arg2->cn[3] = ml_map_f(dist - lim, 0.0f, 200.0f, 0, 255.0f);
        }
    }
}
