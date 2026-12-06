#include "common.h"
#define _gcnewoption_entrypoint_41 _gcnewoption_entrypoint_41_hdr
#include "gc/newoption.h"
#undef _gcnewoption_entrypoint_41
void _gcnewoption_entrypoint_41(OptionState*, s32);
#include "core2/1EB3750.h"
#include "core2/1EB5E70.h"
#include "core2/1EC4CC0.h"
#include "core2/1ED4E30.h"
#include "core2/1ED68A0.h"
#include "core2/1ED8C80.h"

void func_80800714_chmusicmenu(Actor* arg0);
void func_800FE8AC(void);
void func_80101870(Actor*, void*);

void _capod_entrypoint_22(void);
void _capod_entrypoint_21(s32, s32, s32, s32);
s32 func_80101238(s32, s32);

/* dh1 prototypes for this unit */
typedef struct {
    /* 0x00 */ s16 unk0;
    /* 0x02 */ u8 unk2;
    /* 0x03 */ s8 unk3;
} MusicMenuOption; // size 4

typedef struct {
    /* 0x00 */ MusicMenuOption* unk0;
    /* 0x04 */ u32 unk4;
} MusicMenuEntry; // size 8

typedef struct {
    /* 0x00 */ MusicMenuOption* unk0;
    /* 0x04 */ u8 unk4;
    /* 0x05 */ u8 unk5;
    /* 0x06 */ u8 pad6[2];
} Dh1MusicMenuEntryBytes;

extern MusicMenuEntry D_808014F4_chmusicmenu[];

void func_80800930_chmusicmenu(Actor* arg0, s32 arg1);
extern s16 D_808012A0_chmusicmenu[];
u32 func_8010A828(Actor*, u32);
s32 cheat_isActive(u32);

typedef struct {
    /* 0x00 */ u8 unk0[6];
} Dh1SixByte;

extern Dh1SixByte D_80801554_chmusicmenu;
extern Dh1SixByte D_8080155C_chmusicmenu;
void _gcnewoption_entrypoint_27(OptionState*, s32, s32);
s32 func_800FCF50(s32);
void func_800FEF94(s32, s32, s32, s32*, s16*);
s32 func_800FCDE0(u32, s32, s32);
s32 func_800FCED0(s32, s32, s32);

void func_80800000_chmusicmenu(Actor* arg0)
{
    if (!flag_getValue(0xC0)) {
        return;
    }
    if (*(s32*)((u8*)arg0 + 0x28) != 0) {
        arg0->unk58 = 10.0f;
        _capod_entrypoint_22();
        _capod_entrypoint_21((s32)arg0->unk0, (s32)arg0->unk0, 0x11, 4);
        *(s32*)((u8*)arg0 + 0x28) = 0;
        func_80101238(0x6E, 0);
    } else {
        arg0->unk58 = 15.0f;
        _capod_entrypoint_22();
        _capod_entrypoint_21((s32)arg0->unk0, (s32)arg0->unk0, 0x12, 4);
        *(s32*)((u8*)arg0 + 0x28) = 1;
        func_80101238(0x6E, 1);
    }
}

