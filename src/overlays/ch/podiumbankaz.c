#include "common.h"
#include "core2/1EB3750.h"

void _subaddiefade_entrypoint_1(Actor*, s32);
s32 ability_getValue(s32);
s32 _subaddiedialog_entrypoint_1(f32* a0, u32 a1, s32 arg2);
s32 _subaddiedialog_entrypoint_11(Unk80132ED0*, u32, u32, f32*, u32);
void func_80800228_chpodiumbankaz(Unk80132ED0*, s32);
void func_80800318_chpodiumbankaz(Unk80132ED0*, s32);
void func_808003C4_chpodiumbankaz(Actor *arg0, s32 arg1);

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

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/podiumbankaz/func_808000B8_chpodiumbankaz.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/podiumbankaz/func_80800170_chpodiumbankaz.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/podiumbankaz/func_80800228_chpodiumbankaz.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/podiumbankaz/func_80800318_chpodiumbankaz.s")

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
