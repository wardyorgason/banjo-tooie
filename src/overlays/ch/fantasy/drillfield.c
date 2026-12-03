#include "common.h"

typedef struct {
    s32 unk0;
    s32 unk4;
} DrillFieldSlot;

extern DrillFieldSlot B_80800A10_chfantasydrillfield[8];
extern DrillFieldSlot B_80800A18_chfantasydrillfield[8];
extern s32 D_808008B0_chfantasydrillfield[];
extern f32 D_808008D0_chfantasydrillfield[];
extern f32 D_80800950_chfantasydrillfield[];
extern f32 D_80800988_chfantasydrillfield[];

extern s32 flag_getValue(GameFlag);
extern void flag_setValue(GameFlag, s32);
extern void flag_setValueTrue(GameFlag);
extern void flag_setValueFalse(GameFlag);
extern s32 _subaddiefind_entrypoint_4(s32, Actor**, s32);
extern s32 _gccubesearch_entrypoint_9(s32, Prop**, s32);
extern void ml_vec3f_assign_value(f32[], f32, f32, f32);
extern void func_80103014(Actor*);
extern void func_80103110(Actor*, u32);
extern void func_80108B04(Actor*, u32);
extern s32 _subaddieDll_entrypoint_6(Actor*, s32);
extern void func_80800000_chfantasydrillfield(Actor*);
extern void func_808000C4_chfantasydrillfield(Actor*);
extern s32 func_80800360_chfantasydrillfield(void);
extern s32 func_808003C8_chfantasydrillfield(s32);
extern void func_8080048C_chfantasydrillfield(Actor*);
extern void func_808004E8_chfantasydrillfield(Actor*);
extern s32 func_8080054C_chfantasydrillfield(Actor*, s32, s32);

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/fantasy/drillfield/func_80800000_chfantasydrillfield.s")
#else
// NONMATCHING: frame 8 bytes too big (array at sp+0x30 vs sp+0x28) and temp register picks differ
void func_80800000_chfantasydrillfield(Actor* arg0)
{
    Actor* sp28[8];
    Actor** p;
    s32 i;
    s32 count;

    i = _subaddiefind_entrypoint_4(0x40A, sp28, 8) - 1;
    count = 0;
    if (i >= 0) {
        p = &sp28[i];
        do {
            if ((u32)arg0->unk6C_21 > (u32)(*p)->unk6C_21) {
                count++;
            }
            p--;
        } while (p >= sp28);
    }
    ml_vec3f_assign_value(arg0->position, D_808008D0_chfantasydrillfield[count * 4],
        D_808008D0_chfantasydrillfield[count * 4 + 1], D_808008D0_chfantasydrillfield[count * 4 + 2]);
    arg0->rotation[0] = D_808008D0_chfantasydrillfield[count * 4 + 3];
    func_80103014(arg0);
}
#endif

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/fantasy/drillfield/func_808000C4_chfantasydrillfield.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/fantasy/drillfield/func_80800360_chfantasydrillfield.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/fantasy/drillfield/func_808003C8_chfantasydrillfield.s")

void func_8080048C_chfantasydrillfield(Actor* arg0)
{
    s32 v;

    func_80800000_chfantasydrillfield(arg0);
    v = flag_getValue(0xA0F);
    if (v == 0) {
        flag_setValueTrue(0xA0F);
        func_808000C4_chfantasydrillfield(arg0);
    }
    arg0->actorData[7] = func_808003C8_chfantasydrillfield(arg0->unk6C_21);
}

void func_808004E8_chfantasydrillfield(Actor* arg0)
{
    switch ((u32)*(u16*)((u8*)arg0 + 0x72) >> 10) {
    case 1:
        func_80103110(arg0, 0);
        break;
    case 2:
        if (_subaddieDll_entrypoint_6(arg0, 0xB) != 0) {
            func_80108B04(arg0, 1);
        }
        break;
    }
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/fantasy/drillfield/func_8080054C_chfantasydrillfield.s")

extern ActorData D_808009C4_chfantasydrillfield;
ActorData* chfantasydrillfield_entrypoint_0()
{
    return &D_808009C4_chfantasydrillfield;
}
