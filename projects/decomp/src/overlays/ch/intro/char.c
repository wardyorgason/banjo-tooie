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
void func_8080071C_chintrochar(Actor*, s32);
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

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/intro/char/func_8080071C_chintrochar.s")
#else
// NONMATCHING: frame 0x30 vs 0x68 and registers (sp5C kept in s2, not stack slot 0x5C; loop pointers in s0, not spilled), table loops get a pre-check, lui hoisted into dispatch delay slots, .rodata vs jtbl_ labels; jal list and all float constants identical
extern u8 _inantab_entrypoint_2[];
extern u8 _indrv_audio_entrypoint_0[];
extern f32 D_80805270_chintrochar[];
extern f32 D_8080527C_chintrochar[];
extern f32 D_80805288_chintrochar[];
extern f32 D_808052A4_chintrochar[];
extern f32 D_808052AC_chintrochar[];
extern f32 D_808052B4_chintrochar[];
extern f32 D_808052C0_chintrochar[];
extern f32 D_808052D8_chintrochar[];
extern f32 D_808052E8_chintrochar[];
void _anseq_entrypoint_0(s16*);
void _anseq_entrypoint_2(s16*, f32, void*, Unk80132ED0*, s32);
void _anseq_entrypoint_3(s16*, f32, void*, Unk80132ED0*, s32, s32);
void _anseq_entrypoint_7(s16*, s32);

#define A2(c, n) _anseq_entrypoint_2(p, c, _inantab_entrypoint_2, sp5C, n)
#define A3(c, n) _anseq_entrypoint_3(p, c, _indrv_audio_entrypoint_0, sp5C, n, -1)
#define A3X(c, n, m) _anseq_entrypoint_3(p, c, _indrv_audio_entrypoint_0, sp5C, n, m)

