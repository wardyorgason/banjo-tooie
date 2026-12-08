#include "common.h"
#include "gl/cutDll.h"
#include "ca/pod.h"
#include "gc/frontend.h"
#include "core2/1E7EE40.h"
#include "core2/1EAD060.h"
#include "core2/1EB5E70.h"
#include "core2/1EDAEA0.h"

void ml_vec3f_assign_value(f32[3], f32, f32, f32);
s32 func_800B8CFC(char*);
void func_800B80D0(GraphicsBuffers*);
void func_800B8E28(GraphicsBuffers*, s32, s32, char*);
s32 _glglobalsettings_entrypoint_3(void);
void graphics_setTextAlpha(s32);
void graphics_setTextScale(f32);
void* actor_getAdditionalMem(Actor*, u32);
void graphics_resetTextParams(void);
void func_800B7F14(GraphicsBuffers*);
void func_800B811C(GraphicsBuffers*);
void func_800B8CB0(s32);
s32 string_length(char*);
void func_80800E4C_chcredits(char*, s32, GraphicsBuffers*, s32);
void func_800E41CC(void);
void func_800E3C8C(f32, f32);
void func_800E39D8(s32*, s32*);
void func_800E3CE8(void);
void func_800E44FC(void*);
void func_800E7C28(void*);
void func_800E7CF4(void*);
void func_800E4208(void);
u32* _gldbstring_entrypoint_0(u32*, u32);
char* _gldbstring_entrypoint_1(u32*, s16);
void _gldbstring_entrypoint_2(s32);

typedef struct {
    /* 0x00 */ u8 unk0;
    /* 0x01 */ u8 unk1;
} CreditsSub;

typedef struct {
    /* 0x00 */ u8 pad0[3];
    /* 0x03 */ CreditsSub unk3;
    /* 0x05 */ u8 pad5[2];
} CreditsState;

typedef struct {
    s16 unk0;
    u8 pad[6];
} CreditsTableEntry;

extern CreditsState D_8012760D;
extern CreditsTableEntry D_80801208_chcredits[];
extern CreditsTableEntry D_80801202_chcredits[];
extern CreditsTableEntry D_808012C0_chcredits[];
extern CreditsTableEntry D_808012BA_chcredits[];

typedef struct {
    s8 unk0;
    u8 pad[7];
} CreditsByteEntry;

extern CreditsByteEntry D_80801204_chcredits[];
extern CreditsByteEntry D_808012BC_chcredits[];
extern CreditsByteEntry D_808012BD_chcredits[];
extern CreditsByteEntry D_808012BE_chcredits[];
extern u32 R_808011B0_chcredits;
extern u32 R_808011B4_chcredits;
extern u32 R_808011B8_chcredits;
extern u32 R_808011BC_chcredits;
extern u32 R_808011C0_chcredits;
extern f32 D_8080155C_chcredits;
extern f32 D_80801578_chcredits[][3];
extern f32 D_80801560_chcredits[][3];
extern f32 D_80801548_chcredits[];
extern f32 D_80801554_chcredits[];

s32 func_80800000_chcredits(s32 arg0)
{
    if (D_8012760D.unk3.unk1 == 2)
    {
        return D_808012C0_chcredits[arg0].unk0;
    }
    return D_80801208_chcredits[arg0].unk0;
}

