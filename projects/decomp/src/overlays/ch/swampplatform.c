#include "common.h"

/* prototypes for this unit */
s32 flag_getValue(s32);
s32 _gccubesearch_entrypoint_10(s32, s32);
void func_80101FDC(Actor*, u32);
void func_80103110(Actor*, u32);
void* actor_getAdditionalMem(Actor*, u32);
void ml_vec3f_copy(f32*, f32*);
void ml_vec3f_assign_value(f32*, f32, f32, f32);
f32 func_80103EF4(Actor*);
void func_80103DFC(Actor*, f32*);
s32 _subaddiefind_entrypoint_4(s32, void*, s32);
void _sumumbofx_entrypoint_9(void*, void*);
void _sumumbofx_entrypoint_8(void*, void*);
void _sumumbofx_entrypoint_7(void*, f32, s32, s32, f32*, s32, s32);
void func_80101870(Actor*, void*);
void func_800DF500(f32, f32, f32);

void func_80800000_chswampplatform(Actor* arg0)
{
    if (flag_getValue(0x160) == 0) {
        if (_gccubesearch_entrypoint_10(0x28E, arg0->unk6C_21) == 0) {
            func_80101FDC(arg0, 0);
        }
        arg0->scale = 2.0f;
    } else {
        arg0->scale = 7.0f;
    }
    ml_vec3f_copy((f32*)&arg0->actorData[0], arg0->position);
    ml_vec3f_assign_value((f32*)&arg0->actorData[4], 1.0f, 1.0f, 1.0f);
    *(u8*)((u8*)arg0 + 0x65) &= 0xFFEF;
    *(u8*)((u8*)arg0 + 0x65) &= 0xF7;
    *(f32*)((u8*)arg0 + 0x34) = 0.0f;
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/swampplatform/func_808000BC_chswampplatform.s")
#else
// NONMATCHING: the switch table is .rodata instead of jtbl_808009B0_chswampplatform
// (R_MIPS_HI16/LO16 .rodata vs the jtbl_ label); register choice, one stack slot
// for the case-4 float (48(sp) vs a nop) and instruction scheduling only.
s32 _chmumbopad_entrypoint_0(s32);
void _sumumbofx_entrypoint_0(s32, s32, s32, s32);
void _sumumbofx_entrypoint_2(void*);
void _sumumbofx_entrypoint_25(void*, s32, s32*);
void _sumumbofx_entrypoint_24(void*, f32);
void _sumumbofx_entrypoint_15(void*, f32);
void _sumumbofx_entrypoint_14(void*);
s32 _sumumbofx_entrypoint_27(void*);
void _sumumbofx_entrypoint_18(void*, f32);
void _sumumbofx_entrypoint_5(void*, f32);
void _sumumbofx_entrypoint_17(void*, f32);
f32 _sumumbofx_entrypoint_21(void*);
void _sumumbofx_entrypoint_16(void*, f32);
void _sumumbofx_entrypoint_1(void*, s32);
void _chglowbo_entrypoint_6(void);
void _capod_entrypoint_13(Unk80132ED0*, Unk80132ED0*, u32, u32);
void func_80800804_chswampplatform(Actor*);
void func_8010A800(Actor*, s32);
void flag_setValueTrue(s32);
void flag_setValueFalse(s32);
f32 func_800138D0(f32);
f32 mlAbsF(f32);
void _subaddieaudioquick_entrypoint_2(Actor*, f32*, s32*);
extern s32 D_808009D0_chswampplatform[];
extern s32 D_808009E4_chswampplatform[];

void func_808000BC_chswampplatform(Actor* arg0)
{
    s32 vec[3];
    f32 f;
    f32 f2;

    switch (((u32)*(u16*)((u8*)arg0 + 0x72)) >> 10) {
    case 0:
        func_80103110(arg0, 0);
        break;
    case 1:
        if (flag_getValue(0x9DE) == 0) {
            break;
        }
        vec[0] = 0;
        vec[1] = 0;
        vec[2] = 0;
        _sumumbofx_entrypoint_0((s32)arg0, 1, 0x32, (s16)_chmumbopad_entrypoint_0(8));
        _sumumbofx_entrypoint_2(actor_getAdditionalMem(arg0, 1));
        _sumumbofx_entrypoint_25(actor_getAdditionalMem(arg0, 1), 0x7D, vec);
        _sumumbofx_entrypoint_24(actor_getAdditionalMem(arg0, 1), 0.65f);
        _sumumbofx_entrypoint_15(actor_getAdditionalMem(arg0, 1), 3.0f);
        _capod_entrypoint_13(arg0->unk0, NULL, 0xA, 0x210);
        func_80101FDC(arg0, 2);
        func_8010A800(arg0, 2);
        break;
    case 2:
        func_80800804_chswampplatform(arg0);
        _sumumbofx_entrypoint_14(actor_getAdditionalMem(arg0, 1));
        if (_sumumbofx_entrypoint_27(actor_getAdditionalMem(arg0, 1)) == 0) {
            break;
        }
        _sumumbofx_entrypoint_18(actor_getAdditionalMem(arg0, 1), 4.0f);
        func_80101FDC(arg0, 3);
        break;
    case 3:
        func_80800804_chswampplatform(arg0);
        _sumumbofx_entrypoint_14(actor_getAdditionalMem(arg0, 1));
        _sumumbofx_entrypoint_5(actor_getAdditionalMem(arg0, 1), 2.0f);
        if (_sumumbofx_entrypoint_27(actor_getAdditionalMem(arg0, 1)) == 0) {
            break;
        }
        _sumumbofx_entrypoint_17(actor_getAdditionalMem(arg0, 1), 4.0f);
        func_80101FDC(arg0, 4);
        break;
    case 4:
        f = _sumumbofx_entrypoint_21(actor_getAdditionalMem(arg0, 1));
        if (f > 2.0f) {
            if (!arg0->unk64_20) {
                _subaddieaudioquick_entrypoint_2(arg0, arg0->position, D_808009D0_chswampplatform);
                *(u8*)((u8*)arg0 + 0x65) |= 0x10;
            }
            f = _sumumbofx_entrypoint_21(actor_getAdditionalMem(arg0, 1));
            f = func_800138D0(((f - 2.0f) * 0.5f) * 90.0f);
            arg0->unk58 = f;
            f2 = f + f + 1.0f;
            arg0->actorData[4] = *(u32*)&f2;
            arg0->actorData[5] = *(u32*)&f2;
            arg0->actorData[6] = *(u32*)&f2;
            arg0->scale = f * 5.0f * 0.5f + 2.0f;
        } else {
            if (!arg0->unk64_19) {
                _subaddieaudioquick_entrypoint_2(arg0, arg0->position, D_808009E4_chswampplatform);
                *(u8*)((u8*)arg0 + 0x65) |= 0x08;
            }
            f = _sumumbofx_entrypoint_21(actor_getAdditionalMem(arg0, 1));
            f2 = 1.0f - func_800138D0((f * 0.5f) * 90.0f);
            arg0->unk58 = f2;
            arg0->scale = (1.0f - f2) * 5.0f * 0.5f + 2.0f + 2.5f;
            f = mlAbsF(func_800138D0((f2 * 1.5f) * 360.0f)) * (f2 + f2) + 1.0f;
            arg0->actorData[4] = *(u32*)&f;
            f = mlAbsF(func_800138D0((f2 * 2.5f) * 360.0f)) * (f2 + f2) + 1.0f;
            arg0->actorData[5] = *(u32*)&f;
            f = mlAbsF(func_800138D0((f2 + f2) * 360.0f)) * (f2 + f2) + 1.0f;
            arg0->actorData[6] = *(u32*)&f;
        }
        func_80800804_chswampplatform(arg0);
        _sumumbofx_entrypoint_14(actor_getAdditionalMem(arg0, 1));
        if (_sumumbofx_entrypoint_27(actor_getAdditionalMem(arg0, 1)) == 0) {
            break;
        }
        _chglowbo_entrypoint_6();
        func_80101FDC(arg0, 5);
        _sumumbofx_entrypoint_16(actor_getAdditionalMem(arg0, 1), 3.0f);
        break;
    case 5:
        func_80800804_chswampplatform(arg0);
        _sumumbofx_entrypoint_14(actor_getAdditionalMem(arg0, 1));
        if (_sumumbofx_entrypoint_27(actor_getAdditionalMem(arg0, 1)) == 0) {
            break;
        }
        func_80101FDC(arg0, 6);
        break;
    case 6:
        _sumumbofx_entrypoint_1(arg0, 1);
        flag_setValueFalse(0x9DE);
        flag_setValueTrue(0x9DF);
        func_8010A800(arg0, 0);
        flag_setValueTrue(0x160);
        func_80101FDC(arg0, 7);
        break;
    case 7:
        func_80103110(arg0, 0);
        break;
    }
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/swampplatform/func_8080061C_chswampplatform.s")
#else
// NONMATCHING: frame size only (8 bytes too big: sp-112 vs sp-120) and the stack slots that follow from it
void func_8080061C_chswampplatform(Actor* arg0, void* arg1)
{
    Actor* arr[5];
    f32 temp;
    s32 n;
    s32 i;

    if (flag_getValue(0x9DE) != 0) {
        if (actor_getAdditionalMem(arg0, 1) != NULL) {
            n = _subaddiefind_entrypoint_4(0x28E, arr, 5);
            _sumumbofx_entrypoint_9(actor_getAdditionalMem(arg0, 1), arg1);
            for (i = 0; i < n; i++) {
                temp = func_80103EF4(arr[i]);
                arr[i]->position[1] = *(f32*)((u8*)arr[i] + 0x1C) - temp * 0.5f;
                if (*(f32*)((u8*)arg0 + 0x28) != 0.0f && *(f32*)((u8*)arg0 + 0x2C) != 0.0f && *(f32*)((u8*)arg0 + 0x30) != 0.0f) {
                    func_800DF500(*(f32*)((u8*)arg0 + 0x28), *(f32*)((u8*)arg0 + 0x2C), *(f32*)((u8*)arg0 + 0x30));
                }
                arr[i]->scale = arg0->scale;
                func_80101870(arr[i], arg1);
            }
            _sumumbofx_entrypoint_8(actor_getAdditionalMem(arg0, 1), arg1);
            return;
        }
        return;
    }
    temp = func_80103EF4(arg0);
    arg0->position[1] = *(f32*)((u8*)arg0 + 0x1C) - temp * 0.5f;
    func_80101870(arg0, arg1);
}
#endif

s32 func_808007A4_chswampplatform(Actor* arg0, s32 arg1, s32 arg2)
{
    if (arg1 == 0x4B) {
        if (arg2 == 8) {
            if ((((u32)*(u16*)((u8*)arg0 + 0x72)) >> 10) == 0) {
                func_80101FDC(arg0, 1);
                func_80103110(arg0, 1);
            }
        }
        return 1;
    }
    return 0;
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/swampplatform/func_80800804_chswampplatform.s")
#else
// NONMATCHING: only the stack offset of vec[] differs (sp+0x88 vs sp+0x78), frame is the same
f32 func_80103EAC(Actor*);
#define BT_MAX(x, y) ((x) > (y) ? (x) : (y))

void func_80800804_chswampplatform(Actor* arg0)
{
    Actor* arr[5];
    f32 vec[3];
    f32 val;
    f32 t;
    s32 n;
    s32 i;
    s32 step;

    t = func_80103EAC(arg0);
    val = BT_MAX(BT_MAX(*(f32*)((u8*)arg0 + 0x28), *(f32*)((u8*)arg0 + 0x2C)), *(f32*)((u8*)arg0 + 0x30)) * t;
    n = _subaddiefind_entrypoint_4(0x28E, arr, 5);
    step = 0x32 / n;
    if (val > *(f32*)((u8*)arg0 + 0x34)) {
        *(f32*)((u8*)arg0 + 0x34) = val;
    } else {
        val = *(f32*)((u8*)arg0 + 0x34);
    }
    for (i = 0; i < n; i++) {
        func_80103DFC(arr[i], vec);
        _sumumbofx_entrypoint_7(actor_getAdditionalMem(arg0, 1), val, i * step, (i + 1) * step, vec, 0, 0);
    }
}
#endif

extern ActorData D_808009F8_chswampplatform;
ActorData* chswampplatform_entrypoint_0()
{
    return &D_808009F8_chswampplatform;
}
