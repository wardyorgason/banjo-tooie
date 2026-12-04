#include "common.h"

extern u32 func_80804158_chintrochar[];
extern u32 func_80804160_chintrochar[];
extern u32 D_80804790_chintrochar[];
extern u32 D_808052F8_chintrochar[];
extern u32 D_80805374_chintrochar[];
extern u32 D_8080537C_chintrochar[];
extern u32 D_80805388_chintrochar[];
extern u32 _chintrochar_entrypoint_1;

s16 func_8001B668(s32, s32);
void* func_8001B798(s16);
s32 _suexpression_entrypoint_7(Actor*, u32, s16);
void _suexpression_entrypoint_12(void*, f32, f32);
void _suexpression_entrypoint_3(s32, s32*, s32*, s32*);
void _suexpression_entrypoint_6(void*, s32, s32, s32, s32);
void _suexpression_entrypoint_5(void*, s32);
void graphics_resetTextParams(void);
void graphics_setTextAlpha(s32);
void graphics_setTextFont(s32);
void func_800B8CB0(s32);
void func_800B7F14(GraphicsBuffers*);
void func_800B811C(GraphicsBuffers*);
void func_800B8F88(GraphicsBuffers*, s32, char*);
s32 _subaddiefade_entrypoint_0(Actor*);
u32* _gldbstring_entrypoint_0(u32*, u32);
char* _gldbstring_entrypoint_1(u32*, s16);
void _gldbstring_entrypoint_2(s32);
void string_copy(char*, char*);
void _chanim_entrypoint_7(Actor*, s32);
u32* func_80100074(Actor*, u32, u32);
s16 _anseq_entrypoint_6(void);
s16 _chblink_entrypoint_1(s32);
void func_80105BE0(Actor*, s32);
void func_80108B04(Actor*, u32);
void func_80103D48(Actor*);
void func_80103D70(Actor*);
s32 func_801015D0(Actor*);
void func_800DF830(s32);
void _chblink_entrypoint_4(s32);
void _chanim_entrypoint_8(Actor*);
void _suexpression_entrypoint_11(void*, Actor*);

void func_80800000_chintrochar(Actor*);
void func_808000FC_chintrochar(Actor*);
void func_808002FC_chintrochar(Actor*);
void func_80800398_chintrochar(Actor*);
void func_80800484_chintrochar(Actor*);
void func_80800648_chintrochar(Actor*);
void func_80803388_chintrochar(Actor*, u8*);
void func_80803418_chintrochar(Actor*, s32);
void func_8080374C_chintrochar(Actor*, void*);
Actor* func_80108528(s32, f32*, s32, Actor**);
void func_80103110(Actor*, u32);
void func_80102FDC(Actor*, f32);
void func_80803E98_chintrochar(Actor*);
void func_80803F24_chintrochar(Actor*, void*, s32);
void func_80803F7C_chintrochar(Actor*);
void func_80804054_chintrochar(Actor*, s32, f32, u32*);
void func_80804238_chintrochar(Actor*);

