#include "ch/bottles/family.h"

void func_80800520_chbottlesfamily(Actor*);
void func_80800BC0_chbottlesfamily(Actor*);

extern ActorData D_80800DE0_chbottlesfamily;
ActorData* chbottlesfamily_entrypoint_0()
{
    return &D_80800DE0_chbottlesfamily;
}
extern ActorData D_80800E28_chbottlesfamily;
ActorData* chbottlesfamily_entrypoint_1()
{
    return &D_80800E28_chbottlesfamily;
}
extern ActorData D_80800E70_chbottlesfamily;
ActorData* chbottlesfamily_entrypoint_2()
{
    return &D_80800E70_chbottlesfamily;
}
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/bottles/family/func_80800024_chbottlesfamily.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/bottles/family/func_80800080_chbottlesfamily.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/bottles/family/func_80800124_chbottlesfamily.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/bottles/family/func_808001B0_chbottlesfamily.s")

void func_80800720_chbottlesfamily(Actor *);
void _subaddierouteDll_entrypoint_1(Actor *);

s32 func_8080046C_chbottlesfamily(Actor *arg0, s32 arg1) {
    if (arg1 == 0x95) {
        func_80800720_chbottlesfamily(arg0);
        _subaddierouteDll_entrypoint_1(arg0);
    } else {
        func_80800720_chbottlesfamily(arg0);
        return;
    }
    return 1;
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/bottles/family/func_808004B4_chbottlesfamily.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/bottles/family/func_80800520_chbottlesfamily.s")

void _subaddieaudioquick_entrypoint_3(Actor *, f32 *, u32 *, f32);
extern u32 D_80800F20_chbottlesfamily;

void func_808005D0_chbottlesfamily(Actor *arg0) {
    _subaddieaudioquick_entrypoint_3(arg0, arg0->position, &D_80800F20_chbottlesfamily, 0.08f);
}

void func_80800600_chbottlesfamily(Actor *arg0) {
    if (_glcutDll_entrypoint_20()) {
        func_80102424(arg0, 5);
    }
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/bottles/family/func_80800630_chbottlesfamily.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/bottles/family/func_80800720_chbottlesfamily.s")

void func_8080086C_chbottlesfamily(Actor* arg0) 
{
    _suexpression_entrypoint_8(arg0, 1);
}
void func_8080088C_chbottlesfamily(Actor* arg0, s32 arg1, s32 arg2)
{
	switch (arg1)
	{
	case 0x1503:
		func_80800BC0_chbottlesfamily(arg0);
		func_8009032C(ABILITY_2B_AMAZE_O_GAZE_GOGGLES); //Give Amaze O Gaze
		func_800FC6B0(0xEU);
		break;

	case 0x1501:
		func_80800BC0_chbottlesfamily(arg0);
		_glcutDll_entrypoint_6(0x142U, 0x66U);
		break;

	default:
		if (arg0->unk6C_0)
		{
			func_80800BC0_chbottlesfamily(arg0);
		}
		break;
	}
	if ((u32)(arg0->unk6C_9) == 0x43C)
	{
		if (rand_percentChance(0.5f) != 0)
		{
			func_80800520_chbottlesfamily(arg0);
			return;
		}
		func_80101FDC(arg0, 1U);
		arg0->unk58 = rand_fBounded(5.0f, 10.0f) * 0.5f;
		return;
	}
	func_80101FDC(arg0, 1U);
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/bottles/family/func_8080099C_chbottlesfamily.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/bottles/family/func_808009F0_chbottlesfamily.s")

s32 func_80800A44_chbottlesfamily(Actor *arg0) {
    switch (arg0->unk6C_9) {
        case 0x43C:
            return 0xB0;
        case 0x43D:
            return 0xB1;
        default:
            return 0xAF;
    }
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/bottles/family/func_80800A84_chbottlesfamily.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/bottles/family/func_80800B64_chbottlesfamily.s")

void _capod_entrypoint_3(u32);

void func_80800BC0_chbottlesfamily(Actor *arg0) {
    if (arg0->unk6C_0) {
        _capod_entrypoint_3(0);
        arg0->unk6C_0 = 0;
    }
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/bottles/family/func_80800C08_chbottlesfamily.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/bottles/family/func_80800CA4_chbottlesfamily.s")
