#include "common.h"
#include "gc/newoption.h"

extern void ml_vec3f_copy(f32[3], f32[3]);
extern u32 func_8010A828(Actor*, u32);
extern void* actor_getAdditionalMem(Actor*, u32);
extern void func_800C53EC(s32, s32);
extern void _capod_entrypoint_3(u32);
extern void _subaddieDll_entrypoint_4(Actor*, u32);
extern s32 func_808008B4_chdumbwaiterlift(void);
typedef struct {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    u8 unk6;
    u8 unk7;
} ChDumbwaiterLiftEntry;
extern ChDumbwaiterLiftEntry D_80800BC0_chdumbwaiterlift[5];
extern u32 D_80800C30_chdumbwaiterlift[];
extern s32 D_80800C40_chdumbwaiterlift[];
s32 timer_reachedZero(f32*);
f32 ml_map_f(f32, f32, f32, f32, f32);
void func_800EFE50(f32*, f32*, f32*, f32);
s32 _subaddieaudioloop_entrypoint_4(Actor*, f32*, u32, u32*);
void _subaddieaudioquick_entrypoint_2(Actor*, f32*, s32*);
void _capod_entrypoint_22(void);
u32 _gcgoto_entrypoint_1(u32, u32);
void func_80800770_chdumbwaiterlift(Actor* arg0);
void func_80800804_chdumbwaiterlift(Actor* arg0);

