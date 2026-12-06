#include "common.h"
#include "gl/cutDll.h"

void func_80800314_chfantasyathlete(void *arg0);
int func_800F00A4(f32 *, f32, f32, f32, f32 *);
f32 func_800F1CF0(f32 *, f32 *);
f32 func_800F15F8(f32, f32, f32);
f32 ml_map_f(f32, f32, f32, f32, f32);
void func_80101CDC(Actor *, f32);
f32 func_80101F24(Actor *);
void func_80105A9C(Actor *, f32);
f32 func_800F3780(f32, s32 *, s32);
extern u16 D_80803034_chfantasyathlete[];
extern u8 D_8080315C_chfantasyathlete[];
extern u8 D_8080318C_chfantasyathlete[];
s32 _glcutDll_entrypoint_20(void);
void *actor_getAdditionalMem(Actor *, u32);
void _gspropctrl_entrypoint_11(Prop *, f32 *);
s32 func_800EA090(void);
u32 character_getActiveIndex(void);
void func_800F608C(s32, s32);
void func_8080094C_chfantasyathlete(Actor *, s32);
void func_80801654_chfantasyathlete(Actor *, u8 *);
s32 func_80801114_chfantasyathlete(s32, f32 *, f32 *, f32 *, f32, f32 *, f32 *);
void func_80801718_chfantasyathlete(Actor *);
void func_808015D8_chfantasyathlete(f32 *, f32 *, f32 *, f32 *, f32 *);
f32 func_8010CD28(Actor *);
s32 func_80016B30(s32, s32);
void func_80802D74_chfantasyathlete(Actor *);
s32 func_80802950_chfantasyathlete(Actor *);

s32 func_801015D0(Actor *);
void func_800DF744(s32, s32);
f32 func_80103EF4(Actor *);
f32 func_80103EAC(Actor *);
s32 _gcdialogcamera_entrypoint_0(s32, s32);
void _gcdialogcamera_entrypoint_3(f32 *, f32);
void func_80802D38_chfantasyathlete(Actor *);
void func_80802C94_chfantasyathlete(Actor *arg0, s32 arg1, s32 arg2);
void func_800C01A8(s16, s32);

TransformationId character_getTransform(s32);
s32 character_isStable(s32);
void character_getCoords(s32, f32[3]);
f32 func_800F549C(s32, s32);
s32 func_800F5C94(s32);
s32 timer_reachedZero_dupe(f32 *);
void func_80105834(Actor *);
s32 func_80105A5C(Actor *);
f32 func_80105B0C(Actor *, s32);
s32 func_8010C9B0(f32[3], u32);
void func_8010C908(Actor *, f32 *);
s32 func_80101DDC(Actor *);
void func_800FFA88(Unk80132ED0 *);
s32 func_80016B30(s32, s32);
s32 func_800FCCD4(s32);
u32 _gcgoto_entrypoint_1(u32, u32);
s32 func_80802730_chfantasyathlete(Actor *, s32, s32, s32, s32, s32);
s32 func_8080298C_chfantasyathlete(Actor *, f32 *, f32 *, f32 *, f32);
void func_80801974_chfantasyathlete(Actor *);
void func_80801718_chfantasyathlete(Actor *);

typedef struct {
    u8 pad00[0x24];
    f32 unk24;
    u8 pad28[0x30 - 0x28];
    f32 unk30;
    u8 pad34[0x72 - 0x34];
    u16 unk72;
} AthleteActor718;

typedef struct {
    s32 words[0x30 / 4];
} AthleteCopy48;

typedef struct {
    s32 words[0x28 / 4];
} AthleteCopy40;
void ml_getdiff_vec3f(f32 *, f32 *, f32 *);
void ml_vec3f_normalizeMagnitude(f32 *);

