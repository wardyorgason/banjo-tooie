#include "common.h"

typedef struct {
    s16 unk0;
    s16 unk2;
} Unk80800314_chtalontorpedoboulder;

extern Unk80800314_chtalontorpedoboulder D_80800314_chtalontorpedoboulder[];
extern Unk80800314_chtalontorpedoboulder D_80800318_chtalontorpedoboulder[];
extern s32 D_80800240_chtalontorpedoboulder[];
extern s32 D_808002FC_chtalontorpedoboulder[];

s32 flag_getValue(s32);
void flag_setValueTrue(s32);
void actor_mark_delete(Actor *);
void func_80102FDC(Actor *, f32);
void func_800DF744(s32, s32);
void func_80101870(Actor *, void *);
void _chexploder_entrypoint_3(void *, void *, u32);
void _chexploder_entrypoint_9(Actor *, s32, s32);
s32 func_800BABB8(s32, f32 *, f32 *, f32, s32 *);
void _subaddieaudioquick_entrypoint_2(Actor *, f32 *, s32 *);
void *func_80101080(void);
Actor *func_80106790(void *);
void _capod_entrypoint_13(Unk80132ED0 *, Unk80132ED0 *, u32, u32);
s32 func_808001CC_chtalontorpedoboulder(Actor *);
s32 func_808001F8_chtalontorpedoboulder(Actor *);

extern ActorData D_808002B4_chtalontorpedoboulder;
ActorData* chtalontorpedoboulder_entrypoint_0()
{
    return &D_808002B4_chtalontorpedoboulder;
}
void func_8080000C_chtalontorpedoboulder(Actor *arg0)
{
    s32 f = func_808001CC_chtalontorpedoboulder(arg0);

    if (f && flag_getValue(f))
    {
        actor_mark_delete(arg0);
        return;
    }
    func_80102FDC(arg0, arg0->scale * 2.0f);
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/talontorpedoboulder/func_80800070_chtalontorpedoboulder.s")

void func_80800194_chtalontorpedoboulder(Actor *arg0, void *arg1)
{
    func_800DF744(2, 1);
    func_80101870(arg0, arg1);
}

s32 func_808001CC_chtalontorpedoboulder(Actor *arg0)
{
    s32 v = arg0->unk74_7 - 0x32;

    if (v < 0 || v >= 5)
    {
        return 0;
    }
    return v + 0x3EF;
}

s32 func_808001F8_chtalontorpedoboulder(Actor *arg0)
{
    s32 i;

    for (i = 0; i < 1; i++)
    {
        if ((s32)(arg0->unk74_7 - 0x32) == D_80800314_chtalontorpedoboulder[i].unk0)
        {
            return D_80800314_chtalontorpedoboulder[i].unk2;
        }
    }
    return -1;
}
