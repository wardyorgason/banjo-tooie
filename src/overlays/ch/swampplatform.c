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

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/swampplatform/func_808000BC_chswampplatform.s")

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

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/swampplatform/func_80800804_chswampplatform.s")

extern ActorData D_808009F8_chswampplatform;
ActorData* chswampplatform_entrypoint_0()
{
    return &D_808009F8_chswampplatform;
}
