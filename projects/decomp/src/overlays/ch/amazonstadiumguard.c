#include "common.h"

typedef struct {
    u8 pad0[0x28];
    f32 unk28[3];
} ChAmazonStadiumGuardLocal;

extern s32 D_80800770_chamazonstadiumguard[];
extern s32 D_8080078C_chamazonstadiumguard[];
extern s32 D_808007A8_chamazonstadiumguard[];
extern u32 D_808007C4_chamazonstadiumguard[];
extern u32 D_808007D0_chamazonstadiumguard[];

s32 _subaddiedialog_entrypoint_7(Actor *, f32 *, s32 *);
void _subaddieaudioquick_entrypoint_4(Actor *, f32 *, u32 *, u32 *);
s32 func_8010D278();
s32 func_8010D284();
s32 func_8010CAC0(f32 *, u32);
void func_80102424(Actor *, s32);
void func_800C01A8(s16, s32);
void _capod_entrypoint_13(Unk80132ED0 *, Unk80132ED0 *, u32, u32);
s32 func_800EA090(void);
void func_801020DC(Actor *, s32);
void func_80103014(Actor *);
void _gcdialogcamera_entrypoint_3(f32 *, f32);
s32 _glcutDll_entrypoint_20();
s32 _suexpression_entrypoint_7(Actor *, u32, s16);
void _suexpression_entrypoint_8(Actor *, u32);
void _suexpression_entrypoint_12(void *, f32, f32);
void *actor_getAdditionalMem(Actor *, u32);
void func_80800488_chamazonstadiumguard(Actor *this, s32 arg1, s32 arg2);
void func_80800530_chamazonstadiumguard(Actor *this);
void func_808005CC_chamazonstadiumguard(Actor *this);
void func_80800620_chamazonstadiumguard(Actor *this);
void func_80800648_chamazonstadiumguard(Actor *this);
void _suexpression_entrypoint_10(void *, Unk80132ED0 *, u32);
s32 func_80101DDC(Actor *);
void func_80102078(Actor *, f32);
s32 _subaddieskeleton_entrypoint_2(Unk80132ED0 *, s32, f32 *);
int func_800DB9B0(void);
void ml_vec3f_copy(f32 dst[3], f32 src[3]);
s32 _chbadshad_entrypoint_2(Actor *, s32, f32, f32 *);
s32 _sudeflect_entrypoint_1(f32 *, f32, f32, f32, s32);
void _sudeflect_entrypoint_3(f32 *, f32 *, void *, void *, s32);
void _sudeflect_entrypoint_4(s32, f32 *);
extern u8 D_80800748_chamazonstadiumguard[];
extern u8 D_80800754_chamazonstadiumguard[];

extern f32 D_80800760_chamazonstadiumguard[];
extern f32 D_808006B0_chamazonstadiumguard[];

