#include "common.h"
#include "gc/cubesearch.h"
#include "gs/propctrl.h"
#include "core2/1EB3750.h"
#include "core2/1EDC7B0.h"
#include "gl/cutDll.h"

typedef struct {
    /* 0x00 */ s32 unk0;
    /* 0x04 */ GameFlag unk4;
    /* 0x08 */ s32 unk8;
    /* 0x0C */ s32 unkC;
    /* 0x10 */ s32 unk10;
} TimetableEntry;

extern TimetableEntry D_80800730_chtimetable[];
extern TimetableEntry D_80800738_chtimetable[];
extern TimetableEntry D_8080073C_chtimetable[];
extern TimetableEntry D_8080080C_chtimetable[];

s32 func_808000B0_chtimetable(s32);
void func_80800000_chtimetable(Actor*, s32, f32*);

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/timetable/func_80800000_chtimetable.s")

void func_80800058_chtimetable(Actor* arg0)
{
    func_80102FDC(arg0, arg0->scale * 0.75f);
    func_80800000_chtimetable(arg0, 0, (f32*)((u8*)arg0 + 0x28));
    func_80800000_chtimetable(arg0, 1, (f32*)((u8*)arg0 + 0x18));
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/timetable/func_808000B0_chtimetable.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/timetable/func_8080016C_chtimetable.s")

void _glcutDll_entrypoint_22(u32 arg0);

void func_8080025C_chtimetable(s32 arg0, s32 arg1, s32 arg2)
{
    flag_setValueTrue(D_8080073C_chtimetable[func_808000B0_chtimetable(arg2)].unk0);
    flag_setValueTrue(0x6B7);
    _glcutDll_entrypoint_0();
    _glcutDll_entrypoint_7(arg1);
    _glcutDll_entrypoint_10(arg2);
    _glcutDll_entrypoint_22(0x72);
    _glcutDll_entrypoint_16();
}

s32 func_808002D4_chtimetable(s32 arg0)
{
    return D_80800738_chtimetable[func_808000B0_chtimetable(arg0)].unk0;
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/timetable/func_80800308_chtimetable.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/timetable/func_80800364_chtimetable.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/timetable/func_80800404_chtimetable.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/timetable/func_808005B8_chtimetable.s")

extern ActorData D_808007CC_chtimetable;
ActorData* chtimetable_entrypoint_0()
{
    return &D_808007CC_chtimetable;
}