void func_80800000_chfantasyathlete(s32 arg0, s32 arg1) {
    if (arg1 != 0) {
        if (func_800DA9E4(0xA51, 1) == 0) {
            func_800C78CC(1);
        }
    } else {
        if (func_800DA9E4(0xA51, 0) != 0) {
            func_800C78CC(0);
        }
    }
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/fantasy/athlete/func_80800060_chfantasyathlete.s")
#else
// NONMATCHING: the same calls in the same order; the flag and spawn tests are laid out as taken-to-the-end branches in the original, here inline; frame and register picks differ
void func_80800060_chfantasyathlete(Actor *self)
{
    u8 *ex;
    Prop *props[2];
    f32 sp28[3];

    if (_glcutDll_entrypoint_20() != 0)
    {
        func_8080094C_chfantasyathlete(self, 0x22);
        return;
    }
    ex = actor_getAdditionalMem(self, 0);
    if (collectable_isSpawned(0x48, 1) != 0)
    {
        func_800FFA88(self->unk0);
        return;
    }
    func_80801654_chfantasyathlete(self, ex);
    _gccubesearch_entrypoint_9(0x47B, props, 2);
    _gspropctrl_entrypoint_11(props[0], sp28);
    _gspropctrl_entrypoint_11(props[1], (f32 *)(ex + 0x50));
    func_808015D8_chfantasyathlete(sp28, (f32 *)(ex + 0x50), (f32 *)(ex + 0x68), (f32 *)(ex + 0x5C), (f32 *)(ex + 0x74));
    if (flag_getValue(0x3DD) != 0)
    {
        if (func_800EA090() != 0x18)
        {
            func_8080094C_chfantasyathlete(self, 0x16);
        }
    }
    else
    {
        _gccubesearch_entrypoint_9(0x47A, props, 2);
        _gspropctrl_entrypoint_11(props[0], (f32 *)(ex + 0x28));
        _gspropctrl_entrypoint_11(props[1], sp28);
        func_808015D8_chfantasyathlete(sp28, (f32 *)(ex + 0x28), (f32 *)(ex + 0x40), (f32 *)(ex + 0x34), (f32 *)(ex + 0x4C));
        if (flag_getValue(0x3DC) != 0)
        {
            if (func_800EA090() != 0x17)
            {
                func_8080094C_chfantasyathlete(self, 8);
            }
        }
        else
        {
            _gccubesearch_entrypoint_9(0x478, props, 2);
            _gspropctrl_entrypoint_11(props[1], (f32 *)ex);
            _gspropctrl_entrypoint_11(props[0], sp28);
            func_808015D8_chfantasyathlete(sp28, (f32 *)ex, (f32 *)(ex + 0x18), (f32 *)(ex + 0xC), (f32 *)(ex + 0x24));
            func_8080094C_chfantasyathlete(self, 1);
        }
    }
    if (func_800EA090() == 0x17)
    {
        func_800F608C(character_getActiveIndex(), 3);
        if (flag_getValue(0x6D6) == 0)
        {
            func_8080094C_chfantasyathlete(self, 0xB);
            return;
        }
        if (flag_getValue(0x6D7) == 0)
        {
            func_8080094C_chfantasyathlete(self, 0xE);
        }
        else
        {
            func_8080094C_chfantasyathlete(self, 0xF);
        }
        flag_setValueFalse(0x6D6);
        return;
    }
    if (func_800EA090() == 0x18)
    {
        if (flag_getValue(0x6D6) == 0)
        {
            func_8080094C_chfantasyathlete(self, 0x19);
            return;
        }
        if (flag_getValue(0x6D7) == 0)
        {
            func_8080094C_chfantasyathlete(self, 0x1C);
        }
        else
        {
            func_8080094C_chfantasyathlete(self, 0x1D);
        }
        flag_setValueFalse(0x6D6);
    }
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/fantasy/athlete/func_80800314_chfantasyathlete.s")
#else
// NONMATCHING: jump table in .rodata instead of jtbl_80802DF0, stack slots 4-8 lower, scratch registers, li/move zero picks
void func_80800314_chfantasyathlete(void *arg0) {
    Actor *self;
    u8 *mem;
    s32 other;
    s32 id;
    f32 sp38[3];

    self = arg0;
    mem = actor_getAdditionalMem(self, 0);
    switch ((u32)*(u16 *)((u8 *)self + 0x72) >> 10) {
    case 1:
        id = 0;
        switch (character_getTransform(character_getActiveIndex())) {
        case 1:
            other = 0x13E1;
            id = 0x13E0;
            break;
        case 0xA:
            other = 0x13E1;
            id = 0x1454;
            break;
        case 0xB:
            other = 0x1456;
            id = 0x1455;
            break;
        }
        if (id != 0) {
            func_80802730_chfantasyathlete(self, 0x3D9, 0x1F4, (s16)id, other, 0);
        }
        if (func_800F6720(character_getActiveIndex()) != 0) {
            break;
        }
        if (flag_getValue(0x3D9) == 0) {
            break;
        }
        character_getCoords(character_getActiveIndex(), sp38);
        if (func_80801114_chfantasyathlete((s32)self, (f32 *)(mem + 0xC), (f32 *)(mem + 0x18),
                                           (f32 *)mem, *(f32 *)(mem + 0x24), sp38,
                                           (f32 *)((u8 *)self + 0x2C)) != 0) {
            func_8080094C_chfantasyathlete(self, 2);
        }
        break;
    case 2:
        if (character_isStable(character_getActiveIndex()) != 0) {
            func_8080094C_chfantasyathlete(self, 3);
        }
        break;
    case 3:
        if (timer_reachedZero_dupe(&self->unk58) != 0) {
            func_8080094C_chfantasyathlete(self, 4);
        }
        break;
    case 4:
        func_80802730_chfantasyathlete(self, 0, 0, 0x13E2, 0, 0);
        break;
    case 5:
        if (func_80802950_chfantasyathlete(self) != 0) {
            func_8080094C_chfantasyathlete(self, ((u32)*(u16 *)((u8 *)self + 0x72) >> 10) + 1);
        }
        break;
    case 6:
    case 7:
    case 20:
    case 21:
        func_80801718_chfantasyathlete(self);
        func_80105834(self);
        if (func_80105A5C(self) != 0) {
            func_8080094C_chfantasyathlete(self, ((u32)*(u16 *)((u8 *)self + 0x72) >> 10) + 1);
        }
        break;
    case 8:
        if (character_includedInTransformMask(character_getActiveIndex(), 0x200) != 0) {
            if (func_800F5C94(character_getActiveIndex()) == 0xC) {
                if (timer_reachedZero_dupe(&self->unk58) == 0) {
                    break;
                }
                if (flag_getValue(0x341) != 0) {
                    id = 0x1435;
                } else {
                    id = 0x1434;
                }
                func_80802730_chfantasyathlete(self, 0, 0x1F4, (s16)id, 0, 1);
                break;
            }
        }
        self->unk58 = 2.0f;
        func_80802730_chfantasyathlete(self, 0x3DA, 0x1F4, 0x13E3, 0x13E4, 0);
        break;
    case 11:
        self->unk54 = func_80105B0C(self, 0);
        func_80802950_chfantasyathlete(self);
        break;
    case 12:
        if (func_8080298C_chfantasyathlete(self, (f32 *)(mem + 0x34), (f32 *)(mem + 0x40),
                                           (f32 *)(mem + 0x28), *(f32 *)(mem + 0x4C)) != 0) {
            func_8080094C_chfantasyathlete(self, 0xD);
            flag_setValueTrue(0x341);
        }
        break;
    case 14:
        func_80802730_chfantasyathlete(self, 0, 0, 0x13E7, 0, 1);
        break;
    case 15:
        func_80802730_chfantasyathlete(self, 0, 0, 0x13E6, 0, 0);
        break;
    case 17:
        if (func_80802950_chfantasyathlete(self) != 0) {
            func_8080094C_chfantasyathlete(self, 0x12);
        }
        break;
    case 18:
        if (func_8010C9B0(self->position, 0x1F4) != 0) {
            if (func_80016B30(0, 1) == 0) {
                break;
            }
        }
        func_8080094C_chfantasyathlete(self, 8);
        break;
    case 19:
        if (func_80802950_chfantasyathlete(self) != 0) {
            func_8080094C_chfantasyathlete(self, 0x14);
        }
        break;
    case 22:
        if (0.0f < func_800F549C(character_getActiveIndex(), 3)) {
            func_80802730_chfantasyathlete(self, 0x448, 0x1F4, 0x1437, 0x1437, 1);
        } else {
            func_80802730_chfantasyathlete(self, 0x3DB, 0x1F4, 0x13E8, 0x13E9, 1);
        }
        break;
    case 25:
        self->unk54 = func_80105B0C(self, 0);
        func_80802950_chfantasyathlete(self);
        break;
    case 26:
        if (func_8080298C_chfantasyathlete(self, (f32 *)(mem + 0x5C), (f32 *)(mem + 0x68),
                                           (f32 *)(mem + 0x50), *(f32 *)(mem + 0x74)) != 0) {
            func_8080094C_chfantasyathlete(self, 0x1B);
        }
        break;
    case 27:
        if (func_800FCCD4(0x16) != 0) {
            break;
        }
        if (func_800FCCD4(0x17) != 0) {
            break;
        }
        _gcgoto_entrypoint_1(map_getCurrent(), 0x18);
        break;
    case 28:
        func_80802730_chfantasyathlete(self, 0, 0, 0x13EC, 0, 1);
        break;
    case 29:
        func_80802730_chfantasyathlete(self, 0, 0, 0x13EB, 0, 0);
        break;
    case 31:
        if (func_80802950_chfantasyathlete(self) != 0) {
            func_8080094C_chfantasyathlete(self, 0x20);
        }
        break;
    case 32:
        if (func_8010C9B0(self->position, 0x1F4) != 0) {
            if (func_80016B30(0, 1) == 0) {
                break;
            }
        }
        func_8080094C_chfantasyathlete(self, 0x16);
        break;
    case 33:
        func_80801718_chfantasyathlete(self);
        func_80105834(self);
        if (func_80105A5C(self) != 0) {
            func_80802D38_chfantasyathlete(self);
            func_80800000_chfantasyathlete((s32)self, 0);
            func_800FFA88(self->unk0);
        }
        break;
    case 34:
        if (func_80101DDC(self) != 0) {
            func_8080094C_chfantasyathlete(self, 0x23);
        }
        break;
    }
    func_8010C908(self, self->position);
    func_80801974_chfantasyathlete(self);
}
#endif
void func_808018B8_chfantasyathlete(Actor *, u8 *, s32, s32);
void func_80802C18_chfantasyathlete(Actor *, Unk80132ED0 *, s32, s32);
void func_8010573C(Actor *, f32);
void ml_vec3f_getVecFromYaw(f32 *, f32, f32);
void ml_vec3f_add(f32 *, f32 *);
void ml_vec3f_copy(f32 *, f32 *);
extern f32 D_80803150_chfantasyathlete[];
#define ATH_F32(a, off) (*(f32 *)((u8 *)(a) + (off)))
#define ATH_STATE(a) ((u32)*(u16 *)((u8 *)(a) + 0x72) >> 10)

void func_8080094C_chfantasyathlete(Actor *arg0, s32 arg1)
{
    u8 *mem;
    f32 sp60;
    f32 sp54[3];
    f32 sp48[3];
    f32 sp44;
    f32 sp38[3];
    f32 sp2C[3];

    mem = actor_getAdditionalMem(arg0, 0);
    if (ATH_STATE(arg0) == 0x16) {
        func_80800000_chfantasyathlete((s32)arg0, 1);
    }
    switch (arg1) {
    case 1:
        ATH_F32(arg0, 0x2C) = 1.0f;
        func_808018B8_chfantasyathlete(arg0, mem, 0, 0xA);
        ATH_F32(arg0, 0x30) = 0.0f;
        ATH_F32(arg0, 0x24) = 0.0f;
        break;
    case 2:
        func_800FC6B0(0x10);
        break;
    case 3:
        flag_setValueTrue(0x3DC);
        arg0->unk58 = 0.0f;
        break;
    case 5:
        sp60 = arg0->rotation[1];
        func_80802C18_chfantasyathlete(arg0, arg0->unk0, 0x3B, 0x2810);
        _subaddieDll_entrypoint_4(arg0, 1);
        func_8010573C(arg0, 0.0f);
        arg0->unk54 = arg0->rotation[1];
        arg0->rotation[1] = sp60;
        break;
    case 6:
        ATH_F32(arg0, 0x30) = 750.0f;
        break;
    case 7:
        func_808018B8_chfantasyathlete(arg0, mem, 1, 6);
        func_80802C18_chfantasyathlete(arg0, arg0->unk0, 0x3C, 0x2810);
        ATH_F32(arg0, 0x30) = 800.0f;
        ATH_F32(arg0, 0x24) = 800.0f;
        break;
    case 8:
        if (ATH_STATE(arg0) == 7) {
            func_808018B8_chfantasyathlete(arg0, mem, 2, 5);
        } else {
            func_808018B8_chfantasyathlete(arg0, mem, 2, 0xA);
        }
        _subaddieDll_entrypoint_4(arg0, 0);
        ATH_F32(arg0, 0x30) = 0.0f;
        ATH_F32(arg0, 0x24) = 0.0f;
        arg0->unk58 = 2.0f;
        func_80802D38_chfantasyathlete(arg0);
        break;
    case 9:
        *(u8 *)((u8 *)arg0 + 0x79) = (*(u8 *)((u8 *)arg0 + 0x79) & 0xFF0F) | 0x20;
        _subaddiedialog_entrypoint_11(arg0->unk0, 0x1412, 0xF, arg0->position, 0x6B);
        break;
    case 10:
        func_80802D38_chfantasyathlete(arg0);
        flag_setValueFalse(0x6D6);
        _gcgoto_entrypoint_1(map_getCurrent(), 0x17);
        break;
    case 11:
        character_getCoords(character_getActiveIndex(), sp48);
        ml_vec3f_getVecFromYaw(sp54, 65.0f, 200.0f);
        ml_vec3f_add(sp54, sp48);
        func_808018B8_chfantasyathlete(arg0, mem, 2, 6);
        _subaddiedialog_entrypoint_11(arg0->unk0, 0x13E5, 0xF, sp54, 0x6B);
        func_80802C94_chfantasyathlete(arg0, 2, 0);
        _subaddieDll_entrypoint_4(arg0, 1);
        func_800F7B9C(character_getActiveIndex(), 0x7F);
        break;
    case 12:
        arg0->unk64_20 = 0;
        arg0->unk64_19 = 0;
        ATH_F32(arg0, 0x2C) = 1.0f;
        ATH_F32(arg0, 0x34) = 1.0f;
        ATH_F32(arg0, 0x30) = 1050.0f;
        func_800FDC28(0x13);
        func_80802D38_chfantasyathlete(arg0);
        break;
    case 13:
        flag_setValue(0x6D7, arg0->unk64_19 == 0);
        flag_setValueTrue(0x6D6);
        _gcgoto_entrypoint_1(map_getCurrent(), 0x17);
        break;
    case 14:
        func_808018B8_chfantasyathlete(arg0, mem, 2, 0xA);
        arg0->rotation[1] = func_8010CD28(arg0);
        break;
    case 15:
        flag_setValueTrue(0x3DD);
        func_808018B8_chfantasyathlete(arg0, mem, 2, 0xA);
        arg0->rotation[1] = func_8010CD28(arg0);
        break;
    case 16:
        _subaddiedialog_entrypoint_11(arg0->unk0, 0x1413, 0xF, arg0->position, 0x6B);
        func_800F7B9C(character_getActiveIndex(), 0x80);
        break;
    case 17:
        arg0->unk54 = *(f32 *)(mem + 0x9C);
        func_80802D38_chfantasyathlete(arg0);
        break;
    case 19:
        sp44 = arg0->rotation[1];
        func_808018B8_chfantasyathlete(arg0, mem, 3, 5);
        arg0->unk54 = arg0->rotation[1];
        arg0->rotation[1] = sp44;
        func_80802C18_chfantasyathlete(arg0, arg0->unk0, 0x3D, 0x2811);
        break;
    case 20:
        _subaddieDll_entrypoint_4(arg0, 1);
        ATH_F32(arg0, 0x24) = 0.0f;
        ATH_F32(arg0, 0x30) = 750.0f;
        break;
    case 21:
        func_80802C18_chfantasyathlete(arg0, arg0->unk0, 0x3E, 0x2811);
        func_808018B8_chfantasyathlete(arg0, mem, 4, 6);
        ATH_F32(arg0, 0x30) = 750.0f;
        ATH_F32(arg0, 0x24) = 750.0f;
        func_800F7B9C(character_getActiveIndex(), 0x80);
        break;
    case 22:
        _subaddieDll_entrypoint_4(arg0, 0);
        if (ATH_STATE(arg0) == 0x15) {
            func_808018B8_chfantasyathlete(arg0, mem, 5, 5);
        } else {
            func_808018B8_chfantasyathlete(arg0, mem, 5, 0xA);
        }
        ATH_F32(arg0, 0x30) = 0.0f;
        ATH_F32(arg0, 0x24) = 0.0f;
        func_80800000_chfantasyathlete((s32)arg0, 0);
        func_80802D38_chfantasyathlete(arg0);
        break;
    case 23:
        *(u8 *)((u8 *)arg0 + 0x79) = (*(u8 *)((u8 *)arg0 + 0x79) & 0xFF0F) | 0x20;
        _subaddiedialog_entrypoint_11(arg0->unk0, 0x1414, 0xF, arg0->position, 0x6B);
        break;
    case 24:
        func_80802D38_chfantasyathlete(arg0);
        flag_setValueFalse(0x6D6);
        _gcgoto_entrypoint_1(map_getCurrent(), 0x18);
        break;
    case 25:
        character_getCoords(character_getActiveIndex(), sp2C);
        ml_vec3f_getVecFromYaw(sp38, 335.0f, 200.0f);
        ml_vec3f_add(sp38, sp2C);
        func_808018B8_chfantasyathlete(arg0, mem, 5, 6);
        _subaddiedialog_entrypoint_11(arg0->unk0, 0x13EA, 0xF, sp38, 0x6B);
        break;
    case 26:
        func_80802D38_chfantasyathlete(arg0);
        arg0->unk64_20 = 0;
        arg0->unk64_19 = 0;
        ATH_F32(arg0, 0x2C) = 1.0f;
        ATH_F32(arg0, 0x34) = 1.0f;
        _subaddieDll_entrypoint_4(arg0, 1);
        ATH_F32(arg0, 0x24) = 0.0f;
        ATH_F32(arg0, 0x30) = 1400.0f;
        func_800FDC28(0x13);
        break;
    case 27:
        flag_setValue(0x6D7, arg0->unk64_19 == 0);
        flag_setValueTrue(0x6D6);
        _gcgoto_entrypoint_1(map_getCurrent(), 0x18);
        break;
    case 28:
        func_808018B8_chfantasyathlete(arg0, mem, 5, 0xA);
        arg0->rotation[1] = func_8010CD28(arg0);
        break;
    case 29:
        func_808018B8_chfantasyathlete(arg0, mem, 5, 0xA);
        arg0->rotation[1] = func_8010CD28(arg0);
        break;
    case 30:
        func_800F82D4(character_getActiveIndex(), 0);
        _subaddiedialog_entrypoint_11(arg0->unk0, 0x1415, 0xF, arg0->position, 0x6B);
        break;
    case 31:
        arg0->unk54 = *(f32 *)(mem + 0xA8);
        break;
    case 32:
        func_80802D38_chfantasyathlete(arg0);
        break;
    case 33:
        collectable_spawnItem(0x48, 1, arg0->position, 0, 0);
        func_80802C18_chfantasyathlete(arg0, arg0->unk0, 0x40, 0x2830);
        func_808018B8_chfantasyathlete(arg0, mem, 6, 5);
        _subaddieDll_entrypoint_4(arg0, 1);
        arg0->unk58 = 1.0f;
        ATH_F32(arg0, 0x24) = 0.0f;
        ATH_F32(arg0, 0x30) = 700.0f;
        break;
    case 34:
        ml_vec3f_copy(arg0->position, D_80803150_chfantasyathlete);
        break;
    case 4:
    case 18:
    default:
        break;
    }
    func_80102424(arg0, arg1);
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/fantasy/athlete/func_80801114_chfantasyathlete.s")
#else
// NONMATCHING: stack slot of the local vector (0x2C vs 0x28) and the flag/branch layout of the d >= 0 test differ
s32 func_80801114_chfantasyathlete(s32 arg0, f32 *arg1, f32 *arg2, f32 *arg3, f32 arg4, f32 *arg5, f32 *arg6)
{
    f32 sp28[3];
    f32 d;
    s32 ret;

    if (func_800F00A4(arg2, arg4, 1000.0f, 0.0f, arg5) != 0)
    {
        ml_getdiff_vec3f(sp28, arg5, arg3);
        ml_vec3f_normalizeMagnitude(sp28);
        d = func_800F1CF0(arg1, sp28);
        ret = 0;
        if (0.0f <= d)
        {
            if (*arg6 <= 0.0f)
            {
                ret = 1;
            }
        }
        *arg6 = d;
        return ret;
    }
    *arg6 = 1.0f;
    return 0;
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/fantasy/athlete/func_808011E4_chfantasyathlete.s")
#else
// NONMATCHING: jump tables land in .rodata instead of jtbl_80802F10/24/58, the two sltiu index offsets are hoisted later, and scratch registers differ
s32 func_808011E4_chfantasyathlete(Actor *arg0, s32 arg1, s32 arg2) {
    f32 vec[4];
    s32 lo;
    s32 hi;
    u16 key;

    switch (arg1) {
    case 0x2E:
        *(u8 *)((u8 *)arg0 + 0x79) = (*(u8 *)((u8 *)arg0 + 0x79) & 0xFF0F) | 0x30;
        switch (((s16 *)&arg2)[0]) {
        case 0x13E2:
            func_8080094C_chfantasyathlete(arg0, 5);
            break;
        case 0x1434:
        case 0x1435:
            if (((s16 *)&arg2)[1] == 1) {
                func_8080094C_chfantasyathlete(arg0, 0xA);
            } else {
                func_8080094C_chfantasyathlete(arg0, 9);
            }
            break;
        case 0x1412:
            func_8080094C_chfantasyathlete(arg0, 8);
            break;
        case 0x1411:
            func_8080094C_chfantasyathlete(arg0, 8);
            break;
        case 0x13E5:
            func_8080094C_chfantasyathlete(arg0, 0xC);
            break;
        case 0x13E7:
            if (((s16 *)&arg2)[1] == 1) {
                func_8080094C_chfantasyathlete(arg0, 0xB);
            } else {
                func_8080094C_chfantasyathlete(arg0, 0x10);
            }
            break;
        case 0x1413:
            func_8080094C_chfantasyathlete(arg0, 0x11);
            break;
        case 0x13E6:
            func_800C01A8(0x6B, 0x4000);
            func_8080094C_chfantasyathlete(arg0, 0x13);
            break;
        case 0x13E8:
        case 0x13E9:
        case 0x1437:
            if (((s16 *)&arg2)[1] == 1) {
                func_8080094C_chfantasyathlete(arg0, 0x18);
            } else {
                func_8080094C_chfantasyathlete(arg0, 0x17);
            }
            break;
        case 0x1414:
            func_8080094C_chfantasyathlete(arg0, 0x16);
            break;
        case 0x13EA:
            func_8080094C_chfantasyathlete(arg0, 0x1A);
            break;
        case 0x13EC:
            if (((s16 *)&arg2)[1] == 1) {
                func_8080094C_chfantasyathlete(arg0, 0x19);
            } else {
                func_8080094C_chfantasyathlete(arg0, 0x1E);
            }
            break;
        case 0x1415:
            func_8080094C_chfantasyathlete(arg0, 0x20);
            break;
        case 0x13EB:
            func_8080094C_chfantasyathlete(arg0, 0x21);
            break;
        case 0x1454:
        case 0x1455:
        case 0x1456:
        case 0x13E0:
        case 0x13E1:
        case 0x13E3:
        case 0x13E4:
            func_80802D38_chfantasyathlete(arg0);
            break;
        }
        return 1;
    case 0x52:
        vec[0] = func_80103EF4(arg0);
        vec[1] = func_80103EAC(arg0);
        vec[2] = func_80103EAC(arg0);
        vec[3] = vec[0] * 0.25f;
        _gcdialogcamera_entrypoint_3(vec, arg0->scale);
        return 1;
    case 0x57:
        lo = arg2 & 0xFFFF;
        hi = (arg2 & 0xFFFF0000) >> 16;
        if (_gcdialogcamera_entrypoint_0(lo, hi) != 0) {
            func_80802C94_chfantasyathlete(arg0, lo, hi);
            return 2;
        }
        return 1;
    case 0x1F:
        func_801015D0(arg0);
        key = D_80803034_chfantasyathlete[((u32)*(u16 *)((u8 *)arg0 + 0x72) >> 10) * 4];
        switch (key) {
        case 0x3F9:
        case 0x3FA:
        case 0x3FD:
        case 0x3FE:
            func_800DF744(3, 0);
            func_800DF744(4, 1);
            break;
        case 0x3FB:
        case 0x3FC:
        case 0x3FF:
        case 0x400:
            func_800DF744(3, 1);
            func_800DF744(4, 2);
            break;
        }
        return 1;
    }
    return 0;
}
#endif

void ml_getdiff_vec3f(f32 *, f32 *, f32 *);
void ml_vec3f_normalizeMagnitude(f32 *);
void ml_vec3f_sum(f32 *, f32 *, f32 *);
void ml_vec3f_apply_scale(f32 *, f32);
f32 ml_vec3f_distance(f32 *, f32 *);

void func_808015D8_chfantasyathlete(f32 *arg0, f32 *arg1, f32 *arg2, f32 *arg3, f32 *arg4) {
    ml_getdiff_vec3f(arg3, arg0, arg1);
    ml_vec3f_normalizeMagnitude(arg3);
    ml_vec3f_sum(arg2, arg1, arg0);
    ml_vec3f_apply_scale(arg2, 0.5f);
    *arg4 = ml_vec3f_distance(arg1, arg0) * 0.5f;
}

s32 _gspropctrl_entrypoint_8(Prop *);
void _gspropctrl_entrypoint_11(Prop *, f32 *);
s32 _gspropctrl_entrypoint_12(Prop *);
s32 _glsplinefind_entrypoint_3(f32 *);

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/fantasy/athlete/func_80801654_chfantasyathlete.s")
#else
// NONMATCHING: frame 8 bytes short and saved-register/spill-slot picks differ
void func_80801654_chfantasyathlete(Actor *arg0, u8 *arg1) {
    Prop *props[10];
    f32 vec[4];
    Prop **end;
    Prop **p;
    u8 *e;
    s32 i;
    s32 n;

    n = _gccubesearch_entrypoint_9(0x479, props, 10);
    if (n <= 0) {
        return;
    }
    end = props + n;
    p = props;
    do {
        i = _gspropctrl_entrypoint_8(*p) - 0x32;
        _gspropctrl_entrypoint_11(*p, vec);
        e = arg1 + i * 4;
        *(f32 *)(e + 0x94) = (f32)_gspropctrl_entrypoint_12(*p);
        *(s32 *)(e + 0x78) = _glsplinefind_entrypoint_3(vec);
        p++;
    } while (p < end);
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/fantasy/athlete/func_80801718_chfantasyathlete.s")
#else
// NONMATCHING: frame 152 vs 144 and table/copy stack slots differ; the key test is laid out the other way round, and a multiply operand order differs
void func_80801718_chfantasyathlete(Actor *arg0)
{
    AthleteActor718 *self;
    u8 sp38[0x28];
    u8 sp60[0x30];
    u16 key;
    f32 f;

    self = (AthleteActor718 *)arg0;
    self->unk24 = func_800F15F8(self->unk24, self->unk30, 50.0f);
    key = D_80803034_chfantasyathlete[((u32)self->unk72 >> 10) * 4];
    if (key == 0x3FA)
    {
        *(AthleteCopy48 *)sp60 = *(AthleteCopy48 *)D_8080315C_chfantasyathlete;
        f = ml_map_f(self->unk24, 250.0f, 1000.0f, 1.25f, 0.5f);
        func_80101CDC(arg0, f);
        f = func_800F3780(func_80101F24(arg0), (s32 *)sp60, 6);
        func_80105A9C(arg0, self->unk24 * f);
        return;
    }
    if (key == 0x3FC)
    {
        *(AthleteCopy40 *)sp38 = *(AthleteCopy40 *)D_8080318C_chfantasyathlete;
        f = ml_map_f(self->unk24, 250.0f, 800.0f, 1.5f, 0.75f);
        func_80101CDC(arg0, f);
        f = func_800F3780(func_80101F24(arg0), (s32 *)sp38, 5);
        func_80105A9C(arg0, self->unk24 * f);
    }
}
#endif

void *func_800D7520(s32);
void func_801058C4(Actor *, s32, f32, u32);

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/fantasy/athlete/func_808018B8_chfantasyathlete.s")
#else
// NONMATCHING: frame 8 bytes too big (spill offsets) and temp register picks
void func_808018B8_chfantasyathlete(Actor *arg0, u8 *arg1, s32 arg2, s32 arg3) {
    s32 s;
    s32 flag;

    s = arg3 & 0xFF;
    flag = s & 2;
    if (flag != 0) {
        func_800C7A68(func_800D7520(*(s32 *)(arg1 + arg2 * 4 + 0x78)), 0.0f, (s32 *)((u8 *)arg0 + 4));
    }
    func_801058C4(arg0, *(s32 *)(arg1 + arg2 * 4 + 0x78), 0.0f, flag ? 0 : 1);
    if ((s & 8) != 0) {
        arg0->rotation[1] = *(f32 *)(arg1 + arg2 * 4 + 0x94);
    }
}
#endif

f32 rand_fBounded(f32, f32);
s32 func_80101E14(Actor *, f32);
void func_800C4140(u32, f32 *, u32);

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/fantasy/athlete/func_80801974_chfantasyathlete.s")
#else
// NONMATCHING: only the redundant move of the converted u32 into a temp (14 places), register picks, delay-slot order of ctc1/sll and .rodata vs jtbl/R_ labels differ
#define ATH_SFX(lo, hi, k) func_800C4140((((u32)(rand_fBounded(lo, hi) * 1023.0f)) << 21) + (k), arg0->position, 0x4B000FA)

void func_80801974_chfantasyathlete(Actor *arg0)
{
    switch (D_80803034_chfantasyathlete[arg0->unk70_10 * 4]) {
    case 0x3F9:
        if (func_80101E14(arg0, 0.06f) || func_80101E14(arg0, 0.26f) || func_80101E14(arg0, 0.46f)) {
            ATH_SFX(1.1f, 1.2f, 0x1B5E23);
        }
        if (func_80101E14(arg0, 0.17f) || func_80101E14(arg0, 0.37f) || func_80101E14(arg0, 0.57f)) {
            ATH_SFX(1.1f, 1.2f, 0x1B5E24);
        }
        if (func_80101E14(arg0, 0.7f)) {
            ATH_SFX(0.95f, 1.05f, 0x1B5E26);
        }
        break;
    case 0x3FA:
        if (func_80101E14(arg0, 0.45f) || func_80101E14(arg0, 0.95f)) {
            ATH_SFX(0.9f, 1.1f, 0x1F4404);
        }
        if (func_80101E14(arg0, 0.4f)) {
            ATH_SFX(1.25f, 1.35f, 0xBBD8A);
        }
        if (func_80101E14(arg0, 0.9f)) {
            ATH_SFX(1.25f, 1.35f, 0x1F58B);
        }
        break;
    case 0x3FD:
        if (func_80101E14(arg0, 0.05f)) {
            ATH_SFX(0.95f, 1.05f, 0x1B5E26);
        }
        if (func_80101E14(arg0, 0.42f)) {
            ATH_SFX(0.75f, 0.85f, 0x1B5E1F);
        }
        if (func_80101E14(arg0, 0.66f)) {
            ATH_SFX(0.75f, 0.85f, 0x1B5E1F);
        }
        break;
    case 0x3FE:
        if (func_80101E14(arg0, 0.32f)) {
            ATH_SFX(0.55f, 0.65f, 0x1B5E1E);
        } else if (func_80101E14(arg0, 0.1f)) {
            ATH_SFX(0.95f, 1.05f, 0x1B5E25);
        }
        break;
    case 0x3FC:
        if (func_80101E14(arg0, 0.1f)) {
            ATH_SFX(1.1f, 1.2f, 0x138E23);
        }
        if (func_80101E14(arg0, 0.17f)) {
            func_800C4140(0x7FF38CD5, arg0->position, 0x4B000FA);
        }
        if (func_80101E14(arg0, 0.7f)) {
            ATH_SFX(1.25f, 1.35f, 0x9C58B);
        }
        break;
    case 0x3FF:
        if (func_80101E14(arg0, 0.1f) || func_80101E14(arg0, 0.42f) || func_80101E14(arg0, 0.6f)) {
            func_800C4140(0x665B5E1F, arg0->position, 0x4B000FA);
        }
        break;
    case 0x400:
        if (func_80101E14(arg0, 0.34f)) {
            ATH_SFX(0.55f, 0.65f, 0x1B5E1E);
        }
        break;
    case 0x3FB:
        break;
    }
}
#undef ATH_SFX
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/fantasy/athlete/func_80802730_chfantasyathlete.s")
#else
// NONMATCHING: same calls in the same order on every path; branch layout (bnez/beqz swapped, early returns inline) and the flags/mode locals' registers differ
s32 func_80802730_chfantasyathlete(Actor *self, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5)
{
    s32 flags;
    s32 v;
    s32 mode;

    flags = ((arg5 == 0) ? 1 : 0x40) | 0xE;
    mode = ((u32)*(u8 *)((u8 *)self + 0x79)) >> 4;
    if (mode == 0)
    {
        v = 1;
        if (arg2 != 0)
        {
            v = func_8010C9B0(self->position, arg2);
        }
        if (v == 0)
        {
            return 0;
        }
        if (character_isStable(character_getActiveIndex()) == 0)
        {
            return 0;
        }
        self->unk54 = func_8010CD28(self);
        self->unk50 = self->rotation[1];
        if (arg1 == 0)
        {
            *(u8 *)((u8 *)self + 0x79) = (*(u8 *)((u8 *)self + 0x79) & 0xFF0F) | 0x10;
            _subaddiedialog_entrypoint_11(self->unk0, (s16)arg3, flags, self->position, 0x6B);
            func_80802D74_chfantasyathlete(self);
            return 1;
        }
        if (flag_getValue(arg1) == 0)
        {
            *(u8 *)((u8 *)self + 0x79) = (*(u8 *)((u8 *)self + 0x79) & 0xFF0F) | 0x10;
            flag_setValueTrue(arg1);
            _subaddiedialog_entrypoint_11(self->unk0, (s16)arg3, flags, self->position, 0x6B);
            func_80802D74_chfantasyathlete(self);
            return 1;
        }
        if (func_80016B30(0, 1) == 0)
        {
            return 0;
        }
        *(u8 *)((u8 *)self + 0x79) = (*(u8 *)((u8 *)self + 0x79) & 0xFF0F) | 0x10;
        _subaddiedialog_entrypoint_11(self->unk0, (s16)arg4, flags, self->position, 0x6B);
        func_80802D74_chfantasyathlete(self);
        return 1;
    }
    if (mode == 1)
    {
        if (func_80802950_chfantasyathlete(self) != 0)
        {
            *(u8 *)((u8 *)self + 0x79) = (*(u8 *)((u8 *)self + 0x79) & 0xFF0F) | 0x20;
        }
        return 1;
    }
    if (mode == 2)
    {
        return 1;
    }
    if (mode == 3)
    {
        self->unk54 = self->unk50;
        if (func_80802950_chfantasyathlete(self) != 0)
        {
            *(u8 *)((u8 *)self + 0x79) = (*(u8 *)((u8 *)self + 0x79) & 0xFF0F);
            return 0;
        }
        return 1;
    }
    return 0;
}
#endif

void func_80102BAC(Actor *, f32, f32, f32);
s32 func_80102CCC(Actor *);

s32 func_80802950_chfantasyathlete(Actor *arg0) {
    func_80102BAC(arg0, 0.2f, 0.1f, 10.0f);
    return func_80102CCC(arg0);
}


#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/fantasy/athlete/func_8080298C_chfantasyathlete.s")
#else
// NONMATCHING: the only remaining difference is the 0.9f constant (.rodata here vs the R_8080302C late_rodata label); the calls and their order match
s32 func_8080298C_chfantasyathlete(Actor *self, f32 *arg1, f32 *arg2, f32 *arg3, f32 arg4)
{
    f32 vec[3];
    s32 r;

    func_80801718_chfantasyathlete(self);
    func_80105834(self);
    character_getCoords(character_getActiveIndex(), vec);
    if ((*(u32 *)((u8 *)self + 0x64) & 0x80000) == 0)
    {
        if (vec[1] < arg2[1] - 150.0f)
        {
            if (character_isStable(character_getActiveIndex()) == 0)
            {
                func_800F7ECC(character_getActiveIndex(), 3, 0);
                func_800FDC28(0);
                if ((*(u32 *)((u8 *)self + 0x64) & 0x100000) == 0)
                {
                    func_800FC6B0(0x17);
                    *(u8 *)((u8 *)self + 0x65) |= 0x08;
                }
                return 1;
            }
        }
        r = func_80801114_chfantasyathlete((s32)self, arg1, arg2, arg3, arg4, vec, (f32 *)((u8 *)self + 0x2C));
        if (r != 0)
        {
            func_800FDC28(0);
            func_800FC6B0(0x16);
            *(u8 *)((u8 *)self + 0x65) |= 0x10;
        }
    }
    if ((*(u32 *)((u8 *)self + 0x64) & 0x100000) == 0)
    {
        if (vec[1] < arg2[1] - 150.0f)
        {
            if (character_isStable(character_getActiveIndex()) == 0)
            {
                func_800F7ECC(character_getActiveIndex(), 3, 0);
                func_800FDC28(0);
                func_800FC6B0(0x17);
                *(u8 *)((u8 *)self + 0x65) |= 0x08;
                return 1;
            }
        }
        r = func_80801114_chfantasyathlete((s32)self, arg1, arg2, arg3, arg4, self->position, (f32 *)((u8 *)self + 0x34));
        if (r != 0)
        {
            func_800FDC28(0);
            func_800FC6B0(0x17);
            *(u8 *)((u8 *)self + 0x65) |= 0x08;
        }
    }
    if (((*(u32 *)((u8 *)self + 0x64) & 0x100000) == 0) && ((*(u32 *)((u8 *)self + 0x64) & 0x80000) == 0))
    {
        return 0;
    }
    func_800F7ECC(character_getActiveIndex(), 3, 0);
    ((AthleteActor718 *)self)->unk24 = ((AthleteActor718 *)self)->unk24 * 0.9f;
    if (func_800FCCD4(0x16) != 0)
    {
        return 0;
    }
    if (func_800FCCD4(0x17) != 0)
    {
        return 0;
    }
    return 1;
}
#endif

void _capod_entrypoint_2(Unk80132ED0 *, u32, s32);
void _capod_entrypoint_6(Unk80132ED0 *, s32, s32);

void func_80802C18_chfantasyathlete(Actor *arg0, Unk80132ED0 *arg1, s32 arg2, s32 arg3) {
    switch (arg0->actorData[0]) {
    case 0:
        _capod_entrypoint_2(arg0->unk0, 0x2B, 0x10);
    case 1:
        arg0->actorData[0] = 2;
    case 2:
        _capod_entrypoint_6(arg1, arg2, arg3);
        break;
    }
}

void _capod_entrypoint_2(Unk80132ED0 *, u32, s32);
void _capod_entrypoint_6(Unk80132ED0 *, s32, s32);
void _capod_entrypoint_7(s32, s32);
void _capod_entrypoint_8(s32);
void _gcdialogcamera_entrypoint_6(Unk80132ED0 *);
void _gcdialogcamera_entrypoint_8(void);

void func_80802C94_chfantasyathlete(Actor *arg0, s32 arg1, s32 arg2) {
    switch (arg0->actorData[0]) {
    case 0:
        _capod_entrypoint_2(arg0->unk0, 0x2B, 0);
    case 2:
        _capod_entrypoint_8(1);
        arg0->actorData[0] = 1;
        arg1 = 2;
        arg2 = 1;
        _gcdialogcamera_entrypoint_6(arg0->unk0);
        _gcdialogcamera_entrypoint_8();
    case 1:
        _capod_entrypoint_7(arg1, arg2);
        break;
    }
}

void _capod_entrypoint_3(u32, Actor *);

void func_80802D38_chfantasyathlete(Actor *arg0) {
    if (arg0->actorData[0] != 0) {
        _capod_entrypoint_3(0, arg0);
        arg0->actorData[0] = 0;
    }
}

void func_80802C94_chfantasyathlete(Actor *arg0, s32 arg1, s32 arg2);

void func_80802D74_chfantasyathlete(Actor *arg0) {
    if (arg0->actorData[0] != 1) {
        func_80802C94_chfantasyathlete(arg0, 2, 0);
    }
}

void func_80802DA8_chfantasyathlete(void *arg0) {
    if (_glcutDll_entrypoint_20() != 0) {
        func_80800314_chfantasyathlete(arg0);
    }
}

extern ActorData D_808031B4_chfantasyathlete;
ActorData* chfantasyathlete_entrypoint_0()
{
    return &D_808031B4_chfantasyathlete;
}
