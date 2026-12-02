#include "common.h"

s32 func_800BEC1C();
s32 func_800BEC28(s32);
s32 _glzone_entrypoint_4(s32, s32);
s32 _glzone_entrypoint_5(s32, f32 *, s32);

void subaddiezone_entrypoint_0(Actor *this) {
    if (!this->unk70_18) {
        this->unk78 = _glzone_entrypoint_5(func_800BEC28(0), this->position, this->unk78);
    }
}

s32 subaddiezone_entrypoint_1(Actor *this) {
    return _glzone_entrypoint_4(func_800BEC1C(), this->unk78);
}