extern ActorData D_80800700_chamazonstadiumguard;
ActorData* chamazonstadiumguard_entrypoint_0()
{
    return &D_80800700_chamazonstadiumguard;
}
void func_8080000C_chamazonstadiumguard(Actor *this) {
    ((ChAmazonStadiumGuardLocal *)this)->unk28[0] = this->position[0];
    ((ChAmazonStadiumGuardLocal *)this)->unk28[1] = this->position[1];
    ((ChAmazonStadiumGuardLocal *)this)->unk28[2] = this->position[2];
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/amazonstadiumguard/func_80800028_chamazonstadiumguard.s")
#else
// NONMATCHING: the unk7C_12 test at the common tail is materialised (sll/srl) in each case instead of lw in delay slot + sll/bgez; unk70_10>=5 uses sltiu vs slti; same calls and values
void func_80800028_chamazonstadiumguard(Actor *arg0)
{
    s32 flag;
    f32 vec48[3];
    f32 vec3C[3];
    f32 scl;
    void *mem1;

    flag = 0;
    mem1 = actor_getAdditionalMem(arg0, 1);
    if (mem1 != NULL) {
        _suexpression_entrypoint_10(actor_getAdditionalMem(arg0, 1), arg0->unk0, 0);
    }
    switch (arg0->unk70_10) {
    case 1:
        flag = 1;
        func_80800530_chamazonstadiumguard(arg0);
        func_80800648_chamazonstadiumguard(arg0);
        break;
    case 2:
        flag = 1;
        if (func_80101DDC(arg0)) {
            func_80102424(arg0, 3);
        }
        break;
    case 3:
        flag = 1;
        if (!func_8010CAC0(arg0->position, 0x1F4)) {
            func_80102078(arg0, 0.5f);
            func_80102424(arg0, 1);
        } else {
            func_808005CC_chamazonstadiumguard(arg0);
        }
        break;
    case 4:
        flag = 1;
        break;
    case 5:
        if (func_80101DDC(arg0)) {
            if (_subaddieskeleton_entrypoint_2(arg0->unk0, 4, vec48)) {
                arg0->position[0] = vec48[0];
                arg0->position[2] = vec48[2];
            } else {
                arg0->position[0] = D_808006B0_chamazonstadiumguard[0];
                arg0->position[2] = D_808006B0_chamazonstadiumguard[1];
            }
            func_80103014(arg0);
            func_801020DC(arg0, 0);
            func_80102424(arg0, 6);
        }
        break;
    case 6:
        func_80800620_chamazonstadiumguard(arg0);
        func_80800648_chamazonstadiumguard(arg0);
        if (!func_800DB9B0() && !func_8010CAC0(arg0->position, 0xBB8) && !arg0->unk7C_12) {
            ml_vec3f_copy(arg0->position, (f32 *)((u8 *)arg0 + 0x28));
            func_80103014(arg0);
            func_80102424(arg0, 1);
        }
        break;
    case 7:
        func_80800648_chamazonstadiumguard(arg0);
        break;
    case 8:
        func_80800648_chamazonstadiumguard(arg0);
        break;
    default:
        break;
    }
    if (arg0->unk7C_12 != 0) {
        if (arg0->unk70_10 >= 5) {
            scl = 0.8f;
        } else {
            scl = 1.0f;
        }
        if (_chbadshad_entrypoint_2(arg0, 3, 2.5f, vec3C)) {
            if (_sudeflect_entrypoint_1(vec3C, 350.0f, 0.0f, scl * 160.0f, 10) & 2) {
                _sudeflect_entrypoint_4(9, arg0->position);
            }
        }
    }
    if (flag) {
        _sudeflect_entrypoint_3((f32 *)((u8 *)arg0 + 0x28), (f32 *)((u8 *)arg0 + 0x44), D_80800748_chamazonstadiumguard, D_80800754_chamazonstadiumguard, 2);
    }
}
#endif

void func_808002F4_chamazonstadiumguard(Actor* arg0) 
{
    if (actor_getAdditionalMem(arg0,1) != 0)
    {
        _suexpression_entrypoint_8(arg0, 1);
    }
}
s32 func_80800328_chamazonstadiumguard(Actor *this, s32 arg1, s32 arg2) {
    switch (arg1) {
        case 0x2E:
            func_80800488_chamazonstadiumguard(this, ((s16 *)&arg2)[0], ((s16 *)&arg2)[1]);
            return 1;
        case 0x52:
            _gcdialogcamera_entrypoint_3(D_80800760_chamazonstadiumguard, this->scale);
            return 1;
        case 0x95:
            if (_glcutDll_entrypoint_20()) {
                func_80102424(this, 8);
                return 1;
            }
            if (func_800EA090() == 4) {
                this->position[0] = D_808006B0_chamazonstadiumguard[0];
                this->position[2] = D_808006B0_chamazonstadiumguard[1];
                func_80103014(this);
                func_801020DC(this, 0);
                func_80102424(this, 6);
                return 1;
            }
            break;
        case 0x29:
            _suexpression_entrypoint_7(this, 1, 0x30);
            _suexpression_entrypoint_12(actor_getAdditionalMem(this, 1), 65.0f, 15.0f);
            return 1;
        case 0x2A:
            if (actor_getAdditionalMem(this, 1)) {
                _suexpression_entrypoint_8(this, 1);
                return 1;
            }
            break;
        default:
            return 0;
    }
    return 1;
}

void func_80800488_chamazonstadiumguard(Actor *this, s32 arg1, s32 arg2) {
    switch (arg1) {
        case 0xF0A:
            func_800C01A8(100, 0);
            _capod_entrypoint_13(this->unk0, NULL, 0x24, 0x2010);
            func_80102424(this, 5);
            break;
        case 0xF0C:
            func_80102424(this, 6);
            break;
        case 0xF09:
        case 0xF0B:
            func_80102424(this, 3);
            break;
    }
}

void func_80800530_chamazonstadiumguard(Actor *this) {
    if (func_8010CAC0(this->position, 500) && func_8010D284() != 5 && func_8010D284() != 10) {
        if (func_8010D278() == 8) {
            func_80102424(this, flag_getValue(0x59) ? 5 : 2);
        } else {
            func_80102424(this, 2);
        }
    }
}

void func_808005CC_chamazonstadiumguard(Actor *this) {
    if (func_8010D278() == 8) {
        _subaddiedialog_entrypoint_7(this, this->position, D_80800770_chamazonstadiumguard);
    } else {
        _subaddiedialog_entrypoint_7(this, this->position, D_8080078C_chamazonstadiumguard);
    }
}

void func_80800620_chamazonstadiumguard(Actor *this) {
    _subaddiedialog_entrypoint_7(this, this->position, D_808007A8_chamazonstadiumguard);
}

void func_80800648_chamazonstadiumguard(Actor *this) {
    _subaddieaudioquick_entrypoint_4(this, this->position, D_808007C4_chamazonstadiumguard, D_808007D0_chamazonstadiumguard);
}
