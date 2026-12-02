#include "common.h"

typedef struct {
    s16 unk0;
    s16 unk2;
    s32 (*unk4)(Actor *);
} ChWeatherEntry;

extern ChWeatherEntry D_80800410_chweather[];

void func_8010D254(f32 *);
s32 func_8010C500(Actor *);
s32 func_800B7C10(void);
s32 func_800B7C54(void);
s32 func_800B7CA4(void);
void func_800B7D28(void);
void func_800B7DC8(void);
void func_800B90C8(void);
void func_800B90E8(void);
void _fxleaves_entrypoint_5(s32);
void _fxleaves_entrypoint_6(s32);
void _fxrain_entrypoint_6(s32, f32, f32, f32, f32);
void _fxrain_entrypoint_7(s32);
void _fxrain_entrypoint_8(s32);

void func_80800138_chweather(Actor *this, s32 state);

s32 func_80800000_chweather(Actor *this) {
    return 1;
}

s32 func_8080000C_chweather(Actor *this) {
    f32 pos[3];

    func_8010D254(pos);
    return pos[2] < -1700.0f;
}

s32 func_80800050_chweather(Actor *this) {
    f32 pos[3];

    func_8010D254(pos);
    return 1700.0f < pos[2];
}

s32 func_80800094_chweather(Actor *this) {
    f32 pos[3];

    func_8010D254(pos);
    return 1700.0f < pos[0];
}

extern ActorData D_80800440_chweather;
ActorData* chweather_entrypoint_0()
{
    return &D_80800440_chweather;
}
extern ActorData D_80800488_chweather;
ActorData* chweather_entrypoint_1()
{
    return &D_80800488_chweather;
}
extern ActorData D_808004D0_chweather;
ActorData* chweather_entrypoint_2()
{
    return &D_808004D0_chweather;
}
extern ActorData D_80800518_chweather;
ActorData* chweather_entrypoint_3()
{
    return &D_80800518_chweather;
}
extern ActorData D_80800560_chweather;
ActorData* chweather_entrypoint_4()
{
    return &D_80800560_chweather;
}
extern ActorData D_808005A8_chweather;
ActorData* chweather_entrypoint_5()
{
    return &D_808005A8_chweather;
}
extern ActorData D_808005F0_chweather;
ActorData* chweather_entrypoint_6()
{
    return &D_808005F0_chweather;
}
extern ActorData D_80800638_chweather;
ActorData* chweather_entrypoint_7()
{
    return &D_80800638_chweather;
}
void func_80800138_chweather(Actor *this, s32 state) {
    s32 rain;
    ChWeatherEntry *entry;

    if (state == 3) {
        _fxleaves_entrypoint_5(func_800B7C10());
    }
    if (this->unk70_10 == 3) {
        _fxleaves_entrypoint_6(func_800B7C10());
    }
    if (state == 4) {
        rain = func_800B7C54();
        entry = D_80800410_chweather + (s32)(this->unk6C_9 - 0x204);
        _fxrain_entrypoint_7(rain);
        if (entry->unk2 != 0) {
            _fxrain_entrypoint_6(rain, 5.0f, 30.0f, 5.0f, 30.0f);
        }
    }
    if (this->unk70_10 == 4) {
        _fxrain_entrypoint_8(func_800B7C54());
    }
    if (state == 5) {
        func_800B7CA4();
        func_800B90C8();
    }
    if (this->unk70_10 == 5) {
        func_800B7CA4();
        func_800B90E8();
    }
    this->unk70_10 = state;
}

void func_808002A8_chweather(Actor *this) {
    ChWeatherEntry *entry;

    entry = D_80800410_chweather + (s32)(this->unk6C_9 - 0x204);
    if (this->unk70_10 == 2) {
        if (entry->unk4(this)) {
            func_80800138_chweather(this, entry->unk0);
        }
    }
    if (this->unk70_10 != 2) {
        if (!entry->unk4(this)) {
            func_80800138_chweather(this, 2);
        }
    }
}

void func_8080035C_chweather(Actor *this) {
    if (func_8010C500(this)) {
        func_800B7D28();
    }
}

void func_8080038C_chweather(Actor *this) {
    if (func_8010C500(this)) {
        func_800B7DC8();
    }
}

s32 func_808003BC_chweather(Actor *this, s32 arg1, s32 arg2) {
    if (arg1 == 0x95) {
        func_80800138_chweather(this, 2);
        return 1;
    }
    return 0;
}
