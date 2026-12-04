#include "common.h"
#include "core2/1EB3750.h"
#include "core2/1EDA900.h"
#include "core2/1EDB4D0.h"
#include "core2/1ED8C80.h"
#include "core2/1EDCA30.h"
#include "su/baddiefind.h"
#include "core2/1EE4020.h"
#include "core2/1EC3810.h"
#include "core2/1EDC7B0.h"

void func_80800000_chmumbohealspell(Actor *arg0)
{
    if (flag_getValue(0x15E) && map_getCurrent() == 0x155) {
        func_800FFA88(arg0->unk0);
    } else if (!flag_getValue(0x189)) {
        func_800FFA88(arg0->unk0);
    }
    func_80103110(arg0, 0);
}

extern void _sumumbofx_entrypoint_5(void *, f32);
extern void _sumumbofx_entrypoint_8(void *, s32);
extern void _sumumbofx_entrypoint_9(void *, s32);
extern void _sumumbofx_entrypoint_7(void *, f32, s32, s32, f32 *, s32, s32);
extern void _sumumbofx_entrypoint_14(void *);
extern f32 _sumumbofx_entrypoint_21(void *);
void func_80800740_chmumbohealspell(Actor *arg0);
void func_80800450_chmumbohealspell(Actor *arg0, s32 arg1);

void func_80800074_chmumbohealspell(Actor *arg0)
{
    Actor *found9;
    Actor *found10;
    void *mem;

    switch (arg0->unk70_10) {
        case 2:
            if (flag_getValue(0x9DE)) {
                func_80800450_chmumbohealspell(arg0, 3);
            }
            break;
        case 3:
            func_80800740_chmumbohealspell(arg0);
            _sumumbofx_entrypoint_14(actor_getAdditionalMem(arg0, 0));
            if (_sumumbofx_entrypoint_21(actor_getAdditionalMem(arg0, 0)) <= 0.0f) {
                func_80800450_chmumbohealspell(arg0, 4);
            }
            break;
        case 4:
            func_80800740_chmumbohealspell(arg0);
            _sumumbofx_entrypoint_14(actor_getAdditionalMem(arg0, 0));
            _sumumbofx_entrypoint_5(actor_getAdditionalMem(arg0, 0), 4.0f);
            if (_sumumbofx_entrypoint_21(actor_getAdditionalMem(arg0, 0)) <= 0.0f) {
                func_80800450_chmumbohealspell(arg0, 5);
            }
            break;
        case 5:
            func_80800740_chmumbohealspell(arg0);
            _sumumbofx_entrypoint_14(actor_getAdditionalMem(arg0, 0));
            if (_sumumbofx_entrypoint_21(actor_getAdditionalMem(arg0, 0)) <= 0.0f) {
                func_80800450_chmumbohealspell(arg0, 6);
            }
            break;
        case 6:
            func_80800740_chmumbohealspell(arg0);
            _sumumbofx_entrypoint_14(actor_getAdditionalMem(arg0, 0));
            if (_sumumbofx_entrypoint_21(actor_getAdditionalMem(arg0, 0)) <= 0.0f) {
                func_80800450_chmumbohealspell(arg0, 8);
            }
            break;
        case 7:
            func_800FFA88(arg0->unk0);
            break;
        case 9:
            found9 = _subaddiefind_entrypoint_2(0x52D, 0);
            if (found9) {
                mem = actor_getAdditionalMem(arg0, 0);
                _sumumbofx_entrypoint_7(mem, func_80103EAC(found9), 0, 0x3C, found9->position, 0, 0);
            }
            _sumumbofx_entrypoint_14(actor_getAdditionalMem(arg0, 0));
            if (_sumumbofx_entrypoint_21(actor_getAdditionalMem(arg0, 0)) <= 0.0f) {
                func_80800450_chmumbohealspell(arg0, 10);
            }
            break;
        case 10:
            found10 = _subaddiefind_entrypoint_2(0x52D, 0);
            mem = actor_getAdditionalMem(arg0, 0);
            _sumumbofx_entrypoint_7(mem, func_80103EAC(found10), 0, 0x3C, found10->position, 0, 0);
            _sumumbofx_entrypoint_14(actor_getAdditionalMem(arg0, 0));
            if (_sumumbofx_entrypoint_21(actor_getAdditionalMem(arg0, 0)) <= 0.0f) {
                func_80800450_chmumbohealspell(arg0, 11);
            }
            break;
        case 1:
        case 8:
        case 11:
        default:
            break;
    }
}

void _capod_entrypoint_14(void);
void func_80103110(Actor*, u32);
void func_80800450_chmumbohealspell(Actor*, s32);

s32 func_808003A8_chmumbohealspell(Actor* arg0, s32 arg1, s32 arg2)
{
    switch (arg1) {
        case 0x4B:
            func_80800450_chmumbohealspell(arg0, 2);
            func_80103110(arg0, 1);
            return 1;
        case 0xB:
            if (arg2 == 0x10) {
                _capod_entrypoint_14();
                func_80800450_chmumbohealspell(arg0, 7);
                return 4;
            }
            return 3;
        case 0x49:
            if (arg2 == 0x71) {
                func_80800450_chmumbohealspell(arg0, 9);
                return 1;
            }
            return 0;
    }
    return 0;
}

