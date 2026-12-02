#include "common.h"
#include "core2/1EB5980.h"
#include "core2/1EDFED0.h"

typedef struct {
    s16 unk0;
    s16 unk2;
} InAntabEntry;

extern InAntabEntry *D_80806D5C_inantab[];
void func_80101CDC(Actor *, f32);

void inantab_entrypoint_0()
{
    func_800BF744();
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/in/antab/func_80800020_inantab.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/in/antab/func_808057BC_inantab.s")

void func_808064DC_inantab(s32 arg0, s32 arg1, s32 arg2)
{
    if (!func_80800020_inantab(arg0, arg1, arg2)) {
        func_808057BC_inantab(arg0, arg1, arg2);
    }
}

void inantab_entrypoint_1(Unk80132ED0 *arg0, s32 arg1, s32 arg2, s32 arg3)
{
    Actor *actor;

    actor = func_80106790(arg0);
    if (arg1 == 0) {
        func_80101CDC(actor, rand_fBounded(arg2 * 0.00390625f, arg3 * 0.00390625f));
    }
}

void inantab_entrypoint_2(s32 arg0,s32 arg1)
{
    func_8010114C(arg0,0x5A,arg1);
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/in/antab/inantab_entrypoint_3.s")

void inantab_entrypoint_4(s32 arg0, s32 arg1, s32 arg2, s16 arg3)
{
    InAntabEntry *p;
    s32 id;

    p = D_80806D5C_inantab[arg0];
    while ((id = p->unk2) != 0) {
        if (arg3 == p->unk0) {
            func_808064DC_inantab(id, arg2, arg1);
            return;
        }
        p++;
    }
}
