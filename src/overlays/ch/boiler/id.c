#include "common.h"

extern ActorData D_80800D5C_chboilerid;
typedef struct {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
    s16 unk8;
    s16 unkA;
    s16 unkC;
    s16 unkE;
    s16 unk10;
    s16 unk12;
    s16 unk14;
    s16 unk16;
    s16 unk18;
    s16 unk1A;
    s16 unk1C;
} BoilerIdParam;

extern BoilerIdParam D_80800D00_chboilerid[];
extern s32 D_80800DA4_chboilerid;
extern s32 D_80800DB0_chboilerid;
extern s32 D_80800DE8_chboilerid;
extern s32 D_80800DFC_chboilerid;

void func_8080000C_chboilerid(Actor*);
void func_80800128_chboilerid(Actor*);
void chboilerid_entrypoint_2(s32, u8*, u8*, s32, s32);
void chboilerid_entrypoint_4(s32, u8*, u8*, s32, s32);
void chboilerid_entrypoint_5(Actor*);
void chboilerid_entrypoint_6(Actor*, f32);
void func_80800700_chboilerid(u8*, u8*, u8*);
void func_8080079C_chboilerid(u8*, u8*, u8*);
void func_80800918_chboilerid(s16*, s16*, u8*);
s32 func_80800C48_chboilerid(Actor*);
s32 func_80800CB0_chboilerid(Actor*);
void func_80800998_chboilerid(s32);
void func_80800418_chboilerid(Actor*);
void func_80800440_chboilerid(Actor*);
void func_80800468_chboilerid(Actor*);
void _chboilerid_entrypoint_1(void);
void _chboilerid_entrypoint_2(void);
void _chboilerid_entrypoint_3(void);
void _chboilerid_entrypoint_4(void);
void _mlwave_entrypoint_0(void*, f32, f32);
void _mlwave_entrypoint_3(void*, f32, f32);
f32 _mlwave_entrypoint_4(void*, f32, f32, f32);
void ml_vec3s_to_vec3f(f32*, s16*);
f32 ml_vec3f_magnitude(f32*);
s32 func_800F3320(u8*, u8*, void*, f32);
void func_800F2FD0(u8*, u8*, f32);
f32 func_800136D0(f32);
f32 func_800138BC(f32);
void* actor_getAdditionalMem(Actor*, u32);
Actor* func_80106790(Unk80132ED0*);
s32 map_getCurrent(void);
f32 time_getDelta(void);
void func_8010D254(f32*);
s32 timer_reachedZero(f32*);
u32 character_getActiveIndex(void);
s32 character_isStable(s32);
s32 func_800F6478(s32);
s32 character_includedInTransformMask(s32, u32);
s32 func_800F55FC(s32);
s32 func_800F7B9C(s32, u32);
void func_800BBCB8(f32*, f32*, f32, s32, s32*);
void func_800C4AF0(f32*, void*);
void func_80101FDC(Actor*, u32);
void flag_setValueFalse(s32);
void flag_setValue(s32, s32);
void func_800CF494(void);
void func_800CF2D4(s32);
s32 func_800BEA88(s32);
void _glid_entrypoint_0(s32, s32, void*, Unk80132ED0*);
void _subaddielink_entrypoint_0(s32*);
s32 _subaddieaudioloop_entrypoint_4(Actor*, f32*, u32, u32*);
ActorData* chboilerid_entrypoint_0()
{
    return &D_80800D5C_chboilerid;
}
void func_8080000C_chboilerid(Actor* arg0)
{
    u8* mem;
    s32 idx;

    mem = actor_getAdditionalMem(arg0, 0);
    *(s16*)(mem + 0x5E) = map_getCurrent();
    _subaddielink_entrypoint_0((s32*)(mem + 0x60));
    func_80800C48_chboilerid(arg0);
    *(f32*)(mem + 0x1C) = 0.0f;
    idx = func_80800CB0_chboilerid((Actor*)mem);
    _mlwave_entrypoint_0(mem, 500.0f, (f32)D_80800D00_chboilerid[idx].unk0);
    _mlwave_entrypoint_0(mem + 0x3C, 200.0f, (f32)D_80800D00_chboilerid[idx].unk8);
    _mlwave_entrypoint_0(mem + 0x20, 300.0f, (f32)D_80800D00_chboilerid[idx].unk10);
    *(s16*)(mem + 0x58) = D_80800D00_chboilerid[idx].unk1A;
    *(s16*)(mem + 0x5A) = D_80800D00_chboilerid[idx].unk18;
    *(s16*)(mem + 0x5C) = D_80800D00_chboilerid[idx].unk1C;
    flag_setValueFalse(0x66F);
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/boiler/id/func_80800128_chboilerid.s")
#else
// NONMATCHING: state!=1 temp in v0 vs a2 + extra move, stack slot 52 vs 56, scheduling
void func_80800128_chboilerid(Actor* arg0)
{
    f32 sp44[3];
    u8* mem;
    f32 delta;
    s32 charIdx;
    u32 state;

    mem = actor_getAdditionalMem(arg0, 0);
    delta = time_getDelta();
    func_8010D254(sp44);
    state = ((u32)*(u16*)((u8*)arg0 + 0x72)) >> 10;
    if (state != 1 || arg0->unk5F != 0) {
        _subaddieaudioloop_entrypoint_4(arg0, NULL, state != 1, (u32*)&D_80800DA4_chboilerid);
        state = ((u32)*(u16*)((u8*)arg0 + 0x72)) >> 10;
    }
    switch (state) {
    case 2:
        *(f32*)(mem + 0x1C) += delta;
        if (*(f32*)(mem + 0x1C) >= 1.5f) {
            *(f32*)(mem + 0x1C) = 1.5f;
            func_80101FDC(arg0, 3);
        }
        break;
    case 3:
        charIdx = character_getActiveIndex();
        if (timer_reachedZero((f32*)((u8*)arg0 + 0x58))) {
            chboilerid_entrypoint_5(arg0);
        }
        if (!character_isStable(charIdx)) {
            break;
        }
        if (func_800F6478(charIdx) == 0) {
            break;
        }
        if (character_includedInTransformMask(charIdx, 0x601) == 0) {
            break;
        }
        if (!(func_800F55FC(charIdx) & 0x8000000)) {
            break;
        }
        if (func_800F7B9C(charIdx, 0x51) != 2) {
            break;
        }
        func_800BBCB8(sp44, NULL, 1.0f, 1, &D_80800DB0_chboilerid);
        func_800C4AF0(sp44, &D_80800DE8_chboilerid);
        break;
    case 4:
        if (timer_reachedZero((f32*)((u8*)arg0 + 0x58))) {
            *(f32*)(mem + 0x1C) = 0.0f;
            func_80101FDC(arg0, 1);
            flag_setValue(0x66F, 0);
            func_800CF494();
        }
        break;
    }
    func_80800418_chboilerid(arg0);
    func_80800440_chboilerid(arg0);
    func_80800468_chboilerid(arg0);
    func_80800998_chboilerid((s32)arg0);
    _glid_entrypoint_0(func_800BEA88(0), 0x3C, _chboilerid_entrypoint_1, arg0->unk0);
    _glid_entrypoint_0(func_800BEA88(0), 0x3D, _chboilerid_entrypoint_2, arg0->unk0);
    _glid_entrypoint_0(func_800BEA88(0), 0x3E, _chboilerid_entrypoint_3, arg0->unk0);
    _glid_entrypoint_0(func_800BEA88(0), 0x3F, _chboilerid_entrypoint_4, arg0->unk0);
}
#endif

void _subaddielink_entrypoint_3(s32*);

s32 func_808003AC_chboilerid(Actor* arg0, s32 arg1, s32 arg2)
{
    if (arg1 == 0x95) {
        _subaddielink_entrypoint_3((s32*)((u8*)actor_getAdditionalMem(arg0, 0) + 0x60));
        return TRUE;
    }
    return FALSE;
}

void func_808003EC_chboilerid(s32 arg0)
{
    flag_setValueFalse(0x66F);
    func_800CF494();
}

void _mlwave_entrypoint_1(void*);

void func_80800418_chboilerid(Actor* arg0)
{
    _mlwave_entrypoint_1(actor_getAdditionalMem(arg0, 0));
}

void func_80800440_chboilerid(Actor* arg0)
{
    _mlwave_entrypoint_1((u8*)actor_getAdditionalMem(arg0, 0) + 0x20);
}

void func_80800468_chboilerid(Actor* arg0)
{
    _mlwave_entrypoint_1((u8*)actor_getAdditionalMem(arg0, 0) + 0x3C);
}

void func_80800700_chboilerid(u8*, u8*, u8*);

void chboilerid_entrypoint_1(s32 arg0, u8* arg1, u8* arg2, s32 arg3, s32 arg4)
{
    u8* end;
    u8* mem;

    mem = actor_getAdditionalMem(func_80106790(arg4), 0);
    end = arg2 + arg3 * 16;
    for (; arg2 < end; arg2 += 16, arg1 += 16) {
        func_80800700_chboilerid(arg1, arg2, mem);
    }
}

void chboilerid_entrypoint_2(s32 arg0, u8* arg1, u8* arg2, s32 arg3, s32 arg4)
{
    u8* end;
    u8* mem;

    mem = actor_getAdditionalMem(func_80106790(arg4), 0);
    end = arg2 + arg3 * 16;
    for (; arg2 < end; arg2 += 16, arg1 += 16) {
        func_80800700_chboilerid(arg1, arg2, mem);
        func_8080079C_chboilerid(arg1, arg2, mem);
    }
}

void func_8080079C_chboilerid(u8*, u8*, u8*);

void chboilerid_entrypoint_3(s32 arg0, u8* arg1, u8* arg2, s32 arg3, s32 arg4)
{
    u8* end;
    u8* mem;

    mem = actor_getAdditionalMem(func_80106790(arg4), 0);
    end = arg2 + arg3 * 16;
    for (; arg2 < end; arg2 += 16, arg1 += 16) {
        func_8080079C_chboilerid(arg1, arg2, mem);
    }
}

void chboilerid_entrypoint_4(s32 arg0, u8* arg1, u8* arg2, s32 arg3, s32 arg4)
{
    u8* end;
    u8* mem;

    mem = actor_getAdditionalMem(func_80106790(arg4), 0);
    end = arg2 + arg3 * 16;
    for (; arg2 < end; arg2 += 16, arg1 += 16) {
        func_80800700_chboilerid(arg1, arg2, mem);
        func_8080079C_chboilerid(arg1, arg2, mem);
        func_80800918_chboilerid((s16*)arg1, (s16*)arg2, mem);
    }
}

void func_80800700_chboilerid(u8* arg0, u8* arg1, u8* arg2)
{
    f32 vec[3];
    u8 col[3];
    f32 res;

    ml_vec3s_to_vec3f(vec, (s16*)arg0);
    res = _mlwave_entrypoint_4(arg2, ml_vec3f_magnitude(vec), 0.6f, 1.0f);
    func_800F3320(col, arg0 + 0xC, &D_80800DFC_chboilerid, *(f32*)(arg2 + 0x1C) * 0.6666667f);
    func_800F2FD0(arg1 + 0xC, col, res);
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/boiler/id/func_8080079C_chboilerid.s")
#else
// NONMATCHING: float register allocation only (f4/f6 vs f6/f4 etc.)
void func_8080084C_chboilerid(u8*, s16*, f32*);

void func_8080079C_chboilerid(u8* arg0, u8* arg1, u8* arg2)
{
    f32 sp18[2];

    func_8080084C_chboilerid(arg2, arg0, sp18);
    *(s16*)(arg1 + 8) = (s16)((f32)*(s16*)(arg0 + 8) + sp18[0] * (f32)*(s16*)(arg2 + 0x58));
    *(s16*)(arg1 + 0xA) = (s16)((f32)*(s16*)(arg0 + 0xA) + sp18[1] * (f32)*(s16*)(arg2 + 0x58));
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/boiler/id/func_8080084C_chboilerid.s")
#else
// NONMATCHING: frame 0x40 vs 0x38 (vec/mag slot offsets 8 too high), float regs
void func_8080084C_chboilerid(u8* arg0, s16* arg1, f32* arg2)
{
    f32 vec[3];
    f32 mag;
    f32 z;
    f32 q;

    ml_vec3s_to_vec3f(vec, arg1);
    mag = ml_vec3f_magnitude(vec);
    z = func_800138BC(func_800136D0(*(f32*)(arg0 + 0x24) * (mag - *(f32*)(arg0 + 0x20)))) * (f32)*(s16*)(arg0 + 0x5A) * *(f32*)(arg0 + 0x24);
    if (mag != 0.0f) {
        q = z / mag;
        arg2[0] = vec[0] * q;
        arg2[1] = vec[2] * q;
    } else {
        arg2[0] = vec[0] * z;
        arg2[1] = vec[2] * z;
    }
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/boiler/id/func_80800918_chboilerid.s")
#else
// NONMATCHING: frame 0x28 vs 0x30, angle spilled to 0x22(sp), register allocation
f32 _mlwave_entrypoint_4(void*, f32, f32, f32);
void ml_vec3s_to_vec3f(f32*, s16*);
f32 ml_vec3f_magnitude(f32*);

void func_80800918_chboilerid(s16* arg0, s16* arg1, u8* arg2)
{
    f32 sp24[3];
    s16 angle;

    angle = *(s16*)(arg2 + 0x5C);
    ml_vec3s_to_vec3f(sp24, arg0);
    arg1[1] = arg0[1] + (s16)_mlwave_entrypoint_4(arg2 + 0x3C, ml_vec3f_magnitude(sp24), 0.0f, (f32)angle);
}
#endif

void func_80800998_chboilerid(s32 arg0) 
{
}
#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/boiler/id/chboilerid_entrypoint_5.s")
#else
// NONMATCHING: temp index spilled to 0x20(sp) instead of 0x24(sp) only
void chboilerid_entrypoint_5(Actor* arg0)
{
    u8* mem;
    s32 idx;
    u32 state;

    mem = actor_getAdditionalMem(arg0, 0);
    state = ((u32)*(u16*)((u8*)arg0 + 0x72)) >> 10;
    if (state == 1) {
        return;
    }
    if (state == 4) {
        return;
    }
    idx = func_80800CB0_chboilerid((Actor*)mem);
    _mlwave_entrypoint_3(mem, (f32)D_80800D00_chboilerid[idx].unk0, (f32)D_80800D00_chboilerid[idx].unk2);
    _mlwave_entrypoint_3(mem + 0x3C, (f32)D_80800D00_chboilerid[idx].unk8, (f32)D_80800D00_chboilerid[idx].unkA);
    _mlwave_entrypoint_3(mem + 0x20, (f32)D_80800D00_chboilerid[idx].unk10, (f32)D_80800D00_chboilerid[idx].unk12);
    *(s16*)(mem + 0x58) = D_80800D00_chboilerid[idx].unk1A;
    *(s16*)(mem + 0x5A) = D_80800D00_chboilerid[idx].unk18;
    *(s16*)(mem + 0x5C) = D_80800D00_chboilerid[idx].unk1C;
    func_80101FDC(arg0, 4);
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/boiler/id/chboilerid_entrypoint_6.s")
#else
// NONMATCHING: temp table base spilled to 0x20(sp) instead of 0x24(sp) only
void chboilerid_entrypoint_6(Actor* arg0, f32 arg1)
{
    u8* mem;
    s32 idx;
    u32 state;

    mem = actor_getAdditionalMem(arg0, 0);
    *(f32*)((u8*)arg0 + 0x58) = arg1;
    state = ((u32)*(u16*)((u8*)arg0 + 0x72)) >> 10;
    if (state == 3) {
        return;
    }
    if (state == 2) {
        return;
    }
    idx = func_80800CB0_chboilerid((Actor*)mem);
    _mlwave_entrypoint_3(mem, (f32)D_80800D00_chboilerid[idx].unk4, (f32)D_80800D00_chboilerid[idx].unk6);
    _mlwave_entrypoint_3(mem + 0x3C, (f32)D_80800D00_chboilerid[idx].unkC, (f32)D_80800D00_chboilerid[idx].unkE);
    _mlwave_entrypoint_3(mem + 0x20, (f32)D_80800D00_chboilerid[idx].unk14, (f32)D_80800D00_chboilerid[idx].unk16);
    *(s16*)(mem + 0x58) = D_80800D00_chboilerid[idx].unk1A;
    *(s16*)(mem + 0x5A) = D_80800D00_chboilerid[idx].unk18;
    *(s16*)(mem + 0x5C) = D_80800D00_chboilerid[idx].unk1C;
    func_80101FDC(arg0, 2);
    flag_setValue(0x66F, 1);
    func_800CF2D4(3);
}
#endif

s32* _subaddiefind_entrypoint_0(f32*, s32, s32, s32);

s32 func_80800C48_chboilerid(Actor* arg0)
{
    u8* mem;
    s32* found;

    mem = actor_getAdditionalMem(arg0, 0);
    found = _subaddiefind_entrypoint_0(arg0->position, 0x118, -1, 0);
    if (found != NULL) {
        _subaddielink_entrypoint_1((s32*)(mem + 0x60), found[0]);
        return TRUE;
    }
    _subaddielink_entrypoint_0((s32*)(mem + 0x60));
    return FALSE;
}

s32 func_80800CB0_chboilerid(Actor* arg0)
{
    switch (*(s16*)((u8*)arg0 + 0x5E)) {
    case 0xD1:
        return 0;
    case 0xE7:
        return 1;
    default:
        return 2;
    }
}
