#include "gc/audiolist.h"

void func_800C4AF0(f32 *, void *);
void func_800C4B70(s32);

extern void *D_808000F0_gcaudiolist[];

void gcaudiolist_entrypoint_0(s32 arg0)
{
    func_800C4AF0(NULL, D_808000F0_gcaudiolist[arg0]);
}

void gcaudiolist_entrypoint_1(s32 arg0, s32 arg1)
{
    func_800C4B70(arg1);
    func_800C4AF0(NULL, D_808000F0_gcaudiolist[arg0]);
}