extern f32 D_808008D0_chmumbohealspell[];
extern void _sumumbofx_entrypoint_0(Actor *, s32, s32, s16);
extern void _sumumbofx_entrypoint_1(Actor *, s32);
extern void _sumumbofx_entrypoint_2(void *);
extern void _sumumbofx_entrypoint_3(void *, f32);
extern void _sumumbofx_entrypoint_4(void *);
extern void _sumumbofx_entrypoint_15(void *, f32);
extern void _sumumbofx_entrypoint_16(void *, f32);
extern void _sumumbofx_entrypoint_17(void *, f32);
extern void _sumumbofx_entrypoint_18(void *, f32);
extern void _sumumbofx_entrypoint_24(void *, f32);
extern void _sumumbofx_entrypoint_25(void *, s32, f32 *);
extern s16 _chmumbopad_entrypoint_0(s32);
extern void _capod_entrypoint_13(Unk80132ED0 *, Unk80132ED0 *, u32, u32);
extern void _chglowbo_entrypoint_6(void);
extern void _glcutDll_entrypoint_6(u32, u32);

void func_80800450_chmumbohealspell(Actor *arg0, s32 arg1)
{
    s32 sp2C[3];

    switch (arg1) {
        case 2:
            func_80103110(arg0, 1);
            break;
        case 3:
            sp2C[0] = 0;
            sp2C[1] = 0;
            sp2C[2] = 0;
            _sumumbofx_entrypoint_0(arg0, 0, 0x3C, (s16)_chmumbopad_entrypoint_0(0x10));
            _sumumbofx_entrypoint_2(actor_getAdditionalMem(arg0, 0));
            _sumumbofx_entrypoint_25(actor_getAdditionalMem(arg0, 0), 0x7D, (f32 *)sp2C);
            _sumumbofx_entrypoint_24(actor_getAdditionalMem(arg0, 0), 0.65f);
            _sumumbofx_entrypoint_15(actor_getAdditionalMem(arg0, 0), 3.0f);
            _capod_entrypoint_13(arg0->unk0, arg0->unk0, 0x10, 0x800);
            func_8010A800(arg0, 2);
            break;
        case 4:
            _sumumbofx_entrypoint_18(actor_getAdditionalMem(arg0, 0), 4.0f);
            _chglowbo_entrypoint_6();
            break;
        case 5:
            _sumumbofx_entrypoint_17(actor_getAdditionalMem(arg0, 0), 3.0f);
            break;
        case 6:
            _sumumbofx_entrypoint_16(actor_getAdditionalMem(arg0, 0), 3.0f);
            break;
        case 7:
            _glcutDll_entrypoint_6(0x121, 0x71);
            break;
        case 8:
            _sumumbofx_entrypoint_1(arg0, 0);
            break;
        case 9:
            func_80103110(arg0, 1);
            _sumumbofx_entrypoint_0(arg0, 0, 0x3C, (s16)_chmumbopad_entrypoint_0(0x10));
            _sumumbofx_entrypoint_2(actor_getAdditionalMem(arg0, 0));
            _sumumbofx_entrypoint_25(actor_getAdditionalMem(arg0, 0), 0x7D, D_808008D0_chmumbohealspell);
            _sumumbofx_entrypoint_24(actor_getAdditionalMem(arg0, 0), 0.65f);
            _sumumbofx_entrypoint_17(actor_getAdditionalMem(arg0, 0), 3.0f);
            _sumumbofx_entrypoint_3(actor_getAdditionalMem(arg0, 0), 375.0f);
            _sumumbofx_entrypoint_4(actor_getAdditionalMem(arg0, 0));
            _capod_entrypoint_13(arg0->unk0, arg0->unk0, 0, 0x2900);
            break;
        case 10:
            _sumumbofx_entrypoint_16(actor_getAdditionalMem(arg0, 0), 3.0f);
            event_sendToActorsOfType(0x52D, 0x33, 0);
            break;
        case 11:
            _sumumbofx_entrypoint_1(arg0, 0);
            flag_setValueFalse(0x9DE);
            flag_setValueTrue(0x9DF);
            flag_setValueTrue(0x15E);
            break;
        case 1:
        default:
            break;
    }
    func_80102424(arg0, arg1);
}

extern Vec3f D_808008DC_chmumbohealspell;
extern Vec3f D_808008E8_chmumbohealspell;
extern Vec3f D_808008F4_chmumbohealspell;
extern void _sumumbofx_entrypoint_6(void *, f32, f32, s32, s32, Vec3f *, Vec3f *, Vec3f *);

void func_80800740_chmumbohealspell(Actor *arg0)
{
    Vec3f sp44;
    Vec3f sp38;
    Vec3f sp2C;

    sp44 = D_808008DC_chmumbohealspell;
    sp38 = D_808008E8_chmumbohealspell;
    sp2C = D_808008F4_chmumbohealspell;
    _sumumbofx_entrypoint_6(actor_getAdditionalMem(arg0, 0), 1400.0f, 500.0f, 0, 0x3C, &sp38, &sp2C, &sp44);
}

void func_80800800_chmumbohealspell(Actor *arg0, s32 arg1)
{
    if (actor_getAdditionalMem(arg0, 0) != NULL) {
        _sumumbofx_entrypoint_9(actor_getAdditionalMem(arg0, 0), arg1);
        _sumumbofx_entrypoint_8(actor_getAdditionalMem(arg0, 0), arg1);
    }
}

extern ActorData D_80800900_chmumbohealspell;
ActorData* chmumbohealspell_entrypoint_0()
{
    return &D_80800900_chmumbohealspell;
}
