#include "nc/ba/pan.h"
#include "core2/1EC8070.h"
#include "core2/1ECB0F0.h"

void func_801107F0(PlayerState*, f32*);
s32 func_800F1EA4(f32[3], f32*);

s32 ncbapan_entrypoint_0() 
{
    return 0x4;
}

void func_80800008_ncbapan(PlayerState* arg0, f32* arg1)
{
    func_80112524(arg0,arg1);
}

void func_80800028_ncbapan(PlayerState* arg0, f32* arg1)
{
    func_80112524(arg0,arg1);
}

void func_80800048_ncbapan(PlayerState* arg0)
{
    f32 sp34[3];
    f32 sp28[3];
    f32 sp1C[3];

    func_801107F0(arg0, sp34);
    func_80800028_ncbapan(arg0, sp1C);
    ml_getdiff_vec3f(sp28, sp34, sp1C);
    func_800F1EA4(sp28, (f32*)*(void**)&arg0->unk38);
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/nc/ba/pan/ncbapan_entrypoint_1.s")

void ncbapan_entrypoint_2(s32 arg0) 
{
}
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/nc/ba/pan/ncbapan_entrypoint_3.s")
