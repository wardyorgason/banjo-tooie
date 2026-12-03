#include "common.h"
#include "core2/1EB2840.h"

typedef struct {
    u8 pad0[8];
    f32 unk8;
    u8 padC[0x10];
    f32 unk1C;
    u8 pad20[0xC];
    f32 unk2C;
    u8 pad30[4];
    f32 unk34;
} SubAddieBounce;

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/su/baddie/bounce/subaddiebounce_entrypoint_0.s")

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/su/baddie/bounce/subaddiebounce_entrypoint_1.s")

s32 subaddiebounce_entrypoint_2(SubAddieBounce *arg0) {
    f32 delta;

    delta = time_getDelta();
    if ((arg0->unk1C < arg0->unk8) || (0.0f < arg0->unk2C)) {
        arg0->unk8 = arg0->unk8 + arg0->unk2C * delta;
        if (arg0->unk8 < arg0->unk1C) {
            arg0->unk8 = arg0->unk1C;
            arg0->unk2C = arg0->unk2C * -0.5f;
            return 1;
        }
        arg0->unk2C = arg0->unk2C + arg0->unk34 * delta;
        return 0;
    }
    return 1;
}
