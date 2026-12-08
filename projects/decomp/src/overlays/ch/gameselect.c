/* the header declares _gczoombox_entrypoint_2 with one parameter; func_80806FAC passes two */
#define _gczoombox_entrypoint_2 _gczoombox_entrypoint_2_proto
#define _gcnewoption_entrypoint_10 _gcnewoption_entrypoint_10_hdr
#define _gcnewoption_entrypoint_41 _gcnewoption_entrypoint_41_hdr
#include "ch/gameselect.h"
#undef _gczoombox_entrypoint_2
#undef _gcnewoption_entrypoint_10
#undef _gcnewoption_entrypoint_41
void _gcnewoption_entrypoint_10(OptionState*, s32);
void _gcnewoption_entrypoint_41(OptionState*, s32);
s32 _gczoombox_entrypoint_2();

extern s32 D_8011A3F0;

extern ActorData D_80807FD8_chgameselect;
extern ActorData D_80808038_chgameselect;
extern ActorData D_808080C8_chgameselect;
extern ActorData D_80808298_chgameselect;
extern ActorData D_808082E0_chgameselect;
extern ActorData D_80808328_chgameselect;
extern ActorData D_808084B4_chgameselect;
extern ActorData D_80808504_chgameselect;
void func_808005D4_chgameselect(Actor*, s32);
void func_808006A0_chgameselect(Actor*, s32);
void func_8080086C_chgameselect(Actor*, s32);
void func_808020CC_chgameselect(Actor*, s32);
void func_80803D00_chgameselect(s32, s32);
s32 func_80803D60_chgameselect(s32);
void func_808065F4_chgameselect(Actor*);
void func_808065C0_chgameselect(Actor*);
void func_80805310_chgameselect(Actor*);
void func_80806AF4_chgameselect(s32, s32, s32);
s32 func_808068E8_chgameselect(void);
s32 func_80806A30_chgameselect(void);
s32 _gcfrontend_entrypoint_3(s32);
s32 _gcfrontend_entrypoint_4(s32);
s32 _gcfrontend_entrypoint_5(s32);
s32 _gcfrontend_entrypoint_14(s32);
s32 func_800AA274(s32);
void func_808032CC_chgameselect(Unk80132ED0*, s32, s32, s32);
void func_8080714C_chgameselect(Actor*, s32 (*)(s32), s32, s32, s32, s32, s32);
s32 func_800AA148(void);
s32 func_800AA180(s32);
s32 func_800AA16C(s32);
s32 func_800AA0C4(void);
extern s32 B_80808588_chgameselect[];
void func_80803E94_chgameselect(char*, s32, s32, s32, s32*);
extern s16 B_80808570_chgameselect[];
s32 _gcstatusDll_entrypoint_10(void);
s32 _gcstatusDll_entrypoint_16(s32);
s32 func_80806AA8_chgameselect(void);
void func_80802E38_chgameselect(Unk80132ED0*, s32, s32, s32);
extern f32 B_80808578_chgameselect;

/* prototypes for this unit */
void func_80806218_chgameselect(OptionState*, s32, s32, s32);
void _gcnewoption_entrypoint_24(OptionState*);
void _gczoomboxdata_entrypoint_0(s32);
void _gczoombox_entrypoint_16(s32);
void _gczoombox_entrypoint_18(s32);
s32 _gcstatusDll_entrypoint_15(void);
s32 _gcstatusDll_entrypoint_17(void);
s32 _gcstatusDll_entrypoint_18(void);
u8* _glsavegame_entrypoint_4(s32);
s32 func_800DB7C0(u8*);
s32 func_800D04A0(s32, s32);
s32 func_808037C0_chgameselect(s32);
extern u8 D_8080841C_chgameselect[];

/* ds3 unit: callees needed by this unit's functions */
void func_80803678_chgameselect(void);
void func_808036B8_chgameselect(void);
s32 func_80803DCC_chgameselect(s32);
void _subaddiefade_entrypoint_4(Actor*);
void _subaddiefade_entrypoint_5(Actor*);
void* func_80101080(void);
void func_808030EC_chgameselect(Actor*, void*, s32, s32);
void func_808034BC_chgameselect(Actor*, void*, s32, u32);
void func_80800AEC_chgameselect(Unk80132ED0*, void*, s32, s32);
s32 func_800AA240(void);
s32 func_800AA0D0(void);
s32 func_808066CC_chgameselect(void);
void func_80805474_chgameselect(s32, s32);

typedef struct {
    u8 pad0[0x24];
    f32 unk24;
} GameSelectTarget;

/* ds4 unit prototypes */
typedef struct {
    u8 pad0[0x28];
    s32 (*unk28)(Actor*, s32*);
    u8 pad2C[8];
} GameSelectStateEntry;
extern GameSelectStateEntry D_80807DD0_chgameselect[];
s32 _gczoombox_entrypoint_3(s32);
s32 _gcstatusDll_entrypoint_10(void);
void func_808062CC_chgameselect(s32, s32);
void func_80802BE8_chgameselect(Unk80132ED0*);
void func_80803604_chgameselect(s32, s32, s32, s32);
void func_8080401C_chgameselect(OptionState*, s32, s32);
s32 func_80807790_chgameselect(Actor*, s32);
void func_80806370_chgameselect(Actor*, s32);
void func_80803420_chgameselect(Actor*, s32);
void func_80803048_chgameselect(Actor*, s32);
void func_80805F30_chgameselect(s32, s32);
void func_80805FCC_chgameselect(s32, s32);
s32 func_80800CA0_chgameselect(Unk80132ED0*);
void func_8080145C_chgameselect(f32*, f32, f32*, f32*);
s32 _subaddieskeleton_entrypoint_1(Unk80132ED0*, s32, f32*);
f32 func_800FF060(f32, f32*, f32, f32, f32, f32);
s32 func_80103C94(Actor*);
void func_800B237C(s32, f32*, f32*);
void func_8080179C_chgameselect(Actor*);
extern s16 B_80808590_chgameselect[];
void _gczoombox_entrypoint_27(ZoomboxStruct*, s16*);
void func_800F16AC(f32*, f32*, f32*, f32);
void func_800E39D8(s32*, s32*);



typedef struct {
    f32 unk0;
    f32 unk4;
    f32 unk8;
    f32 unkC;
    f32 unk10;
    f32 unk14;
    f32 unk18;
    f32 unk1C;
}GameSelectActorData;

#define GAMESELECT_DATA(arg0) ((GameSelectActorData*)(arg0->actorData))

typedef struct
{
    u8 unk0[0xD0];
} GameSelectStruct;

typedef struct {

    void (*unk0)(void);
    u8 unk4[0x30];
}unkD_80807DFC_GAMESELECT;

extern unkD_80807DFC_GAMESELECT D_80807DFC_chgameselect[];
extern unkD_80807DFC_GAMESELECT D_80807E00_chgameselect[];
extern unkD_80807DFC_GAMESELECT D_80807DE4_chgameselect[];
extern unkD_80807DFC_GAMESELECT D_80807DE8_chgameselect[];

void func_80801658_chgameselect(s32, s32);
void func_808026C8_chgameselect(s32, s32);
s32 func_80800D3C_chgameselect(Unk80132ED0*);
void func_80801338_chgameselect(Actor*, s32);
void func_808013C8_chgameselect(Actor*, s32);
s32 func_808014F0_chgameselect(Actor*, u8*);
void func_808016E8_chgameselect();
void func_80803638_chgameselect();
void func_80800478_chgameselect(Actor*, s32);
void _gcstatusDll_entrypoint_4(s32);
void _gcstatusDll_entrypoint_6(s32, s32);
void _gcstatusDll_entrypoint_7(s32);
void _gcstatusDll_entrypoint_8(s32);
void _gcstatusDll_entrypoint_9(s32);
void func_80803940_chgameselect();
void func_80803988_chgameselect();
void func_80803B84_chgameselect();
void func_8080407C_chgameselect();
void func_808040DC_chgameselect();
void func_808036D8_chgameselect();
void func_80803C80_chgameselect();
void func_80803C60_chgameselect();
s32 func_80803E40_chgameselect();
void func_80802640_chgameselect(s32, s32, s32);
void func_80804C30_chgameselect(Actor*, s32);
void func_80804D30_chgameselect(Actor*, s32);
void func_808038EC_chgameselect(Actor*, s32, s32);
void func_80807A10_chgameselect(Actor*, s32, s32);
void _glglobalsettings_entrypoint_2();
void _glglobalsettings_entrypoint_4(s32);
void _glglobalsettings_entrypoint_8(s32);
void _gldbstring_entrypoint_2(s32);
void func_80802620_chgameselect(Actor*);

s32 _gcnewoption_entrypoint_18(OptionState*);
void _gcnewoption_entrypoint_22(OptionState*, s32);
s32 _gczoombox_entrypoint_5(s32, s32, s32, s32, s32);
void _gczoombox_entrypoint_19(s32);
extern u32 D_808083D8_chgameselect;
extern u32* func_80100074(Actor*, u32, u32);
void _gcfrontend_entrypoint_8();
void _gczoombox_entrypoint_32(s32);
void _gczoombox_entrypoint_8(s32, s32);
s32 _gcstatusDll_entrypoint_14(void);
s32 _gcstatusDll_entrypoint_19(void);
void func_8080218C_chgameselect(s32, s32);
void func_808015DC_chgameselect(s32, s32);
void func_80802AD4_chgameselect(s32, s32, s32, s32, s32);

typedef struct {
    s16 unk0;
    s16 unk2;
} GameSelectPair;

extern GameSelectPair D_80807DB0_chgameselect[];

typedef struct {
    u8 pad0[0x24];
    s32 unk24;
    s32 unk28;
    u8 pad2C[0x8];
    s32 unk34;
} GameSelectBoxData;

ActorData* chgameselect_entrypoint_0(void)
{
    return &D_80807FD8_chgameselect;
}

void func_8080000C_chgameselect(Actor* arg0) {
    s32 temp_s0;
    u32 var_s0;

    func_80016BDC(4);
    temp_s0 = func_800D395C();
    _gcfrontend_entrypoint_0();
    if (func_800AA0B8() != 0)
    {
        arg0->unk79_4 = 5;
        arg0->unk6C_0 = 5;
    }
    else if (temp_s0 != 0)
    {
        arg0->unk79_4 = 7;
        arg0->unk6C_0 = 7;
        func_800AA00C();
    }
    else
    {
        arg0->unk79_4 = 0;
        arg0->unk6C_0 = 1;
        func_800AA00C();
    }
    func_80803638_chgameselect();
    func_80108B04(arg0, 0x4ABU);
    var_s0 = 0;
    do {
        func_80108B04(arg0, var_s0);
        var_s0 += 1;
    } while (var_s0 != 8);
    func_80108B04(arg0, 0x4AAU);
    func_80108B04(arg0, 0x4A9U);
    func_80108B04(arg0, 0x4ACU);
    func_80108B04(arg0, 0x4B9U);
    arg0->actorData[7] = 0;
    arg0->unk58 = 0.1f;
    //I didn't want to mess with the actor data until I saw this happening multiple times
    *(f32**)&arg0->unk50 = (f32*)heap_alloc(0x100);
}

void func_8080015C_chgameselect(Actor* arg0)
{
    s32 sp1C;

    switch (arg0->unk70_10)
    {
    case 1:
        sp1C = func_80803E40_chgameselect();
        if (sp1C != 0)
        {
            if (_gcstatusDll_entrypoint_10() != sp1C)
            {
                _gcstatusDll_entrypoint_2(sp1C);
                return;
            }
        }
        return;
    case 9:
        if (timer_reachedZero(&arg0->unk58) != 0)
        {
            if (D_8011A3F0 != 0)
            {
                func_80803C80_chgameselect();
            }
            func_808016E8_chgameselect(arg0->actorData[4], arg0->unk79_4, arg0);
            func_80800478_chgameselect(arg0, arg0->unk6C_0);
        }
        break;
    }
}

s32 func_80800228_chgameselect(Actor* arg0, s32 arg1, s32 arg2)
{
    Actor* temp_v0;
    switch (arg1)
    {
    case EVENT_95_ACTOR_SPAWNED:
        func_80803D00_chgameselect(0, 0);
        break;

    case 0x3D:
    {
        if (arg2 >= 9)
        {
            temp_v0 = func_80108528(arg2, &B_80808578_chgameselect, 0, &arg0);
            temp_v0->unk79_4 = arg0->unk79_4;
            switch (arg2)
            {
            default:
                arg0->unk3C = temp_v0->unk0;
                break;
            case 0x4AB:
                arg0->actorData[4] = (u32)temp_v0->unk0;
                temp_v0->scale = arg0->scale;
                break;
            case 0x4AA:
                arg0->actorData[5] = (u32)temp_v0->unk0;
                break;
            case 0x4A9:
                arg0->actorData[3] = (u32)temp_v0->unk0;
                temp_v0->unk64_20 = 1;
                break;
            case 0x4AC:
                arg0->actorData[6] = (u32)temp_v0->unk0;
                break;
            case 0x1E8:
                arg0->actorData[7] = (u32)temp_v0->unk0;
                break;
            }
        }
        else
        {
            temp_v0 = func_80108528(0x4A8, &B_80808578_chgameselect, 0, &arg0);
            temp_v0->unk79_4 = arg2;
            func_808020CC_chgameselect(temp_v0, func_80803D60_chgameselect(arg2));
        }
        temp_v0->unk3C = arg0->unk0;
        break;
    }
    case 0xA:
        func_808005D4_chgameselect(arg0, arg2);
        break;
    case 0x7:
        func_808006A0_chgameselect(arg0, arg2);
        break;
    case 0x8:
        func_8080086C_chgameselect(arg0, arg2);
        break;
    case 0x23:
    {
        if ((arg0->unk70_10) == 5)
        {
            func_808065F4_chgameselect(arg0);
        }
        break;
    }
    default:
        return 0;
    }

    return 1;
}

void func_80800440_chgameselect(Actor* arg0) {
    s32 temp_a0;

    func_808036D8_chgameselect();
    temp_a0 = *(f32**)&arg0->unk50;
    if (temp_a0 != 0)
    {
        heap_free(temp_a0);
    }
}

