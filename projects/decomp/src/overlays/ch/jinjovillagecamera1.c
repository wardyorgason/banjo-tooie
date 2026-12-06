#include "common.h"

s32 _chjinjo_entrypoint_2(s32);
extern u8 D_80800488_chjinjovillagecamera1[];
void _glcutDll_entrypoint_17();
extern void func_80101FDC(Actor*, u32);
void _chjinjo_entrypoint_1(s32, s32);
extern s32 timer_reachedZero(f32*);
void func_808002BC_chjinjovillagecamera1(s32);
extern s32 _glcutDll_entrypoint_19(u32);
extern u32 map_getCurrent(void);
extern s32 collectable_getNumJinjoCollectedColor(s32);
extern s32 func_800D129C(u32);
extern s32 event_sendToActorsOfType(s32, s32, s32);
extern s32 func_800FDC28(u32);

void func_80800000_chjinjovillagecamera1(Actor* arg0, s32 arg1, s32 arg2)
{
    switch (arg1) {
    case 0x1522:
        _glcutDll_entrypoint_17();
        break;
    case 0x1523:
    case 0x1524:
    case 0x1565:
        func_80101FDC(arg0, 2);
        arg0->unk58 = 1.5f;
        break;
    }
}

extern u8 D_80800470_chjinjovillagecamera1[];
extern u8 D_8080047C_chjinjovillagecamera1[];
s32 _chjinjo_entrypoint_0(s32);
s32 _chjinjo_entrypoint_3(s32);
extern s32 _glcutDll_entrypoint_9();
extern void _glcutDll_entrypoint_24(u32, u32, u32);
extern void _capod_entrypoint_13(Unk80132ED0*, s32, u32, u32);
extern s32 _subaddiedialog_entrypoint_11(Unk80132ED0*, u32, u32, void*, u32);
extern s32 flag_getMultipleValue(s32, s32);
extern void flag_setValueTrue(s32);
extern s32 func_800DA9E4(s32, s32);

s32 func_80800078_chjinjovillagecamera1(Actor* arg0, s32 arg1, s32 arg2)
{
    s32 idxB;
    s32 a;
    s32 idx;
    s32 pad;
    s32 ev;

    switch (arg1) {
    case 0xB:
        idxB = flag_getMultipleValue(0x6D0, 4);
        if (map_getCurrent() == 0x142) {
            a = _chjinjo_entrypoint_3(idxB);
            _glcutDll_entrypoint_24(a, _glcutDll_entrypoint_9(), 0x84);
            return 3;
        }
        if (arg2 == D_8080047C_chjinjovillagecamera1[idxB]) {
            flag_setValueTrue(0x39E);
        }
        return 3;
    case 0x49:
        idx = flag_getMultipleValue(0x6D0, 4);
        if (!_glcutDll_entrypoint_19(0x84)) {
            return 0;
        }
        if (map_getCurrent() == 0x142) {
            _capod_entrypoint_13(arg0->unk0, 0, D_80800470_chjinjovillagecamera1[idx], 0x810);
            return 1;
        }
        _capod_entrypoint_13(arg0->unk0, 0, D_8080047C_chjinjovillagecamera1[idx], 0x2830);
        if (func_800DA9E4(0x43C, 1) == 0) {
            if (collectable_getNumJinjoCollectedColor(idx) == func_800D129C(idx)) {
                flag_setValueTrue(0x43D);
                _subaddiedialog_entrypoint_11(arg0->unk0, 0x1524, 4, 0, _chjinjo_entrypoint_0(idx));
            } else {
                _subaddiedialog_entrypoint_11(arg0->unk0, 0x1522, 4, 0, _chjinjo_entrypoint_0(idx));
            }
            return 1;
        }
        if (func_800DA9E4(0x43D, 1) == 0) {
            if (idx == 0) {
                ev = 0x1565;
            } else {
                ev = 0x1523;
            }
            _subaddiedialog_entrypoint_11(arg0->unk0, ev, 4, 0, _chjinjo_entrypoint_0(idx));
            return 1;
        }
        break;
    case 0x2E:
        func_80800000_chjinjovillagecamera1(arg0, ((s16*)&arg2)[0], ((s16*)&arg2)[1]);
        break;
    default:
        return 0;
    }
    return 1;
}

void func_808002BC_chjinjovillagecamera1(s32 arg0)
{
    s32 idx = _chjinjo_entrypoint_2(-1);

    if (idx == -1) {
        return;
    }
    func_800BF744(9, 0);
    func_800BF744(D_80800488_chjinjovillagecamera1[idx], 1);
}

void func_80800310_chjinjovillagecamera1(s32 arg0)
{
    s32 jinjo;
    s32 num;
    s32 unk;
    s32 same;

    func_808002BC_chjinjovillagecamera1(arg0);
    if (map_getCurrent() == 0x142) {
        return;
    }
    jinjo = _chjinjo_entrypoint_2(-1);
    num = collectable_getNumJinjoCollectedColor(jinjo);
    unk = func_800D129C(jinjo);
    same = (num == unk);
    if (_glcutDll_entrypoint_19(0x84)) {
        if (same && unk != 1) {
            return;
        }
        event_sendToActorsOfType(0x48F, 0x7E, 0);
    } else {
        if (!same) {
            return;
        }
        func_800FDC28(0x12);
    }
}

void func_808003C0_chjinjovillagecamera1(Actor* arg0)
{
    switch (arg0->unk70_10) {
    case 2:
        if (timer_reachedZero(&arg0->unk58)) {
            _chjinjo_entrypoint_1(_chjinjo_entrypoint_2(-1), 0);
            func_80101FDC(arg0, 3);
            arg0->unk58 = 2.5f;
        }
        break;
    case 3:
        if (timer_reachedZero(&arg0->unk58)) {
            _glcutDll_entrypoint_17();
        }
        break;
    }
}

extern ActorData D_80800494_chjinjovillagecamera1;
ActorData* chjinjovillagecamera1_entrypoint_0()
{
    return &D_80800494_chjinjovillagecamera1;
}
