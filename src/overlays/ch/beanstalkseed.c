#include "common.h"

s32 flag_getValue(s32);
void func_800FFA88(Unk80132ED0 *);

void func_80800000_chbeanstalkseed(Actor *arg0) {
    if (flag_getValue(arg0->unk74_7 + 0x33D)) {
        func_800FFA88(arg0->unk0);
    }
}

typedef struct {
    f32 v[5];
} BeanstalkArr5;

typedef struct {
    f32 v[3];
} BeanstalkArr3;

s32 func_80101E4C(Actor *, f32 *);
f32 rand_fBounded(f32, f32);
void func_800C4140(u32, f32 *, u32);
extern BeanstalkArr5 D_80800BE0_chbeanstalkseed;
extern BeanstalkArr3 D_80800BF4_chbeanstalkseed;

void func_8080003C_chbeanstalkseed(Actor *arg0) {
    BeanstalkArr5 a;
    BeanstalkArr3 b;

    a = D_80800BE0_chbeanstalkseed;
    b = D_80800BF4_chbeanstalkseed;
    if (func_80101E4C(arg0, a.v)) {
        func_800C4140((((u16)(rand_fBounded(0.95f, 1.05f) * 1023.0f)) << 21) + 0xDABF0, arg0->position, 0x3E800FA);
    } else if (func_80101E4C(arg0, b.v)) {
        func_800C4140((((u16)(rand_fBounded(0.95f, 1.05f) * 1023.0f)) << 21) + 0xDACD5, arg0->position, 0x3E800FA);
    }
}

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

void func_80103140(Actor *, u32, u16);
void _subaddieDll_entrypoint_4(Actor *, u32);
void _capod_entrypoint_13(Unk80132ED0 *, Unk80132ED0 *, u32, u32);
void func_800C3F48(u32);
void func_8010A63C(Actor *);
void func_80102424(Actor *, s32);

void func_80800804_chbeanstalkseed(Actor *arg0, s32 arg1) {
    switch (arg1) {
        case 1:
            arg0->unk64_16 = 0;
            break;
        case 3:
            arg0->unk64_16 = 1;
            func_80103140(arg0, 0x8CF, arg0->unk0->unk16);
            flag_setValueTrue(arg0->unk74_7 + 0x323);
            break;
        case 4:
            _subaddieDll_entrypoint_4(arg0, 1);
            func_80103140(arg0, 0x8DD, arg0->unk0->unk16);
            arg0->unk58 = 0.0f;
            arg0->scale = 0.01f;
            _capod_entrypoint_13(arg0->unk0, NULL, arg0->unk74_7 * 2 - 0x58, 0x6810);
            arg0->unk54 = 1.0f;
            func_800C3F48(0x3FFB5C1D);
            break;
        case 5:
            flag_setValueTrue(arg0->unk74_7 + 0x325);
            _subaddieDll_entrypoint_4(arg0, 0);
            arg0->scale = 1.0f;
            func_8010A63C(arg0);
            break;
    }
    func_80102424(arg0, arg1);
}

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

void _capod_entrypoint_14(void);
s32 event_sendToActorsOfType(s32, s32, s32);
void ml_vec3f_copy(f32 dst[3], f32 src[3]);

s32 func_80800A0C_chbeanstalkseed(Actor *arg0, s32 arg1, f32 arg2) {
    switch (arg1) {
        case 0xB:
            _capod_entrypoint_14();
            event_sendToActorsOfType(0x40E, 0x4C, 0);
            return 4;
        case 0x4B:
            if (arg0->unk70_10 == 3) {
                func_80800804_chbeanstalkseed(arg0, 4);
                return 1;
            }
            return 0;
        case 0x95:
            ml_vec3f_copy((f32 *)&arg0->actorData[4], arg0->position);
            ((f32 *)arg0->actorData)[5] += 2412.0f * arg0->scale * 0.8f;
            if ((s32)arg0->unk74_7 >= 0x33 || (s32)arg0->unk74_7 < 0x35) {
                if (flag_getValue(arg0->unk74_7 + 0x325)) {
                    func_80800804_chbeanstalkseed(arg0, 5);
                    return 1;
                }
                if (flag_getValue(arg0->unk74_7 + 0x323)) {
                    func_80800804_chbeanstalkseed(arg0, 3);
                    return 1;
                }
                func_80800804_chbeanstalkseed(arg0, 1);
            }
            return 1;
    }
    return 0;
}

extern ActorData D_80800C54_chbeanstalkseed;
ActorData* chbeanstalkseed_entrypoint_1()
{
    return &D_80800C54_chbeanstalkseed;
}