s32 func_800DBFF8(void);
void func_80105DFC(Actor*);
s32 func_800AE020(void);
void func_800DBEFC(void*, s32, f32*);
void func_80103014(Actor*);
s32 func_801065A4(Actor*);
void func_80103140(Actor*, u32, u16);
void flag_setValueTrue(s32);
void ml_vec3f_copy(f32*, f32*);
s32 func_800C6A7C(f32*, f32*, f32*, s32);
void* func_800C84B0(s32);
void* actor_getAdditionalMem(Actor*, u32);
void func_800C4B64(f32);
void func_800C4B70(s32);
void func_800C4B7C(s32);
void func_8010D930(s32, s32, f32*, s32*);
s32 _fxstep_entrypoint_15(s32, s32, void*, void*, void*);
f32 func_800F1DF4(f32*, f32*);
s32 func_80106790(s32);
s32 func_800ADFE0(s32);
void func_8001B754(s32);
void _chanim_entrypoint_6(Actor*);
void _anseq_entrypoint_5(s32);
void _chblink_entrypoint_3(s32);
void _glid_entrypoint_0(s32, s32, void*, Unk80132ED0*);
void _subaddieDll_entrypoint_0(Actor*);
void _subaddiefade_entrypoint_11(Actor*, s32*);
void func_8010A800(Actor*, s32);
void func_80108658(Actor*, s32, s32, Prop*);
void func_8010A63C(Actor*);
s16* _anseq_entrypoint_9(s16);
void _anseq_entrypoint_8(s16*, void*);
void func_8010588C(Actor*);
s32 func_801022E4(Actor*);
void* func_80104248(Actor*);
void _chblink_entrypoint_2(s32);
void _chanim_entrypoint_9(Actor*);
s32 flag_getValue(s32);
void _chanim_entrypoint_1(s32, s32, s32);
s32 func_8008FFE8(void);
void func_8010FFB0(s32, s32, s32);
void _suexpression_entrypoint_10(u32*, Unk80132ED0*, u32);
void _chbadshad_entrypoint_1(Actor*, f32*, f32);
void func_8080071C_chintrochar(Actor*);
void func_80803990_chintrochar(Actor*, GraphicsBuffers*);
s32 func_801017D0(Actor*);
void func_800DF47C(s32 (*)(Actor*), Actor*);
void func_800DF4CC(f32*);
void ml_vec3f_assign_value(f32*, f32, f32, f32);
s32 func_8010347C(Unk80132ED0*);
void func_800DF944(GraphicsBuffers*, f32*, f32, f32, s32, s32, void*);
void func_800E39A8(f32*, f32*);
void func_800EF5A0(f32*, f32*, f32, f32, f32);
void ml_vec3f_add(f32*, f32*);
s32 func_801039E4(Unk80132ED0*);
void* func_800DE448(f32*, f32*, f32, f32*, s32);
void func_800DF440(s32);
void func_80101970(Actor*);
void func_800DF464(f32);
extern u32 D_80805318_chintrochar[];
extern u8 func_80804168_chintrochar[];

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/intro/char/func_80800000_chintrochar.s")
#else
// NONMATCHING: only stack slots/frame size, register choice and instruction order differ
void func_80800000_chintrochar(Actor* arg0)
{
    u8* mem;
    u8* p;
    s32 flags;
    s32 a;
    s32 b;
    s32 c;
    void* model;

    mem = actor_getAdditionalMem(arg0, 2);
    p = (u8*)D_80804790_chintrochar + (((u32)*(u16*)((u8*)arg0 + 0x76) >> 7) * 32);
    flags = *(s32*)(p - 0x630);
    _suexpression_entrypoint_7(arg0, 1, *(s16*)(p - 0x63A));
    if (flags & 0x40000) {
        _suexpression_entrypoint_12(actor_getAdditionalMem(arg0, 1), 160.0f, 120.0f);
    }
    if (flags & 0x2000) {
        _suexpression_entrypoint_3(0x7B, &a, &b, &c);
        *(s16*)(mem + 0xC6) = func_8001B668(0, a + b + c);
        model = func_8001B798(*(s16*)(mem + 0xC6));
        _suexpression_entrypoint_6(model, 0x7B, c, a, b);
        _suexpression_entrypoint_5(model, 2);
    }
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/intro/char/func_808000FC_chintrochar.s")
#else
// NONMATCHING: only register choice, stack slots, instruction order differ
void func_808000FC_chintrochar(Actor* arg0)
{
    u8* p;
    s32 flags;
    s32 other;
    s32 vals[3];

    p = (u8*)D_80804790_chintrochar + (((u32)*(u16*)((u8*)arg0 + 0x76) >> 7) * 32);
    flags = *(s32*)(p - 0x638) & 0x3FFFFFFF;
    other = *(s32*)(p - 0x634) & 0x3FFFFFFF;
    if (flags & 0x400) {
        _subaddieDll_entrypoint_0(arg0);
    }
    if (other & 0x80800000) {
        *(u8*)((u8*)arg0 + 0x94) |= 0x40;
    }
    if (flags & 0x800000) {
        *(u8*)((u8*)arg0 + 0x71) |= 0x20;
    }
    if (flags & 8) {
        *(u8*)((u8*)arg0 + 0x70) |= 1;
    }
    if (other & 0x80000010) {
        *(u8*)((u8*)arg0 + 0x7B) |= 2;
        p = (u8*)D_80804790_chintrochar + (((u32)*(u16*)((u8*)arg0 + 0x76) >> 7) * 32);
        vals[0] = *(u8*)(p - 0x62C);
        vals[1] = *(u8*)(p - 0x62B);
        vals[2] = *(u8*)(p - 0x62A);
        _subaddiefade_entrypoint_11(arg0, vals);
    }
    if (flags & 0x20000) {
        func_8010A800(arg0, 2);
    }
    if (flags & 0x400000) {
        func_8010A800(arg0, 3);
    }
    if (flags & 0x100) {
        arg0->unk74_0 = 1;
    }
    func_80108658(arg0, flags, other, NULL);
    if (flags & 0x20000) {
        func_8010A800(arg0, 2);
    } else if (flags & 0x400000) {
        func_8010A800(arg0, 3);
    } else {
        func_8010A800(arg0, 0);
    }
    if (flags & 0x800) {
        func_8010A63C(arg0);
    }
}
#endif

typedef struct {
    u32 flags;
    u32 pad[7];
} ChIntroCharEntry;

void func_808002FC_chintrochar(Actor* arg0)
{
    u32 flags;

    flags = ((ChIntroCharEntry*)func_80804158_chintrochar)[arg0->unk74_7].flags & 0x3FFFFFFF;
    if (flags & 0x40) {
        arg0->unk0->unk4 = (u32*)func_800DBFF8();
    }
    if (flags & 0x1000) {
        func_80105DFC(arg0);
    }
    if (flags & 0x20) {
        arg0->unk0->unk10 = (s16)func_800AE020();
    }
}

void func_80800398_chintrochar(Actor* arg0)
{
    u8* mem;
    u32* text;
    s32 v;

    mem = actor_getAdditionalMem(arg0, 2);
    text = _gldbstring_entrypoint_0(NULL, 0x186C);
    v = ((u32)*(u16*)((u8*)arg0 + 0x76) >> 7) - 0x32;
    switch (v) {
    case 0xC:
        string_copy((char*)mem, _gldbstring_entrypoint_1(text, 0));
        string_copy((char*)(mem + 0x40), _gldbstring_entrypoint_1(text, 1));
        break;
    case 3:
        string_copy((char*)mem, _gldbstring_entrypoint_1(text, 2));
        string_copy((char*)(mem + 0x40), _gldbstring_entrypoint_1(text, 4));
        string_copy((char*)(mem + 0x80), _gldbstring_entrypoint_1(text, 5));
        break;
    }
    _gldbstring_entrypoint_2(0x186C);
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/intro/char/func_80800484_chintrochar.s")
#else
// NONMATCHING: only register choice differs (same instructions, same order)
void func_80800484_chintrochar(Actor* arg0)
{
    s32 idx1;
    s32 idx2;
    u32 flags;
    u8* p;

    idx1 = (u32)*(u16*)((u8*)arg0 + 0x76) >> 7;
    flags = func_80804160_chintrochar[idx1 * 8];
    func_808000FC_chintrochar(arg0);
    idx2 = (u32)*(u16*)((u8*)arg0 + 0x76) >> 7;
    p = (u8*)D_80804790_chintrochar + idx2 * 32;
    func_80103140(arg0, *(u16*)(p - 0x640), *(u16*)(p - 0x63E));
    if (flags & 0x40) {
        func_80800000_chintrochar(arg0);
    }
    if (flags & 0x1000) {
        func_80800398_chintrochar(arg0);
    }
    if (flags & 0x10000) {
        func_80803E98_chintrochar(arg0);
    }
    if (flags & 0x80000) {
        flag_setValueTrue(0xD);
    }
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/intro/char/func_80800540_chintrochar.s")
#else
// NONMATCHING: only register choice, spill slot and frame size differ
void func_80800540_chintrochar(Actor* arg0)
{
    u8* mem;
    u8* p;
    s32 flags;

    *(u8*)((u8*)arg0 + 0x65) |= 0x8;
    p = (u8*)D_80804790_chintrochar + (((u32)*(u16*)((u8*)arg0 + 0x76) >> 7) * 32);
    flags = *(s32*)(p - 0x630);
    _chanim_entrypoint_7(arg0, *(s16*)(p - 0x63C));
    func_80100074(arg0, 2, 0x10C);
    mem = (u8*)actor_getAdditionalMem(arg0, 2);
    *(s16*)(mem + 0xC0) = _anseq_entrypoint_6();
    *(s32*)(mem + 0xC8) = 0;
    func_80800484_chintrochar(arg0);
    func_80105BE0(arg0, 1);
    if (flags & 1) {
        *(s16*)(mem + 0xC2) = _chblink_entrypoint_1(0);
    } else {
        *(s16*)(mem + 0xC2) = 0;
    }
    if (flags & 0x400) {
        *(s16*)(mem + 0xC4) = _chblink_entrypoint_1(1);
    } else if (flags & 0x4000) {
        *(s16*)(mem + 0xC4) = _chblink_entrypoint_1(2);
    } else {
        *(s16*)(mem + 0xC4) = 0;
    }
    func_80108B04(arg0, 0);
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/intro/char/func_80800648_chintrochar.s")
#else
// NONMATCHING: only register choice differs (same instructions, same order)
void func_80800648_chintrochar(Actor* arg0)
{
    u8* mem;
    u32 flags;
    s32 idx;
    s32 v;

    mem = actor_getAdditionalMem(arg0, 2);
    idx = (u32)*(u16*)((u8*)arg0 + 0x76) >> 7;
    flags = func_80804158_chintrochar[idx * 8];
    if (flags & 0x20) {
        v = arg0->unk0->unk10;
        if (v != 0) {
            func_800ADFE0(v);
            arg0->unk0->unk10 = 0;
        }
    }
    _chanim_entrypoint_6(arg0);
    v = *(s16*)(mem + 0xC0);
    if (v != 0) {
        _anseq_entrypoint_5(v);
    }
    v = *(s16*)(mem + 0xC2);
    if (v != 0) {
        _chblink_entrypoint_3(v);
    }
    v = *(s16*)(mem + 0xC4);
    if (v != 0) {
        _chblink_entrypoint_3(v);
    }
    v = *(s16*)(mem + 0xC6);
    if (v != 0) {
        func_8001B754(v);
    }
}
#endif

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/intro/char/func_8080071C_chintrochar.s")

void func_80803388_chintrochar(Actor* arg0, u8* arg1)
{
    f32 sp3C[3];
    f32 sp30[3];
    s32 sp24[3];
    s32 v;

    ml_vec3f_copy(sp30, arg0->position);
    ml_vec3f_copy(sp3C, arg0->position);
    sp30[1] -= 100.0f;
    sp3C[1] += 100.0f;
    v = func_800C6A7C(sp3C, sp30, (f32*)sp24, arg0->unk14);
    if (v != 0)
    {
        *(s32*)(arg1 + 0xCC) = func_800C84B0(*(s32*)(v + 8));
    }
}

void func_80803418_chintrochar(Actor* arg0, s32 arg1)
{
    u8* mem;
    s32 sp30;
    f32 sp2C;
    s32 sp28;
    s32 a1;

    mem = actor_getAdditionalMem(arg0, 2);
    func_80803388_chintrochar(arg0, mem);
    if (arg1 == 0) {
        a1 = 0;
    } else {
        a1 = 1;
    }
    if (_fxstep_entrypoint_15(*(s32*)(mem + 0xCC), a1, &sp30, &sp28, &sp2C) != 0) {
        func_800C4B64(sp2C);
        func_800C4B70(sp28);
        func_800C4B7C(sp30);
        func_8010D930(2, arg0->unk70_0, arg0->position, (s32*)D_808052F8_chintrochar);
    }
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/intro/char/func_808034C4_chintrochar.s")
#else
// NONMATCHING: only register choice, stack slots/frame size and instruction order differ
extern u8 func_8080416C_chintrochar[];

void func_808034C4_chintrochar(Actor* arg0)
{
    u8* mem;
    s16* seq;
    s32 flags;
    s32 i;
    u8* p;
    void* ctrl;
    s32 v;
    s32 sp40[3];
    s32 sp34[3];

    mem = (u8*)actor_getAdditionalMem(arg0, 2);
    seq = _anseq_entrypoint_9(*(s16*)(mem + 0xC0));
    flags = func_80804160_chintrochar[((u32)*(u16*)((u8*)arg0 + 0x76) >> 7) * 8];
    func_8010588C(arg0);
    if (flags & 0x100) {
        arg0->rotation[0] = 0.0f;
    }
    if (flags & 0x10000) {
        func_80803F7C_chintrochar(arg0);
    }
    if (flags & 0x20000) {
        i = 0;
        p = mem;
        do {
            func_80803F24_chintrochar(arg0, (void*)func_80106790(*(s32*)(p + 0x104)), i);
            i++;
            p += 4;
        } while (i != 2);
    }
    v = func_801022E4(arg0);
    if (v != *(s32*)(mem + 0xC8)) {
        *(s32*)(mem + 0xC8) = v;
        func_8080071C_chintrochar(arg0);
    }
    ctrl = func_80104248(arg0);
    _anseq_entrypoint_8(seq, ctrl);
    v = *(s16*)(mem + 0xC2);
    if (v != 0) {
        _chblink_entrypoint_2(v);
    }
    v = *(s16*)(mem + 0xC4);
    if (v != 0) {
        _chblink_entrypoint_2(v);
    }
    _chanim_entrypoint_9(arg0);
    if (flags & 0x80000) {
        _chanim_entrypoint_1((s32)arg0->unk0, 0xD, flag_getValue(0xD));
    }
    if (flags & 0x40) {
        if (flags & 0x40000) {
            func_8010FFB0(func_8008FFE8(), (s32)sp40, (s32)sp34);
            _suexpression_entrypoint_10(actor_getAdditionalMem(arg0, 1), arg0->unk0, (u32)sp40);
        } else {
            _suexpression_entrypoint_10(actor_getAdditionalMem(arg0, 1), arg0->unk0, 0);
        }
    }
    if (*(s16*)(mem + 0xC6) != 0) {
        _suexpression_entrypoint_10(func_8001B798(*(s16*)(mem + 0xC6)), arg0->unk0, 0);
    }
    if (_subaddiefade_entrypoint_0(arg0) == 0) {
        arg0->unk64_16 = 0;
    } else {
        arg0->unk64_16 = arg0->unk64_19;
    }
    v = ((u32)*(u16*)((u8*)arg0 + 0x76) >> 7) * 8;
    if (0.0f < ((f32*)func_8080416C_chintrochar)[v]) {
        _chbadshad_entrypoint_1(arg0, arg0->position, ((f32*)func_8080416C_chintrochar)[v]);
    }
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/intro/char/func_8080374C_chintrochar.s")
#else
// NONMATCHING: saved-register numbers and scheduling of loop body (lbu/mfc1/delay slot) differ
extern u8 D_80805308_chintrochar[];
extern u8 D_8080530E_chintrochar[];
extern u8 D_80805310_chintrochar[];
extern u8 D_80805316_chintrochar[];
void func_800E0AFC(void*, s32, f32, f32, f32, f32);
void* func_8010262C(void*, u32);
void _suexpression_entrypoint_19(void*, Actor*);

void func_8080374C_chintrochar(Actor* arg0, void* arg1)
{
    u8* p;
    void* obj;
    u8* mem;
    u8* end;
    s32 flags;

    mem = actor_getAdditionalMem(arg0, 2);
    if (*(s16*)(mem + 0xC6) != 0) {
        _suexpression_entrypoint_19(func_8001B798(*(s16*)(mem + 0xC6)), arg0);
    }
    flags = func_80804160_chintrochar[((u32)*(u16*)((u8*)arg0 + 0x76) >> 7) * 8];
    if (flags & 0x10000) {
        obj = func_8010262C(arg0->unk0, 6);
        if (obj != NULL) {
            mem = actor_getAdditionalMem(arg0, 2);
            p = D_80805308_chintrochar;
            end = D_8080530E_chintrochar;
            do {
                func_800E0AFC(obj, p[1], -1.0f, *(f32*)(mem + 0xD0), 0.0f, 0.0f);
                p += 2;
            } while (p < end);
            p = D_80805310_chintrochar;
            end = D_80805316_chintrochar;
            do {
                func_800E0AFC(obj, p[1], -1.0f, *(f32*)(mem + 0xD4), 0.0f, 0.0f);
                p += 2;
            } while (p != end);
        }
    }
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/intro/char/func_80803888_chintrochar.s")
#else
// NONMATCHING: only register choice differs (same instructions, same order)
void func_80803888_chintrochar(Actor* arg0)
{
    u8* mem;
    s32 flags;

    mem = actor_getAdditionalMem(arg0, 2);
    flags = func_80804160_chintrochar[((u32)*(u16*)((u8*)arg0 + 0x76) >> 7) * 8];
    func_80103D48(arg0);
    _chanim_entrypoint_8(arg0);
    if (*(s16*)(mem + 0xC2) != 0) {
        _chblink_entrypoint_4(*(s16*)(mem + 0xC2));
    }
    if (*(s16*)(mem + 0xC4) != 0) {
        _chblink_entrypoint_4(*(s16*)(mem + 0xC4));
    }
    func_801015D0(arg0);
    if (*(s16*)(mem + 0xC6) != 0) {
        _suexpression_entrypoint_11(func_8001B798(*(s16*)(mem + 0xC6)), arg0);
    }
    if (flags & 0x10) {
        func_800DF830(2);
    } else if (flags & 8) {
        func_800DF830(0);
    } else if (flags & 0x20) {
        func_800DF830(3);
    }
    func_80103D70(arg0);
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/intro/char/func_80803990_chintrochar.s")
#else
// NONMATCHING: original keeps arg0 in s0 and spills mem; we do the reverse (frame 0x28 vs 0x20)
void func_80803990_chintrochar(Actor* arg0, GraphicsBuffers* arg1)
{
    u8* mem;

    mem = actor_getAdditionalMem(arg0, 2);
    graphics_resetTextParams();
    graphics_setTextAlpha(_subaddiefade_entrypoint_0(arg0));
    graphics_setTextFont(0);
    func_800B8CB0(1);
    func_800B7F14(arg1);
    switch (((u32)*(u16*)((u8*)arg0 + 0x76) >> 7) - 0x32) {
    case 0xC:
        func_800B8F88(arg1, 0xB6, (char*)mem);
        func_800B8F88(arg1, 0xC2, (char*)(mem + 0x40));
        break;
    case 3:
        func_800B8F88(arg1, 0xB6, (char*)mem);
        func_800B8F88(arg1, 0xC2, (char*)(mem + 0x40));
        func_800B8F88(arg1, 0xCE, (char*)(mem + 0x80));
        break;
    }
    func_800B811C(arg1);
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/intro/char/func_80803A78_chintrochar.s")
#else
// NONMATCHING: register choice, stack slots/frame size, instruction order and .rodata vs R_ label differ
void func_80803A78_chintrochar(Actor* arg0, GraphicsBuffers* arg1)
{
    u8* p;
    s32 flags;
    f32 sp60[3];
    f32 sp54[3];
    f32 sp48[3];
    f32 sp3C[3];
    f32 sp68[3];
    s32 v;

    p = (u8*)func_80804160_chintrochar + (((u32)*(u16*)((u8*)arg0 + 0x76) >> 7) * 32);
    flags = *(s32*)p;
    if (flags & 2) {
        if (flags & 0x8000) {
            *(s32*)&sp60[0] = D_80805318_chintrochar[0];
            *(s32*)&sp60[1] = D_80805318_chintrochar[1];
            v = ((u32)*(u16*)((u8*)arg0 + 0x76) >> 7) - 0x32;
            if (v == 3 || v == 4) {
                sp60[1] -= 20.0f;
            }
            if (!(flags & 4) && arg0->rotation[1] != 0.0f) {
                ml_vec3f_assign_value(sp68, 0.0f, arg0->rotation[1], 0.0f);
                func_800DF4CC(sp68);
            }
            func_800DF47C(func_801017D0, arg0);
            v = func_8010347C(arg0->unk0);
            func_800DF944(arg1, sp60, 0.0f, arg0->scale * 0.35f, 0, 1, (void*)v);
        } else {
            func_800E39A8(sp54, sp48);
            func_800EF5A0(sp3C, sp48, 0.0f, 0.0f, -1000.0f);
            ml_vec3f_add(sp3C, sp54);
            func_800DF47C(func_801017D0, arg0);
            if (flags & 4) {
                func_800DE448(sp3C, sp48, arg0->scale, NULL, func_801039E4(arg0->unk0));
            } else {
                func_800DE448(sp3C, arg0->rotation, arg0->scale, NULL, func_801039E4(arg0->unk0));
            }
        }
    } else {
        if (arg0->unk94_31) {
            func_800DF440(0);
        } else {
            func_80101970(arg0);
        }
        if (flags & 0x200) {
            func_800DF464(((f32*)func_80804168_chintrochar)[((u32)*(u16*)((u8*)arg0 + 0x76) >> 7) * 8]);
        }
        func_800DF47C(func_801017D0, arg0);
        func_800DE448(arg0->position, arg0->rotation, arg0->scale, NULL, func_801039E4(arg0->unk0));
    }
    if (flags & 0x1000) {
        func_80803990_chintrochar(arg0, arg1);
    }
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/intro/char/func_80803D0C_chintrochar.s")
#else
// NONMATCHING: arg2 reloaded from stack in original, i/mem saved-register swap, branch-likely vs plain, dead trailing return stubs
s32 func_80803D0C_chintrochar(Actor* arg0, s32 arg1, s32 arg2)
{
    s32 flags;
    u8* mem;
    s32 i;
    Actor* spawned;

    switch (arg1) {
    case 0x29:
        func_808002FC_chintrochar(arg0);
        return 1;
    case 0x9C:
        func_8080374C_chintrochar(arg0, (void*)arg2);
        return 1;
    case 0x1F:
        func_80803888_chintrochar(arg0);
        return 1;
    case 0x5A:
        if (arg2 == 0 || arg2 == 1) {
            func_80803418_chintrochar(arg0, arg2);
        }
        return 1;
    case 0x3D:
        flags = func_80804160_chintrochar[((u32)*(u16*)((u8*)arg0 + 0x76) >> 7) * 8];
        if (!(flags & 0x20000)) {
            return 1;
        }
        mem = (u8*)actor_getAdditionalMem(arg0, 2);
        i = 0;
        do {
            spawned = func_80108528(0x50A, (f32*)((u8*)arg0 + 4), 0xA, &arg0);
            *(s32*)(mem + 0x104) = *(s32*)spawned;
            func_80103110(spawned, 1);
            func_80102FDC(spawned, 1.5f);
            i += 4;
            mem += 4;
        } while (i != 8);
        return 1;
    default:
        return 0;
    }
    return 1;
}
#endif

extern ActorData D_8080532C_chintrochar;
ActorData* chintrochar_entrypoint_0()
{
    return &D_8080532C_chintrochar;
}
#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/intro/char/func_80803E98_chintrochar.s")
#else
// NONMATCHING: only register choice, stack slot offsets and instruction order differ
void func_80803E98_chintrochar(Actor* arg0)
{
    u8* mem;
    u8* p;
    s32 i;

    mem = actor_getAdditionalMem(arg0, 2);
    i = 0;
    p = mem;
    do {
        i++;
        p += 4;
        *(f32*)(p + 0xCC) = 0.0f;
    } while (i != 2);
    ml_vec3f_copy((f32*)(mem + 0xF4), arg0->position);
    ml_vec3f_copy((f32*)(mem + 0xE4), arg0->position);
    *(f32*)(mem + 0x100) = arg0->rotation[1];
    *(f32*)(mem + 0xF0) = arg0->rotation[1];
}
#endif

void func_80803F24_chintrochar(Actor* arg0, void* arg1, s32 arg2)
{
    if (arg0->unk7C_12) {
        func_800DBEFC(arg0->unk0->unk4, D_80805374_chintrochar[arg2], (f32*)((u8*)arg1 + 4));
    }
    func_80103014((Actor*)arg1);
}

void func_80803F7C_chintrochar(Actor* arg0)
{
    u8* mem;
    f32 sp28[3];

    mem = actor_getAdditionalMem(arg0, 2);
    if (arg0->unk7C_12) {
        func_800DBEFC(arg0->unk0->unk4, 7, (f32*)(mem + 0xE4));
        func_800DBEFC(arg0->unk0->unk4, 8, sp28);
        *(f32*)(mem + 0xF0) = func_800F1DF4(sp28, (f32*)(mem + 0xF4));
    }
    func_80804054_chintrochar(arg0, 0, -1.0f, D_80805388_chintrochar);
    func_80804054_chintrochar(arg0, 1, 1.0f, D_8080537C_chintrochar);
    func_80804238_chintrochar(arg0);
    ml_vec3f_copy((f32*)(mem + 0xF4), (f32*)(mem + 0xE4));
    *(f32*)(mem + 0x100) = *(f32*)(mem + 0xF0);
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/intro/char/func_80804054_chintrochar.s")

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/intro/char/func_80804238_chintrochar.s")
#else
// NONMATCHING: only register choice and instruction order differ
void func_80804238_chintrochar(Actor* arg0)
{
    void* mem;
    void* cb;

    mem = (void*)func_801065A4(arg0);
    if (mem != NULL) {
        cb = &_chintrochar_entrypoint_1;
        _glid_entrypoint_0((s32)mem, 1, cb, arg0->unk0);
        _glid_entrypoint_0((s32)mem, 2, cb, arg0->unk0);
    }
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/intro/char/chintrochar_entrypoint_1.s")
#else
// NONMATCHING: only register choice and instruction order differ (same instructions, same branch shape)
void chintrochar_entrypoint_1(s32 arg0, u8* arg1, u8* arg2, s32 arg3, s32 arg4)
{
    u8* mem;
    u8* p;
    u8* end;

    mem = (u8*)actor_getAdditionalMem(func_80106790(arg4), 2);
    switch (arg0) {
    case 1:
        end = arg1 + arg3 * 16;
        p = arg1;
        while (p < end) {
            *(s16*)(arg2 + 0xA) = *(s16*)(p + 0xA) + *(s16*)(mem + 0xE0);
            p += 16;
            arg2 += 16;
        }
        break;
    case 2:
        end = arg1 + arg3 * 16;
        p = arg1;
        while (p < end) {
            *(s16*)(arg2 + 0xA) = *(s16*)(p + 0xA) + *(s16*)(mem + 0xE2);
            p += 16;
            arg2 += 16;
        }
        break;
    }
}
#endif
