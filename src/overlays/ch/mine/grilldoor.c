#include "ch/minegrilldoor.h"
#include "ch/doormake.h"
#include "ca/pod.h"

s32 _chdoor_entrypoint_1(Actor *, s32, s32);
void _chdoor_entrypoint_0(Actor *);

extern ActorData D_80800190_chminegrilldoor;

void func_80800000_chminegrilldoor(Actor *this) {
    this->unk6C_0 = 0;
    if (_chdoormake_entrypoint_3(this, 0, 90.0f, this->scale * 220.0f, 4, 0x43B)) {
        _chdoormake_entrypoint_8(this, 2);
    }
}

s32 func_80800068_chminegrilldoor(Actor *this, s32 arg1, s32 arg2) {
    s32 idx;
    s32 m;

    if (!flag_getValue(0x43B) && arg1 >= 0x79 && arg1 < 0x7D) {
        idx = arg1 - 0x79;
        m = (idx & 2) ? 2 : 1;
        this->unk6C_0 = (this->unk6C_0 & (3 - m)) + (idx & 1) * m;
        if (this->unk6C_0 == 3) {
            flag_setValueTrue(0x43B);
            _capod_entrypoint_13(this->unk0, 0, 8, 0x10);
        }
        return 1;
    }
    return _chdoor_entrypoint_1(this, arg1, arg2);
}

void func_80800144_chminegrilldoor(Actor *this) {
    if (this->unk6C_0 == 3) {
        _chdoor_entrypoint_0(this);
    }
}

ActorData* chminegrilldoor_entrypoint_0(void) {
    return &D_80800190_chminegrilldoor;
}