s32 func_808000B4_chmusicmenu(s32 arg0)
{
    if (arg0 < 9) {
        return arg0 + 0x1851;
    }
    return arg0 + 0x1860;
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/musicmenu/func_808000D0_chmusicmenu.s")
#else
// NONMATCHING: register allocation and instruction order only (s1/s3 swap on D_808014F4 base)
void func_808000D0_chmusicmenu(Actor* arg0, OptionState* arg1)
{
    Dh1MusicMenuEntryBytes* e;
    s32 i;

    switch (((u32)*(u16*)((u8*)arg0 + 0x72)) >> 10) {
    case 1:
        _gcnewoption_entrypoint_32(arg1, 0x6F);
        e = (Dh1MusicMenuEntryBytes*)D_808014F4_chmusicmenu;
        for (i = 0; i < 12; i++) {
            if (e->unk5 == 0x50 && rand_percentChance(0.5f)) {
                _gcnewoption_entrypoint_31(arg1, i, 0x51);
            } else {
                _gcnewoption_entrypoint_31(arg1, i, e->unk5);
            }
            e++;
        }
        break;
    case 2:
        _gcnewoption_entrypoint_32(arg1, 0x6F);
        _gcnewoption_entrypoint_33(arg1);
        for (i = 0; i < ((Dh1MusicMenuEntryBytes*)D_808014F4_chmusicmenu)[*(u32*)((u8*)arg0 + 0x30)].unk4; i++) {
            _gcnewoption_entrypoint_31(arg1, i, ((Dh1MusicMenuEntryBytes*)D_808014F4_chmusicmenu)[*(u32*)((u8*)arg0 + 0x30)].unk5);
        }
        break;
    }
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/musicmenu/func_8080021C_chmusicmenu.s")
#else
// NONMATCHING: stack slots of a/b 4 bytes off, beql vs beq+move for the guarded arg
void func_8080021C_chmusicmenu(Actor* arg0, OptionState* arg1)
{
    Dh1SixByte a;
    Dh1SixByte b;
    s32 i;

    switch (((u32)*(u16*)((u8*)arg0 + 0x72)) >> 10) {
    case 1:
        for (i = 0; i < 12; i++) {
            _gcnewoption_entrypoint_12(arg1, i, (s16)(i + 10));
        }
        if (arg0->actorData[1] != -1) {
            _gcnewoption_entrypoint_27(arg1, arg0->actorData[1], 1);
            _gcnewoption_entrypoint_41(arg1, arg0->actorData[1]);
        }
        break;
    case 2:
        a = D_80801554_chmusicmenu;
        b = D_8080155C_chmusicmenu;
        for (i = 0; i < ((Dh1MusicMenuEntryBytes*)D_808014F4_chmusicmenu)[arg0->actorData[6]].unk4; i++) {
            _gcnewoption_entrypoint_12(arg1, i, (s16)(i + 10));
            if (func_800FCF50(((MusicMenuOption*)((Dh1MusicMenuEntryBytes*)D_808014F4_chmusicmenu)[arg0->actorData[6]].unk0)[i].unk0)) {
                _gcnewoption_entrypoint_13(arg1, i, (u32*)&a);
            } else {
                _gcnewoption_entrypoint_13(arg1, i, (u32*)&b);
            }
        }
        if (arg0->actorData[1] == arg0->actorData[6] && arg0->actorData[0] != -1) {
            _gcnewoption_entrypoint_27(arg1, arg0->actorData[0], 1);
            _gcnewoption_entrypoint_41(arg1, arg0->actorData[0]);
        }
        break;
    }
}
#endif

void func_80800400_chmusicmenu(Actor* arg0)
{
    MusicMenuOption* opt;
    s32 a;
    s16 b;
    s32 c;

    if ((s32)arg0->actorData[0] < 0) {
        return;
    }
    if (arg0->unk74_30 && arg0->unk74_29) {
        return;
    }
    opt = ((Dh1MusicMenuEntryBytes*)D_808014F4_chmusicmenu)[arg0->actorData[6]].unk0;
    if (opt[arg0->actorData[0]].unk3 == -1) {
        return;
    }
    a = -1;
    b = -1;
    c = opt[arg0->actorData[0]].unk0;
    func_800FEF94(4, opt[arg0->actorData[0]].unk3, opt[arg0->actorData[0]].unk2, &a, &b);
    if (!arg0->unk74_30) {
        arg0->unk74_30 = func_800FCDE0(c, a, *(s32*)((u8*)arg0 + 0x24));
    }
    if (!arg0->unk74_29) {
        arg0->unk74_29 = func_800FCED0(c, 0x3938700 / b, *(s32*)((u8*)arg0 + 0x24));
    }
}

void func_80800610_chmusicmenu(Actor* arg0);
void func_80800400_chmusicmenu(Actor* arg0);
void func_80800560_chmusicmenu(Actor* arg0, s32 arg1, s32 arg2);
void func_800FC660(s32);
void func_800FCAE0(u32, u32, u32);

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/musicmenu/func_80800560_chmusicmenu.s")
#else
// NONMATCHING: $f4/$f6 swapped on the arg2 == 0.0f compare
void func_80800560_chmusicmenu(Actor* arg0, s32 arg1, s32 arg2)
{
    MusicMenuOption* opt;

    opt = D_808014F4_chmusicmenu[*(u32*)((u8*)arg0 + 0x30)].unk0;
    if (*(f32*)&arg2 == 0.0f) {
        func_800FC660(opt[arg0->actorData[0]].unk0);
    } else {
        func_800FCAE0((u32)opt[arg0->actorData[0]].unk0, -1, 0x14D);
    }
    *(u8*)((u8*)arg0 + 0x74) &= 0xFFBF;
    *(u8*)((u8*)arg0 + 0x74) &= 0xDF;
    *(f32*)((u8*)arg0 + 0x24) = *(f32*)&arg2;
    func_80800400_chmusicmenu(arg0);
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/musicmenu/func_80800610_chmusicmenu.s")
#else
// NONMATCHING: register numbers, frame size / spill slot of v, scheduling of li a2
void func_80800610_chmusicmenu(Actor* arg0)
{
    MusicMenuOption* opt;
    s16 v;
    u32 cur;

    if (!arg0->unk64_20) {
        func_800FEC60(5);
        *(u8*)((u8*)arg0 + 0x65) |= 0x10;
        flag_setValueTrue(0);
    }
    opt = ((Dh1MusicMenuEntryBytes*)D_808014F4_chmusicmenu)[*(u32*)((u8*)arg0 + 0x30)].unk0;
    v = opt[arg0->actorData[0]].unk0;
    cur = ((u32)*(u16*)((u8*)arg0 + 0x76)) >> 7;
    if (cur) {
        func_800FCAE0(((u32)*(u16*)((u8*)arg0 + 0x76)) >> 7, 0, 0x14D);
        func_800FCA90(((u32)*(u16*)((u8*)arg0 + 0x76)) >> 7);
        cur = ((u32)*(u16*)((u8*)arg0 + 0x76)) >> 7;
    }
    if (v == cur) {
        func_80800560_chmusicmenu(arg0, v, 0x3FC00000);
    } else {
        *(u8*)((u8*)arg0 + 0x65) |= 0x8;
        *(f32*)((u8*)arg0 + 0x2C) = 2.0f;
    }
    *(u16*)((u8*)arg0 + 0x76) = (v << 7) | (*(u16*)((u8*)arg0 + 0x76) & 0x7F);
}
#endif

void func_80800714_chmusicmenu(Actor* arg0)
{
    if (arg0->unk64_20) {
        func_800FECB8(5);
        *(u8*)((u8*)arg0 + 0x65) &= 0xFFEF;
        func_800FE8AC();
        func_800FCAE0(((u32)*(u16*)((u8*)arg0 + 0x76)) >> 7, 0, 0x14D);
        func_800FCA90(((u32)*(u16*)((u8*)arg0 + 0x76)) >> 7);
        *(u16*)((u8*)arg0 + 0x76) &= 0x7F;
        flag_setValueFalse(0);
    }
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/musicmenu/func_8080079C_chmusicmenu.s")
#else
// NONMATCHING: jtbl label in .rodata, register/schedule of 0x1C/0x18 stores
void func_8080079C_chmusicmenu(Actor* arg0, void* arg1, s32 arg2, s32 arg3)
{
    switch (arg3) {
    case 4:
        if (func_800FCF50(((MusicMenuOption*)D_808014F4_chmusicmenu[*(u32*)((u8*)arg0 + 0x30)].unk0)[arg2].unk0)) {
            if (!arg0->unk64_19 && arg2 != *(s32*)((u8*)arg0 + 0x18)) {
                _gcnewoption_entrypoint_27((OptionState*)arg1, arg2, 1);
                if (*(s32*)((u8*)arg0 + 0x18) != -1) {
                    _gcnewoption_entrypoint_27((OptionState*)arg1, *(s32*)((u8*)arg0 + 0x18), 0);
                }
                *(s32*)((u8*)arg0 + 0x20) = arg2;
                *(s32*)((u8*)arg0 + 0x1C) = *(s32*)((u8*)arg0 + 0x30);
                *(s32*)((u8*)arg0 + 0x18) = arg2;
                func_80800610_chmusicmenu(arg0);
            }
        } else {
            func_800FC660(0xF);
        }
        break;
    case 3:
        *(s32*)((u8*)arg0 + 0x30) = arg2;
        func_80800930_chmusicmenu(arg0, 2);
        break;
    case 0:
        func_8080021C_chmusicmenu(arg0, (OptionState*)arg1);
        break;
    case 5:
        if (!arg0->unk64_19) {
            _gcnewoption_entrypoint_37((OptionState*)actor_getAdditionalMem(arg0, 1), 1);
        }
        break;
    case 2:
        switch (((u32)*(u16*)((u8*)arg0 + 0x72)) >> 10) {
        case 1:
            func_80800930_chmusicmenu(arg0, 3);
            break;
        case 2:
            func_80800930_chmusicmenu(arg0, 1);
            break;
        }
        break;
    case 1:
        break;
    }
}
#endif

s32 _gccubesearch_entrypoint_12(f32*, s32, f32*);
void func_808000D0_chmusicmenu(Actor*, OptionState*);

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/musicmenu/func_80800930_chmusicmenu.s")
#else
// NONMATCHING: stack slots (original uses separate opt locals per case, s0 for opt in case 1), rodata labels
void func_80800930_chmusicmenu(Actor* arg0, s32 arg1)
{
    OptionState* opt;
    f32 sp34[3];
    s32 n;

    switch (((u32)*(u16*)((u8*)arg0 + 0x72)) >> 10) {
    case 2:
        _gcnewoption_entrypoint_6((OptionState*)arg0, 1);
        break;
    case 1:
        _gcnewoption_entrypoint_6((OptionState*)arg0, 1);
        *(s32*)((u8*)arg0 + 0x18) = -1;
        *(u8*)((u8*)arg0 + 0x65) &= 0xFFF7;
        if (arg1 == 3) {
            _capod_entrypoint_22();
            func_80101238(0x6E, 0);
        }
        break;
    case 5:
        func_800F8300(character_getActiveIndex(), 2, (f32*)((u8*)arg0 + 4));
        _capod_entrypoint_21(*(s32*)arg0, *(s32*)arg0, 0x11, 4);
        *(s32*)((u8*)arg0 + 0x28) = 0;
        *(f32*)((u8*)arg0 + 0x58) = 10.0f;
        break;
    }
    func_80102424(arg0, arg1);
    switch (((u32)*(u16*)((u8*)arg0 + 0x72)) >> 10) {
    case 1:
        _gcnewoption_entrypoint_4(arg0, 1, (u32*)_gcnewoption_entrypoint_35, 0, 0x1850);
        opt = (OptionState*)actor_getAdditionalMem(arg0, 1);
        _gcnewoption_entrypoint_40(opt, 0x41, 0x22, 0x20, 0.8f, 1.0f);
        _gcnewoption_entrypoint_8(opt, 5);
        _gcnewoption_entrypoint_9(opt, 0xC);
        _gcnewoption_entrypoint_10(opt, 0);
        func_808000D0_chmusicmenu(arg0, opt);
        _gcnewoption_entrypoint_14(opt, 0, 1, 3, 4.0f);
        _gcnewoption_entrypoint_11(opt);
        break;
    case 2:
        _gcnewoption_entrypoint_4(arg0, 1, (u32*)_gcnewoption_entrypoint_35, 0, func_808000B4_chmusicmenu(*(s32*)((u8*)arg0 + 0x30)));
        opt = (OptionState*)actor_getAdditionalMem(arg0, 1);
        _gcnewoption_entrypoint_40(opt, 0x41, 0x22, 0x20, 0.8f, 1.0f);
        n = ((Dh1MusicMenuEntryBytes*)D_808014F4_chmusicmenu)[*(u32*)((u8*)arg0 + 0x30)].unk4;
        _gcnewoption_entrypoint_8(opt, (n < 5) ? n : 5);
        _gcnewoption_entrypoint_9(opt, ((Dh1MusicMenuEntryBytes*)D_808014F4_chmusicmenu)[*(u32*)((u8*)arg0 + 0x30)].unk4);
        _gcnewoption_entrypoint_10(opt, 2);
        func_808000D0_chmusicmenu(arg0, opt);
        _gcnewoption_entrypoint_14(opt, 0, 1, 3, 4.0f);
        if (*(s32*)((u8*)arg0 + 0x1C) == *(s32*)((u8*)arg0 + 0x30) && *(s32*)((u8*)arg0 + 0x20) != -1) {
            *(s32*)((u8*)arg0 + 0x18) = *(s32*)((u8*)arg0 + 0x20);
        }
        _gcnewoption_entrypoint_11(opt);
        break;
    case 4:
        *(s32*)((u8*)arg0 + 0x20) = -1;
        *(s32*)((u8*)arg0 + 0x1C) = -1;
        break;
    case 3:
        func_800F82D4(character_getActiveIndex(), 0);
        func_80800714_chmusicmenu(arg0);
        *(s32*)((u8*)arg0 + 0x20) = -1;
        *(s32*)((u8*)arg0 + 0x1C) = -1;
        *(s32*)((u8*)arg0 + 0x30) = -1;
        break;
    case 5:
        _gccubesearch_entrypoint_12(sp34, 0x299, (f32*)((u8*)arg0 + 4));
        func_8008F8B0();
        func_8008F8D8(1);
        func_8008F904((void*)func_8010D5DC, *(s32*)arg0);
        func_8008F938(1);
        func_8008F990((s32)sp34, 400.0f);
        break;
    }
}
#endif

void func_80800CBC_chmusicmenu(Actor* arg0)
{
    s32 i;

    *(s32*)((u8*)arg0 + 0x30) = -1;
    *(u16*)((u8*)arg0 + 0x76) &= 0x7F;
    *(s32*)((u8*)arg0 + 0x18) = -1;
    i = 0;
    func_8010A828(arg0, 9);
    if (cheat_isActive(5)) {
        func_80800930_chmusicmenu(arg0, 4);
    } else if (flag_getValue(0x344)) {
        func_80800930_chmusicmenu(arg0, 6);
    } else {
        func_80800930_chmusicmenu(arg0, 7);
    }
    while (D_808012A0_chmusicmenu[i] != 0x9A) {
        i++;
    }
    flag_setValue(i + 0x53E, flag_getValue(0x43));
}

s32 func_8010C500(Actor*);
s32 func_80016B30(s32, s32);
s32 timer_reachedZero_dupe(f32*);
void func_80800000_chmusicmenu(Actor*);

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/musicmenu/func_80800DA4_chmusicmenu.s")
#else
// NONMATCHING: jtbl label in .rodata, li a2,0 vs move a2,zero
void func_80800DA4_chmusicmenu(Actor* arg0)
{
    switch (((u32)*(u16*)((u8*)arg0 + 0x72)) >> 10) {
    case 4:
        if (func_8010C500(arg0)) {
            if (!flag_getValue(0x3E1)) {
                func_80800930_chmusicmenu(arg0, 5);
                flag_setValueTrue(0x3E1);
            } else if (func_80016B30(0, 1)) {
                func_80800930_chmusicmenu(arg0, 5);
            }
        }
        break;
    case 2:
        if (arg0->unk64_19) {
            if (timer_reachedZero_dupe((f32*)((u8*)arg0 + 0x2C))) {
                func_80800560_chmusicmenu(arg0, ((u32)*(u16*)((u8*)arg0 + 0x76)) >> 7, 0);
                *(u8*)((u8*)arg0 + 0x65) &= 0xFFF7;
            }
        }
        /* fallthrough */
    case 1:
        if (((u32)*(u16*)((u8*)arg0 + 0x76)) >> 7) {
            if (func_800FCCD4(((u32)*(u16*)((u8*)arg0 + 0x76)) >> 7) && !arg0->unk64_19) {
                func_80800400_chmusicmenu(arg0);
            }
            if (timer_reachedZero_dupe((f32*)((u8*)arg0 + 0x58))) {
                func_80800000_chmusicmenu(arg0);
            }
        }
        _gcnewoption_entrypoint_0((OptionState*)actor_getAdditionalMem(arg0, 1));
        break;
    case 3:
        func_80800930_chmusicmenu(arg0, 4);
        break;
    case 5:
    case 6:
        break;
    case 7:
        if (func_8010C500(arg0)) {
            _subaddiedialog_entrypoint_11(*(Unk80132ED0**)arg0, 0x1048, 0xF, (f32*)((u8*)arg0 + 4), 0x6F);
            flag_setValueTrue(0x344);
            func_80800930_chmusicmenu(arg0, 6);
        }
        break;
    }
}
#endif

void func_80800F50_chmusicmenu(Actor* arg0)
{
    func_80800714_chmusicmenu(arg0);
    if (((u32)*(u16*)((u8*)arg0 + 0x72) >> 10) == 1 || ((u32)*(u16*)((u8*)arg0 + 0x72) >> 10) == 2) {
        _gcnewoption_entrypoint_6((OptionState*)arg0, 1);
    }
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/musicmenu/func_80800F98_chmusicmenu.s")
#else
// NONMATCHING: register numbers only (lhu/srl pair lands in v0/t7 vs t7/t8)
void func_80800F98_chmusicmenu(Actor* arg0, GraphicsBuffers* arg1)
{
    s32 state;
    OptionState* tmp;

    if (func_800EB854() == 0) {
        state = ((u32)*(u16*)((u8*)arg0 + 0x72) >> 10);
        if (state < 6) {
            func_800DF744(1, 0);
            func_800DF744(2, 1);
        } else {
            func_800DF744(1, 1);
            func_800DF744(2, 0);
        }
        func_80101870(arg0, arg1);
    } else {
        tmp = actor_getAdditionalMem(arg0, 1);
        if (tmp != NULL) {
            _gcnewoption_entrypoint_1(tmp, arg1);
        }
    }
}
#endif

void func_8080079C_chmusicmenu(Actor* arg0, void* arg1, s32 arg2, s32 arg3);
void func_80800930_chmusicmenu(Actor* arg0, s32 arg1);
void* func_80101080(void);

s32 func_80801040_chmusicmenu(Actor* arg0, s32 arg1, s32 arg2)
{
    switch (arg1) {
    case 0x20:
        func_8080079C_chmusicmenu(arg0, func_80101080(), ((s16*)&arg2)[0], ((s16*)&arg2)[1]);
        return 1;
    case 0x32:
        func_80800930_chmusicmenu(arg0, 1);
        return 1;
    default:
        return 0;
    }
}

extern ActorData D_8080157C_chmusicmenu;
ActorData* chmusicmenu_entrypoint_0()
{
    return &D_8080157C_chmusicmenu;
}
extern ActorData D_808015C4_chmusicmenu;
ActorData* chmusicmenu_entrypoint_1()
{
    return &D_808015C4_chmusicmenu;
}
#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/musicmenu/func_808010C4_chmusicmenu.s")
#else
// NONMATCHING: register numbers (s0/s1), doubled andi on arg2&1, last diff before the count==0 reorder was not rebuilt
s32 func_808010C4_chmusicmenu(Actor* arg0, s32 arg1, s32 arg2)
{
    s32 arr[14];
    s32 count;
    s32 i;
    s32 r;
    u8* b;

    switch (arg1) {
    case 0x95:
        if (!cheat_isActive(5) || !flag_getValue(0xC0) || _glcutDll_entrypoint_20()) {
            actor_mark_delete(arg0);
        } else {
            *(u8*)((u8*)arg0 + 0x65) &= 0xFFFE;
        }
        return 1;
    case 0x6E:
        b = (u8*)arg0 + 0x65;
        *b = (*b & 0xFFFE) | (arg2 & 1);
        if (arg2 & 1) {
            if (((u32)*(u16*)((u8*)arg0 + 0x76) >> 7) != 0x33) {
                count = 0;
                for (i = 0; i < 0xE; i++) {
                    if (flag_getValue(i + 1) == 0) {
                        arr[count] = i;
                        count++;
                    }
                }
                if (count == 0) {
                    for (i = 0; i < 0xE; i++) {
                        flag_setValueFalse(i + 1);
                    }
                    r = rand_iBounded(0, 0xE);
                } else {
                    r = arr[rand_iBounded(0, count)];
                }
                flag_setValueTrue(r + 1);
                func_80102424(arg0, r + 1);
            }
        }
        return 1;
    }
    return 0;
}
#endif

extern ActorData D_8080160C_chmusicmenu;
ActorData* chmusicmenu_entrypoint_2()
{
    return &D_8080160C_chmusicmenu;
}
