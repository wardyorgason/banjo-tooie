#include "bs/drone/suckunder.h"
#include "ba/anim.h"
#include "ba/data.h"
#include "ba/physics.h"
#include "ba/timer.h"
#include "core2/1E6F080.h"
#include "core2/1E72EA0.h"
#include "core2/1E77A20.h"
#include "core2/1E78BF0.h"
#include "core2/1EC8070.h"

void func_80800000_bsdronesuckunder(PlayerState *self) {
    f32 vec[3];
    ml_vec3f_assign_value(vec, 0.0f, -333.3333f, 0.0f);
    func_8009BA9C(self, vec);
}

void bsdronesuckunder_entrypoint_0(s32 arg0)
{
    func_800961A0(arg0,0);
}

void bsdronesuckunder_entrypoint_1(PlayerState *self) {
    f32 duration;
    AssetId anim;
    _badata_entrypoint_4(self, &anim, &duration);
    baanim_playForDuration_loopSmooth(self, anim, duration);
    func_8009FFD8(self, 1, 1, 3, 8);
    _batimer_set(self, 10, 0.3f);
    func_800961A0(self, 1);
    func_80800000_bsdronesuckunder(self);
}

void bsdronesuckunder_entrypoint_2(PlayerState *self) {
    s32 next = func_8009E6EC(self);
    if (next == 0x26 || next == 0x51 || next == 0x52 || next == 0x6A) {
        func_80099B94(self);
    } else {
        func_80099AA8(self);
    }
}

void bsdronesuckunder_entrypoint_3(PlayerState *self) {
    _batimer_decrement(self, 10);
    if (_batimer_get(self, 10) != 0.0f) {
        func_80800000_bsdronesuckunder(self);
    } else {
        func_8009BA9C(self, NULL);
    }
}
