#include "gc/lightsDll.h"

typedef struct {
    u8 pad0[0x14];
    u8 unk14;
    u8 unk15;
    u8 pad16[6];
} LightEntry;

void gclightsDll_entrypoint_1();
void gclightsDll_entrypoint_5(s32* arg0);
s32** func_800C911C(void);
void ml_vec3i_copy(s32* dst, s32* src);
void func_800C8C90(s32* arg0);
void func_800C8F08(s32* arg0, f32* arg1);
s32 func_800C8A98(void);

extern s32 D_80800560_gclightsDll[];
extern s32 D_8080056C_gclightsDll[];
extern f32 D_80800578_gclightsDll[];

void func_80800000_gclightsDll(Vector* arg0)
{
    gclightsDll_entrypoint_1();
    _gclightsDll_entrypoint_0(arg0);
}

void gclightsDll_entrypoint_0(Vector** arg0)
{
    arg0[0] = vector_new(0x1C, 1);
    func_800C8C90(D_80800560_gclightsDll);
    gclightsDll_entrypoint_5(D_8080056C_gclightsDll);
    func_800C8F08(D_8080056C_gclightsDll, D_80800578_gclightsDll);
}

void gclightsDll_entrypoint_1(Vector** arg0)
{
    vector_free(arg0[0]);
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/gc/lightsDll/gclightsDll_entrypoint_2.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/gc/lightsDll/gclightsDll_entrypoint_3.s")

s32 gclightsDll_entrypoint_4(void)
{
    Vector** vecp;
    LightEntry* begin;
    LightEntry* end;
    s32 idx;

    vecp = func_800C911C();
    begin = vector_begin(vecp[0]);
    end = vector_end(vecp[0]);
    for (; begin < end; begin++) {
        if (begin->unk14 == 0) {
            begin->unk15 = 0;
        }
    }
    idx = func_800C8A98();
    begin = vector_at(vecp[0], idx - 1);
    begin->unk14 = 1;
    begin->unk15 = 0xD;
    return idx;
}


void gclightsDll_entrypoint_5(s32* arg0)
{
    ml_vec3i_copy((s32*)((u8*)func_800C911C() + 0x10), arg0);
}

