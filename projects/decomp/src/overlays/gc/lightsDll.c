#include "gc/lightsDll.h"

typedef struct {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
    s16 unk8;
    u8 unkA;
    u8 unkB;
    u8 unkC;
    u8 padD[3];
    f32 unk10;
    u8 unk14;
    u8 unk15;
    u8 unk16;
    u8 unk17;
    u8 unk18;
    u8 unk19;
    u8 pad1A[2];
} LightEntry;

void gclightsDll_entrypoint_1();
void gclightsDll_entrypoint_5(s32* arg0);
void gclightsDll_entrypoint_2(Vector* arg0, void* arg1);
s32 gclightsDll_entrypoint_4(void);
s32** func_800C911C(void);
void ml_vec3i_copy(s32* dst, s32* src);
void ml_vec3s_to_vec3f(f32* dst, s16* src);
f32 ml_vec3f_distance(f32* a, f32* b);
s32 _gsmaker_entrypoint_16(void* arg0, s32 arg1);
s32 _gsmaker_entrypoint_17(void* arg0, s32 arg1, u8* arg2);
s32 _gsmaker_entrypoint_20(void* arg0, s32 arg1, f32* arg2, s32 arg3);
s32 _gsmaker_entrypoint_22(void* arg0, s32 arg1, s32* arg2, s32 arg3);
void func_800C8C90(s32* arg0);
void func_800C8F08(s32* arg0, f32* arg1);
s32 func_800C8A98(void);
void func_800C8CB8(s32 arg0, f32* arg1);
void func_800C8D4C(s32 arg0, f32* arg1);
void func_800C8E84(s32 arg0, s32* arg1);
void func_800C8F64(s32 arg0, s32 arg1);
void func_800C8B84(s32 arg0);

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

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/gc/lightsDll/gclightsDll_entrypoint_2.s")
#else
// NONMATCHING: local stack slots are 8-20 bytes off and s2/s3/s4 register assignment differs
void gclightsDll_entrypoint_2(Vector* arg0, void* arg1)
{
    Vector* files;
    f32 spA0[3];
    s32 sp98[2];
    s32 sp8C[3];
    u8 b;
    s32 sp78[3];
    s32 sp6C[3];
    s32 sp58[3];
    f32 sp4C[3];
    s32 sp40[3];
    s32 v;

    files = vector_new(4, 0x10);
    func_80800000_gclightsDll(arg0);
    while (_gsmaker_entrypoint_16(arg1, 0) == 0) {
        if (_gsmaker_entrypoint_16(arg1, 1) &&
            _gsmaker_entrypoint_20(arg1, 2, spA0, 3) &&
            _gsmaker_entrypoint_20(arg1, 3, sp98, 2) &&
            _gsmaker_entrypoint_22(arg1, 4, sp8C, 3)) {
            v = gclightsDll_entrypoint_4();
            func_800C8CB8(v, spA0);
            func_800C8D4C(v, sp98);
            func_800C8E84(v, sp8C);
            if (_gsmaker_entrypoint_17(arg1, 7, &b)) {
                func_800C8F64(v, b);
            }
        } else if (_gsmaker_entrypoint_16(arg1, 5) &&
                   _gsmaker_entrypoint_22(arg1, 4, sp78, 3)) {
            func_800C8C90(sp78);
        } else if (_gsmaker_entrypoint_16(arg1, 6) &&
                   _gsmaker_entrypoint_22(arg1, 4, sp6C, 3)) {
            gclightsDll_entrypoint_5(sp6C);
        } else if (_gsmaker_entrypoint_16(arg1, 8)) {
            v = gclightsDll_entrypoint_4();
            *(s32*)vector_push_back(&files) = v;
        } else if (_gsmaker_entrypoint_16(arg1, 9) &&
                   _gsmaker_entrypoint_20(arg1, 2, sp4C, 3) &&
                   _gsmaker_entrypoint_22(arg1, 4, sp58, 3)) {
            func_800C8F08(sp58, sp4C);
        } else if (_gsmaker_entrypoint_16(arg1, 0xA) &&
                   _gsmaker_entrypoint_22(arg1, 4, sp40, 3)) {
        }
    }
    {
        s32* end;
        s32* p;

        end = vector_end(files);
        for (p = vector_begin(files); p < end; p++) {
            func_800C8B84(*p);
        }
    }
    vector_free(files);
}
#endif


#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/gc/lightsDll/gclightsDll_entrypoint_3.s")
#else
// NONMATCHING: local vec[] is at sp+0x40, original at sp+0x3C (one stack slot)
s32 gclightsDll_entrypoint_3(Vector** arg0, f32* arg1)
{
    LightEntry* begin;
    LightEntry* end;
    LightEntry* p;
    LightEntry* best;
    f32 dist;
    f32 vec[3];
    f32 d;
    s32 ret;

    begin = vector_begin(arg0[0]);
    end = vector_end(arg0[0]);
    best = NULL;
    dist = -1.0f;
    for (p = begin; p < end; p++) {
        if ((p->unk15 != 0) && (p->unk14 != 0) && (p->unk17 != 0)) {
            ml_vec3s_to_vec3f(vec, (s16*)p);
            d = ml_vec3f_distance(arg1, vec);
            if ((best == NULL) || (d < dist)) {
                best = p;
                dist = d;
            }
        }
    }
    if (best != NULL) {
        ret = ((u8*)best - (u8*)begin + 0x1C) / 0x1C;
    } else {
        ret = 0;
    }
    return ret;
}
#endif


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

