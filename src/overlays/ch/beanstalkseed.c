#include "common.h"

s32 flag_getValue(s32);
void func_800FFA88(Unk80132ED0 *);

void func_80800000_chbeanstalkseed(Actor *arg0) {
    if (flag_getValue(arg0->unk74_7 + 0x33D)) {
        func_800FFA88(arg0->unk0);
    }
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/beanstalkseed/func_8080003C_chbeanstalkseed.s")

void flag_setValueTrue(s32);
void func_800FC6B0(u32);
void inventory_incrementValue(s32);
u32 character_getActiveIndex(void);
s32 character_getTransform(s32);
s32 _subaddiedialog_entrypoint_11(Unk80132ED0 *, u32, u32, f32 *, u32);

s32 func_8080026C_chbeanstalkseed(Actor *arg0, s32 arg1, f32 arg2) {
    if (arg1 == 0x3E) {
        flag_setValueTrue(arg0->unk74_7 + 0x33D);
        func_800FC6B0(0);
        inventory_incrementValue(0x50);
        if (!flag_getValue(0x6BE)) {
            if (character_getTransform(character_getActiveIndex()) == 1) {
                _subaddiedialog_entrypoint_11(arg0->unk0, 0x1430, 6, arg0->position, 0xC);
                flag_setValueTrue(0x6BE);
            }
        }
        func_800FFA88(arg0->unk0);
        return 1;
    }
    return 0;
}

extern ActorData D_80800C00_chbeanstalkseed;
ActorData* chbeanstalkseed_entrypoint_0()
{
    return &D_80800C00_chbeanstalkseed;
}
s32 func_8010C500(Actor *);
s32 inventory_getValue(s32);
s32 character_includedInTransformMask(s32, s32);
s32 func_800F6720(s32);
s32 func_800F66F0(s32);

s32 func_80800328_chbeanstalkseed(Actor *arg0) {
    if (!func_8010C500(arg0)) {
        return 0;
    }
    if (!inventory_getValue(0x50)) {
        return 0;
    }
    if (!character_includedInTransformMask(character_getActiveIndex(), 0x201)) {
        return 0;
    }
    if (func_800F6720(character_getActiveIndex())) {
        return 0;
    }
    if (func_800F66F0(character_getActiveIndex())) {
        return 0;
    }
    return 1;
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/beanstalkseed/func_808003D8_chbeanstalkseed.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/beanstalkseed/func_80800804_chbeanstalkseed.s")

typedef struct {
    f32 v[3];
} BeanstalkVec3;

void func_80101870(Actor *, void *);
void func_800DF830(s32);
void *asset_load(s32);
void func_800DE498(void *, f32 *, f32 *, f32, s32, void *);
extern BeanstalkVec3 D_80800C48_chbeanstalkseed;

void func_80800950_chbeanstalkseed(Actor *arg0, void *arg1) {
    BeanstalkVec3 vec;

    switch (arg0->unk70_10) {
        case 1:
        case 2:
            break;
        case 4:
            func_80101870(arg0, arg1);
            if (arg0->unk7C_12) {
                vec = D_80800C48_chbeanstalkseed;
                func_800DF830(1);
                func_800DE498(arg1, arg0->position, vec.v, 1.0f, 0, asset_load(0x8CF));
            }
            break;
        default:
            func_80101870(arg0, arg1);
            break;
    }
}

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/beanstalkseed/func_80800A0C_chbeanstalkseed.s")

extern ActorData D_80800C54_chbeanstalkseed;
ActorData* chbeanstalkseed_entrypoint_1()
{
    return &D_80800C54_chbeanstalkseed;
}
