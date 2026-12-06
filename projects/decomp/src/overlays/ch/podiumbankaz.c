#include "common.h"
#include "core2/1EB3750.h"

void _subaddiefade_entrypoint_1(Actor*, s32);
s32 ability_getValue(s32);
s32 _subaddiedialog_entrypoint_1(f32* a0, u32 a1, s32 arg2);
s32 _subaddiedialog_entrypoint_11(Unk80132ED0*, u32, u32, f32*, u32);
void func_80800228_chpodiumbankaz(Unk80132ED0*, s32);
void func_80800318_chpodiumbankaz(Unk80132ED0*, s32);
void func_808003C4_chpodiumbankaz(Actor *arg0, s32 arg1);
s32 character_getTransform(s32);
s32 character_existsAtIndex(s32);
s32 func_800F7B9C(s32, u32);
s32 func_800F7CF4(s32, s32, f32*);
s32 func_800F7D38(s32, s32, f32*, f32);
void _sudeflect_entrypoint_1(f32[3], f32, f32, f32, s32);
void character_getCoords(s32, f32[3]);
void func_80101FDC(Actor*, u32);
Actor* func_80106790(Unk80132ED0 *);
void func_80800044_chpodiumbankaz(Actor *arg0);

void func_80800000_chpodiumbankaz(Actor *arg0) {
    if (ability_getValue(0x1C)) {
        _subaddiefade_entrypoint_1(arg0, 0xFF);
    } else {
        _subaddiefade_entrypoint_1(arg0, 0x87);
    }
}

void func_80800044_chpodiumbankaz(Actor *arg0) {
    if (!flag_getValue(FLAG_4F4_FTT_SPLIT_UP_PAD)) {
        if (_subaddiedialog_entrypoint_1(arg0->position, 0xFA, 0)) {
            if (_subaddiedialog_entrypoint_11(arg0->unk0, 0xD82, 0xE, arg0->position, 0)) {
                flag_setValueTrue(FLAG_4F4_FTT_SPLIT_UP_PAD);
            }
        }
    }
}

void func_808000B8_chpodiumbankaz(Actor *arg0) {
    switch (arg0->unk70_10) {
        case 1:
            func_80800044_chpodiumbankaz(arg0);
            break;
        case 2:
            func_80101FDC(arg0, 3);
            break;
        case 3:
            if (!character_existsAtIndex(arg0->unk79_4) || func_800F7B9C(arg0->unk79_4, 4) == 2) {
                func_80101FDC(arg0, 1);
            }
            break;
    }
}

void func_80800170_chpodiumbankaz(Actor *arg0) {
    switch (arg0->unk70_10) {
        case 1:
            func_80800044_chpodiumbankaz(arg0);
            break;
        case 2:
            func_80101FDC(arg0, 3);
            break;
        case 3:
            if (!character_existsAtIndex(arg0->unk79_4) || func_800F7B9C(arg0->unk79_4, 5) == 2) {
                func_80101FDC(arg0, 1);
            }
            break;
    }
}

void func_80800228_chpodiumbankaz(Unk80132ED0 *arg0, s32 arg1) {
    Actor *actor;
    s32 transform;
    f32 sp2C[3];

    if (ability_getValue(0x1C)) {
        transform = character_getTransform(arg1);
        actor = func_80106790(arg0);
        if (transform == 1 || transform == 0xA) {
            if (actor->unk70_10 == 3 || func_800F7D38(arg1, 0x3A, actor->position, actor->rotation[1]) == 2) {
                if (transform == 0xA) {
                    character_getCoords(arg1, sp2C);
                    _sudeflect_entrypoint_1(sp2C, 125.0f, 0.0f, 40.0f, 0x1C);
                }
                actor->unk79_4 = arg1;
                func_80101FDC(actor, 2);
            }
        }
    }
}

void func_80800318_chpodiumbankaz(Unk80132ED0 *arg0, s32 arg1) {
    Actor *actor;
    s32 transform;

    if (ability_getValue(0x1C)) {
        transform = character_getTransform(arg1);
        actor = func_80106790(arg0);
        if (transform == 0xB) {
            if (actor->unk70_10 == 3 || func_800F7CF4(arg1, 0x3B, actor->position) == 2) {
                actor->unk79_4 = arg1;
                func_80101FDC(actor, 2);
            }
        }
    }
}

void func_808003C4_chpodiumbankaz(Actor *arg0, s32 arg1) {
    if (arg1 == 0x1C) {
        _subaddiefade_entrypoint_1(arg0, 0xFF);
    }
}

s32 func_808003EC_chpodiumbankaz(Actor *arg0, s32 arg1, s32 arg2) {
    switch (arg1) {
        case 0x1A:
            func_808003C4_chpodiumbankaz(arg0, arg2);
            return 1;
        case 0x91:
            if (flag_getValue(FLAG3_A84_UNK)) {
                func_80800228_chpodiumbankaz(arg0->unk0, arg2);
            }
            return 1;
    }
    return 0;
}

s32 func_80800464_chpodiumbankaz(Actor *arg0, s32 arg1, s32 arg2) {
    switch (arg1) {
        case 0x1A:
            func_808003C4_chpodiumbankaz(arg0, arg2);
            return 1;
        case 0x91:
            if (flag_getValue(FLAG3_AC2_UNK)) {
                func_80800318_chpodiumbankaz(arg0->unk0, arg2);
            }
            return 1;
    }
    return 0;
}

extern ActorData D_80800500_chpodiumbankaz;
ActorData* chpodiumbankaz_entrypoint_0()
{
    return &D_80800500_chpodiumbankaz;
}
extern ActorData D_80800548_chpodiumbankaz;
ActorData* chpodiumbankaz_entrypoint_1()
{
    return &D_80800548_chpodiumbankaz;
}