s32 func_8080003C_chcredits(s32 arg0)
{
    if (D_8012760D.unk3.unk1 == 2)
    {
        return D_808012BA_chcredits[arg0].unk0;
    }
    return D_80801202_chcredits[arg0].unk0;
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/credits/func_80800078_chcredits.s")
#else
// NONMATCHING: base address folded as D_8012760D+3 in the original (offsets 0/1), and sltiu vs slti
s32 func_80800078_chcredits(void)
{
    if (D_8012760D.unk3.unk1 == 2)
    {
        return D_8012760D.unk3.unk0 > 0x50;
    }
    return D_8012760D.unk3.unk0 > 0x15;
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/credits/func_808000B4_chcredits.s")
#else
// NONMATCHING: base address folded as D_8012760D+3 in the original (offsets 0/1)
void func_808000B4_chcredits(u8 arg0)
{
    D_8012760D.unk3.unk0 = 0;
    D_8012760D.unk3.unk1 = arg0;
}
#endif

void func_808000C8_chcredits()
{
    _glcutDll_entrypoint_17();
}

typedef struct {
    u8 unk0;
    u8 state;
    u8 mode;
} CreditsAt3;

extern CreditsAt3 D_80127610;

#define CRED3 (&D_80127610)

void func_808000E8_chcredits(void)
{
    switch (CRED3->mode) {
    case 0:
        switch (CRED3->state) {
        case 0:
            func_808000B4_chcredits(1);
            break;
        case 1:
            func_808000C8_chcredits();
            break;
        }
        break;
    case 1:
        _gcfrontend_entrypoint_9(0x85);
        switch (CRED3->state) {
        case 0:
            func_808000B4_chcredits(2);
            break;
        case 2:
            func_808000C8_chcredits();
            break;
        }
        break;
    case 2:
        switch (CRED3->state) {
        case 0:
            func_808000B4_chcredits(1);
            break;
        case 1:
            func_808000B4_chcredits(2);
            break;
        case 2:
            func_808000C8_chcredits();
            break;
        }
        break;
    }
}

extern void func_808000E8_chcredits(void);
extern void _glcutDll_entrypoint_22(u32);

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/credits/chcredits_entrypoint_0.s")
#else
// NONMATCHING: base address folded as D_8012760D+3 in the original; also store order/offsets
void chcredits_entrypoint_0(u8 arg0)
{
    D_8012760D.pad5[0] = arg0;
    D_8012760D.unk3.unk1 = 0;
    func_808000E8_chcredits();
    flag_setValueTrue(FLAG2_650_UNK);
    _glcutDll_entrypoint_0();
    _glcutDll_entrypoint_7(func_80800000_chcredits(-1));
    _glcutDll_entrypoint_22(0x8C);
    _glcutDll_entrypoint_16();
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/credits/chcredits_entrypoint_1.s")
#else
// NONMATCHING: base address folded as D_8012760D+3 in the original
s32 chcredits_entrypoint_1(void)
{
    if (D_8012760D.unk3.unk1 == 2)
    {
        return func_8080003C_chcredits(D_8012760D.unk3.unk0);
    }
    return -1;
}
#endif

extern s32 func_80800710_chcredits(s32, s32);
extern void func_808003E8_chcredits(s32 *, s32);
extern void _capod_entrypoint_21(s32, s32, s32, s32);

void func_808002A4_chcredits(s32 *arg0)
{
    if (D_8012760D.unk3.unk0 == 0)
    {
        func_80800710_chcredits((s32)arg0, 2);
    }
    else
    {
        func_80800710_chcredits((s32)arg0, 3);
    }
    func_808003E8_chcredits(arg0, func_8080003C_chcredits(D_8012760D.unk3.unk0));
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/credits/func_80800300_chcredits.s")
#else
// NONMATCHING: base address folded as D_8012760D+3 in the original
void func_80800300_chcredits(s32 *arg0)
{
    s32 t;
    s32 m;

    if (func_80800078_chcredits() != 0)
    {
        func_808000E8_chcredits();
        return;
    }
    t = func_80800000_chcredits(D_8012760D.unk3.unk0);
    D_8012760D.unk3.unk0 = D_8012760D.unk3.unk0 + 1;
    m = map_getCurrent();
    if (m != t)
    {
        _glcutDll_entrypoint_24(t, -1, -1);
    }
    else
    {
        _capod_entrypoint_14();
        func_808002A4_chcredits(arg0);
    }
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/credits/func_8080038C_chcredits.s")
#else
// NONMATCHING: branch sense inverted and a duplicate li a0,0x194 where the original has a nop
void func_8080038C_chcredits(void)
{
    MapId map;

    map = map_getCurrent();
    if (map == 0x19C || map == 0x19D)
    {
        if (func_800D395C() == 0)
        {
            _gcgoto_entrypoint_1(0x194, 0);
        }
        else
        {
            _gcfrontend_entrypoint_10(0x194);
        }
    }
}
#endif

void func_808003E8_chcredits(s32 *arg0, s32 arg1)
{
    s32 t;

    t = func_800A5854(arg1);
    switch (t)
    {
    case 5:
    case 6:
    case 8:
        _capod_entrypoint_13((Unk80132ED0 *)*arg0, NULL, arg1, 0x834);
        break;
    case 2:
        _capod_entrypoint_21(*arg0, 0, arg1, 0x814);
        break;
    }
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/credits/func_80800464_chcredits.s")
#else
// NONMATCHING: frame 0x48 vs 0x38, D_8012760D+3 base folding (offsets 3/4 vs 0/1), R_808011B4/BC
// hoisted into a register by the original but rematerialised in the loop here; register choice
void func_80800464_chcredits(Actor* arg0)
{
    u8* mem;
    u32* text;
    s32 i;
    u8* p;
    char* s;
    s32 id;
    s32 v;

    mem = actor_getAdditionalMem(arg0, 0);
    if (D_8012760D.unk3.unk1 == 2)
    {
        v = D_808012BC_chcredits[D_8012760D.unk3.unk0].unk0;
        id = v + 0x1B86;
        p = mem;
        if (v >= 0)
        {
            text = _gldbstring_entrypoint_0(NULL, id);
            for (i = 0; i != 2; i++)
            {
                s = _gldbstring_entrypoint_1(text, i);
                if (s != NULL)
                {
                    string_copy((char*)p, s);
                }
                else
                {
                    string_copy((char*)p, (char*)&R_808011B0_chcredits);
                }
                p += 0x80;
            }
            _gldbstring_entrypoint_2(id);
        }
        else
        {
            for (i = 0; i != 0x100; i += 0x80)
            {
                string_copy((char*)p, (char*)&R_808011B4_chcredits);
                p += 0x80;
            }
        }
        id = D_808012BD_chcredits[D_8012760D.unk3.unk0].unk0 + 0x1B88;
        text = _gldbstring_entrypoint_0(NULL, id);
        s = _gldbstring_entrypoint_1(text, D_808012BE_chcredits[D_8012760D.unk3.unk0].unk0);
        string_copy((char*)(mem + 0x100), s);
        _gldbstring_entrypoint_2(id);
    }
    else
    {
        v = D_80801204_chcredits[D_8012760D.unk3.unk0].unk0;
        id = v + 0x1B68;
        p = mem;
        if (v >= 0)
        {
            text = _gldbstring_entrypoint_0(NULL, id);
            for (i = 0; i != 2; i++)
            {
                s = _gldbstring_entrypoint_1(text, i);
                if (s != NULL)
                {
                    string_copy((char*)p, s);
                }
                else
                {
                    string_copy((char*)p, (char*)&R_808011B8_chcredits);
                }
                p += 0x80;
            }
            _gldbstring_entrypoint_2(id);
        }
        else
        {
            for (i = 0; i != 0x100; i += 0x80)
            {
                string_copy((char*)p, (char*)&R_808011BC_chcredits);
                p += 0x80;
            }
        }
        id = D_8012760D.unk3.unk0 + 0x1B6F;
        text = _gldbstring_entrypoint_0(NULL, id);
        p = mem + 0x100;
        for (i = 0; i != 3; i++)
        {
            s = _gldbstring_entrypoint_1(text, i);
            if (s != NULL)
            {
                string_copy((char*)p, s);
            }
            else
            {
                string_copy((char*)p, (char*)&R_808011C0_chcredits);
            }
            p += 0x80;
        }
        _gldbstring_entrypoint_2(id);
    }
}
#endif


extern void func_8080038C_chcredits(void);
extern void func_80800464_chcredits(Actor*);

s32 func_80800710_chcredits(s32 arg0, s32 arg1)
{
    Actor *a = (Actor *)arg0;

    func_80102424(a, arg1);
    switch (a->unk70_10) {
    case 2:
        a->unk64_19 = 1;
        *(f32 *)&a->actorData[7] = 1.0f;
        break;
    case 3:
        func_80800464_chcredits(a);
        a->unk58 = 0.75f;
        break;
    case 4:
        a->unk64_19 = 0;
        if (map_getCurrent() == 0x116) {
            a->unk58 = 10.0f;
        } else {
            a->unk58 = 7.0f;
        }
        break;
    case 5:
        a->unk58 = 0.75f;
        break;
    case 8:
        func_8080038C_chcredits();
        break;
    case 6:
        *(f32 *)&a->actorData[7] = 1.0f;
        break;
    case 7:
        break;
    default:
        break;
    }
}

extern void func_80015ECC(s32, s32 *);

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/credits/func_80800800_chcredits.s")
#else
// NONMATCHING: stack slots, float register choice, 0.0f hoisted once, jtbl label (sp34 has 6 words: func_80015ECC writes 6)
void func_80800800_chcredits(Actor *arg0)
{
    f32 delta;
    s32 sp34[6];
    MapId map;

    delta = time_getDelta();
    if ((s32)arg0->unk70_10 >= 3 && (s32)arg0->unk70_10 < 6) {
        func_80015ECC(0, sp34);
        if (sp34[1] == 1) {
            func_808000C8_chcredits();
        }
    }
    switch (arg0->unk70_10) {
    case 2:
        if (*(f32 *)&arg0->actorData[7] <= 0.0f) {
            func_80800710_chcredits((s32)arg0, 3);
        } else {
            *(f32 *)&arg0->actorData[7] = *(f32 *)&arg0->actorData[7] - delta;
        }
        break;
    case 3:
        if (arg0->unk58 <= 0.0f) {
            func_80800710_chcredits((s32)arg0, 4);
            arg0->unk6C_0 = 0xFF;
        } else {
            arg0->unk58 = arg0->unk58 - delta;
            arg0->unk6C_0 = (u32)ml_map_f(arg0->unk58, 0.75f, 0.0f, 0.0f, 255.0f);
        }
        break;
    case 4:
        if (arg0->unk58 <= 0.0f) {
            func_80800710_chcredits((s32)arg0, 5);
        } else {
            arg0->unk58 = arg0->unk58 - delta;
        }
        break;
    case 5:
        if (arg0->unk58 <= 0.0f) {
            func_80800300_chcredits((s32 *)arg0);
            arg0->unk6C_0 = 0;
        } else {
            arg0->unk58 = arg0->unk58 - delta;
            arg0->unk6C_0 = (u32)ml_map_f(arg0->unk58, 0.75f, 0.0f, 255.0f, 0.0f);
        }
        break;
    case 7:
        if (func_800C954C() == 0) {
            map = map_getCurrent();
            switch (map) {
            case 0x19C:
                if (func_800DA9E4(FLAG2_650_UNK, 0) != 0) {
                    func_8080038C_chcredits();
                } else {
                    chcredits_entrypoint_0(0);
                }
                break;
            case 0x19D:
                if (func_800DA9E4(FLAG2_650_UNK, 0) != 0) {
                    func_8080038C_chcredits();
                } else {
                    chcredits_entrypoint_0(1);
                }
                break;
            }
        }
        break;
    case 6:
        if (*(f32 *)&arg0->actorData[7] <= 0.0f) {
            func_80800710_chcredits((s32)arg0, 8);
        } else {
            *(f32 *)&arg0->actorData[7] = *(f32 *)&arg0->actorData[7] - delta;
        }
        break;
    case 8:
        break;
    }
}
#endif

void func_80800BCC_chcredits(s32 arg0) 
{
}
void func_80800BD4_chcredits(Actor* arg0)
{
    MapId map;

    *(u8 *)((u8 *)arg0 + 0x7A) &= 0xFF3F;
    ml_vec3f_assign_value(arg0->position, 0.0f, 0.0f, 0.0f);
    map = map_getCurrent();
    if (map == 0x19C || map == 0x19D)
    {
        if (func_800DA9E4(FLAG2_650_UNK, 0) != 0)
        {
            func_80800710_chcredits((s32)arg0, 6);
        }
        else
        {
            func_80800710_chcredits((s32)arg0, 7);
        }
        func_808003E8_chcredits((s32 *)arg0, 0);
    }
    else
    {
        func_808002A4_chcredits((s32 *)arg0);
    }
}

void func_80800C84_chcredits(Actor* arg0, GraphicsBuffers* arg1)
{
    f32 alpha;
    s32 idx;

    alpha = 0.0f;
    idx = _glglobalsettings_entrypoint_3();
    func_800E41CC();
    func_800E3C8C(50.0f, 2000.0f);
    func_800E39D8((s32 *)&D_80801578_chcredits[idx], (s32 *)&D_80801560_chcredits[idx]);
    func_800E3CE8();
    func_800E44FC(arg1);
    func_800E7C28(arg1);
    func_800E7CF4(arg1);
    switch ((u32)(*(u16 *)((u8 *)arg0 + 0x72)) >> 10)
    {
    case 2:
        alpha = ml_map_f(*(f32 *)((u8 *)arg0 + 0x34), 1.0f, 0.0f, 1.0f, 0.0f);
        D_8080155C_chcredits = alpha * 360.0f;
        break;
    case 6:
        alpha = ml_map_f(*(f32 *)((u8 *)arg0 + 0x34), 1.0f, 0.0f, 0.0f, 1.0f);
        D_8080155C_chcredits = alpha * 360.0f;
        break;
    case 7:
    case 8:
        alpha = 1.0f;
        break;
    }
    if (alpha > 0.0f)
    {
        func_800DF830(1);
        func_800DE498(arg1, D_80801548_chcredits, D_80801554_chcredits, alpha, NULL, (s32)asset_load(0x9A1));
    }
    func_80101870(arg0, arg1);
    func_800E4208();
    func_800E44FC(arg1);
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/credits/func_80800E4C_chcredits.s")
#else
// NONMATCHING: shared header declares graphics_setTextColors(s8,...) so 0xFF folds to li -1 (original li 255);
// 0.95f loads from .rodata not R_808011FC_chcredits; y and alpha+1 use different stack slots
void func_80800E4C_chcredits(char* arg0, s32 arg1, GraphicsBuffers* arg2, s32 arg3)
{
    f32 scale;
    s32 alpha;
    s32 y;

    scale = _glglobalsettings_entrypoint_3() ? 0.95f : 1.0f;
    alpha = (s32)((304.0f - func_800B8CFC(arg0) * scale) / 2.0f);
    graphics_setTextAlpha(arg3);
    graphics_setTextColors(0, 0, 0);
    graphics_setTextScale(scale);
    func_800B80D0(arg2);
    y = arg1 + 1;
    func_800B8E28(arg2, alpha + 1, y, arg0);
    graphics_setTextColors(0xFF, 0xFF, 0xFF);
    graphics_setTextScale(scale);
    func_800B80D0(arg2);
    func_800B8E28(arg2, alpha + 1, y, arg0);
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/credits/func_80800F50_chcredits.s")
#else
// NONMATCHING: register allocation/frame size and one extra redundant branch
void func_80800F50_chcredits(Actor* arg0, GraphicsBuffers* arg1)
{
    s32 i;
    s32 x;
    u8* mem;
    s32 y;
    char* p;

    mem = actor_getAdditionalMem(arg0, 0);
    graphics_resetTextParams();
    func_800B7F14(arg1);
    func_800B8CB0(1);
    x = 0x55;
    y = 0x78;
    if (D_8012760D.unk3.unk1 == 2)
    {
        x = 0xA0;
        y = 0xAF;
        if (string_length((char *)(mem + 0x80)) != 0)
        {
            x = 0x91;
        }
    }
    if (string_length((char *)mem) != 0)
    {
        if (string_length((char *)(mem + 0x80)) != 0)
        {
            func_80800E4C_chcredits((char *)mem, (s32)(x - 7.5f), arg1, arg0->unk6C_0);
            func_80800E4C_chcredits((char *)(mem + 0x80), (s32)(x + 7.5f), arg1, arg0->unk6C_0);
        }
        else
        {
            func_80800E4C_chcredits((char *)mem, x, arg1, arg0->unk6C_0);
        }
    }
    p = (char *)(mem + 0x100);
    for (i = 0; i < 3; i++)
    {
        if (string_length(p) != 0)
        {
            func_80800E4C_chcredits(p, y + i * 0xF, arg1, arg0->unk6C_0);
        }
        p += 0x80;
    }
    func_800B811C(arg1);
}
#endif

extern u32 D_80801590_chcredits[];
void func_800B99CC(s32, s32, u32 *);

void func_80801108_chcredits(Actor *arg0, s32 arg1)
{
    s32 a;

    if (!arg0->unk64_19) {
        a = 0xFF - arg0->unk6C_0;
        if (a >= 0xF6) {
            a = 0xFF;
        } else if (a < 0xA) {
            a = 0;
        }
        func_800B99CC(arg1, a, D_80801590_chcredits);
    }
    func_80800F50_chcredits(arg0, (GraphicsBuffers *)arg1);
    func_80800C84_chcredits(arg0, (GraphicsBuffers *)arg1);
}

extern ActorData D_8080159C_chcredits;
ActorData* chcredits_entrypoint_2()
{
    return &D_8080159C_chcredits;
}
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/credits/R_808011B0_chcredits.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/credits/R_808011B4_chcredits.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/credits/R_808011B8_chcredits.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/credits/R_808011BC_chcredits.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/credits/R_808011C0_chcredits.s")