void func_8080071C_chintrochar(Actor* arg0, s32 arg1)
{
    s16* p;
    Unk80132ED0* sp5C;
    f32* q;

    p = _anseq_entrypoint_9(*(s16*)((u8*)actor_getAdditionalMem(arg0, 2) + 0xC0));
    sp5C = arg0->unk0;
    _anseq_entrypoint_0(p);
    switch (arg1)
    {
    case 0x39B:
        for (q = D_80805270_chintrochar; q != D_8080527C_chintrochar; q++)
        {
            A2(*q, 0);
        }
        for (q = D_8080527C_chintrochar; q != D_80805288_chintrochar; q++)
        {
            A2(*q, 1);
        }
        break;
    case 0x39C:
        A3(0.2942f, 6);
        A3(0.9053f, 7);
        break;
    case 0x264:
        A2(0.0295f, 0);
        A2(0.5199f, 1);
        break;
    case 0x44C:
        A3(0.5425f, 0xA);
        A3(0.6254f, 0xA);
        break;
    case 0x455:
        A3(0.1078f, 0xB);
        A3(0.2643f, 0xC);
        A3(0.294f, 0xD);
        break;
    case 0x4F2:
        A3(0.0957f, 0x88);
        A3(0.1513f, 0x88);
        A3(0.2234f, 0x88);
        A3(0.3048f, 0x89);
        A3(0.3715f, 0x89);
        break;
    case 0x4F4:
        A3(0.1268f, 0x8A);
        A3(0.855f, 0x8B);
        A3(0.9178f, 0x8C);
        break;
    case 0x422:
        A3(0.8051f, 0x77);
        break;
    case 0x474:
        for (q = D_80805288_chintrochar; q != D_808052A4_chintrochar; q++)
        {
            A3(*q, 0x64);
        }
        break;
    case 0x40C:
        A3(0.5316f, 0xE);
        A3(0.02f, 0xF);
        break;
    case 0x40D:
        for (q = D_808052A4_chintrochar; q != D_808052AC_chintrochar; q++)
        {
            A3(*q, 0xE);
        }
        for (q = D_808052AC_chintrochar; q != D_808052B4_chintrochar; q++)
        {
            A3(*q, 0xF);
        }
        A3(0.17f, 0x10);
        break;
    case 0x463:
        A3(0.5708f, 0x11);
        break;
    case 0x466:
        A3(0.1f, 0x13);
        A3(0.536f, 0xB0);
        A3(0.5727f, 0xB1);
        A3(0.6092f, 0xB2);
        break;
    case 0x48C:
        A3(0.01f, 0x78);
        A3X(0.58f, 0x67, -2);
        A3X(0.7f, 0xB0, -2);
        A3X(0.73f, 0xB1, -2);
        A3X(0.76f, 0xB2, -2);
        break;
    case 0x521:
        A3(0.2218f, 0xAE);
        A3(0.3564f, 0x7D);
        A3(0.4507f, 0xAF);
        A3(0.7054f, 0x7E);
        break;
    case 0x536:
        A3(0.0469f, 0x9F);
        A3(0.1034f, 0xA0);
        A3(0.1074f, 0x9C);
        A3(0.2039f, 0xA0);
        A3(0.2079f, 0x9D);
        A3(0.3116f, 0xA0);
        A3(0.3156f, 0x9E);
        A3(0.441f, 0xA1);
        A3(0.445f, 0x9C);
        A3(0.6096f, 0xA1);
        A3(0.6136f, 0x9D);
        A3(0.7606f, 0xA1);
        A3(0.7646f, 0x9E);
        A3(0.9055f, 0xA2);
        A3(0.9095f, 0x83);
        break;
    case 0xB4:
        A2(0.2262f, 0);
        A2(0.7165f, 1);
        break;
    case 0x462:
        A2(0.2262f, 0);
        A2(0.7165f, 1);
        break;
    case 0x465:
        for (q = D_808052B4_chintrochar; q != D_808052C0_chintrochar; q++)
        {
            A3(*q, 0x17);
        }
        break;
    case 0x467:
        A3(0.0423f, 0x18);
        A3(0.174f, 0x19);
        A3(0.2292f, 0x19);
        break;
    case 0x468:
        A3(0.6787f, 0x1A);
        A3(0.9612f, 0x1B);
        A3(0.9668f, 0x19);
        A3(0.98f, 0x1C);
        break;
    case 0x46A:
        A3(0.109f, 0x1D);
        A3(0.2597f, 0x19);
        A3(0.22806f, 0x19);
        break;
    case 0x470:
        A3(0.4592f, 0x1E);
        break;
    case 0x51F:
        A3(0.0588f, 0x90);
        A3(0.063f, 0x9C);
        A3(0.2207f, 0x90);
        A3(0.226f, 0x9E);
        A3(0.3848f, 0x90);
        A3(0.389f, 0x9D);
        A3(0.5445f, 0x90);
        A3(0.5495f, 0x9C);
        A3(0.7007f, 0x90);
        A3(0.7059f, 0x9D);
        A3(0.8867f, 0x91);
        A3(0.8907f, 0x83);
        break;
    case 0x46B:
        for (q = D_808052C0_chintrochar; q != D_808052D8_chintrochar; q++)
        {
            A3(*q, 0x1F);
        }
        break;
    case 0x46C:
        A3(0.0384f, 0x20);
        break;
    case 0x46E:
        A3(0.8038f, 0x21);
        break;
    case 0x513:
        A3(0.2147f, 0x93);
        A3(0.8433f, 0x94);
        break;
    case 0x519:
        A3(0.7f, 0xA6);
        A3(0.9152f, 0x97);
        A3(0.9152f, 0xAA);
        break;
    case 0x511:
        A3(0.6686f, 0x98);
        break;
    case 0x512:
        A3(0.8164f, 0x99);
        A3(0.9059f, 0x99);
        A3(0.9972f, 0x99);
        A3(0.1483f, 0x99);
        A3(0.2543f, 0x99);
        break;
    case 0x4B0:
        A2(0.0556f, 0);
        A2(0.5594f, 1);
        break;
    case 0x3AB:
        A3(0.1312f, 0x22);
        A3(0.1602f, 0x22);
        A3(0.2172f, 0x22);
        A3(0.2306f, 0x5B);
        A3(0.2512f, 0x22);
        A3(0.2578f, 0x22);
        A3(0.2725f, 0x5B);
        A3(0.2827f, 0x22);
        A3(0.2913f, 0x22);
        A3(0.2948f, 0x22);
        A3(0.3109f, 0x5B);
        A3(0.3176f, 0x22);
        A3(0.3433f, 0x22);
        A3(0.3539f, 0x22);
        A3(0.378f, 0x5B);
        A3(0.4003f, 0x22);
        A3(0.4154f, 0x22);
        break;
    case 0x410:
        A3(0.2456f, 0x22);
        A3(0.2613f, 0x22);
        A3(0.2664f, 0x22);
        A3(0.2777f, 0x5B);
        A3(0.2883f, 0x22);
        A3(0.2965f, 0x22);
        A3(0.3141f, 0x5B);
        A3(0.348f, 0x22);
        A3(0.3668f, 0x5B);
        A3(0.3908f, 0x22);
        A3(0.4052f, 0x22);
        break;
    case 0x40F:
        A3(0.6331f, 0x27);
        A3(0.6818f, 0x27);
        A3(0.7217f, 0x27);
        A3(0.7217f, 0x27);
        break;
    case 0x411:
        A3(0.6963f, 0x29);
        A3(0.99f, 0x2B);
        break;
    case 0x447:
        A3(0.0f, 0x2C);
        A3(0.35f, 0x2D);
        A3(0.4363f, 0x2E);
        A3(0.7912f, 0x30);
        break;
    case 0x414:
        A2(0.6171f, 0);
        A2(0.0604f, 1);
        break;
    case 0x415:
        A2(0.6171f, 0);
        A2(0.0604f, 1);
        break;
    case 0x417:
        A3(0.2363f, 0x35);
        A3(0.2363f, 0x5C);
        break;
    case 0x418:
        A3(0.7346f, 0x36);
        break;
    case 0x41C:
        A3(0.65f, 0x37);
        break;
    case 0x421:
        A3(0.0f, 0x38);
        break;
    case 0x425:
        A3(0.0976f, 0x39);
        break;
    case 0x457:
        A3(0.5518f, 0x3A);
        A3(0.6288f, 0x3A);
        A3(0.7087f, 0x3A);
        A3(0.9147f, 0x3C);
        break;
    case 0x45A:
        A3(0.3607f, 0x3B);
        A3(0.6853f, 0x3D);
        A3(0.7503f, 0x3D);
        A3(0.805f, 0x3D);
        break;
    case 0x45E:
        A3(0.3607f, 0x3B);
        A3(0.6853f, 0x3D);
        A3(0.7503f, 0x3D);
        A3(0.805f, 0x3D);
        break;
    case 0x50E:
        A3(0.3607f, 0x3B);
        A3(0.6853f, 0x3D);
        A3(0.7503f, 0x3D);
        A3(0.805f, 0x3D);
        break;
    case 0x4F1:
        A3(0.2404f, 0x82);
        break;
    case 0x41A:
        A2(0.4917f, 0);
        A2(0.9823f, 1);
        break;
    case 0x41E:
        A3(0.0435f, 0x40);
        A3(0.3748f, 0x41);
        break;
    case 0x420:
        A3(0.1112f, 0x42);
        break;
    case 0x45B:
        A3(0.0f, 0x45);
        break;
    case 0x45C:
        A3(0.3423f, 0x46);
        A3(0.6316f, 0x47);
        A3(0.9195f, 0x47);
        break;
    case 0x501:
        _anseq_entrypoint_7(p, 1);
        A3(0.7473f, 0x80);
        break;
    case 0x446:
        A3(0.3201f, 0x48);
        A3(0.661f, 0x48);
        break;
    case 0x44F:
        A2(0.0f, 0);
        A2(0.5f, 1);
        break;
    case 0x450:
        A3(0.7324f, 0x4C);
        for (q = D_808052D8_chintrochar; q != D_808052E8_chintrochar; q++)
        {
            A2(*q, 0);
        }
        for (q = D_808052E8_chintrochar; q != (f32*)D_808052F8_chintrochar; q++)
        {
            A2(*q, 1);
        }
        break;
    case 0x451:
        A3(0.0352f, 0x4D);
        A3(0.0623f, 0x4E);
        A3(0.0623f, 0x4F);
        A3(0.4408f, 0x52);
        break;
    case 0x492:
        A3(0.6206f, 0x53);
        A3(0.6861f, 0x53);
        A3(0.7631f, 0x53);
        A3(0.9322f, 0x55);
        break;
    case 0x4FC:
        A3(0.3064f, 0x79);
        break;
    case 0x4FE:
        A3(0.2319f, 0x7A);
        break;
    case 0x500:
        _anseq_entrypoint_7(p, 1);
        A3(0.3456f, 0x7B);
        break;
    case 0x190:
        A3(0.55f, 0x66);
        break;
    case 0x1E6:
        A2(0.0f, 0);
        A2(0.5f, 1);
        break;
    case 0x1E9:
        A3(0.1f, 0x65);
        break;
    case 0x45F:
        A2(0.401f, 0);
        A2(0.8978f, 1);
        break;
    case 0x460:
        A3(0.7838f, 0x59);
        A3(0.8626f, 0x5A);
        break;
    case 0x538:
        A3(0.0567f, 0xA7);
        A3(0.0567f, 0x9D);
        A3(0.2458f, 0xA8);
        A3(0.2458f, 0xA0);
        A3(0.2458f, 0x9C);
        A3(0.3446f, 0xA8);
        A3(0.3446f, 0x9E);
        A3(0.3446f, 0xA0);
        A3(0.4654f, 0xA8);
        A3(0.4654f, 0x9C);
        A3(0.4654f, 0xA0);
        A3(0.5848f, 0xA8);
        A3(0.5848f, 0x9D);
        A3(0.5848f, 0xA0);
        A3(0.6758f, 0xA8);
        A3(0.6758f, 0x9E);
        A3(0.6758f, 0xA0);
        A3(0.8244f, 0xA9);
        A3(0.8244f, 0x9C);
        A3(0.8244f, 0xA2);
        break;
    case 0x523:
        A3(0.5449f, 0x78);
        break;
    case 0x4DC:
        A3(0.01f, 0xA2);
        A3X(0.31f, 0x83, -2);
        break;
    case 0x4EC:
        A3(0.0459f, 0x84);
        A3(0.8119f, 0x85);
        A3(0.8661f, 0x85);
        break;
    case 0x4ED:
        A3(0.7114f, 0x86);
        break;
    case 0x502:
        A3(0.2169f, 0x8D);
        A3(0.5548f, 0x8F);
        break;
    case 0x533:
        A3(0.0621f, 0xA3);
        A3(0.1569f, 0xA4);
        A3(0.5547f, 0xA4);
        A3X(0.91f, 0xA5, -4);
        A3X(0.91f, 0xAB, -4);
        break;
    case 0x535:
        A3(0.65f, 0xA5);
        A3(0.65f, 0xAB);
        break;
    case 0x50A:
        A3(0.1049f, 0x9B);
        A3(0.2766f, 0x9B);
        A3(0.4496f, 0x9B);
        break;
    case 0x53B:
        A3(0.1744f, 0xAC);
        A3(0.6107f, 0xAC);
        break;
    case 0x540:
        A3(0.66f, 0xB3);
        break;
    case 0x541:
        A3(0.1273f, 0xB4);
        A3(0.2008f, 0xB4);
        A3(0.2438f, 0xB4);
        break;
    case 0xB3:
    case 0x1E7:
    case 0x39D: case 0x39E: case 0x39F: case 0x3A0: case 0x3A1: case 0x3A2: case 0x3A3:
    case 0x3A4: case 0x3A5: case 0x3A6: case 0x3A7: case 0x3A8: case 0x3A9: case 0x3AA:
    case 0x408:
    case 0x445:
    case 0x493: case 0x494: case 0x495: case 0x496: case 0x497: case 0x498: case 0x499:
    case 0x49A: case 0x49B: case 0x49C: case 0x49D: case 0x49E: case 0x49F: case 0x4A0:
    case 0x4A1: case 0x4A2: case 0x4A3: case 0x4A4: case 0x4A5: case 0x4A6: case 0x4A7:
    case 0x4A8: case 0x4A9: case 0x4AA: case 0x4AB: case 0x4AC: case 0x4AD: case 0x4AE:
    case 0x4AF:
    case 0x4DB:
        break;
    }
}
#undef A2
#undef A3
#undef A3X
#endif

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
// NONMATCHING: same calls, same stores; only register choice and the two temp arrays' stack
// slots differ (sp+0x3C/sp+0x30 here, sp+0x40/sp+0x34 in the original). Frame 0x60 and the
// four frame stores (ra, s2, s1, s0) match the original.
extern u8 func_8080416C_chintrochar[];

void func_808034C4_chintrochar(Actor* arg0)
{
    u8* mem;
    s16* seq;
    s32 flags;
    s32 i;
    u8* p;
    s32 v;
    f32 sp40[3];
    f32 sp34[3];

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
        func_8080071C_chintrochar(arg0, v);
    }
    _anseq_entrypoint_8(seq, func_80104248(arg0));
    if (*(s16*)(mem + 0xC2) != 0) {
        _chblink_entrypoint_2(*(s16*)(mem + 0xC2));
    }
    if (*(s16*)(mem + 0xC4) != 0) {
        _chblink_entrypoint_2(*(s16*)(mem + 0xC4));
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
        if (arg0->unk94_30) {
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
