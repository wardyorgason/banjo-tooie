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

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/amazonstadiumguard/func_80800028_chamazonstadiumguard.s")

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