typedef struct {
    void (*unk0)(Actor*, s32);
    u8 pad4[0x30];
} GameSelectEnterEntry;
extern GameSelectEnterEntry D_80807DD4_chgameselect[];
void func_80801714_chgameselect(Unk80132ED0*, s32);
void func_80802780_chgameselect(s32, s32);

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/gameselect/func_80800478_chgameselect.s")
#else
// NONMATCHING: registers; -1 constant loaded twice vs once
void func_80800478_chgameselect(Actor* arg0, s32 arg1)
{
    s32 ret;
    s32 (*fn)(Actor*);

    ret = -1;
    if (arg1 != arg0->unk70_10) {
        if (D_80807DD4_chgameselect[arg0->unk70_10].unk0 != NULL) {
            D_80807DD4_chgameselect[arg0->unk70_10].unk0(arg0, arg1);
        }
        func_80101FDC(arg0, arg1);
        arg0->actorData[0] = 0;
        arg0->actorData[1] = -1;
        arg0->actorData[2] = -1;
        fn = *(s32 (**)(Actor*))&D_80807DD0_chgameselect[arg0->unk70_10];
        if (fn != NULL) {
            ret = fn(arg0);
        }
        switch (arg0->unk70_10) {
        case 8:
            func_80802780_chgameselect(arg0->actorData[3], 0);
            func_8080218C_chgameselect(arg0->unk79_4, 1);
            func_80801658_chgameselect(arg0->actorData[4], 1);
            func_80801714_chgameselect((Unk80132ED0*)arg0->actorData[4], 0);
            break;
        case 1:
            ret = func_80803DCC_chgameselect(arg0->unk79_4);
            func_80803D00_chgameselect(0, 1);
            break;
        }
        if (ret != -1) {
            func_808026C8_chgameselect(arg0->actorData[5], ret);
        }
    }
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/gameselect/func_808005D4_chgameselect.s")
#else
// NONMATCHING: constant 1 in $at instead of $v1; state byte read into v0 instead of a0
void func_808005D4_chgameselect(Actor* arg0, s32 arg1)
{
    arg0->unk79_4 = arg1;
    switch (arg0->unk70_10) {
    case 1:
    case 9:
        switch (arg0->unk79_4) {
        case 0:
        case 1:
        case 2:
            func_80803678_chgameselect();
            break;
        default:
            func_808036B8_chgameselect();
            break;
        }
        func_80802640_chgameselect(arg0->actorData[5], D_80807DB0_chgameselect[arg0->unk79_4].unk0, 0);
        func_808026C8_chgameselect(arg0->actorData[5], func_80803DCC_chgameselect(arg0->unk79_4));
        break;
    }
}
#endif

typedef struct {
    s32 (*unk0)(Actor*, s32, s32*);
    u8 pad4[0x30];
} GameSelectExitEntry;
extern GameSelectExitEntry D_80807DD8_chgameselect[];
extern s16 D_80807DB2_chgameselect[];
s32 func_808036F8_chgameselect();
s32 func_80803718_chgameselect();

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/gameselect/func_808006A0_chgameselect.s")
#else
// NONMATCHING: temp register numbers only (t0..t4 shifted by one)
void func_808006A0_chgameselect(Actor* arg0, s32 arg1)
{
    s32 ret;
    s32 flag;

    ret = -1;
    flag = 0;
    if (D_80807DD8_chgameselect[arg0->unk70_10].unk0 != NULL) {
        flag = D_80807DD8_chgameselect[arg0->unk70_10].unk0(arg0, arg1, &ret);
    }
    if (arg0->unk70_10 == 1) {
        switch (arg1) {
        case 3:
            if (func_80803718_chgameselect() == 0) {
                ret = 5;
            } else if (func_808036F8_chgameselect(0) != 0
                    && func_808036F8_chgameselect(1) != 0
                    && func_808036F8_chgameselect(2) != 0) {
                ret = 7;
            }
            break;
        case 4:
            if (func_80803718_chgameselect() == 0) {
                ret = 4;
            }
            break;
        case 5:
            if (func_80803D60_chgameselect(arg1) == 0) {
                ret = 0;
            } else if (func_80803E40_chgameselect() < 2) {
                ret = 0x23;
            }
            break;
        case 7:
            if (func_80803D60_chgameselect(arg1) == 0) {
                ret = 0;
            }
            break;
        }
        if (ret != -1) {
            flag = 1;
        } else {
            func_80800478_chgameselect(arg0, D_80807DB2_chgameselect[arg0->unk79_4 * 2]);
        }
    }
    if (flag != 0) {
        func_80803C60_chgameselect();
    }
    if (ret != -1) {
        func_808026C8_chgameselect(arg0->actorData[5], ret);
    }
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/gameselect/func_8080086C_chgameselect.s")
#else
// NONMATCHING: jump table label/rodata position
void func_8080086C_chgameselect(Actor* arg0, s32 arg1)
{
    switch (arg0->unk70_10) {
    case 1:
        func_80803D00_chgameselect(0, 3);
        break;
    case 2:
    case 5:
    case 6:
    case 7:
    case 8:
    case 9:
        break;
    case 3:
    case 4:
    default:
        func_80800478_chgameselect(arg0, 1);
        break;
    }
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/gameselect/func_808008D0_chgameselect.s")
#else
// NONMATCHING: result kept in a1 instead of a3; arg0 spilled late
typedef struct {
    void (*unk0)(void);
    u8 pad[0x30];
} GameSelectTable1C;

extern GameSelectTable1C D_80807DE0_chgameselect[];

void func_808008D0_chgameselect(Actor* arg0)
{
    s32 (*fn)(void);
    s32 ret;

    ret = -1;
    fn = D_80807DE0_chgameselect[(u32)*(u16*)((u8*)arg0 + 0x72) >> 10].unk0;
    if (fn != NULL) {
        ret = fn();
    }
    if (ret != -1) {
        func_808026C8_chgameselect(arg0->actorData[5], ret);
    }
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/gameselect/func_80800944_chgameselect.s")
#else
// NONMATCHING: missing `move a3,a0` and the `sw a3,24(sp)` arg home store
void func_80800944_chgameselect(Actor* arg0)
{
    void (*temp_v0)(Actor*);

    temp_v0 = (void (*)(Actor*))D_80807DE4_chgameselect[arg0->unk70_10].unk0;
    if (temp_v0 != NULL)
    {
        temp_v0(arg0);
    }
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/gameselect/func_80800998_chgameselect.s")
#else
// NONMATCHING: missing `move a3,a0` and the `sw a3,24(sp)` arg home store
void func_80800998_chgameselect(Actor* arg0)
{
    void (*temp_v0)(Actor*);

    temp_v0 = (void (*)(Actor*))D_80807DE8_chgameselect[arg0->unk70_10].unk0;
    if (temp_v0 != NULL)
    {
        temp_v0(arg0);
    }
}
#endif

extern unkD_80807DFC_GAMESELECT D_80807DEC_chgameselect[];

void func_808009EC_chgameselect(Actor* arg0)
{
    void (*temp_v0)();

    temp_v0 = D_80807DEC_chgameselect[arg0->unk70_10].unk0;
    if (temp_v0 != NULL)
    {
        temp_v0();
    }
    else
    {
        func_80800478_chgameselect(arg0, 1);
    }
}

void func_80800A4C_chgameselect(Actor* arg0)
{
    void (*temp_v0)();

    temp_v0 = D_80807DFC_chgameselect[arg0->unk70_10].unk0;
    if (temp_v0 != NULL)
    {
        temp_v0();
    }
}

void func_80800A9C_chgameselect(Actor* arg0)
{
    void (*temp_v0)();

    temp_v0 = D_80807E00_chgameselect[arg0->unk70_10].unk0;
    if (temp_v0 != NULL)
    {
        temp_v0();
    }
}

typedef struct {
    void (*unk0)(Actor*, void*, s32);
    u8 unk4[0x30];
} GsEventHandler;

extern GsEventHandler D_80807DDC_chgameselect[];
extern GsEventHandler D_80807DF0_chgameselect[];
extern GsEventHandler D_80807DF4_chgameselect[];

void func_80800AEC_chgameselect(Unk80132ED0* arg0, void* arg1, s32 arg2, s32 arg3)
{
    Actor* actor;

    actor = func_80106790(arg0);
    switch (arg3) {
    case 0:
        D_80807DDC_chgameselect[actor->unk70_10].unk0(actor, arg1, arg2);
        break;
    case 3:
        func_80800998_chgameselect(actor);
        break;
    case 2:
        func_808009EC_chgameselect(actor);
        break;
    case 4:
        func_808008D0_chgameselect(actor);
        break;
    case 5:
        func_80800944_chgameselect(actor);
        break;
    case 6:
        func_80800A9C_chgameselect(actor);
        break;
    case 7:
        func_80800A4C_chgameselect(actor);
        break;
    case 1:
        break;
    case 0xFF:
        D_80807DF0_chgameselect[actor->unk70_10].unk0(actor, arg1, arg2);
        break;
    case 0xFE:
    case 0xFD:
    case 0xFC:
        D_80807DF4_chgameselect[actor->unk70_10].unk0(actor, arg1, arg2);
        break;
    }
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/gameselect/func_80800CA0_chgameselect.s")
#else
// NONMATCHING: actor pointer stays in $a2 instead of $v0 (same slots)
s32 func_80800CA0_chgameselect(Unk80132ED0* arg0)
{
    s32 ret;
    Actor* actor;

    ret = -1;
    actor = func_80106790(arg0);
    if (D_80807DD0_chgameselect[actor->unk70_10].unk28 != NULL) {
        D_80807DD0_chgameselect[actor->unk70_10].unk28(actor, &ret);
    }
    if (ret != -1) {
        func_808026C8_chgameselect(actor->actorData[5], ret);
    }
}
#endif

s32 func_80800D3C_chgameselect(Unk80132ED0* arg0)
{
    return ((u32)*(u16*)((u8*)func_80106790(arg0) + 0x72) >> 10) != 9;
}

ActorData* chgameselect_entrypoint_1()
{
    return &D_80808038_chgameselect;
}
void func_80800D74_chgameselect(Actor* arg0)
{
    u8* mem;

    mem = actor_getAdditionalMem(arg0, 0);
    ml_vec3f_clear(arg0->position);
    arg0->rotation[0] = 45.0f;
    arg0->rotation[2] = 45.0f;
    arg0->rotation[1] = 60.0f;
    func_808015DC_chgameselect(arg0->unk0, 0);
    arg0->unk64_20 = 0;
    *(f32*)((u8*)arg0 + 0x34) = 1.0f;
    ml_vec3f_assign_value((f32*)(mem + 0xC8), 0.0f, 0.0f, 1.0f);
    ml_vec3f_normalizeMagnitude((f32*)(mem + 0xC8));
    *(f32*)(mem + 0xD4) = 200.0f;
}

void func_80800E24_chgameselect(Actor* arg0)
{
    GameSelectStruct* sp34;
    f32 sp30;
    f32 sp2C;
    f32 sp28;


    sp34 = (GameSelectStruct*)actor_getAdditionalMem(arg0, 0U);
    sp30 = time_getDelta();
    if (func_80800D3C_chgameselect(arg0->unk3C) != 0)
    {
        if (arg0->unk58 >= 0.0f)
        {
            arg0->unk58 = arg0->unk58 - sp30;
        }
        if (!(arg0->unk64_19) && (arg0->unk58 <= 0.0f))
        {
            func_80016068(0U, &sp28);
            if (mlAbsF(sp28) > mlAbsF(sp2C))
            {
                sp2C = 0.0f;
            }
            else
            {
                sp28 = 0.0f;
            }
            if ((sp28 < -0.1f) && (((u8)arg0->unk79_4) & 3))
            {
                func_80801338_chgameselect(arg0, -1);
            }
            else if ((sp28 > 0.1f) && ((((u8)arg0->unk79_4) & 3) != 3))
            {
                func_80801338_chgameselect(arg0, 1);
            }
            if ((sp2C < -0.1f) && ((arg0->unk79_4 & 4) != 4))
            {
                func_808013C8_chgameselect(arg0, arg0->unk79_4 + 4);
            }
            else if (sp2C > 0.1f)
            {
                if (arg0->unk79_4 & 4)
                {
                    func_808013C8_chgameselect(arg0, arg0->unk79_4 - 4);
                }
            }
        }
        if (flag_getValue(FLAG2_64A_UNK) != 0)
        {
            if (func_80016B30(0U, 1U) == 1)
            {
                func_8010114C(arg0->unk3C, 8, arg0->unk79_4);
            }
            else if (func_80016B30(0U, 0U) == 1)
            {
                func_8010114C(arg0->unk3C, 7, arg0->unk79_4);
            }
        }
        if (((arg0->unk6C_0) == 1) && (arg0->unk7C_12))
        {
            if ((sp34->unk0[arg0->unk79_4 + 0xC0] != 0) && (func_808014F0_chgameselect(arg0, &sp34->unk0[arg0->unk79_4 * 0xC + 0x60])))
            {
                arg0->unk58 = 0.0f;
            }
        }
        if ((arg0->unk64_19) && !(arg0->unk64_20))
        {
            if (GAMESELECT_DATA(arg0)->unk1C > 0.0f)
            {
                GAMESELECT_DATA(arg0)->unk1C -= ((1 * time_getDelta()));
                if (GAMESELECT_DATA(arg0)->unk1C < 0.0f)
                {
                    GAMESELECT_DATA(arg0)->unk1C = 0;
                }
            }
        }
        else if (GAMESELECT_DATA(arg0)->unk1C < 1.0f)
        {
            GAMESELECT_DATA(arg0)->unk1C += ((1 * time_getDelta()));
            if (GAMESELECT_DATA(arg0)->unk1C > 1.0f)
            {
                GAMESELECT_DATA(arg0)->unk1C = 1.0f;
            }
        }
    }
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/gameselect/func_808011B4_chgameselect.s")
#else
// NONMATCHING: s1/s2 swapped, arg0 kept in $s5 instead of its home slot
s32 func_808011B4_chgameselect(Actor* arg0, s32 arg1, s32 arg2)
{
    u8* mem;
    u8* p;
    s32 i;

    switch (arg1) {
    case 0x23:
        mem = actor_getAdditionalMem(arg0, 0);
        p = mem;
        for (i = 0; i < 8; i++) {
            if (p[0xC0] != 0) {
                func_8080145C_chgameselect((f32*)(mem + 0xC8), *(f32*)(mem + 0xD4), (f32*)(mem + i * 0xC + 0x60), (f32*)(mem + i * 0xC));
            }
            p++;
        }
        arg0->unk6C_0 = 1;
        return 1;
    case 0x31:
        if (arg0->unk74_21) {
            mem = actor_getAdditionalMem(arg0, 0);
            func_80101038((f32*)(mem + arg2 * 0xC));
            mem[arg2 + 0xC0] = 1;
            func_8080145C_chgameselect((f32*)(mem + 0xC8), *(f32*)(mem + 0xD4), (f32*)(mem + arg2 * 0xC + 0x60), (f32*)(mem + arg2 * 0xC));
            return 1;
        }
        return 0;
    }
    return 0;
}
#endif

extern void _subaddiefade_entrypoint_8(Actor*, s32);
extern void func_80101870(Actor*, void*);

void func_808012E4_chgameselect(Actor* arg0, void* arg1)
{
    s32 temp;

    temp = (s32)(*(f32*)((u8*)arg0 + 0x34) * 255.0f);
    if (temp != 0) {
        _subaddiefade_entrypoint_8(arg0, temp);
        func_80101870(arg0, arg1);
    }
}

void func_80801338_chgameselect(Actor *arg0, s32 arg1)
{
    s32 pos;
    s32 col;

    pos = arg0->unk79_4 + arg1;
    col = arg0->unk79_4 & 3;
    if ((arg0->actorData[0] != 0) && ((pos + 1) == arg0->actorData[0])) {
        col = pos & 3;
        if (arg1 == 0) {
            arg1 = (pos == 0) ? 1 : -1;
        }
        pos += arg1;
    }
    if ((arg1 < 0) && (col != 0)) {
        func_808013C8_chgameselect(arg0, pos);
    } else if ((arg1 > 0) && (col != 3)) {
        func_808013C8_chgameselect(arg0, pos);
    }
}

void func_808013C8_chgameselect(Actor* arg0, s32 arg1)
{
    if (!arg0->unk64_20 || (arg1 < 3)) {
        arg0->unk79_4 = arg1;
        func_80101238(0xA, arg0->unk79_4);
        arg0->unk6C_0 = 1;
        func_80102424(arg0, 1);
        arg0->unk58 = 0.5f;
    }
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/gameselect/func_8080145C_chgameselect.s")
#else
// NONMATCHING: frame 8 bytes too big and $f10 vs $f2 in div.s
void func_8080145C_chgameselect(f32* arg0, f32 arg1, f32* arg2, f32* arg3)
{
    f32 dot;
    f32 sp1C[3];

    func_800E3980(sp1C);
    ml_vec3f_subtract(sp1C, arg3);
    dot = ml_vec3f_dot_product(sp1C, arg0);
    if (dot != 0.0f) {
        ml_vec3f_scaled_sum(arg2, arg3, sp1C, (arg1 - ml_vec3f_dot_product(arg3, arg0)) / dot);
    }
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/gameselect/func_808014F0_chgameselect.s")
#else
// NONMATCHING: frame 80 vs 72, stack offsets, rodata label, branch-likely scheduling at tail
s32 func_808014F0_chgameselect(Actor* arg0, u8* arg1)
{
    f32 sp3C[3];
    f32 sp30[3];
    f32 dist;
    s32 ret;
    GameSelectTarget* t;

    t = (GameSelectTarget*)arg0;
    _subaddieskeleton_entrypoint_1((Unk80132ED0*)arg0, 5, sp30);
    ml_getdiff_vec3f(sp3C, (f32*)arg1, sp30);
    dist = ml_vec3f_magnitude(sp3C);
    if (dist != 0.0f) {
        ml_vec3f_translate_scale(arg0->position, sp3C, func_800FF060(dist, &t->unk24, 4000.0f, -4000.0f, 3000.0f, time_getDelta()) / dist);
    }
    ret = 0;
    if ((dist == 0.0f) || (t->unk24 < 0.01f)) {
        ret = 1;
    }
    return ret;
}
#endif

void func_808015DC_chgameselect(s32 arg0, s32 arg1)
{
    Actor* actor;

    actor = func_80106790((Unk80132ED0*)arg0);
    switch (arg1) {
    case 1:
        _subaddiefade_entrypoint_12(actor, 0xFF, 0, 0);
        break;
    case 2:
        _subaddiefade_entrypoint_12(actor, 0, 0xFF, 0);
        break;
    default:
        _subaddiefade_entrypoint_12(actor, 0xFF, 0xFF, 0xFF);
        break;
    }
}

void func_80801658_chgameselect(s32 arg0, s32 arg1)
{
    Actor* temp_v0;

    temp_v0 = func_80106790((Unk80132ED0*)arg0);
    if (arg1 != 0) {
        temp_v0->unk64_19 = 1;
    } else {
        temp_v0->unk64_19 = 0;
    }
}

void func_808016A0_chgameselect(s32 arg0, s32 arg1)
{
    Actor* temp_v0;

    temp_v0 = func_80106790((Unk80132ED0*)arg0);
    if (arg1 != 0) {
        temp_v0->unk64_20 = 1;
    } else {
        temp_v0->unk64_20 = 0;
    }
}

void func_808016E8_chgameselect(arg0, arg1)
s32 arg0;
s32 arg1;
{
    func_808013C8_chgameselect(func_80106790((Unk80132ED0*)arg0), arg1);
}

void func_80801714_chgameselect(Unk80132ED0* arg0, s32 arg1)
{
    Actor* temp_v0;

    temp_v0 = func_80106790(arg0);
    func_80102424(temp_v0, 2);
    temp_v0->unk64_19 = 1;
    func_80803C80_chgameselect();
}

void func_80801758_chgameselect(s32 arg0, s32 arg1)
{
    Actor* temp_v0 = func_80106790((Unk80132ED0*)arg0);

    temp_v0->actorData[0] = arg1 + 1;
    func_80801338_chgameselect(temp_v0, 0);
}

ActorData* chgameselect_entrypoint_2()
{
    return &D_808080C8_chgameselect;
}
extern f32 D_80808288_chgameselect[];
extern f32 D_80808110_chgameselect[][11];
extern u16 D_80808270_chgameselect[];
extern u8 D_80808280_chgameselect[];

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/gameselect/func_8080179C_chgameselect.s")
#else
// NONMATCHING: rodata R_ labels; instruction scheduling in the last block
void func_8080179C_chgameselect(Actor* arg0)
{
    switch (arg0->unk79_4) {
    case 4:
        if (func_80101E4C(arg0, D_80808288_chgameselect)) {
            func_800C3F48((((u16)(rand_fBounded(0.7f, 0.8f) * 1023.0f)) << 21) + 0xFA4D5);
        }
        break;
    case 6:
        if (func_80101E14(arg0, 0.77f)) {
            func_800C3F48((((u16)(rand_fBounded(0.9f, 1.1f) * 1023.0f)) << 21) + 0xDACD5);
        }
        break;
    }
    if (func_80101E4C(arg0, D_80808110_chgameselect[arg0->unk79_4])) {
        func_800C3F48((((u16)(rand_fBounded(0.9f, 1.1f) * 1023.0f)) << 21)
                      + ((D_80808270_chgameselect[arg0->unk79_4] & 0x7FF)
                         + ((((D_80808280_chgameselect[arg0->unk79_4] * 1000) >> 5) & 0x3FF) << 11)));
    }
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/gameselect/func_80801AC4_chgameselect.s")
#else
// NONMATCHING: t0/t1 vs t1/t2 in the |= 0x10 and t2 vs t3 for the unk70_10 reads
void func_80801AC4_chgameselect(Actor* arg0)
{
    s32 model;
    f32 sp28[3];
    f32 sp24;

    if (!(arg0->unk64_20)) {
        model = func_80103C94(arg0);
        if (model != 0) {
            func_800B237C(model, sp28, &sp24);
            func_80101010(sp28);
            if (event_sendToActorsOfType(0x4AB, 0x31, (u32)(*(u8*)((u8*)arg0 + 0x79)) >> 4) != 0) {
                *(u8*)((u8*)arg0 + 0x65) |= 0x10;
            }
        }
    }
    if (_subaddiefade_entrypoint_0(arg0) < 100) {
        _subaddiefade_entrypoint_1(arg0, 100);
    }
    if ((arg0->unk70_10 != 2) && (arg0->unk70_10 != 3)) {
        if ((arg0->unk70_10 == 4) && func_80101DDC(arg0)) {
            func_80102424(arg0, 2);
        }
    }
    func_8080179C_chgameselect(arg0);
}
#endif

extern u16 D_808080A8_chgameselect[];
extern s16 D_808080AA_chgameselect[];
void func_8008C200(s16, void*, s32);
void func_80801D74_chgameselect(Actor*, s32);
void func_80802070_chgameselect(Actor*, s32);
s32 _gcfrontend_entrypoint_1(s32);
s32 _gcfrontend_entrypoint_2(void);

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/gameselect/func_80801BA8_chgameselect.s")
#else
// NONMATCHING: temp register numbers and one delay slot (move v0,zero vs nop)
s32 func_80801BA8_chgameselect(Actor* arg0, s32 arg1, s32 arg2)
{
    AnimCtrl* anim;
    void* sp20;

    switch (arg1) {
    case 0x95:
        func_801032B0(arg0, D_808080A8_chgameselect[arg0->unk79_4 * 2], 0);
        anim = func_80104248(arg0);
        func_8008B304(anim);
        sp20 = func_800B27E0((void*)func_801039E4(arg0->unk0));
        func_8008C200(arg0->unk0->unk10, sp20, func_8008AEDC(anim));
        func_80102424(arg0, 2);
        switch (arg0->unk79_4) {
        case 5:
            if (_gcfrontend_entrypoint_1(3) == 0) {
                _subaddiefade_entrypoint_1(arg0, 100);
            }
            break;
        case 7:
            if (_gcfrontend_entrypoint_2() == 0) {
                _subaddiefade_entrypoint_1(arg0, 100);
            }
            break;
        }
        return 1;
    case 0xA:
        func_80802070_chgameselect(arg0, (arg2 == arg0->unk79_4) ? 1 : 0);
        if (arg2 == arg0->unk79_4) {
            if (D_808080AA_chgameselect[arg2 * 2] >= 0) {
                func_80803D00_chgameselect(D_808080AA_chgameselect[arg2 * 2], 2);
            }
        }
        return 1;
    case 0x1F:
        func_80801D74_chgameselect(arg0, arg2);
        return 1;
    case 0x21:
        if (arg0->unk79_4 == ((s16*)&arg2)[0]) {
            func_808020CC_chgameselect(arg0, ((s16*)&arg2)[1]);
            return 1;
        }
        return 0;
    }
    return 0;
}
#endif

void func_80103D48(Actor*);
void func_80103D70(Actor*);
void func_800DF7C4(s32, s32);
void func_800DF7E8(u8);

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/gameselect/func_80801D74_chgameselect.s")
#else
// NONMATCHING: frame 88 vs 80 (stack slots), temp registers, lhu scheduling in the unk18 store
void func_80801D74_chgameselect(Actor* arg0, s32 arg1)
{
    AnimCtrl* anim;
    Unk80132ED0* sp50;
    void* sp4C;
    f32 sp40[3];
    f32 sp3C;
    s32 flags;
    s32 i;
    u8 temp;

    func_80103D48(arg0);
    anim = func_80104248(arg0);
    sp50 = arg0->unk0;
    if (anim != NULL) {
        if (!arg0->unk7C_12) {
            func_8008B304(anim);
        }
    }
    if (sp50->unk10 != 0) {
        sp4C = func_800B27E0((void*)arg1);
        if (anim != NULL && sp4C != NULL && !arg0->unk7C_12) {
            func_8008C200(sp50->unk10, sp4C, func_8008AEDC(anim));
        }
        func_800DF72C(func_800AE080(sp50->unk10));
    }
    if (_subaddiefade_entrypoint_0(arg0) < 0xFF) {
        func_800DF410(_subaddiefade_entrypoint_0(arg0));
    }
    func_800DF830(arg0->unk7A_14);
    func_800DF738(_subaddieskeleton_entrypoint_4(arg0));
    if (!arg0->unk7C_12) {
        func_800B237C(func_800B2840((void*)arg1), sp40, &sp3C);
        sp50->unk1E = sp40[0] * arg0->scale;
        *(s16*)((u8*)sp50 + 0x20) = sp40[1] * arg0->scale;
        *(s16*)((u8*)sp50 + 0x22) = sp40[2] * arg0->scale;
        *(u16*)((u8*)sp50 + 0x18) = (((u32)sp3C) << 5) | (*(u16*)((u8*)sp50 + 0x18) & 0x1F);
    }
    temp = func_800D731C(arg0->unk0->unk14);
    if (temp != 0) {
        func_800DF7E8(temp);
    }
    func_80103D70(arg0);
    arg0->unk7C_12 = 1;
    switch (arg0->unk79_4) {
    case 0:
    case 1:
    case 2:
        flags = 1;
        if (arg0->unk64_19) {
            flags = 2;
        }
        func_800DF744(arg0->unk79_4 + 1, flags);
        break;
    case 5:
        flags = 0;
        for (i = 0; i < 4; i++) {
            if (func_80016800(i)) {
                flags |= 1 << i;
            }
        }
        func_800DF7C4(3, flags);
        break;
    }
}
#endif

void func_80102424(Actor*, s32);

void func_80802070_chgameselect(Actor* arg0, s32 arg1)
{
    if (arg1) {
        if (arg0->unk70_10 != 3) {
            func_80102424(arg0, 3);
        }
    } else {
        if (arg0->unk70_10 == 3) {
            func_80102424(arg0, 4);
        }
    }
}

void func_808020CC_chgameselect(Actor* arg0, s32 arg1)
{
    if (arg1 == arg0->unk64_19) {
        return;
    }
    if (arg1 != 0) {
        if (arg0->unk79_4 != 0 && arg0->unk79_4 != 1 && arg0->unk79_4 != 2) {
            _subaddiefade_entrypoint_4(arg0);
        }
    } else {
        if (arg0->unk79_4 != 0 && arg0->unk79_4 != 1 && arg0->unk79_4 != 2) {
            _subaddiefade_entrypoint_5(arg0);
        }
    }
    arg0->unk64_19 = arg1;
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/gameselect/func_8080218C_chgameselect.s")
#else
// NONMATCHING: extra `sw a0,32(sp)` param home store; t8 vs t6 for the 1
void func_8080218C_chgameselect(s32 arg0, s32 arg1)
{
    GameSelectPair sp28;

    sp28.unk0 = (s16)arg0;
    if (arg1) {
        sp28.unk2 = 1;
    } else {
        sp28.unk2 = 0;
    }
    event_sendToActorsOfType(0x4A8, 0x21, *(s32*)&sp28);
}
#endif

ActorData* chgameselect_entrypoint_3()
{
    return &D_80808298_chgameselect;
}
ActorData* chgameselect_entrypoint_4()
{
    return &D_808082E0_chgameselect;
}
void func_808021E4_chgameselect(GameSelectBoxData* arg0)
{
    arg0->unk28 = _gczoombox_entrypoint_5(0xC8, 0xC, 2, 0, 0);
    _gczoombox_entrypoint_19(arg0->unk28);
    arg0->unk24 = (s32)heap_alloc(0x40);
    arg0->unk34 = (s32)heap_alloc(0x40);
}

extern s32 B_80808558_chgameselect[];
void _gczoombox_entrypoint_4(s32);
void _gczoombox_entrypoint_7(s32, s32, s32*);
void _gczoombox_entrypoint_9(s32);
void _gczoombox_entrypoint_11(s32);
void _gczoombox_entrypoint_10(s32);
void _gczoombox_entrypoint_12(s32);
void _gczoombox_entrypoint_15(s32);
void _gczoombox_entrypoint_17(s32);
void time_to_string(char*, s32);
s32 func_80803738_chgameselect(s32, s32*, s32*);

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/gameselect/func_80802248_chgameselect.s")
#else
// NONMATCHING: temp register numbers and the load of sp3C scheduled after the actorData[0] test
void func_80802248_chgameselect(Actor* arg0)
{
    s32 sp3C;
    s32 sp38;
    s32 sp34;
    s32 sp30;

    sp3C = 0;
    if (arg0->unk64_20) {
        if (arg0->unk79_4 == 0 || arg0->unk79_4 == 1 || arg0->unk79_4 == 2) {
            sp3C = arg0->unk79_4 + 1;
        }
    }
    if (arg0->actorData[0] != 0) {
        _gczoombox_entrypoint_18(arg0->actorData[4]);
        _gczoombox_entrypoint_16(arg0->actorData[4]);
        _gczoombox_entrypoint_9(arg0->actorData[4]);
        _gczoombox_entrypoint_11(arg0->actorData[4]);
    } else if (sp3C != 0) {
        if (sp3C != arg0->actorData[5]) {
            _gczoombox_entrypoint_18(arg0->actorData[4]);
            _gczoombox_entrypoint_16(arg0->actorData[4]);
            _gczoombox_entrypoint_9(arg0->actorData[4]);
            _gczoombox_entrypoint_11(arg0->actorData[4]);
            string_setNull((char*)arg0->actorData[3]);
            string_setNull((char*)arg0->actorData[7]);
            sp30 = arg0->unk79_4 + 1;
            if (func_80803738_chgameselect(arg0->unk79_4, &sp38, &sp34)) {
                func_80803E94_chgameselect((char*)arg0->actorData[3], 0x18F3, 1, 1, &sp30);
                time_to_string((char*)arg0->actorData[3], sp38);
                string_concatChar((char*)arg0->actorData[3], ',');
                sp30 = sp34;
                if (sp34 == 1) {
                    func_80803E94_chgameselect((char*)arg0->actorData[7], 0x18F3, 3, 1, &sp30);
                } else {
                    func_80803E94_chgameselect((char*)arg0->actorData[7], 0x18F3, 2, 1, &sp30);
                }
            } else {
                func_80803E94_chgameselect((char*)arg0->actorData[3], 0x18F3, 0, 1, &sp30);
            }
            _gczoombox_entrypoint_32(arg0->actorData[4]);
            if (*(u8*)arg0->actorData[7] != 0) {
                B_80808558_chgameselect[0] = arg0->actorData[3];
                B_80808558_chgameselect[1] = arg0->actorData[7];
                _gczoombox_entrypoint_7(arg0->actorData[4], 2, B_80808558_chgameselect);
            } else {
                _gczoombox_entrypoint_8(arg0->actorData[4], arg0->actorData[3]);
            }
        }
    } else {
        _gczoombox_entrypoint_15(arg0->actorData[4]);
        _gczoombox_entrypoint_17(arg0->actorData[4]);
        _gczoombox_entrypoint_12(arg0->actorData[4]);
        _gczoombox_entrypoint_10(arg0->actorData[4]);
    }
    arg0->actorData[5] = sp3C;
    _gczoombox_entrypoint_4(arg0->actorData[4]);
}
#endif

extern void func_80802620_chgameselect(Actor*);

void func_80802480_chgameselect(Actor* arg0)
{
    Actor* p;
    s32 temp;

    p = arg0;
    temp = p->actorData[3];
    if (temp != 0) {
        heap_free((void*)temp);
    }
    if (*(void**)((u8*)p + 0x34) != NULL) {
        heap_free(*(void**)((u8*)p + 0x34));
    }
    func_80802620_chgameselect(p);
}

typedef struct {
    u8 pad0[0x1C];
    s32 unk1C;
    u8 pad20[0x8];
    s32 unk28;
} GameSelectZoom;

s32 _gczoombox_entrypoint_5(s32, s32, s32, s32, s32);
void _gczoombox_entrypoint_9(s32);
void _gczoombox_entrypoint_11(s32);

void func_808024D4_chgameselect(GameSelectZoom* arg0)
{
    arg0->unk28 = _gczoombox_entrypoint_5(0x1C, 0xD, 2, 1, 0);
    _gczoombox_entrypoint_9(arg0->unk28);
    _gczoombox_entrypoint_11(arg0->unk28);
    arg0->unk1C = -1;
}

s32 _gczoombox_entrypoint_3(s32);
void _gczoombox_entrypoint_4(s32);

void func_80802530_chgameselect(Actor* arg0)
{
    s32 temp;

    _gczoombox_entrypoint_4((s32)arg0->actorData[4]);
    temp = _gczoombox_entrypoint_3((s32)arg0->actorData[4]);
    if (temp != arg0->actorData[2])
    {
        arg0->actorData[2] = temp;
        if (temp == 3)
        {
            func_80800CA0_chgameselect(arg0->unk3C);
        }
    }
}

void func_80802588_chgameselect(Actor* arg0)
{
    if (arg0->actorData[6] != 0) {
        _gldbstring_entrypoint_2(arg0->actorData[0]);
        arg0->actorData[6] = 0;
    }
    func_80802620_chgameselect(arg0);
}

void func_808025CC_chgameselect(Actor* arg0)
{
    _gczoombox_entrypoint_2(arg0->actorData[4]);
}

s32 func_808025EC_chgameselect(Actor* arg0, s32 arg1, s32 arg2)
{
    if (arg1 == 0xA) {
        arg0->unk79_4 = arg2;
    } else {
        return 0;
    }
    return 1;
}

void func_80802620_chgameselect(Actor* arg0)
{
    _gczoombox_entrypoint_0(arg0->actorData[4]);
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/gameselect/func_80802640_chgameselect.s")
#else
// NONMATCHING: arg home stores in the other order (a2 before a1) and one redundant re-store of a1 to its home slot
void func_80802640_chgameselect(s32 arg0, s32 arg1, s32 arg2)
{
    Actor* actor;

    actor = func_80106790((Unk80132ED0*)arg0);
    if (arg1 == actor->actorData[0]) {
        return;
    }
    if (actor->actorData[6] != 0) {
        _gldbstring_entrypoint_2(actor->actorData[0]);
        actor->actorData[6] = 0;
    }
    actor->actorData[0] = arg1;
    if (arg1) {
        actor->actorData[6] = (u32)_gldbstring_entrypoint_0((u32*)actor->actorData[6], arg1);
    }
    actor->actorData[1] = -1;
    _gczoombox_entrypoint_32(actor->actorData[4]);
}
#endif

typedef struct {
    u8 pad0[0x1C];
    s32 unk1C;
    s32 unk20;
    s32 unk24;
    s32 unk28;
    u8 pad2C[0x4];
    u32* unk30;
} GameSelectActorState;

void func_808026C8_chgameselect(s32 arg0, s32 arg1)
{
    Actor* actor;
    s32 temp;

    actor = func_80106790((Unk80132ED0*)arg0);
    if (((GameSelectActorState*)actor)->unk1C == arg1) {
        return;
    }
    ((GameSelectActorState*)actor)->unk1C = arg1;
    _gczoombox_entrypoint_32(((GameSelectActorState*)actor)->unk28);
    temp = _gldbstring_entrypoint_1(((GameSelectActorState*)actor)->unk30, *(s16*)((u8*)actor + 0x1E));
    _gczoombox_entrypoint_8(((GameSelectActorState*)actor)->unk28, temp);
    ((GameSelectActorState*)actor)->unk20 = -1;
}

void func_80802730_chgameselect(Unk80132ED0* arg0, s32 arg1)
{
    Actor* temp_v0;

    temp_v0 = func_80106790(arg0);
    temp_v0->actorData[1] = 0xFFFFFFFF;
    _gczoombox_entrypoint_32((s32)temp_v0->actorData[4]);
    _gczoombox_entrypoint_8((s32)temp_v0->actorData[4], arg1);
    temp_v0->actorData[2] = 0xFFFFFFFF;
}

void func_80802780_chgameselect(s32 arg0, s32 arg1)
{
    Actor* temp_v0;

    temp_v0 = func_80106790((Unk80132ED0*)arg0);
    if (arg1 != 0) {
        temp_v0->unk64_20 = 1;
    } else {
        temp_v0->unk64_20 = 0;
    }
}

ActorData* chgameselect_entrypoint_5()
{
    return &D_80808328_chgameselect;
}
void func_808027D4_chgameselect(s32 arg0) 
{
}
s32 _gcnewoption_entrypoint_45(OptionState*);
s32 _gcnewoption_entrypoint_48(OptionState*);
s32 func_80016B54(s32, s32);
void func_80803CE0_chgameselect(void);

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/gameselect/func_808027DC_chgameselect.s")
#else
// NONMATCHING: frame size 64 vs 48 only (unused stack space)
void func_808027DC_chgameselect(Actor* arg0)
{
    OptionState* mem;
    s8* sp28;
    s32 val;
    s32 i;

    mem = actor_getAdditionalMem(arg0, 0);
    if (mem != NULL) {
        if (arg0->unk64_20) {
            if (_gcnewoption_entrypoint_48(mem)) {
                func_80800AEC_chgameselect(arg0->unk3C, mem, -1, 0xFF);
            }
        }
        switch (arg0->unk70_10) {
        case 2:
            sp28 = actor_getAdditionalMem(arg0, 1);
            val = sp28[_gcnewoption_entrypoint_45(mem) * 6 + 3];
            if (val >= 0) {
                func_808026C8_chgameselect(func_80106790(arg0->unk3C)->actorData[3], val);
            }
            break;
        case 3:
            if (func_80015FA0(0) == 1) {
                for (i = 0; i < (s32)arg0->actorData[5]; i++) {
                    if (_gcnewoption_entrypoint_17(mem, i)) {
                        break;
                    }
                }
                if (i < (s32)arg0->actorData[5]) {
                    _gcnewoption_entrypoint_37(mem, 0);
                } else {
                    func_80803C60_chgameselect();
                }
            } else if (func_80016B54(0, 0) == 1) {
                for (i = 0; i < (s32)arg0->actorData[5]; i++) {
                    func_80803604_chgameselect((s32)mem, i, 0, 0);
                }
                func_80803CE0_chgameselect();
            }
            break;
        }
        _gcnewoption_entrypoint_0(mem);
    }
}
#endif

void func_80802994_chgameselect(Actor* arg0, GraphicsBuffers* arg1)
{
    void* temp_v0;

    if (actor_getAdditionalMem(arg0, 0) != 0) {
        temp_v0 = actor_getAdditionalMem(arg0, 0);
        _gcnewoption_entrypoint_1(temp_v0, arg1);
    }
}

void func_808029D8_chgameselect(Actor* arg0)
{
    if (actor_getAdditionalMem(arg0, 0) != 0)
    {
        _gcnewoption_entrypoint_6((OptionState*)arg0, 0);
    }
}

s32 func_80802A0C_chgameselect(Actor* arg0, s32 arg1, s32 arg2)
{
    if (arg1 == 0x20) {
        switch (arg0->unk70_10) {
        case 2:
            func_808030EC_chgameselect(arg0, func_80101080(), *(s16*)((u8*)&arg2), *(s16*)((u8*)&arg2 + 2));
            break;
        case 3:
            func_808034BC_chgameselect(arg0, func_80101080(), *(s16*)((u8*)&arg2), *(s16*)((u8*)&arg2 + 2));
            break;
        default:
            func_80800AEC_chgameselect(arg0->unk3C, func_80101080(), *(s16*)((u8*)&arg2), *(s16*)((u8*)&arg2 + 2));
            break;
        }
    } else {
        return 0;
    }
    return 1;
}

void func_80802AD4_chgameselect(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4)
{
    Actor* actor;
    OptionState* mem;
    s32 limit;

    actor = func_80106790((Unk80132ED0*)arg0);
    _gcnewoption_entrypoint_4(actor, 0, _gcnewoption_entrypoint_35, 0, arg1);
    mem = actor_getAdditionalMem(actor, 0);
    _gcnewoption_entrypoint_36(mem);
    limit = arg4;
    if (limit <= 0) {
        limit = 5;
    }
    _gcnewoption_entrypoint_8(mem, (arg2 < limit) ? arg2 : limit);
    _gcnewoption_entrypoint_9(mem, arg2);
    _gcnewoption_entrypoint_10(mem, arg3 ? 2 : 3);
    _gcnewoption_entrypoint_40(mem, 0x41, 0x22, 0x20, 0.8f, 1.0f);
    _gcnewoption_entrypoint_42(mem, 0.1f);
    _gcnewoption_entrypoint_11(mem);
    func_80101FDC(actor, 1);
}

void func_80802BE8_chgameselect(Unk80132ED0* arg0)
{
    func_808029D8_chgameselect(func_80106790(arg0));
}

s32 func_80802C10_chgameselect(Unk80132ED0* arg0)
{
    return _gcnewoption_entrypoint_38(actor_getAdditionalMem(func_80106790(arg0), 0), 1);
}

s32 func_80802C48_chgameselect(Unk80132ED0* arg0)
{
    return _gcnewoption_entrypoint_39(actor_getAdditionalMem(func_80106790(arg0), 0));
}

void func_80802C7C_chgameselect(Unk80132ED0* arg0)
{
    Actor* actor = func_80106790(arg0);

    actor->unk64_20 = 0;
    _gcnewoption_entrypoint_37(actor_getAdditionalMem(actor, 0), 1);
}

void func_80802CC0_chgameselect(Unk80132ED0* arg0)
{
    Actor* actor = func_80106790(arg0);

    actor->unk64_20 = 0;
    _gcnewoption_entrypoint_37(actor_getAdditionalMem(actor, 0), 0);
}

void func_80802D04_chgameselect(Unk80132ED0* arg0, s32 arg1)
{
    Actor* actor = func_80106790(arg0);

    actor->unk64_20 = arg1;
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/gameselect/func_80802D40_chgameselect.s")
#else
// NONMATCHING: arg1 reloaded after the spill instead of before
void func_80802D40_chgameselect(Unk80132ED0* arg0, s32 arg1, s32 arg2)
{
    Actor* actor;
    Actor* temp_v0;

    actor = func_80106790(arg0);
    actor->actorData[5] = 0;
    actor->actorData[4] = arg1;
    temp_v0 = func_80106790((Unk80132ED0*)actor->unk3C);
    func_80802640_chgameselect(temp_v0->actorData[3], arg2, 0);
    func_80100074(actor, 1, actor->actorData[4] * 6);
    func_80101FDC(actor, 2);
}
#endif

typedef struct {
    u8 unk0;
    u8 unk1;
    s8 unk2;
    u8 unk3;
    s16 unk4;
} GameSelectEntry6;

void func_80802DB4_chgameselect(Unk80132ED0* arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5)
{
    Actor* actor;
    GameSelectEntry6* p;

    actor = func_80106790(arg0);
    p = &((GameSelectEntry6*)actor_getAdditionalMem(actor, 1))[actor->actorData[5]];
    p->unk0 = arg1;
    p->unk1 = arg2;
    p->unk2 = arg3;
    p->unk3 = arg4;
    p->unk4 = arg5;
    actor->actorData[5]++;
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/gameselect/func_80802E38_chgameselect.s")
#else
// NONMATCHING: bgtz/b not branch-likely, move order, float in .rodata+136
void func_80802E38_chgameselect(Unk80132ED0* arg0, s32 arg1, s32 arg2, s32 arg3)
{
    Actor* actor;
    OptionState* mem;
    u8* p;
    s32 n;
    s32 i;

    actor = func_80106790(arg0);
    _gcnewoption_entrypoint_4(actor, 0, _gcnewoption_entrypoint_35, 0, arg1);
    mem = actor_getAdditionalMem(actor, 0);
    _gcnewoption_entrypoint_36(mem);
    if (arg3 <= 0) {
        arg3 = 5;
    }
    n = actor->actorData[5];
    if (n < arg3) {
        arg3 = n;
    }
    _gcnewoption_entrypoint_8(mem, arg3);
    _gcnewoption_entrypoint_9(mem, actor->actorData[5]);
    _gcnewoption_entrypoint_10(mem, 0);
    actor->actorData[6] = arg2;
    p = actor_getAdditionalMem(actor, 1);
    for (i = 0; i < (s32)actor->actorData[5]; i++) {
        _gcnewoption_entrypoint_31(mem, i, *(s16*)(p + 4));
        p += 6;
    }
    _gcnewoption_entrypoint_40(mem, 0x41, 0x22, 0x20, 0.8f, 1.0f);
    _gcnewoption_entrypoint_42(mem, 0.1f);
    _gcnewoption_entrypoint_11(mem);
}
#endif

s32 func_80802F8C_chgameselect(Unk80132ED0* arg0)
{
    Actor* actor;
    s32 temp;

    actor = func_80106790((Unk80132ED0*)arg0);
    temp = _gcnewoption_entrypoint_37(actor_getAdditionalMem(actor, 0), 1);
    if (temp != 0)
    {
        actor->unk64_20 = 0;
    }
    return temp;
}

void func_80802FE4_chgameselect(Actor* arg0)
{
    func_80100074(arg0, 1, 0);
    arg0->actorData[5] = 0;
    arg0->actorData[4] = 0;
    arg0->unk64_20 = 0;
    _gcnewoption_entrypoint_6((OptionState*)arg0, 0);
    func_80802640_chgameselect(func_80106790(arg0->unk3C)->actorData[3], 0, 0);
}

void func_80803048_chgameselect(Actor* arg0, s32 arg1)
{
    s32 i;
    GameSelectEntry6* p;

    p = actor_getAdditionalMem(arg0, 1);
    for (i = 0; i < (s32)arg0->actorData[5]; i++) {
        _gcnewoption_entrypoint_12(arg1, i, p->unk1);
        if (p->unk2 >= 0) {
            func_8080401C_chgameselect(arg1, i, 0);
        }
        p++;
    }
    _gcnewoption_entrypoint_41(arg1, arg0->actorData[6]);
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/gameselect/func_808030EC_chgameselect.s")
#else
// NONMATCHING: arg spills/register choice differ (a1 spilled vs a3), entry passed as lh not lw
void func_808030EC_chgameselect(Actor* arg0, void* arg1, s32 arg2, s32 arg3)
{
    Unk80132ED0* temp;
    void* mem;
    s32 entry;

    switch (arg3)
    {
    case 0:
        func_80803048_chgameselect(arg0, arg1);
        break;
    case 3:
        if (_gcnewoption_entrypoint_19((OptionState*)arg1, arg2) != 0)
        {
            func_80803C60_chgameselect();
            temp = func_80106790(arg0->unk3C);
            mem = actor_getAdditionalMem(arg0, 1);
            func_808026C8_chgameselect(temp->unk2C, ((GameSelectEntry6*)mem)[arg2].unk2);
            break;
        }
        /* fallthrough */
    case 2:
        mem = actor_getAdditionalMem(arg0, 1);
        entry = ((GameSelectEntry6*)mem)[arg2].unk0;
        func_80802FE4_chgameselect(arg0);
        func_80800AEC_chgameselect(arg0->unk3C, NULL, entry, arg3);
        break;
    }
}
#endif

extern u32* func_80100074(Actor*, u32, u32);
extern void func_80101FDC(Actor*, u32);

void func_808031F4_chgameselect(Unk80132ED0* arg0, s32 arg1)
{
    Actor* temp_v0;
    s32 temp;

    temp_v0 = func_80106790(arg0);
    temp = arg1;
    temp_v0->actorData[5] = 0;
    temp_v0->actorData[4] = temp;
    func_80100074(temp_v0, 1, temp * 6);
    func_80101FDC(temp_v0, 3);
}

void func_80803248_chgameselect(arg0, arg1, arg2, arg3, arg4)
Unk80132ED0* arg0;
s32 arg1;
s32 arg2;
s32 arg3;
s32 arg4;
{
    Actor* actor;
    GameSelectEntry6* p;

    actor = func_80106790(arg0);
    p = &((GameSelectEntry6*)actor_getAdditionalMem(actor, 1))[actor->actorData[5]];
    p->unk0 = arg1;
    p->unk1 = arg2;
    p->unk2 = -1;
    p->unk3 = arg3;
    p->unk4 = arg4;
    actor->actorData[5]++;
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/gameselect/func_808032CC_chgameselect.s")
#else
// NONMATCHING: move s0,zero one instruction later; float in .rodata+140
void func_808032CC_chgameselect(Unk80132ED0* arg0, s32 arg1, s32 arg2, s32 arg3)
{
    Actor* actor;
    OptionState* mem;
    u8* p;
    s32 n;
    s32 i;

    actor = func_80106790(arg0);
    _gcnewoption_entrypoint_4(actor, 0, _gcnewoption_entrypoint_35, 0, arg1);
    mem = actor_getAdditionalMem(actor, 0);
    _gcnewoption_entrypoint_36(mem);
    if (arg3 <= 0) {
        arg3 = 5;
    }
    n = actor->actorData[5];
    _gcnewoption_entrypoint_8(mem, (n < arg3) ? n : arg3);
    _gcnewoption_entrypoint_9(mem, actor->actorData[5]);
    _gcnewoption_entrypoint_10(mem, 2);
    actor->actorData[6] = arg2;
    p = actor_getAdditionalMem(actor, 1);
    for (i = 0; i < (s32)actor->actorData[5]; i++) {
        _gcnewoption_entrypoint_31(mem, i, *(s16*)(p + 4));
        p += 6;
    }
    _gcnewoption_entrypoint_40(mem, 0x41, 0x22, 0x20, 0.8f, 1.0f);
    _gcnewoption_entrypoint_42(mem, 0.1f);
    _gcnewoption_entrypoint_11(mem);
}
#endif

void func_80803420_chgameselect(Actor* arg0, s32 arg1)
{
    s32 i;
    GameSelectEntry6* p;

    p = actor_getAdditionalMem(arg0, 1);
    for (i = 0; i < (s32)arg0->actorData[5]; i++) {
        _gcnewoption_entrypoint_12(arg1, i, p->unk1);
        func_80803604_chgameselect(arg1, i, *(s8*)((u8*)p + 3), 0);
        p++;
    }
    _gcnewoption_entrypoint_41(arg1, arg0->actorData[6]);
}

s32 _gcnewoption_entrypoint_20(OptionState*, s32);

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/gameselect/func_808034BC_chgameselect.s")
#else
// NONMATCHING: mem pointer spilled to stack in original (frame 0x30 vs 0x28), jump table label
void func_808034BC_chgameselect(Actor* arg0, void* arg1, s32 arg2, u32 arg3)
{
    s32 i;
    s32 sel;
    GameSelectEntry6* p;

    switch (arg3) {
    case 0:
        func_80803420_chgameselect(arg0, (s32)arg1);
        break;
    case 4:
        func_80803604_chgameselect((s32)arg1, arg2, _gcnewoption_entrypoint_20((OptionState*)arg1, arg2), 1);
        break;
    case 5:
        _gcnewoption_entrypoint_37((OptionState*)arg1, 1);
        break;
    case 2:
    case 3:
        p = actor_getAdditionalMem(arg0, 1);
        func_80800AEC_chgameselect(arg0->unk3C, arg1, -1, 0xFC);
        for (i = 0; i < (s32)arg0->actorData[5]; i++) {
            if (_gcnewoption_entrypoint_17(arg1, i)) {
                sel = 0xFE;
            } else {
                sel = 0xFD;
            }
            func_80800AEC_chgameselect(arg0->unk3C, arg1, p->unk0, sel);
            p++;
        }
        func_80802FE4_chgameselect(arg0);
        func_80800AEC_chgameselect(arg0->unk3C, 0, -1, arg3);
        break;
    default:
        break;
    }
}
#endif

void func_80803604_chgameselect(s32 arg0, s32 arg1, s32 arg2, s32 arg3)
{
    if (arg2 != 0)
    {
        func_8080407C_chgameselect(arg0, arg1, arg3);
    }
    else
    {
        func_808040DC_chgameselect(arg0, arg1, arg3);
    }
}

void func_80803638_chgameselect()
{
    _glsavegame_entrypoint_0();
}

void func_80803658_chgameselect()
{
    _glsavegame_entrypoint_9();
}

void func_80803678_chgameselect()
{
    func_800D37C0();
}

void func_80803698_chgameselect()
{
    _glsavegame_entrypoint_10();
}

void func_808036B8_chgameselect()
{
    func_800D37D4();
}

void func_808036D8_chgameselect()
{
    _glsavegame_entrypoint_1();
}

s32 func_808036F8_chgameselect()
{
    return _glsavegame_entrypoint_2();
}

s32 func_80803718_chgameselect()
{
    return _glsavegame_entrypoint_3();
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/gameselect/func_80803738_chgameselect.s")
#else
// NONMATCHING: the final 1 is built with `li v0,1` in the delay slot; original sets `li v1,1` early and does `move v0,v1`
s32 func_80803738_chgameselect(s32 arg0, s32* arg1, s32* arg2)
{
    u8* temp;

    if (func_808036F8_chgameselect()) {
        temp = _glsavegame_entrypoint_4(arg0);
        *arg1 = func_800DB7C0(temp);
        *arg2 = func_800D04A0((s32)temp, 1);
        if (*arg1 < 0) {
            return 0;
        } else {
            return 1;
        }
    }
    return 0;
}
#endif

s32 func_808037C0_chgameselect(s32 arg0)
{
    u8* save;
    s32 a;
    s32 b;
    s32 c;
    s32 ret;

    if (func_808036F8_chgameselect()) {
        save = _glsavegame_entrypoint_4(arg0);
        a = func_800DAC78(save, 0x441);
        b = func_800D046C((s32)save, 0x5A, 1);
        c = func_800DAC78(save, 0x360);
        if (a == 0 && b != 0 && c == 0) {
            return 0xA4;
        }
        if (a != 0 && c != 0) {
            return 0xA5;
        }
        if (func_800DB83C(save, 0x1A) > 0) {
            ret = 0xA3;
        } else {
            ret = 0xA2;
        }
        return ret;
    }
    return 0xA1;
}

void func_80803888_chgameselect(Actor* arg0, s32 arg1, s32 arg2)
{
    func_80016BDC((arg2 != 0) ? 2 : 1);
    func_800C9E20(1.5f, (u32*)&_gcfrontend_entrypoint_8, arg1, arg2);
    func_80800478_chgameselect(arg0, 8);
}

void func_800C9E20(f32 timerLength, u32* callback, u32 callbackArg0, u32 callbackArg1);
void _gcfrontend_entrypoint_7();

void func_808038EC_chgameselect(Actor* arg0, s32 arg1, s32 arg2)
{
    func_80016BDC(1);
    func_800C9E20(1.5f, (u32*)&_gcfrontend_entrypoint_7, arg1, arg2);
    func_80800478_chgameselect(arg0, 8);
}

void func_80803940_chgameselect(void)
{
    _gcstatusDll_entrypoint_6(0, 0);
    _gcstatusDll_entrypoint_6(1, 1);
    _gcstatusDll_entrypoint_6(2, 2);
    _gcstatusDll_entrypoint_6(3, 3);
}

void func_80803988_chgameselect(void)
{
    _gcstatusDll_entrypoint_3(0, 1);
    _gcstatusDll_entrypoint_3(1, 1);
    _gcstatusDll_entrypoint_3(2, 1);
    _gcstatusDll_entrypoint_3(3, 1);
}

void func_808039D0_chgameselect(void)
{
    _gcstatusDll_entrypoint_4(2);
    _gcstatusDll_entrypoint_8(0);
    _gcstatusDll_entrypoint_7(2);
    _gcstatusDll_entrypoint_9(2);
    func_80803940_chgameselect();
    func_80803988_chgameselect();
}

void func_80803A18_chgameselect(void)
{
    _gcstatusDll_entrypoint_4(6);
    _gcstatusDll_entrypoint_8(0xA);
    _gcstatusDll_entrypoint_7(2);
    func_80803940_chgameselect();
    func_80803988_chgameselect();
}

void func_80803A58_chgameselect(void)
{
    _gcstatusDll_entrypoint_4(6);
    func_80803940_chgameselect();
    func_80803988_chgameselect();
}

void func_80803A88_chgameselect(void)
{
    _gcstatusDll_entrypoint_8(0);
    _gcstatusDll_entrypoint_7(3);
}

void func_80803AB0_chgameselect(void)
{
    s32 i;

    switch (_gcstatusDll_entrypoint_14()) {
    case 4:
        break;
    case 5:
        for (i = 0; i < 4; i++) {
            _gcstatusDll_entrypoint_6(i, (_gcstatusDll_entrypoint_15() == i) ? 5 : 4);
        }
        break;
    case 6:
        return;
    default:
        func_80803940_chgameselect();
        break;
    }
}

void func_800AA1A0(void);

void func_80803B3C_chgameselect(Actor* arg0)
{
    func_80016BDC(_gcstatusDll_entrypoint_10());
    func_800C9DAC(1.5f, (u32*)func_800AA1A0);
    func_80800478_chgameselect(arg0, 8);
}

typedef struct {
    s32 id;
    void (*fn)(void);
} ChGameSelectEntry;

extern ChGameSelectEntry D_80808370_chgameselect[];
s32 func_800AA120(void);

void func_80803B84_chgameselect(arg0)
Actor* arg0;
{
    s32 ret;
    s32 i;

    ret = func_800AA120();
    for (i = 0; i < 6; i++) {
        if (D_80808370_chgameselect[i].id == ret) {
            D_80808370_chgameselect[i].fn();
            break;
        }
    }
    func_80803B3C_chgameselect(arg0);
}

extern ChGameSelectEntry D_808083A0_chgameselect[];
void func_80803B3C_chgameselect(Actor*);
void func_800AA054(s32);
void func_800AA074(void);

void func_80803BE8_chgameselect(Actor* arg0)
{
    s32 ret;
    s32 i;

    func_800AA074();
    func_800AA054(arg0->unk54s);
    ret = func_800AA120();
    for (i = 0; i < 5; i++) {
        if (D_808083A0_chgameselect[i].id == ret) {
            D_808083A0_chgameselect[i].fn();
            break;
        }
    }
    func_80803B3C_chgameselect(arg0);
}

void func_80803C60_chgameselect()
{
    func_800FC660(0xF);
}

void func_80803C80_chgameselect()
{
    func_800FC660(0xE);
}

void func_80803CA0_chgameselect()
{
    func_800FC660(0x10);
}

void func_80803CC0_chgameselect()
{
    func_800FC660(0x96);
}

void func_80803CE0_chgameselect()
{
    func_800FC660(0x97);
}

s32 func_800A5800(s32);
void _cadbfunc_entrypoint_0(s32*);
void _cadbfunc_entrypoint_2(s32*);
void func_800E39D8(s32*, s32*);

void func_80803D00_chgameselect(s32 arg0, s32 arg1)
{
    GameSelectPair pair;
    s32 sp28[3];
    s32 sp1C[3];

    pair.unk0 = arg1;
    pair.unk2 = arg0;
    if (event_sendToActorsOfType(0x4B9, 0x21, *(s32*)&pair) != 0) {
        return;
    }
    func_800A5800(arg0);
    _cadbfunc_entrypoint_0(sp28);
    _cadbfunc_entrypoint_2(sp1C);
    func_800E39D8(sp28, sp1C);
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/gameselect/func_80803D60_chgameselect.s")
#else
// NONMATCHING: jump table label/rodata position
s32 func_80803D60_chgameselect(s32 arg0)
{
    switch (arg0) {
    case 0:
    case 1:
    case 2:
        return func_808036F8_chgameselect();
    case 5:
        return _gcfrontend_entrypoint_1(3);
    case 7:
        return _gcfrontend_entrypoint_2();
    case 3:
    case 4:
    case 6:
    default:
        return 1;
    }
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/gameselect/func_80803DCC_chgameselect.s")
#else
// NONMATCHING: result comes back in v1 with an extra move v0,v1
s32 _gcfrontend_entrypoint_1(s32);
s32 _gcfrontend_entrypoint_2(void);

s32 func_80803DCC_chgameselect(s32 arg0)
{
    s32 ret;

    switch (arg0) {
    case 5:
        if (_gcfrontend_entrypoint_1(3) != 0) {
            return 1;
        }
        ret = 0;
        return ret;
    case 7:
        if (_gcfrontend_entrypoint_2() != 0) {
            return 1;
        }
        ret = 0;
        return ret;
    }
    return 0;
}
#endif

s32 func_80803E40_chgameselect(void)
{
    s32 i;

    for (i = 0; i < 4; i++)
    {
        if (!func_80016800(i))
        {
            return i;
        }
    }
    return i;
}

void func_80803E94_chgameselect(char* arg0, s32 arg1, s32 arg2, s32 arg3, s32* arg4)
{
    u8* text;
    char* dst;
    s32 i;

    text = (u8*)_gldbstring_entrypoint_1(_gldbstring_entrypoint_0(0, arg1), (s16)arg2);
    dst = arg0;
    i = 0;
    while (*text != 0) {
        *dst = 0;
        if (*text == '~') {
            string_IToA(arg0, arg4[i++]);
            dst = arg0;
            while (*dst != 0) {
                dst++;
            }
        } else {
            *dst = *text;
            dst++;
        }
        text++;
    }
    *dst = 0;
    _gldbstring_entrypoint_2(arg1);
}

void func_80803F90_chgameselect(char* arg0, s32 arg1, GameSelectPair* arg2)
{
    s32 i;
    u32* text;

    string_setNull(arg0);
    for (i = 0; i < arg1; i++) {
        text = _gldbstring_entrypoint_0(0, arg2[i].unk0);
        if (text != 0) {
            string_concat(arg0, _gldbstring_entrypoint_1(text, arg2[i].unk2));
        }
        _gldbstring_entrypoint_2(arg2[i].unk0);
    }
}

extern u32 D_808083C8_chgameselect;

void func_8080401C_chgameselect(OptionState* arg0, s32 arg1, s32 arg2)
{
    if (_gcnewoption_entrypoint_19(arg0, arg1) != 0) {
        return;
    }
    _gcnewoption_entrypoint_23(arg0, arg1);
    _gcnewoption_entrypoint_13(arg0, arg1, &D_808083C8_chgameselect);
    if (arg2 != 0) {
        func_80803CE0_chgameselect();
    }
}

extern u32 D_808083D0_chgameselect;

void func_8080407C_chgameselect(OptionState* arg0, s32 arg1, s32 arg2)
{
    if (_gcnewoption_entrypoint_17(arg0) != 0) {
        return;
    }
    _gcnewoption_entrypoint_21(arg0, arg1);
    _gcnewoption_entrypoint_13(arg0, arg1, &D_808083D0_chgameselect);
    if (arg2 != 0) {
        func_80803CC0_chgameselect();
    }
}

void func_808040DC_chgameselect(OptionState* arg0, s32 arg1, s32 arg2)
{
    if (_gcnewoption_entrypoint_18(arg0) != 0) {
        return;
    }
    _gcnewoption_entrypoint_22(arg0, arg1);
    _gcnewoption_entrypoint_13(arg0, arg1, &D_808083D8_chgameselect);
    if (arg2 != 0) {
        func_80803CE0_chgameselect();
    }
}

s32 func_8080413C_chgameselect(Actor* arg0)
{
    func_8080218C_chgameselect(arg0->unk79_4, 1);
    func_80801658_chgameselect(arg0->actorData[4], 1);
    func_80803D00_chgameselect(arg0->unk79_4 + 8, 1);
    flag_setValue(FLAG5_D69_UNK, func_80803718_chgameselect());
    func_80803888_chgameselect(arg0, func_808037C0_chgameselect(arg0->unk79_4), 0);
    return -1;
}

s32 func_808041C8_chgameselect(Actor* arg0)
{
    func_808015DC_chgameselect(arg0->actorData[4], 2);
    func_808016A0_chgameselect(arg0->actorData[4], 1);
    func_808016E8_chgameselect(arg0->actorData[4], 0);
    func_80803D00_chgameselect(1, 1);
    return 1;
}

void func_80804220_chgameselect(Actor* arg0)
{
    func_8080218C_chgameselect(arg0->actorData[1], func_80803D60_chgameselect(arg0->actorData[1]));
    func_8080218C_chgameselect(arg0->actorData[2], func_80803D60_chgameselect(arg0->actorData[2]));
    func_80801758_chgameselect(arg0->actorData[4], -1);
    func_80801658_chgameselect(arg0->actorData[4], 0);
    func_808015DC_chgameselect(arg0->actorData[4], 0);
    func_808016A0_chgameselect(arg0->actorData[4], 0);
    func_808016E8_chgameselect(arg0->actorData[4], 3);
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/gameselect/func_808042A8_chgameselect.s")
#else
// NONMATCHING: arg0 kept in a3 and spilled around calls in the original; mine uses s0 (frame 32 vs 40)
s32 func_808042A8_chgameselect(Actor* arg0, s32 arg1, s32* arg2)
{
    s32 ret;

    ret = 0;
    switch (arg0->actorData[0]) {
    case 0:
        if (func_808036F8_chgameselect()) {
            *arg2 = 2;
            arg0->actorData[0] = 1;
            arg0->actorData[1] = arg1;
            func_80801758_chgameselect(arg0->actorData[4], arg1);
            func_8080218C_chgameselect(arg1, 0);
        } else {
            *arg2 = 6;
            ret = 1;
        }
        break;
    case 1:
        if (func_808036F8_chgameselect()) {
            *arg2 = 8;
            ret = 1;
        } else {
            *arg2 = 3;
            arg0->actorData[0] = 2;
            arg0->actorData[2] = arg1;
            func_80801658_chgameselect(arg0->actorData[4], 1);
            arg0->unk64_20 = 1;
        }
        break;
    case 2:
        if (!arg0->unk64_20) {
            *arg2 = 4;
            arg0->actorData[0] = 3;
            func_80803698_chgameselect(arg0->actorData[2], arg0->actorData[1]);
            func_80801714_chgameselect((Unk80132ED0*)arg0->actorData[4], 1);
        }
        break;
    }
    return ret;
}
#endif

void func_80804404_chgameselect(Actor* arg0, s32 arg1)
{
    if ((s32)arg0->actorData[0] >= 3) {
        func_80800478_chgameselect(arg0, 1);
    } else {
        arg0->unk64_20 = 0;
    }
}

s32 func_8080444C_chgameselect(Actor* arg0)
{
    func_808015DC_chgameselect(arg0->actorData[4], 1);
    func_808016A0_chgameselect(arg0->actorData[4], 1);
    func_808016E8_chgameselect(arg0->actorData[4], 0);
    func_80803D00_chgameselect(1, 1);
    return 1;
}

void func_808044A4_chgameselect(Actor* arg0)
{
    func_8080218C_chgameselect(arg0->actorData[1], func_80803D60_chgameselect(arg0->actorData[1]));
    func_80801658_chgameselect(arg0->actorData[4], 0);
    func_808015DC_chgameselect(arg0->actorData[4], 0);
    func_808016A0_chgameselect(arg0->actorData[4], 0);
    func_808016E8_chgameselect(arg0->actorData[4], 4);
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/gameselect/func_8080450C_chgameselect.s")
#else
// NONMATCHING: original pre-loads arg1 into a0 in the beqz delay slot (dead load)
s32 func_8080450C_chgameselect(Actor* arg0, s32 arg1, s32* arg2)
{
    s32 sp24;

    sp24 = 0;
    switch (arg0->actorData[0]) {
    case 0:
        if (func_808036F8_chgameselect()) {
            *arg2 = 2;
            arg0->actorData[0] = 1;
            arg0->actorData[1] = arg1;
            func_80801658_chgameselect(arg0->actorData[4], 1);
            arg0->unk64_20 = 1;
        } else {
            *arg2 = 5;
            sp24 = 1;
        }
        break;
    case 1:
        if (arg0->unk64_20) {
            break;
        }
        *arg2 = 3;
        arg0->actorData[0] = 2;
        func_80803658_chgameselect(arg0->actorData[1]);
        func_80801714_chgameselect((Unk80132ED0*)arg0->actorData[4], 1);
        break;
    }
    return sp24;
}
#endif

void func_808045E4_chgameselect(Actor* arg0, s32 arg1)
{
    if ((s32)arg0->actorData[0] >= 2) {
        func_80800478_chgameselect(arg0, 1);
    } else {
        arg0->unk64_20 = 0;
    }
}

s32 func_8080462C_chgameselect(Actor* arg0)
{
    func_80801658_chgameselect(arg0->actorData[4], 1);
    func_80802AD4_chgameselect(arg0->actorData[6], D_80807DB0_chgameselect[arg0->unk79_4].unk0, 3, 1, 0);
    func_80803D00_chgameselect(5, 1);
    return 1;
}

void func_80804694_chgameselect(Actor* arg0)
{
    func_80801658_chgameselect(arg0->actorData[4], 0);
    func_80802BE8_chgameselect((Unk80132ED0*)arg0->actorData[6]);
    _glglobalsettings_entrypoint_2();
}

extern s16 D_808083E0_chgameselect[];
s32 func_80804948_chgameselect(s32);
void func_808049E8_chgameselect(OptionState*, s32, s32);

void func_808046D0_chgameselect(s32 arg0, OptionState* arg1)
{
    s32 i;

    for (i = 0; i < 3; i++) {
        func_808049E8_chgameselect(arg1, i, func_80804948_chgameselect(i));
        _gcnewoption_entrypoint_31(arg1, i, D_808083E0_chgameselect[i]);
    }
}

void func_80804A38_chgameselect(Actor*);
void func_8080499C_chgameselect(s32, s32);
s32 _gcnewoption_entrypoint_20(OptionState*, s32);

s32 func_80804750_chgameselect(Actor* arg0, s32 arg1, s32 arg2)
{
    s32 ret;
    s32 temp;

    ret = -1;
    if (arg0->actorData[0] == (u32)-2)
    {
        func_80804A38_chgameselect(arg0);
    }
    else if (arg0->actorData[0] != 0)
    {
        temp = _gcnewoption_entrypoint_20((OptionState*)arg1, arg2);
        func_80803C80_chgameselect();
        func_8080499C_chgameselect(arg2, temp);
        if (arg2 == 1)
        {
            ret = (temp != 0) ? 6 : 7;
            arg0->actorData[0] = (u32)-2;
        }
        else
        {
            func_80804A38_chgameselect(arg0);
        }
    }
    else if (arg0->actorData[0] == 0)
    {
        func_80802C10_chgameselect((Unk80132ED0*)arg0->actorData[6]);
        switch (arg2)
        {
        case 0:
            ret = 2;
            arg0->actorData[0] = (u32)-1;
            func_80108B04(arg0, 0x1E8);
            break;
        case 1:
            ret = 3;
            arg0->actorData[0] = 2;
            break;
        case 2:
            ret = 4;
            arg0->actorData[0] = 4;
            break;
        }
    }
    return ret;
}

void func_80804A38_chgameselect(Actor* arg0);
void _glglobalsettings_entrypoint_6(s32, s32);
void func_80804A38_chgameselect(Actor* arg0);

void func_80804878_chgameselect(Actor* arg0, s32 arg1, s32 arg2)
{
    if (arg0->actorData[0]) {
        func_80804A38_chgameselect(arg0);
        if (arg2 == 0) {
            _glglobalsettings_entrypoint_6(0, 0);
        } else {
            func_808049E8_chgameselect((OptionState*)arg1, arg2, func_80804948_chgameselect(arg2));
        }
    } else {
        func_80802C7C_chgameselect((Unk80132ED0*)arg0->actorData[6]);
    }
}

void func_808048F8_chgameselect(Actor* arg0, s32* arg1)
{
    if ((s32)arg0->actorData[0] < -1) {
        func_80802C48_chgameselect((Unk80132ED0*)arg0->actorData[6]);
        arg0->actorData[0] = 0;
        *arg1 = 1;
    }
}

void _glglobalsettings_entrypoint_3();
void _glglobalsettings_entrypoint_7();

s32 func_80804948_chgameselect(s32 arg0)
{
    switch (arg0)
    {
    case 1:
        _glglobalsettings_entrypoint_3();
        break;
    case 2:
        _glglobalsettings_entrypoint_7();
        break;
    default:
        return 0;
    }
}

void func_8080499C_chgameselect(s32 arg0, s32 arg1)
{
    switch (arg0) {
    case 1:
        _glglobalsettings_entrypoint_4(arg1);
        break;
    case 2:
        _glglobalsettings_entrypoint_8(arg1);
        break;
    }
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/gameselect/func_808049E8_chgameselect.s")
#else
// NONMATCHING: home-store order of a1/a2 and t6 vs t7 for the arg1*5
void _gcnewoption_entrypoint_24(OptionState*);

void func_808049E8_chgameselect(OptionState* arg0, s32 arg1, s32 arg2)
{
    s32 temp;

    _gcnewoption_entrypoint_24(arg0);
    temp = (arg2 + 10) + arg1 * 5;
    _gcnewoption_entrypoint_12(arg0, arg1, temp);
}
#endif

void func_808026C8_chgameselect(s32, s32);

void func_80804A38_chgameselect(Actor* arg0)
{
    Unk80132ED0* temp;

    func_80802C48_chgameselect((Unk80132ED0*)arg0->actorData[6]);
    func_808026C8_chgameselect(arg0->actorData[5], 1);
    arg0->actorData[0] = 0;
    temp = (Unk80132ED0*)arg0->actorData[7];
    if (temp != 0)
    {
        func_800FFA88(temp);
        arg0->actorData[7] = 0;
    }
}

typedef struct {
    u8 pad0[0x18];
    s32 unk18;
} GameSelectOptCount;

void func_808049E8_chgameselect(OptionState*, s32, s32);

void func_80804A8C_chgameselect(OptionState* arg0, s32 arg1, s32 arg2)
{
    s32 temp;

    if (((GameSelectOptCount*)arg0)->unk18 > 0)
    {
        temp = _gcnewoption_entrypoint_20(arg1, arg2) + 1;
        if (temp >= ((GameSelectOptCount*)arg0)->unk18)
        {
            temp = 0;
        }
        func_808049E8_chgameselect(arg1, arg2, temp);
    }
}

void func_80804AF0_chgameselect(OptionState* arg0, s32 arg1, s32 arg2)
{
    s32 temp;

    if (((GameSelectOptCount*)arg0)->unk18 > 0)
    {
        temp = _gcnewoption_entrypoint_20(arg1, arg2) - 1;
        if (temp < 0)
        {
            temp = ((GameSelectOptCount*)arg0)->unk18 - 1;
        }
        func_808049E8_chgameselect(arg1, arg2, temp);
    }
}

s32 func_80804B4C_chgameselect(Actor* arg0)
{
    func_80801658_chgameselect(arg0->actorData[4], 1);
    func_80803D00_chgameselect(6, 1);
    func_80804C30_chgameselect(arg0, 0);
    return -1;
}

void func_80804B90_chgameselect(Actor* arg0)
{
    func_80801658_chgameselect(arg0->actorData[4], 0);
}

void func_80804BB4_chgameselect(Actor* arg0, s32 arg1, s32 arg2)
{
    arg1 = arg2;
    if (arg2 < 3) {
        func_80804D30_chgameselect(arg0, arg1);
    } else {
        func_808038EC_chgameselect(arg0, arg1, 1);
    }
}

void func_80804BF4_chgameselect(Actor* arg0, s32 arg1, s32 arg2)
{
    if (arg2 < 3) {
        func_80800478_chgameselect(arg0, 1);
    } else {
        func_80804C30_chgameselect(arg0, arg0->actorData[0]);
    }
}

typedef struct {
    s16 unk0;
    s16 unk2;
    s16 unk4;
} GameSelectRow;

extern GameSelectRow D_808083E8_chgameselect[];

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/gameselect/func_80804C30_chgameselect.s")
#else
// NONMATCHING: s0/s1 swapped (loop counter vs row pointer), lh/lw scheduling
void func_80804C30_chgameselect(Actor* arg0, s32 arg1)
{
    GameSelectRow* row;
    s32 i;
    s32 count = 0;
    s32 sel = 0;

    func_80802D40_chgameselect((Unk80132ED0*)arg0->actorData[6], 3, 0);
    row = D_808083E8_chgameselect;
    for (i = 0; i < 3; i++) {
        if (_gcfrontend_entrypoint_1(row->unk2) != 0) {
            func_80802DB4_chgameselect((Unk80132ED0*)arg0->actorData[6], i, i + 10, -1, -1, row->unk4);
            if (arg1 == row->unk2) {
                sel = count;
            }
            count++;
        }
        row++;
    }
    func_80802E38_chgameselect((Unk80132ED0*)arg0->actorData[6], D_80807DB0_chgameselect[(u32)*(u8*)((u8*)arg0 + 0x79) >> 4].unk0, sel, 0);
    func_808026C8_chgameselect(arg0->actorData[5], 2);
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/gameselect/func_80804D30_chgameselect.s")
#else
// NONMATCHING: frame 80 vs 72, stack slot offsets, lw of base placed before blez instead of delay slot
void func_80804D30_chgameselect(Actor* arg0, s32 arg1)
{
    GameSelectRow* e;
    s32 total;
    s32 base;
    s32 i;
    s32 x;
    s32 m;

    e = &D_808083E8_chgameselect[arg1];
    m = e->unk2;
    total = _gcfrontend_entrypoint_4(m);
    base = _gcfrontend_entrypoint_5(m);
    func_80802D40_chgameselect((Unk80132ED0*)arg0->actorData[6], total, 0);
    x = base;
    for (i = 0; i < total; i++) {
        if (_gcfrontend_entrypoint_3(x) != 0) {
            func_80802DB4_chgameselect((Unk80132ED0*)arg0->actorData[6], x, i, -1, -1, _gcfrontend_entrypoint_14(x));
        }
        x++;
    }
    func_80802E38_chgameselect((Unk80132ED0*)arg0->actorData[6], e->unk0, 0, 0);
    func_808026C8_chgameselect(arg0->actorData[5], arg1 + 3);
    arg0->actorData[0] = m;
}
#endif

s32 func_80804E34_chgameselect(Actor* arg0)
{
    func_80801658_chgameselect(arg0->actorData[4], 1);
    if (_gcstatusDll_entrypoint_18() == 0xA) {
        arg0->actorData[2] = 0;
    } else if (_gcstatusDll_entrypoint_18() == 0x14) {
        arg0->actorData[2] = 1;
    } else if (_gcstatusDll_entrypoint_17() == 5) {
        arg0->actorData[2] = 2;
    } else if (_gcstatusDll_entrypoint_17() == 0xA) {
        arg0->actorData[2] = 3;
    } else {
        arg0->actorData[2] = 0;
    }
    arg0->unk64_20 = 0;
    if (func_800AA0B8()) {
        func_808065C0_chgameselect(arg0);
    } else {
        func_80805310_chgameselect(arg0);
        func_80803D00_chgameselect(4, 1);
    }
    return -1;
}

void func_80804F14_chgameselect(Actor* arg0)
{
    func_80801658_chgameselect(arg0->actorData[4], 0);
}

void func_808069C8_chgameselect(s32);
void func_80806A88_chgameselect();
void func_80805BFC_chgameselect(Actor*, s32);
void func_80806408_chgameselect(Actor*);
void func_80806540_chgameselect(s32);
void func_80805CD8_chgameselect(Actor*, s32);
void func_8080537C_chgameselect(Actor*, s32, s32);
void func_80806744_chgameselect(s32);
void func_808061A8_chgameselect(Actor*);
void func_80806834_chgameselect(Actor*);
s32 func_80805ECC_chgameselect(OptionState*, s32);
void func_80806068_chgameselect(Actor*, s32, s32);
void func_808051B4_chgameselect(Actor*, s32, s32);
s32 _gcfrontend_entrypoint_6(s32);
void func_80804F38_chgameselect(Actor* arg0, s32 arg1, s32 arg2)
{
    u32 state;
    s32 v;

    state = arg0->actorData[0];
    switch (state) {
    case 0:
        func_80802BE8_chgameselect((Unk80132ED0*)arg0->actorData[6]);
        _gcstatusDll_entrypoint_2(arg2 + 2);
        v = func_808068E8_chgameselect();
        func_808069C8_chgameselect(v);
        v = func_80806A30_chgameselect();
        func_80806A88_chgameselect(v);
        if (_gcstatusDll_entrypoint_10() < 3) {
            if (_gcstatusDll_entrypoint_14() == 4) {
                _gcstatusDll_entrypoint_4(1);
            }
        }
        func_80805474_chgameselect((s32)arg0, 0);
        break;
    case 1:
        switch (arg2) {
        case 0:
            func_80805BFC_chgameselect(arg0, 0);
            break;
        case 1:
            func_80806408_chgameselect(arg0);
            break;
        case 2:
            func_80806540_chgameselect((s32)arg0);
            break;
        }
        break;
    case 2:
        *(s32*)((u8*)arg0 + 0x54) = arg2;
        switch (_gcfrontend_entrypoint_6(arg2)) {
        case 1:
            func_80805CD8_chgameselect(arg0, 0);
            break;
        case 2:
            func_8080537C_chgameselect(arg0, 0xA, 0);
            break;
        case 3:
            func_8080537C_chgameselect(arg0, 0xB, 0);
            break;
        default:
            func_80803BE8_chgameselect(arg0);
            break;
        }
        break;
    case 10:
        func_80805F30_chgameselect((s32)arg0, arg2);
        func_80803BE8_chgameselect(arg0);
        break;
    case 11:
        func_80805FCC_chgameselect((s32)arg0, arg2);
        func_80803BE8_chgameselect(arg0);
        break;
    case 8:
        func_80806744_chgameselect((s32)arg0);
        break;
    case 3:
        switch (arg2) {
        case 0:
            func_808061A8_chgameselect(arg0);
            break;
        case 2:
            func_80806834_chgameselect(arg0);
            break;
        default:
            func_8080537C_chgameselect(arg0, arg2 + 4, func_80805ECC_chgameselect((OptionState*)arg0, arg2));
            break;
        }
        break;
    case 5:
    case 6:
    case 7:
        func_80806068_chgameselect(arg0, state - 4, arg2);
        func_808051B4_chgameselect(arg0, arg1, arg2);
        break;
    default:
    case 4:
    case 9:
        func_80800478_chgameselect(arg0, 1);
        break;
    }
}

void func_808068AC_chgameselect(Actor*, s32);

void func_808051B4_chgameselect(Actor* arg0, s32 arg1, s32 arg2)
{
    switch (arg0->actorData[0]) {
    case 0:
        func_80802BE8_chgameselect((Unk80132ED0*)arg0->actorData[6]);
        func_80800478_chgameselect(arg0, 1);
        break;
    case 1:
        func_80805310_chgameselect(arg0);
        break;
    case 2:
        func_80805474_chgameselect((s32)arg0, 0);
        break;
    case 8:
        func_80805474_chgameselect((s32)arg0, 1);
        break;
    case 3:
        if (arg0->unk64_20) {
            func_80803BE8_chgameselect(arg0);
        } else {
            func_80805BFC_chgameselect(arg0, 0);
        }
        break;
    case 10:
    case 11:
        func_80805BFC_chgameselect(arg0, 0);
        break;
    case 5:
        func_80805CD8_chgameselect(arg0, 1);
        break;
    case 6:
        func_808068AC_chgameselect(arg0, arg1);
        func_80805CD8_chgameselect(arg0, 2);
        break;
    case 7:
        func_80805CD8_chgameselect(arg0, 3);
        break;
    case 4:
        func_80806370_chgameselect(arg0, arg1);
        func_80805CD8_chgameselect(arg0, 0);
        break;
    case 9:
    default:
        func_80800478_chgameselect(arg0, 1);
        break;
    }
}

void func_80805310_chgameselect(Actor* arg0)
{
    func_80802AD4_chgameselect(arg0->actorData[6], D_80807DB0_chgameselect[arg0->unk79_4].unk0, 3, 1, 0);
    func_80802D04_chgameselect((Unk80132ED0*)arg0->actorData[6], 1);
    func_808026C8_chgameselect(arg0->actorData[5], 2);
    arg0->actorData[0] = 0;
}

typedef struct {
    u8 unk0;
    u8 unk1;
    u8 unk2;
    s8 unk3;
    s16 unk4;
    s16 unk6;
    u8* unk8;
} GameSelectMenuEntry;

extern GameSelectMenuEntry D_80808424_chgameselect[];

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/gameselect/func_8080537C_chgameselect.s")
#else
// NONMATCHING: constants -1/0x9D hoisted before the bltz; s1/s2/s3 register swap; one extra sw
void func_8080537C_chgameselect(Actor* arg0, s32 arg1, s32 arg2)
{
    s32 i;
    GameSelectMenuEntry* e;
    s32 t0;
    s32 v1;

    e = &D_80808424_chgameselect[arg1];
    func_80802D40_chgameselect((Unk80132ED0*)arg0->actorData[6], e->unk0, e->unk6);
    for (i = 0; i < e->unk0; i++) {
        t0 = -1;
        if (e->unk3 >= 0) {
            t0 = e->unk3 + i;
        }
        v1 = 0x9D;
        if (e->unk8 != NULL) {
            v1 = e->unk8[i];
        }
        func_80802DB4_chgameselect((Unk80132ED0*)arg0->actorData[6], i, e->unk1 + i, -1, t0, v1);
    }
    func_80802E38_chgameselect((Unk80132ED0*)arg0->actorData[6], e->unk4, arg2, 4);
    func_808026C8_chgameselect(arg0->actorData[5], e->unk2);
    arg0->actorData[0] = arg1;
}
#endif

void func_80805474_chgameselect(s32 arg0,s32 arg1)
{
    func_8080537C_chgameselect(arg0,0x1,arg1);
}

extern u8 D_808083FC_chgameselect[];
extern u8 D_8080840C_chgameselect[];
void func_80805BA0_chgameselect(OptionState*, s32, s32);
s32 func_808062A8_chgameselect();
s32 func_80805ECC_chgameselect(OptionState*, s32);

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/gameselect/func_80805498_chgameselect.s")
#else
// NONMATCHING: branch layout of the (n<2)?0:n-2 argument (bnez+delay slot vs beqz/b)
void func_80805498_chgameselect(Actor* arg0, OptionState* arg1)
{
    s32 i;
    s32 n;

    switch (arg0->actorData[0]) {
    case 0:
        for (i = 0; i < 3; i++) {
            _gcnewoption_entrypoint_12(arg1, i, i + 0xC);
            _gcnewoption_entrypoint_31(arg1, i, D_808083FC_chgameselect[i]);
            func_80805BA0_chgameselect(arg1, i, 0);
        }
        _gcnewoption_entrypoint_41(arg1, (_gcstatusDll_entrypoint_10() < 2) ? 0 : _gcstatusDll_entrypoint_10() - 2);
        break;
    case 4:
        n = _gcstatusDll_entrypoint_10();
        for (i = 0; i < n; i++) {
            func_80806218_chgameselect(arg1, i, func_808062A8_chgameselect(i), 0);
        }
        break;
    case 6:
        _gcnewoption_entrypoint_12(arg1, 0, 0);
        _gcnewoption_entrypoint_12(arg1, 1, 1);
        _gcnewoption_entrypoint_12(arg1, 2, 2);
        func_80806AF4_chgameselect((s32)arg1, 4, func_80806A30_chgameselect());
        if (_gcstatusDll_entrypoint_10() < 3) {
            _gcnewoption_entrypoint_12(arg1, 3, 0xC);
            func_8080401C_chgameselect(arg1, 3, 0);
        } else {
            func_80806AF4_chgameselect((s32)arg1, 3, func_808068E8_chgameselect());
        }
        for (i = 0; i < 5; i++) {
            _gcnewoption_entrypoint_31(arg1, i, D_8080840C_chgameselect[i]);
        }
        _gcnewoption_entrypoint_41(arg1, func_80805ECC_chgameselect((OptionState*)arg0, 2));
        break;
    }
}
#endif

void _gcnewoption_entrypoint_43(OptionState*, s32, s32);
void func_80015E80(s32, s32*);
void func_80803CC0_chgameselect();
void func_808062EC_chgameselect(OptionState*, s32, s32);

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/gameselect/func_8080569C_chgameselect.s")
#else
// NONMATCHING: stack slots, rodata labels, one li s8 placement, s7/s8 numbers (sp60 has 6 words: func_80015E80 writes 6)
void func_8080569C_chgameselect(Actor* arg0, OptionState* arg1)
{
    s32 i;
    s32 n;
    u8* mem;
    u8* p;
    f32 sp58[2];
    s32 sp60[6];

    switch (arg0->actorData[0]) {
    case 0:
        for (i = 0; i < 3; i++) {
            func_80805BA0_chgameselect(arg1, i, 1);
        }
        break;
    case 4:
        n = _gcstatusDll_entrypoint_10();
        mem = actor_getAdditionalMem(arg0, 1);
        p = mem;
        for (i = 0; i < n; i++) {
            func_80016068(i, sp58);
            func_80015E80(i, sp60);
            switch (*p) {
            case 1:
                if (timer_reachedZero((f32*)mem + i + 1)) {
                    *p = 0;
                }
                break;
            case 0:
                if (sp60[0] == 1) {
                    *p = 2;
                    _gcnewoption_entrypoint_43(arg1, i, 1);
                    func_80803CC0_chgameselect();
                } else if (0.8f < sp58[0]) {
                    func_808062EC_chgameselect(arg1, i, 1);
                    *p = 1;
                    ((f32*)mem)[i + 1] = 0.5f;
                } else if (sp58[0] < -0.8f) {
                    func_808062EC_chgameselect(arg1, i, -1);
                    *p = 1;
                    ((f32*)mem)[i + 1] = 0.5f;
                }
                break;
            case 2:
                if (sp60[1] == 1) {
                    *p = 0;
                    _gcnewoption_entrypoint_43(arg1, i, 0);
                    func_80803CE0_chgameselect();
                }
                break;
            }
            p++;
        }
        for (i = 0, p = mem; i < n; i++, p++) {
            if (*p != 2) {
                break;
            }
        }
        if (i == n) {
            if (func_80802F8C_chgameselect((Unk80132ED0*)arg0->actorData[6])) {
                arg0->unk64_20 = 1;
            }
        }
        break;
    case 6:
        func_808026C8_chgameselect(arg0->actorData[3], _gcnewoption_entrypoint_45(arg1) + 0x1E);
        break;
    default:
        if (func_80015FA0(0)) {
            if (func_80802F8C_chgameselect((Unk80132ED0*)arg0->actorData[6])) {
                arg0->unk64_20 = 1;
            }
        }
        break;
    }
}
#endif

void func_808069C8_chgameselect(s32);
s32 _gcnewoption_entrypoint_20(OptionState*, s32);
void func_80806A88_chgameselect();

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/gameselect/func_8080595C_chgameselect.s")
#else
// NONMATCHING: same behaviour; shared exit block (func_80802CC0/80803C80/-1) placed after the 0x20 return in the original, inline here; register numbers
s32 func_8080595C_chgameselect(Actor* arg0, OptionState* arg1, s32 arg2)
{
    s32 temp;
    s32 ret;

    switch (arg0->actorData[0]) {
    case 0:
        if (_gcnewoption_entrypoint_19(arg1, arg2)) {
            func_80803C60_chgameselect();
            return arg2 + 0x23;
        }
        func_80802CC0_chgameselect((Unk80132ED0*)arg0->actorData[6]);
        return -1;
    case 6:
        if (arg2 == 3 || arg2 == 4) {
            if (arg0->actorData[1] != -1) {
                temp = _gcnewoption_entrypoint_20(arg1, arg2);
                if (arg2 == 3) {
                    func_808069C8_chgameselect(temp);
                } else {
                    func_80806A88_chgameselect(temp);
                }
                arg0->actorData[1] = -1;
            } else {
                if (_gcnewoption_entrypoint_19(arg1, arg2)) {
                    func_80803C60_chgameselect();
                    return 0x1E;
                }
                func_80802C10_chgameselect((Unk80132ED0*)arg0->actorData[6]);
                arg0->actorData[1] = arg2;
                ret = 0x20;
                if (arg2 == 3) {
                    ret = 0x1F;
                }
                return ret;
            }
        }
        func_80802CC0_chgameselect((Unk80132ED0*)arg0->actorData[6]);
        func_80803C80_chgameselect();
        return -1;
    }
    return -1;
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/gameselect/func_80805AC0_chgameselect.s")
#else
// NONMATCHING: arg0 spills to the stack instead of staying in $s0; frame 0x18 vs 0x20; branch-likely
void func_80805AC0_chgameselect(Actor* arg0, s32 arg1, s32 arg2)
{
    s32 v;
    s32 ret;

    v = arg0->actorData[0];
    if (v == 0) {
        func_80802C7C_chgameselect((Unk80132ED0*)arg0->actorData[6]);
        return;
    }
    if (v != 6) {
        return;
    }
    if (arg0->actorData[1] == -1 || arg2 != arg0->actorData[1]) {
        func_80802C7C_chgameselect((Unk80132ED0*)arg0->actorData[6]);
        return;
    }
    func_80802C48_chgameselect((Unk80132ED0*)arg0->actorData[6]);
    func_808026C8_chgameselect(arg0->actorData[5], 9);
    arg0->actorData[1] = -1;
    if (arg2 == 3) {
        ret = func_808068E8_chgameselect();
    } else {
        ret = func_80806A30_chgameselect();
    }
    func_80806AF4_chgameselect(arg1, arg2, ret);
}
#endif

void func_80805BA0_chgameselect(OptionState* arg0, s32 arg1, s32 arg2)
{
    if (func_80803E40_chgameselect() >= arg1 + 2) {
        func_8080407C_chgameselect(arg0, arg1, arg2);
    } else {
        func_8080401C_chgameselect(arg0, arg1, arg2);
    }
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/gameselect/func_80805BFC_chgameselect.s")
#else
// NONMATCHING: lw s0 placed before blez instead of in its delay slot
void func_80805BFC_chgameselect(Actor* arg0, s32 arg1)
{
    s32 total;
    s32 base;
    s32 x;
    s32 i;

    total = _gcfrontend_entrypoint_4(3);
    base = _gcfrontend_entrypoint_5(3);
    func_80802D40_chgameselect((Unk80132ED0*)arg0->actorData[6], total, 0);
    x = base;
    for (i = 0; i < total; i++) {
        if (_gcfrontend_entrypoint_3(x) != 0) {
            func_80802DB4_chgameselect((Unk80132ED0*)arg0->actorData[6], x, i, -1, -1, _gcfrontend_entrypoint_14(x));
        }
        x++;
    }
    func_80802E38_chgameselect((Unk80132ED0*)arg0->actorData[6], 0x18E4, arg1, 0);
    func_808026C8_chgameselect(arg0->actorData[5], 4);
    arg0->actorData[0] = 2;
}
#endif

extern u8 D_80808404_chgameselect;
extern u8 D_80808405_chgameselect;
extern u8 D_80808406_chgameselect;
extern u8 D_80808407_chgameselect;
void func_80806068_chgameselect(Actor*, s32, s32);

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/gameselect/func_80805CD8_chgameselect.s")
#else
// NONMATCHING: frame 56 vs 48; stack slots shifted by 4/8
void func_80805CD8_chgameselect(Actor* arg0, s32 arg1)
{
    s32 sp34;
    s32 sp2C;
    s32 v;

    sp34 = 0;
    func_80806068_chgameselect(arg0, 1, arg0->actorData[2]);
    if (_gcstatusDll_entrypoint_14() == 6) {
        _gcstatusDll_entrypoint_4(1);
    }
    func_80806068_chgameselect(arg0, 2, _gcstatusDll_entrypoint_14() - 1);
    v = func_80805ECC_chgameselect((OptionState*)arg0, 2);
    if (v == 2 || v == 4) {
        sp34 = 1;
    }
    switch (v) {
    case 3:
        sp2C = func_808068E8_chgameselect() + 0xA;
        break;
    case 4:
        sp2C = func_80806A30_chgameselect() + 0x14;
        break;
    default:
        sp2C = v + 5;
        break;
    }
    func_80802D40_chgameselect((Unk80132ED0*)arg0->actorData[6], 4, 0);
    func_80802DB4_chgameselect((Unk80132ED0*)arg0->actorData[6], 0, 0, -1, -1, D_80808404_chgameselect);
    v = func_80805ECC_chgameselect((OptionState*)arg0, 1);
    func_80802DB4_chgameselect((Unk80132ED0*)arg0->actorData[6], 1, v + 0x23, sp34 ? 0x26 : -1, -1, D_80808405_chgameselect);
    func_80802DB4_chgameselect((Unk80132ED0*)arg0->actorData[6], 2, sp2C, -1, -1, D_80808406_chgameselect);
    v = func_80805ECC_chgameselect((OptionState*)arg0, 3);
    func_80802DB4_chgameselect((Unk80132ED0*)arg0->actorData[6], 3, v + 0x1B, sp34 ? 0x27 : -1, -1, D_80808407_chgameselect);
    func_80802E38_chgameselect((Unk80132ED0*)arg0->actorData[6], 0x18F4, arg1, 4);
    func_808026C8_chgameselect(arg0->actorData[5], 6);
    arg0->actorData[0] = 3;
    func_80802D04_chgameselect((Unk80132ED0*)arg0->actorData[6], 1);
}
#endif

s32 func_80805ECC_chgameselect(OptionState* arg0, s32 arg1)
{
    switch (arg1)
    {
    case 1:
        return ((GameSelectActorState*)arg0)->unk20;
    case 2:
        return _gcstatusDll_entrypoint_14() - 1;
    case 3:
        return _gcstatusDll_entrypoint_19() - 2;
    }
    return 0;
}

void func_80805F30_chgameselect(s32 arg0, s32 arg1)
{
    switch (arg1) {
    case 0:
        _gcstatusDll_entrypoint_8(0xA);
        _gcstatusDll_entrypoint_7(0);
        break;
    case 1:
        _gcstatusDll_entrypoint_8(0x14);
        _gcstatusDll_entrypoint_7(0);
        break;
    case 2:
        _gcstatusDll_entrypoint_8(0);
        _gcstatusDll_entrypoint_7(2);
        break;
    case 3:
        _gcstatusDll_entrypoint_8(0);
        _gcstatusDll_entrypoint_7(5);
        break;
    }
}

void func_80805FCC_chgameselect(s32 arg0, s32 arg1)
{
    switch (arg1) {
    case 0:
        _gcstatusDll_entrypoint_8(0xF);
        _gcstatusDll_entrypoint_7(0);
        break;
    case 1:
        _gcstatusDll_entrypoint_8(0x1E);
        _gcstatusDll_entrypoint_7(0);
        break;
    case 2:
        _gcstatusDll_entrypoint_8(0);
        _gcstatusDll_entrypoint_7(5);
        break;
    case 3:
        _gcstatusDll_entrypoint_8(0);
        _gcstatusDll_entrypoint_7(0xA);
        break;
    }
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/gameselect/func_80806068_chgameselect.s")
#else
// NONMATCHING: frame 32 vs 24; arg2+1 compared (beq 3/bne 5) instead of raw arg2 (beq 2/beq 3/bne 4)
void func_80806068_chgameselect(Actor* arg0, s32 arg1, s32 arg2)
{
    switch (arg1)
    {
    case 1:
        arg0->actorData[2] = arg2;
        switch (arg2)
        {
        case 0:
            _gcstatusDll_entrypoint_8(0xA);
            _gcstatusDll_entrypoint_7(0);
            break;
        case 1:
            _gcstatusDll_entrypoint_8(0x14);
            _gcstatusDll_entrypoint_7(0);
            break;
        case 2:
            _gcstatusDll_entrypoint_8(0);
            _gcstatusDll_entrypoint_7(5);
            break;
        case 3:
            _gcstatusDll_entrypoint_8(0);
            _gcstatusDll_entrypoint_7(0xA);
            break;
        }
        break;
    case 2:
        _gcstatusDll_entrypoint_4(arg2 + 1);
        if (arg2 == 2 || arg2 == 3 || arg2 == 4)
        {
            func_80806068_chgameselect(arg0, 1, 2);
            _gcstatusDll_entrypoint_9(0);
        }
        else if (_gcstatusDll_entrypoint_19() == 0)
        {
            _gcstatusDll_entrypoint_9(2);
        }
        break;
    case 3:
        _gcstatusDll_entrypoint_9(arg2 + 2);
        break;
    }
}
#endif

void func_808061A8_chgameselect(Actor* arg0)
{
    s32 temp = _gcstatusDll_entrypoint_10();

    func_80802AD4_chgameselect(arg0->actorData[6], 0x18EF, temp, 0, 0);
    func_80802D04_chgameselect((Unk80132ED0*)arg0->actorData[6], 1);
    func_808026C8_chgameselect(arg0->actorData[5], 7);
    arg0->actorData[0] = 4;
    func_80100074(arg0, 1, 0x14);
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/gameselect/func_80806218_chgameselect.s")
#else
// NONMATCHING: temp pointer spills to 0x18(sp) instead of 0x1C(sp)
void func_80806218_chgameselect(OptionState* arg0, s32 arg1, s32 arg2, s32 arg3)
{
    u8* temp;

    _gcnewoption_entrypoint_24(arg0);
    _gcnewoption_entrypoint_12(arg0, arg1, (s16)(arg1 * 10 + arg2));
    temp = &D_8080841C_chgameselect[arg2];
    _gcnewoption_entrypoint_31(arg0, arg1, temp[0]);
    if (arg3 != 0) {
        _gczoomboxdata_entrypoint_0(temp[0]);
    }
}
#endif

s32 func_808062A8_chgameselect(void)
{
    return _gcstatusDll_entrypoint_13() - 1;
}

void func_808062CC_chgameselect(s32 arg0, s32 arg1)
{
    _gcstatusDll_entrypoint_3(arg0, arg1 + 1);
}

void func_808062EC_chgameselect(OptionState* arg0, s32 arg1, s32 arg2)
{
    s32 temp;

    temp = _gcnewoption_entrypoint_20(arg0, arg1) + arg2;
    if (temp == 2) {
        if (flag_getValue(GFLAG_C0B_JINJO_IN_MULTIPLAYER) == 0) {
            temp += arg2;
        }
    }
    if (temp >= 5) {
        temp = 0;
    } else if (temp < 0) {
        temp = 4;
    }
    func_80806218_chgameselect(arg0, arg1, temp, 1);
}

void func_80806370_chgameselect(Actor* arg0, s32 arg1)
{
    s32 i;
    s32 count;

    count = _gcstatusDll_entrypoint_10();
    arg0->unk64_20 = 0;
    for (i = 0; i < count; i++) {
        func_808062CC_chgameselect(i, _gcnewoption_entrypoint_20(arg1, i));
    }
    func_80802BE8_chgameselect((Unk80132ED0*)arg0->actorData[6]);
    func_80100074(arg0, 1, 0);
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/gameselect/func_80806408_chgameselect.s")
#else
// NONMATCHING: `x = base` move is scheduled before the blez instead of after its delay slot
void func_80806408_chgameselect(Actor* arg0)
{
    s32 total;
    s32 base;
    s32 i;
    s32 x;

    total = _gcfrontend_entrypoint_4(3);
    base = _gcfrontend_entrypoint_5(3);
    func_808031F4_chgameselect((Unk80132ED0*)arg0->actorData[6], total);
    x = base;
    for (i = 0; i < total; i++) {
        if (_gcfrontend_entrypoint_3(x) != 0) {
            func_80803248_chgameselect((Unk80132ED0*)arg0->actorData[6], x, i, func_800AA274(x), _gcfrontend_entrypoint_14(x));
        }
        x++;
    }
    func_808032CC_chgameselect((Unk80132ED0*)arg0->actorData[6], 0x18E4, 0, 0);
    func_808026C8_chgameselect(arg0->actorData[5], 5);
    arg0->actorData[0] = 8;
}
#endif

void func_800AA054(s32);
void func_800AA074(void);

void func_808064E8_chgameselect(s32 arg0, s32 arg1, s32 arg2, s32 arg3)
{
    switch (arg3) {
    case 0xFD:
        break;
    case 0xFE:
        func_800AA054(arg2);
        break;
    case 0xFC:
        func_800AA074();
        break;
    }
}

s32 _gcfrontend_entrypoint_3(s32);
s32 _gcfrontend_entrypoint_4(s32);
s32 _gcfrontend_entrypoint_5(s32);
void func_80806744_chgameselect(s32);

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/gameselect/func_80806540_chgameselect.s")
#else
// NONMATCHING: the entrypoint_5 result move sits before the blez instead of in its delay slot
void func_80806540_chgameselect(s32 arg0)
{
    s32 i;
    s32 total;
    s32 x;

    func_800AA074();
    total = _gcfrontend_entrypoint_4(3);
    x = _gcfrontend_entrypoint_5(3);
    for (i = 0; i < total; i++) {
        if (_gcfrontend_entrypoint_3(x) != 0) {
            func_800AA054(x);
        }
        x++;
    }
    func_80806744_chgameselect(arg0);
}
#endif

void func_808065C0_chgameselect(Actor* arg0)
{
    func_80803D00_chgameselect(7, 1);
    func_80108B04(arg0, 0x4B6);
}

void func_808065F4_chgameselect(Actor* arg0)
{
    s32 v1;
    s32 sp18;

    func_80802640_chgameselect(arg0->actorData[5], D_80807DB0_chgameselect[arg0->unk79_4].unk0, 0);
    if (func_800AA240()) {
        v1 = func_800AA0D0();
        if (v1 == 1) {
            sp18 = 0;
            func_800AA074();
        } else if (func_808066CC_chgameselect() == v1) {
            sp18 = 2;
            func_800AA074();
        } else {
            sp18 = 1;
        }
        func_800AA00C();
        func_80805474_chgameselect((s32)arg0, sp18);
        func_80803D00_chgameselect(4, 1);
    } else {
        func_80806744_chgameselect((s32)arg0);
    }
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/gameselect/func_808066CC_chgameselect.s")
#else
// NONMATCHING: the entrypoint_5 result move sits before the blez instead of in its delay slot
s32 _gcfrontend_entrypoint_3(s32);
s32 _gcfrontend_entrypoint_4(s32);
s32 _gcfrontend_entrypoint_5(s32);

s32 func_808066CC_chgameselect(void)
{
    s32 count;
    s32 total;
    s32 i;
    s32 x;

    count = 0;
    total = _gcfrontend_entrypoint_4(3);
    x = _gcfrontend_entrypoint_5(3);
    for (i = 0; i < total; i++) {
        if (_gcfrontend_entrypoint_3(x) != 0) {
            count++;
        }
        x++;
    }
    return count;
}
#endif

extern s16 B_80808550_chgameselect[];

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/gameselect/func_80806744_chgameselect.s")
#else
// NONMATCHING: frame 48 vs 40, stack spill slot offsets
void func_80806744_chgameselect(s32 arg0)
{
    s32 a;
    s32 count;

    a = func_800AA0C4() + 1;
    B_80808550_chgameselect[0] = 0x18F2;
    if (func_800AA0D0() == a + 1) {
        B_80808550_chgameselect[1] = 0x27;
    } else {
        B_80808550_chgameselect[1] = a;
    }
    B_80808550_chgameselect[2] = 0x18E4;
    count = func_800AA120() - _gcfrontend_entrypoint_5(3);
    B_80808550_chgameselect[3] = count;
    func_80803F90_chgameselect(*(char**)(arg0 + 0x50), 2, (GameSelectPair*)B_80808550_chgameselect);
    string_concatChar(*(char**)(arg0 + 0x50), 0x21);
    func_80802730_chgameselect(*(Unk80132ED0**)(arg0 + 0x2C), *(s32*)(arg0 + 0x50));
    *(s32*)(arg0 + 0x18) = 9;
}
#endif

void func_80806800_chgameselect(Actor* arg0, s32 arg1)
{
    if (arg0->actorData[0] == 9)
    {
        func_80803B84_chgameselect();
    }
}

void func_80806834_chgameselect(Actor* arg0)
{
    func_80802AD4_chgameselect(arg0->actorData[6], 0x18F0, 5, 1, 4);
    func_80802D04_chgameselect((Unk80132ED0*)arg0->actorData[6], 1);
    func_808026C8_chgameselect(arg0->actorData[5], 9);
    func_80802640_chgameselect(arg0->actorData[3], 0x18F0, 0);
    arg0->actorData[0] = 6;
    arg0->actorData[1] = -1;
}

void func_808068AC_chgameselect(Actor* arg0, s32 arg1)
{
    func_80802BE8_chgameselect((Unk80132ED0*)arg0->actorData[6]);
    func_80802640_chgameselect(arg0->actorData[3], 0, 0);
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/gameselect/func_808068E8_chgameselect.s")
#else
// NONMATCHING: register numbers only (s1/s2 swap for the bit mask, x vs n) and frame 0x30 vs 0x38
s32 func_808068E8_chgameselect(void)
{
    s32 n;
    s32 m;
    s32 x;
    s32 i;
    s32 v;

    n = _gcstatusDll_entrypoint_10();
    m = func_80806AA8_chgameselect();
    x = 0;
    for (i = 0; i < n; i++) {
        v = _gcstatusDll_entrypoint_16(i);
        if (v < 4) {
            break;
        }
        if (v == 4) {
            x |= 1 << i;
        }
    }
    if (i < n) {
        _gcstatusDll_entrypoint_6(0, 4);
        _gcstatusDll_entrypoint_6(1, 5);
        _gcstatusDll_entrypoint_6(2, 5);
        _gcstatusDll_entrypoint_6(3, 5);
        x = 1;
    }
    if (x <= 0) {
        x = 1;
    } else if (m < x) {
        x = m;
    }
    return x - 1;
}
#endif

void func_808069C8_chgameselect(s32 arg0)
{
    s32 i;
    s32 x;

    for (i = 0; i != 4; i++) {
        x = ((1 << i) & (arg0 + 1)) ? 4 : 5;
        _gcstatusDll_entrypoint_6(i, x);
    }
}

s32 _gcstatusDll_entrypoint_15(void);

s32 func_80806A30_chgameselect(void)
{
    s32 ret;

    ret = _gcstatusDll_entrypoint_15();
    if (ret < 0) {
        ret = 0;
    } else if (ret >= _gcstatusDll_entrypoint_10()) {
        ret = _gcstatusDll_entrypoint_10() - 1;
    }
    return ret;
}

void func_80806A88_chgameselect()
{
    _gcstatusDll_entrypoint_5();
}

s32 func_80806AA8_chgameselect(void)
{
    return (1 << (_gcstatusDll_entrypoint_10() + 0x1F)) - 1;
}

s32 func_80806AD4_chgameselect()
{
    return _gcstatusDll_entrypoint_10();
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/gameselect/func_80806AF4_chgameselect.s")
#else
// NONMATCHING: original reloads arg2 from its home slot before the temp spill
void func_80806AF4_chgameselect(s32 arg0, s32 arg1, s32 arg2)
{
    s32 temp;

    if (arg1 == 3) {
        temp = 5;
    } else {
        temp = 0xF;
    }
    _gcnewoption_entrypoint_24((OptionState*)arg0);
    _gcnewoption_entrypoint_12((OptionState*)arg0, arg1, temp + arg2);
}
#endif

void func_80806B5C_chgameselect(OptionState* arg0, s32 arg1, s32 arg2)
{
    s32 temp;
    s32 ret;

    temp = _gcnewoption_entrypoint_20(arg1, arg2) + 1;
    if (arg2 == 3) {
        ret = func_80806AA8_chgameselect();
    } else {
        ret = func_80806AD4_chgameselect();
    }
    if (temp >= ret) {
        temp = 0;
    }
    func_80806AF4_chgameselect(arg1, arg2, temp);
}

void func_80806BD4_chgameselect(OptionState* arg0, s32 arg1, s32 arg2)
{
    s32 temp;
    s32 ret;

    temp = _gcnewoption_entrypoint_20(arg1, arg2) - 1;
    if (arg2 == 3) {
        ret = func_80806AA8_chgameselect();
    } else {
        ret = func_80806AD4_chgameselect();
    }
    if (temp < 0) {
        temp = ret - 1;
    }
    func_80806AF4_chgameselect(arg1, arg2, temp);
}

ActorData* chgameselect_entrypoint_6()
{
    return &D_808084B4_chgameselect;
}
void func_800C9F48(f32, Unk80132ED0*, s32);
void _gczoombox_entrypoint_26(s32, s32, f32, f32, s32);
void func_808073AC_chgameselect(Actor*);

void func_80806C54_chgameselect(Actor* arg0)
{
    u8* mem;
    u8* p;
    s32 i;
    s32 a;
    void* temp;

    mem = actor_getAdditionalMem(arg0, 0);
    arg0->unk6C_0 = _gcstatusDll_entrypoint_10();
    i = 0;
    a = 0x42;
    p = mem;
    while ((u32)i < arg0->unk6C_0) {
        *(s32*)p = _gczoombox_entrypoint_5(a, 0xC, 2, 0, 0);
        _gczoombox_entrypoint_26(*(s32*)p, 0x41, 0.8f, 1.0f, 0);
        func_800C9F48(i * 0.1f, arg0->unk0, i);
        *(void**)(p + 0x10) = heap_alloc(0x100);
        i++;
        a += 0x26;
        p += 4;
    }
    temp = heap_alloc(0x100);
    *(s16*)(mem + 0x26) = 0;
    *(s16*)(mem + 0x24) = *(s16*)(mem + 0x26);
    *(void**)(mem + 0x20) = temp;
    func_808073AC_chgameselect(arg0);
}

void func_808075D0_chgameselect(Actor*, s32);
void func_80807824_chgameselect(Actor*);
#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/gameselect/func_80806D98_chgameselect.s")
#else
// NONMATCHING: mem copied into the loop pointer in s0 early (frame 48 vs 40, a0 vs s0 for the first copy); jump table in .rodata
void func_80806D98_chgameselect(Actor* arg0)
{
    s32* mem;
    s32* p;
    u32 i;

    mem = actor_getAdditionalMem(arg0, 0);
    p = mem;
    for (i = 0; i < arg0->unk6C_0; i++) {
        _gczoombox_entrypoint_4(*p);
        p++;
    }
    switch ((u32)*(u16*)((u8*)arg0 + 0x72) >> 10) {
    case 1:
        if (func_80807790_chgameselect(arg0, 3)) {
            func_80803CA0_chgameselect();
            func_808075D0_chgameselect(arg0, 2);
        }
        break;
    case 2:
        func_80807824_chgameselect(arg0);
        if (timer_reachedZero(&arg0->unk58) || func_80016B30(0, 0)) {
            func_808075D0_chgameselect(arg0, func_800AA0D0() >= 2 ? 3 : 6);
        }
        break;
    case 3:
        if (func_80807790_chgameselect(arg0, 4)) {
            func_808075D0_chgameselect(arg0, 4);
        }
        break;
    case 4:
        if (func_80807790_chgameselect(arg0, 3)) {
            func_808075D0_chgameselect(arg0, arg0->unk64_20 ? 5 : 2);
        }
        break;
    case 5:
        func_80807824_chgameselect(arg0);
        if (timer_reachedZero(&arg0->unk58) || func_80016B30(0, 0) == 1) {
            func_808075D0_chgameselect(arg0, 6);
        } else if (func_80016B30(0, 1) == 1) {
            func_808075D0_chgameselect(arg0, 3);
        }
        break;
    case 6:
        if (func_80807790_chgameselect(arg0, 6)) {
            func_8010114C(arg0->unk3C, 0x23, 0);
            actor_mark_delete(arg0);
        }
        break;
    }
}
#endif

void func_80806FAC_chgameselect(Actor* arg0, s32 arg1)
{
    s32* data;
    s32 i;

    data = actor_getAdditionalMem(arg0, 0);
    for (i = 0; i < arg0->unk6C_0; i++) {
        _gczoombox_entrypoint_2(data[i], arg1);
    }
}

void func_80807030_chgameselect(Actor* arg0)
{
    s32 i;
    s32* data;
    void* temp;

    data = actor_getAdditionalMem(arg0, 0);
    for (i = 0; i < 4; i++) {
        temp = (void*)data[i];
        if (temp != 0) {
            _gczoombox_entrypoint_0((s32)temp);
        }
        temp = (void*)data[i + 4];
        if (temp != 0) {
            heap_free(temp);
        }
    }
    temp = (void*)data[8];
    if (temp != 0) {
        heap_free(temp);
    }
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/gameselect/func_808070C0_chgameselect.s")
#else
// NONMATCHING: two spill slots 4 bytes low; result lands in v1 with tail move v0,v1
s32 func_808070C0_chgameselect(Actor* arg0, s32 arg1, s32 arg2)
{
    s32* data;
    s32 ret;

    if (arg1 == 0x22) {
        data = actor_getAdditionalMem(arg0, 0);
        _gczoombox_entrypoint_18(data[arg2]);
        _gczoombox_entrypoint_16(data[arg2]);
        _gczoombox_entrypoint_9(data[arg2]);
        _gczoombox_entrypoint_11(data[arg2]);
        ret = 1;
    } else {
        ret = 0;
    }
    return ret;
}
#endif

extern s32 B_80808560_chgameselect[];
extern s16 D_808084FC_chgameselect[];
s32 func_800AA194(void);
void func_800AA220(s32, s32);
void _sumultiscore_entrypoint_0(s32*, s32*, u32);
void _sumultiscore_entrypoint_1(s32*, s32*, u32);

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/gameselect/func_8080714C_chgameselect.s")
#else
// NONMATCHING: register allocation, stack slots (sp70/sp60 offsets), pointer-walk vs offset scheduling in the second loop
void func_8080714C_chgameselect(Actor* arg0, s32 (*arg1)(s32), s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6)
{
    s32* mem;
    s32 i;
    s32* p70;
    s32* p60;
    s32* pm;
    s32 sp70[4];
    s32 sp60[4];

    mem = actor_getAdditionalMem(arg0, 0);
    i = 0;
    p70 = sp70;
    if (arg0->unk6C_0 != 0) {
        p60 = sp60;
        do {
            *p70 = arg1(i);
            *p60 = i + 1;
            i++;
            p70++;
            p60++;
        } while (i < arg0->unk6C_0);
        i = 0;
    }
    if (arg6 != 0 || func_800AA194() == 0) {
        _sumultiscore_entrypoint_0(sp70, sp60, arg0->unk6C_0);
    } else {
        _sumultiscore_entrypoint_1(sp70, sp60, arg0->unk6C_0);
    }
    p70 = sp70;
    p60 = sp60;
    if (arg0->unk6C_0 != 0) {
        pm = mem;
        do {
            B_80808560_chgameselect[0] = *p60;
            B_80808560_chgameselect[1] = *p70;
            if (i > 0 && *p70 == p70[-1]) {
                B_80808560_chgameselect[2] = B_80808560_chgameselect[2];
            } else {
                B_80808560_chgameselect[2] = 4 - i;
            }
            if (*p70 == sp70[0]) {
                *(s16*)((u8*)mem + 0x24) = i + 1;
            }
            if (arg5 != 0 && !arg0->unk64_19) {
                func_800AA220(*p60 - 1, B_80808560_chgameselect[2]);
            }
            func_80803E94_chgameselect((char*)pm[4], 0x18F3, (B_80808560_chgameselect[arg2] == 1) ? arg4 : arg3, 3, B_80808560_chgameselect);
            _gczoombox_entrypoint_8(pm[0], pm[4]);
            _gczoombox_entrypoint_27((ZoomboxStruct*)pm[0], D_808084FC_chgameselect);
            i++;
            p70++;
            p60++;
            pm++;
        } while (i < arg0->unk6C_0);
    }
    if (arg5 != 0) {
        arg0->unk64_19 = 1;
    }
}
#endif

void func_808073AC_chgameselect(Actor* arg0)
{
    s32 sp3C;
    u8* mem;
    s32 temp;
    s32 x;

    sp3C = func_80106790(arg0->unk3C)->actorData[5];
    mem = actor_getAdditionalMem(arg0, 0);
    if (func_800AA0D0() == 1) {
        func_8080714C_chgameselect(arg0, func_800AA180, 1, 0x1E, 0x1F, 0, 0);
    } else {
        func_8080714C_chgameselect(arg0, func_800AA180, 2, 0x20, 0x21, 1, 0);
    }
    B_80808570_chgameselect[0] = 0x18E4;
    temp = func_800AA148();
    x = _gcfrontend_entrypoint_5(3);
    B_80808570_chgameselect[1] = temp - x;
    B_80808570_chgameselect[2] = 0x18F3;
    B_80808570_chgameselect[3] = 0x14;
    func_80803F90_chgameselect(*(char**)(mem + 0x20), 2, (GameSelectPair*)B_80808570_chgameselect);
    func_80802730_chgameselect((Unk80132ED0*)sp3C, *(s32*)(mem + 0x20));
    arg0->unk64_20 = 0;
}

void func_808074C8_chgameselect(Actor* arg0)
{
    s32 sp2C;
    u8* mem;

    sp2C = func_80106790(arg0->unk3C)->actorData[5];
    func_8080714C_chgameselect(arg0, func_800AA16C, 1, 0x1E, 0x1F, 0, 1);
    if (func_800AA240()) {
        func_80802640_chgameselect(sp2C, 0x18F3, 0);
        func_808026C8_chgameselect(sp2C, 0x16);
    } else {
        mem = actor_getAdditionalMem(arg0, 0);
        B_80808588_chgameselect[0] = func_800AA0C4() + 1;
        B_80808588_chgameselect[1] = func_800AA0D0();
        func_80803E94_chgameselect(*(char**)(mem + 0x20), 0x18F3, 0x15, 2, B_80808588_chgameselect);
        func_80802640_chgameselect(sp2C, 0, 0);
        func_80802730_chgameselect((Unk80132ED0*)sp2C, *(s32*)(mem + 0x20));
    }
    arg0->unk64_20 = 1;
}

void _gczoombox_entrypoint_34(s32);
#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/gameselect/func_808075D0_chgameselect.s")
#else
// NONMATCHING: mem kept in s0 (shared with the loop pointer) instead of v1 spilled across calls; frame 40 vs 48; jump table in .rodata
void func_808075D0_chgameselect(Actor* arg0, s32 arg1)
{
    s32* mem;
    s32* p;
    u32 i;
    u32 state;

    mem = actor_getAdditionalMem(arg0, 0);
    switch (arg1) {
    case 5:
        if (func_800AA240()) {
            if (*(s16*)((u8*)mem + 0x26) == 0) {
                func_80803CA0_chgameselect();
                *(s16*)((u8*)mem + 0x26) = 1;
            }
        }
    case 2:
        arg0->unk58 = 7.5f;
        break;
    case 3:
        p = mem;
        for (i = 0; i < arg0->unk6C_0; i++) {
            _gczoombox_entrypoint_17(*p);
            _gczoombox_entrypoint_12(*p);
            p++;
        }
        state = (u32)*(u16*)((u8*)arg0 + 0x72) >> 10;
        if (state == 2) {
            func_808074C8_chgameselect(arg0);
        } else if (state == 5) {
            func_808073AC_chgameselect(arg0);
        }
        break;
    case 4:
        p = mem;
        for (i = 0; i < arg0->unk6C_0; i++) {
            _gczoombox_entrypoint_18(*p);
            _gczoombox_entrypoint_11(*p);
            p++;
        }
        break;
    case 6:
        p = mem;
        for (i = 0; i < arg0->unk6C_0; i++) {
            _gczoombox_entrypoint_34(*p);
            p++;
        }
        break;
    }
    func_80101FDC(arg0, arg1);
}
#endif

s32 func_80807790_chgameselect(Actor* arg0, s32 arg1)
{
    s32 i;
    s32* p;

    p = actor_getAdditionalMem(arg0, 0);
    for (i = 0; i < arg0->unk6C_0; i++) {
        if (_gczoombox_entrypoint_3(p[i]) != arg1) {
            return 0;
        }
    }
    return 1;
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/gameselect/func_80807824_chgameselect.s")
#else
// NONMATCHING: register numbers only (s2/s3 swapped, temp regs)
void func_80807824_chgameselect(Actor* arg0)
{
    s32 v;
    s32* mem;
    s32 i;
    s32* p;

    mem = (s32*)actor_getAdditionalMem(arg0, 0);
    v = (func_8001211C() << 5) & 0x1FF;
    if (v >= 0x100) {
        v = 0x200 - v;
    }
    v = v / 2;
    v += 0x7F;
    B_80808590_chgameselect[2] = v;
    B_80808590_chgameselect[1] = v;
    B_80808590_chgameselect[0] = v;
    p = mem;
    for (i = 0; i < *(s16*)((u8*)mem + 0x24); i++) {
        _gczoombox_entrypoint_27((ZoomboxStruct*)p[i], B_80808590_chgameselect);
    }
}
#endif


ActorData* chgameselect_entrypoint_7()
{
    return &D_80808504_chgameselect;
}

void func_808078F0_chgameselect(Actor* arg0)
{
    arg0->unk6C_0 = 0;
}


typedef struct {
    u8 pad0[0x18];
    f32 unk18[3];
    f32 unk24;
    f32 unk28[3];
    f32 unk34;
} GameSelectActorF;

void func_80807900_chgameselect(Actor* arg0)
{
    f32 sp34[3];
    f32 sp28[3];

    if (arg0->unk70_10 != 2) {
        return;
    }
    ((GameSelectActorF*)arg0)->unk34 += ((GameSelectActorF*)arg0)->unk24 * time_getDelta();
    if (((GameSelectActorF*)arg0)->unk34 >= 1.0f) {
        ((GameSelectActorF*)arg0)->unk34 = 1.0f;
        func_80101FDC(arg0, 1);
    }
    func_800EFE50(sp34, &arg0->position[0], ((GameSelectActorF*)arg0)->unk18, ((GameSelectActorF*)arg0)->unk34);
    func_800F16AC(sp28, &arg0->rotation[0], ((GameSelectActorF*)arg0)->unk28, ((GameSelectActorF*)arg0)->unk34);
    func_800E39D8(sp34, sp28);
    event_sendToActorsOfType(0x4AB, 0x23, 0);
}

void func_808079C8_chgameselect(s32 arg0) 
{
}
#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/gameselect/func_808079D0_chgameselect.s")
#else
// NONMATCHING: result comes back in v1 with an extra `move v0,v1`
s32 func_808079D0_chgameselect(Actor* arg0, s32 arg1, GameSelectPair arg2)
{
    s32 ret;

    if (arg1 == 0x21) {
        func_80807A10_chgameselect(arg0, arg2.unk2, arg2.unk0);
        ret = 1;
    } else {
        ret = 0;
    }
    return ret;
}
#endif

void func_800E39A8(f32*, f32*);

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/gameselect/func_80807A10_chgameselect.s")
#else
// NONMATCHING: frame 80 vs 88 / stack slots, 1.0f constant loaded once vs per case, scheduling, rodata labels
void func_80807A10_chgameselect(Actor* arg0, s32 arg1, s32 arg2)
{
    f32* sp2C;
    s32* sp28;
    s32* sp24;
    s32 sp40[3];
    s32 sp34[3];
    f32 dist;

    sp2C = arg0->position;
    func_800E39A8(sp2C, arg0->rotation);
    func_800A5800(arg1);
    sp28 = (s32*)&arg0->actorData[0];
    _cadbfunc_entrypoint_0(sp28);
    sp24 = (s32*)&arg0->actorData[4];
    _cadbfunc_entrypoint_2(sp24);
    dist = ml_vec3f_distance(sp2C, (f32*)sp28);
    switch (arg2) {
    case 0:
        *(f32*)&arg0->actorData[7] = 1.0f;
        *(u16*)((u8*)arg0 + 0x6E) = (arg1 & 0x1FF) | (*(u16*)((u8*)arg0 + 0x6E) & 0xFE00);
        arg0->unk64_20 = 0;
        *(f32*)&arg0->actorData[3] = 1.0f;
        break;
    case 1:
        *(f32*)&arg0->actorData[7] = 0.0f;
        *(u16*)((u8*)arg0 + 0x6E) = (arg1 & 0x1FF) | (*(u16*)((u8*)arg0 + 0x6E) & 0xFE00);
        arg0->unk64_20 = 0;
        *(f32*)&arg0->actorData[3] = 1.0f;
        break;
    case 2:
        func_800A5800(arg0->unk6C_0);
        _cadbfunc_entrypoint_0(sp40);
        _cadbfunc_entrypoint_2(sp34);
        func_800EFE50((f32*)sp28, (f32*)sp40, (f32*)sp28, 0.3f);
        func_800F16AC((f32*)sp24, (f32*)sp34, (f32*)sp24, 0.3f);
        *(f32*)&arg0->actorData[7] = 0.0f;
        if (arg0->unk64_20) {
            dist = ml_vec3f_distance(sp2C, (f32*)sp28);
            *(f32*)&arg0->actorData[3] = 320.0f / dist;
        } else {
            *(f32*)&arg0->actorData[3] = 1.6666666f;
        }
        arg0->unk64_20 = 1;
        break;
    case 3:
        *(f32*)&arg0->actorData[7] = 0.0f;
        *(u16*)((u8*)arg0 + 0x6E) = (arg1 & 0x1FF) | (*(u16*)((u8*)arg0 + 0x6E) & 0xFE00);
        *(f32*)&arg0->actorData[3] = 1.6666666f;
        arg0->unk64_20 = 0;
        break;
    }
    if (dist < 0.01f) {
        func_80101FDC(arg0, 1);
    } else {
        func_80101FDC(arg0, 2);
    }
}
#endif