extern ActorData D_80800BE8_chdumbwaiterlift;
ActorData* chdumbwaiterlift_entrypoint_0()
{
    return &D_80800BE8_chdumbwaiterlift;
}
void func_8080000C_chdumbwaiterlift(Actor* arg0)
{
    ml_vec3f_copy((f32*)((u8*)arg0 + 0x28), arg0->position);
    func_8010A828(arg0, 2);
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/dumbwaiterlift/func_80800044_chdumbwaiterlift.s")
#else
// NONMATCHING: delay-slot/branch-likely scheduling of the audio-loop condition, timer slot offsets, D_80800BC0+4 vs D_80800BC4 label, jump table label
void func_80800044_chdumbwaiterlift(Actor* arg0)
{
    s32 f;
    f32* pos;
    s32 reached;
    s32 reached6;

    pos = arg0->position;
    f = (arg0->unk70_10 == 2) || (arg0->unk70_10 == 6);
    if (f || (f == 0 && arg0->unk5F != 0)) {
        _subaddieaudioloop_entrypoint_4(arg0, pos, f, D_80800C30_chdumbwaiterlift);
    }
    switch (arg0->unk70_10) {
        case 1:
            func_80800770_chdumbwaiterlift(arg0);
            break;
        case 2:
            pos = arg0->position;
            reached = timer_reachedZero(&arg0->unk58);
            func_800EFE50(pos, (f32*)((u8*)arg0 + 0x28), (f32*)((u8*)arg0 + 0x18), ml_map_f(arg0->unk58, 0.0f, 3.0f, 1.0f, 0.0f));
            if (reached) {
                _subaddieaudioquick_entrypoint_2(arg0, pos, D_80800C40_chdumbwaiterlift);
                func_80101FDC(arg0, 1);
                _subaddieDll_entrypoint_4(arg0, 0);
                _capod_entrypoint_22();
            }
            break;
        case 3:
            func_80800804_chdumbwaiterlift(arg0);
            break;
        case 4:
            _gcnewoption_entrypoint_0((OptionState*)actor_getAdditionalMem(arg0, 0));
            break;
        case 5:
            _gcnewoption_entrypoint_6((OptionState*)arg0, 0);
            func_80101FDC(arg0, 1);
            func_8010A828(arg0, 2);
            break;
        case 6:
            pos = arg0->position;
            reached6 = timer_reachedZero(&arg0->unk58);
            func_800EFE50(pos, (f32*)((u8*)arg0 + 0x28), (f32*)((u8*)arg0 + 0x18), ml_map_f(arg0->unk58, 0.0f, 3.0f, 1.0f, 0.0f));
            if (reached6) {
                flag_setValueTrue(D_80800BC0_chdumbwaiterlift[func_808008B4_chdumbwaiterlift()].unk4);
                _subaddieDll_entrypoint_4(arg0, 0);
                _gcgoto_entrypoint_1(D_80800BC0_chdumbwaiterlift[arg0->unk6C_0].unk0, D_80800BC0_chdumbwaiterlift[arg0->unk6C_0].unk2);
            }
            break;
    }
}
#endif

void func_80800268_chdumbwaiterlift(Actor* arg0)
{
    if (arg0->unk70_10 == 6) {
        func_800C53EC(0, 0);
    }
    if (actor_getAdditionalMem(arg0, 0) != NULL) {
        _gcnewoption_entrypoint_6((OptionState*)arg0, 0);
    }
}

void func_80800B40_chdumbwaiterlift(Actor* arg0);
void func_808003C4_chdumbwaiterlift(Actor* arg0);
void func_80800608_chdumbwaiterlift(Actor* arg0, OptionState* arg1, s32 arg2, s32 arg3);

s32 func_808002C0_chdumbwaiterlift(Actor* arg0, s32 arg1, s32 arg2)
{
    switch (arg1) {
    case 0x2E:
        func_80800B40_chdumbwaiterlift(arg0);
        func_80101FDC(arg0, 1);
        break;
    case 0x95:
        func_808003C4_chdumbwaiterlift(arg0);
        break;
    case 0x20:
        func_80800608_chdumbwaiterlift(arg0, (OptionState*)func_80101080(), ((s16*)&arg2)[0], ((s16*)&arg2)[1]);
        break;
    default:
        return 0;
    }
    return 1;
}

extern void func_80101870(Actor*, void*);

void func_8080035C_chdumbwaiterlift(Actor* arg0, GraphicsBuffers* arg1)
{
    if (func_800EB854() == 3) {
        if (arg0->unk70_10 == 4) {
            _gcnewoption_entrypoint_1((OptionState*)actor_getAdditionalMem(arg0, 0), arg1);
        }
    } else {
        func_80101870(arg0, arg1);
    }
}

extern s32 func_8080094C_chdumbwaiterlift(void);
extern u8 D_80800BC6_chdumbwaiterlift[];
extern void _capod_entrypoint_21(Unk80132ED0*, u32, u8, s32);

extern s16 D_80800BC2_chdumbwaiterlift[];

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/dumbwaiterlift/func_808003C4_chdumbwaiterlift.s")
#else
// NONMATCHING: register allocation only (temp regs t8/t9/t0 vs original t7/t8/t9)
void func_808003C4_chdumbwaiterlift(Actor* arg0)
{
    s32 charIdx;
    s32 mapId;
    s32 idx;
    s32 slot;
    f32 f;

    charIdx = character_getActiveIndex();
    mapId = func_800EA090();
    idx = func_808008B4_chdumbwaiterlift();
    if (mapId != D_80800BC2_chdumbwaiterlift[idx * 4]) {
        return;
    }
    slot = func_8080094C_chdumbwaiterlift();
    ml_vec3f_copy((f32*)((u8*)arg0 + 0x18), arg0->position);
    if (slot < idx) {
        f = -150.0f;
    } else {
        f = 150.0f;
    }
    arg0->position[1] = arg0->position[1] + f;
    ml_vec3f_copy((f32*)((u8*)arg0 + 0x28), arg0->position);
    arg0->unk58 = 3.0f;
    func_80101FDC(arg0, 2);
    _subaddieDll_entrypoint_4(arg0, 1);
    func_800F608C(charIdx, 1);
    func_800F8294(charIdx, arg0->position);
    func_800F832C(charIdx, arg0->rotation);
    _capod_entrypoint_21(arg0->unk0, 0, D_80800BC6_chdumbwaiterlift[idx * 8], 0x2010);
}
#endif

void func_808004E8_chdumbwaiterlift(Actor* arg0, OptionState* arg1)
{
    _gcnewoption_entrypoint_14(arg1, 0, 1, 4, 4.0f);
    _gcnewoption_entrypoint_40(arg1, 0x41, 0x22, 0x20, 0.8f, 1.0f);
    _gcnewoption_entrypoint_32(arg1, 0xA3);
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/dumbwaiterlift/func_80800560_chdumbwaiterlift.s")
#else
// NONMATCHING: register allocation only (entry pointer / loop counter swap $s1/$s2)
void func_80800560_chdumbwaiterlift(OptionState* arg0)
{
    ChDumbwaiterLiftEntry* entry;
    s32 opt;
    s32 i;

    opt = 0;
    i = 0;
    entry = D_80800BC0_chdumbwaiterlift;
    for (i = 0; i < 5; i++, entry++) {
        if (map_getCurrent() != entry->unk0) {
            _gcnewoption_entrypoint_12(arg0, opt, i + 0xA);
            _gcnewoption_entrypoint_21(arg0, opt);
            _gcnewoption_entrypoint_31(arg0, opt, entry->unk7);
            opt++;
        }
    }
}
#endif

extern void _capod_entrypoint_21(Unk80132ED0*, u32, u8, s32);
extern u8 D_80800BC6_chdumbwaiterlift[];
extern s32 func_808009B8_chdumbwaiterlift(s32);
extern void func_80800B40_chdumbwaiterlift(Actor*);

void func_80800608_chdumbwaiterlift(Actor* arg0, OptionState* arg1, s32 arg2, s32 arg3)
{
    s32 idx1;
    s32 idx2;
    f32 f;

    switch (arg3) {
        case 0:
            func_80800560_chdumbwaiterlift(arg1);
            break;
        case 2:
            func_80800B40_chdumbwaiterlift(arg0);
            func_80101FDC(arg0, 5);
            break;
        case 3:
            idx1 = func_808009B8_chdumbwaiterlift(arg2);
            idx2 = func_808008B4_chdumbwaiterlift();
            arg0->unk6C_0 = idx1;
            ml_vec3f_copy((f32*)((u8*)arg0 + 0x28), arg0->position);
            ml_vec3f_copy((f32*)((u8*)arg0 + 0x18), arg0->position);
            if (idx1 < idx2) {
                f = -150.0f;
            } else {
                f = 150.0f;
            }
            *(f32*)((u8*)arg0 + 0x1C) = *(f32*)((u8*)arg0 + 0x1C) + f;
            arg0->unk58 = 3.0f;
            func_80101FDC(arg0, 6);
            func_800F8418(character_getActiveIndex(), arg0->position);
            func_800F8444(character_getActiveIndex(), arg0->rotation);
            func_80800B40_chdumbwaiterlift(arg0);
            _capod_entrypoint_21(arg0->unk0, 0, D_80800BC6_chdumbwaiterlift[idx2 * 8], 0x2010);
            _subaddieDll_entrypoint_4(arg0, 1);
            break;
    }
}

void func_80800A8C_chdumbwaiterlift(Actor* arg0);
void func_80800770_chdumbwaiterlift(Actor* arg0)
{
    if (_subaddiedialog_entrypoint_4(arg0->position, 0x50, 0) != 0) {
        if (activePlayer_includedInTransformMask(0x40) == 0) {
            _chmrtannoy_entrypoint_0();
            func_80800A8C_chdumbwaiterlift(arg0);
            _subaddiedialog_entrypoint_11(arg0->unk0, 0x133F, 0xF, NULL, 0xA3);
            func_80101FDC(arg0, 7);
        } else {
            func_80101FDC(arg0, 3);
        }
    }
}

extern void _gcnewoption_entrypoint_16();
extern void func_80101FDC(Actor*, u32);

void func_80800804_chdumbwaiterlift(Actor* arg0)
{
    OptionState* opt;

    _gcnewoption_entrypoint_4(arg0, 0, (u32*)_gcnewoption_entrypoint_16, (u32)_gcnewoption_entrypoint_35, 0x184E);
    opt = (OptionState*)actor_getAdditionalMem(arg0, 0);
    _gcnewoption_entrypoint_8(opt, 4);
    _gcnewoption_entrypoint_9(opt, 4);
    _gcnewoption_entrypoint_10(opt, 0);
    func_808004E8_chdumbwaiterlift(arg0, opt);
    _gcnewoption_entrypoint_11(opt);
    func_80101FDC(arg0, 4);
    func_80800A8C_chdumbwaiterlift(arg0);
    func_8010A828(arg0, 0xA);
}

s32 func_808008B4_chdumbwaiterlift(void)
{
    MapId map;
    s32 i;

    map = map_getCurrent();
    for (i = 0; i < 5; i++) {
        if (map == D_80800BC0_chdumbwaiterlift[i].unk0) {
            return i;
        }
    }
    return -1;
}

s32 func_8080094C_chdumbwaiterlift(void)
{
    ChDumbwaiterLiftEntry* entry = D_80800BC0_chdumbwaiterlift;
    s32 i;

    i = 0;
    for (i = 0; i < 5; i++, entry++) {
        if (flag_getValue(entry->unk4) != 0) {
            flag_setValueFalse(entry->unk4);
            return i;
        }
    }
    return -1;
}

s32 func_808009B8_chdumbwaiterlift(s32 arg0)
{
    MapId map;
    s32 n;
    s32 i;

    map = map_getCurrent();
    n = 0;
    for (i = 0; i < 5; i++) {
        if (map != D_80800BC0_chdumbwaiterlift[i].unk0) {
            if (arg0 == n) {
                return i;
            }
            n++;
        }
    }
    return -1;
}

void func_80800A8C_chdumbwaiterlift(Actor* arg0)
{
    f32 sp24[3];

    if (arg0->unk64_20) {
        return;
    }
    ml_vec3f_assign_value(sp24, 0.0f, arg0->rotation[1], 0.0f);
    func_800F8444(character_getActiveIndex(), sp24);
    _capod_entrypoint_2(arg0->unk0, 0x1B, 0x10);
    _capod_entrypoint_8(1);
    _gcdialogcamera_entrypoint_8();
    _capod_entrypoint_11(1, sp24);
    _capod_entrypoint_7(5, 0);
    _subaddieDll_entrypoint_4(arg0, 1);
    arg0->unk64_20 = 1;
}

void func_80800B40_chdumbwaiterlift(Actor* arg0)
{
    if (arg0->unk64_20) {
        _capod_entrypoint_3(0);
        _subaddieDll_entrypoint_4(arg0, 0);
        arg0->unk64_20 = 0;
    }
}
