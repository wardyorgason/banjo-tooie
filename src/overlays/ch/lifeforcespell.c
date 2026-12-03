#include "common.h"

extern ActorData D_80800460_chlifeforcespell;
extern Vec3f D_808004A8_chlifeforcespell;
extern f32 D_808004C0_chlifeforcespell[];
void* actor_getAdditionalMem(Actor*, u32);
Actor* func_80106790(Unk80132ED0*);
s32 flag_getValue(s32);
void _sumumbofx_entrypoint_9(void *, s32);
void _sumumbofx_entrypoint_8(void *, s32);
void _sumumbofx_entrypoint_0(void *, s32, s32, s16);
void _sumumbofx_entrypoint_2(void *);
void _sumumbofx_entrypoint_25(void *, s32, f32 *);
void _sumumbofx_entrypoint_24(void *, s32);
void _sumumbofx_entrypoint_15(void *, s32);
void _sumumbofx_entrypoint_20(void *, s32);
f32 _sumumbofx_entrypoint_22(void *);
void _subaddiefade_entrypoint_9(Actor *, s32 *);
void func_800F3214(s32 *, f32 *, f32 *, f32);
f32 ml_map_f(f32, f32, f32, f32, f32);
s16 _chmumbopad_entrypoint_0(s32);
Actor *func_80108528(s32, f32[3], s32, Actor **);

ActorData* chlifeforcespell_entrypoint_0()
{
    return &D_80800460_chlifeforcespell;
}

void func_8080000C_chlifeforcespell(Actor *arg0)
{
    Vec3f sp2C;
    void *temp;

    sp2C = D_808004A8_chlifeforcespell;
    _sumumbofx_entrypoint_0(arg0, 1, 0x14, _chmumbopad_entrypoint_0(0xD));
    temp = actor_getAdditionalMem(arg0, 1);
    _sumumbofx_entrypoint_2(temp);
    _sumumbofx_entrypoint_25(temp, 0x96, sp2C.f);
    _sumumbofx_entrypoint_24(temp, 0x3F333333);
    _sumumbofx_entrypoint_15(temp, 0x40000000);
    _sumumbofx_entrypoint_20(temp, 0x40400000);
}

void _subaddieskeleton_entrypoint_0(Actor *, s32, f32 *);
void _sumumbofx_entrypoint_7(void *, f32, s32, s32, f32 *, f32 *, f32 *);
void _sumumbofx_entrypoint_1(Actor *, s32);
s32 _sumumbofx_entrypoint_5(void *, f32);
void _sumumbofx_entrypoint_17(void *, f32);
void _sumumbofx_entrypoint_16(void *, f32);
void _sumumbofx_entrypoint_14(void *);
f32 _sumumbofx_entrypoint_21(void *);
s32 timer_reachedZero(f32 *);
void _chglowbo_entrypoint_6(void);
void ml_vec3f_clear(f32 *);
void func_80101FDC(Actor *, s32);
void func_800FFA88(Unk80132ED0 *);
s32 func_8010114C(Unk80132ED0 *, s32, s32);
void flag_setValueTrue(s32);
void flag_setValueFalse(s32);
extern f32 D_808004B4_chlifeforcespell[];

void func_808000C8_chlifeforcespell(Actor *arg0)
{
    f32 sp44[3];
    void *sp40;
    Actor *sp3C;

    sp40 = actor_getAdditionalMem(arg0, 1);
    sp3C = func_80106790(arg0->unk3C);
    ml_vec3f_clear(sp44);
    if (flag_getValue(0x9DE)) {
        _subaddieskeleton_entrypoint_0(sp3C, arg0->unk6C_0, arg0->position);
        _sumumbofx_entrypoint_7(sp40, *(f32 *)&arg0->actorData[3], 0, 0x14, sp44, arg0->position, D_808004B4_chlifeforcespell);
        switch (arg0->unk70_10) {
        case 1:
            if (_sumumbofx_entrypoint_21(sp40) == 0.0f) {
                timer_reachedZero(&arg0->unk58);
                if (_sumumbofx_entrypoint_5(sp40, 1.85f)) {
                    _sumumbofx_entrypoint_17(sp40, *(f32 *)&arg0->actorData[4]);
                    func_80101FDC(arg0, 2);
                    arg0->unk58 = *(f32 *)&arg0->actorData[4];
                }
            }
            break;
        case 2:
            if (timer_reachedZero(&arg0->unk58)) {
                _chglowbo_entrypoint_6();
                _sumumbofx_entrypoint_16(sp40, 1.5f);
                func_80101FDC(arg0, 3);
            }
            break;
        case 3:
            if (_sumumbofx_entrypoint_22(sp40) < 0.05f) {
                _sumumbofx_entrypoint_1(arg0, 1);
                func_8010114C(arg0->unk3C, 0x4C, 0);
                func_800FFA88(arg0->unk0);
                flag_setValueTrue(0x9DF);
                flag_setValueFalse(0x9DE);
                return;
            }
            break;
        }
        _sumumbofx_entrypoint_14(sp40);
    }
}
void func_8080028C_chlifeforcespell(Actor *arg0, s32 arg1)
{
    _sumumbofx_entrypoint_9(actor_getAdditionalMem(arg0, 1), arg1);
    _sumumbofx_entrypoint_8(actor_getAdditionalMem(arg0, 1), arg1);
}

Unk80132ED0 *chlifeforcespell_entrypoint_1(Actor **arg0, f32 *arg1, s32 arg2, f32 arg3, s32 arg4)
{
    Actor *temp_v0;

    temp_v0 = func_80108528(0x45C, arg1, 0, arg0);
    *(f32 *)&temp_v0->actorData[3] = (f32)arg2;
    temp_v0->unk6C_0 = arg4;
    *(f32 *)&temp_v0->actorData[4] = arg3;
    temp_v0->unk58 = 1.85f;
    temp_v0->unk3C = (*arg0)->unk0;
    return temp_v0->unk0;
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/lifeforcespell/chlifeforcespell_entrypoint_2.s")
#else
// NONMATCHING: frame 8 bytes too small (sp+0x24..0x2C unused in the original); all stack slots 8 bytes lower
s32 chlifeforcespell_entrypoint_2(Actor *arg0, Unk80132ED0 *arg1, s32 *arg2)
{
    Actor *sp3C;
    void *sp38;
    s32 sp2C[3];

    sp3C = func_80106790(arg1);
    sp38 = actor_getAdditionalMem(sp3C, 1);
    if ((flag_getValue(0x9DE) != 0) && (sp38 != NULL)) {
        _subaddiefade_entrypoint_9(arg0, sp2C);
        if (sp3C->unk70_10 == 1) {
            func_800F3214(arg2, (f32 *)sp2C, D_808004C0_chlifeforcespell, ml_map_f(sp3C->unk58, 0.0f, 1.85f, 1.0f, 0.0f));
        } else {
            func_800F3214(arg2, (f32 *)sp2C, D_808004C0_chlifeforcespell, _sumumbofx_entrypoint_22(sp38));
        }
        return 1;
    }
    _subaddiefade_entrypoint_9(arg0, arg2);
    return 0;
}
#endif
