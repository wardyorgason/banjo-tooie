#include "common.h"
#include "gc/cubesearch.h"
#include "gs/propctrl.h"
#include "core2/1EC8070.h"

s32 _gccubesearch_entrypoint_14(s32, s32);
s32 _gspropctrl_entrypoint_12(Prop *);

s32 ncstart_entrypoint_0(s32 arg0, f32 *arg1, f32 *arg2) {
    Prop *prop;
    s32 var_a3;

    var_a3 = 0x29;
    if (func_800A9C98()) {
        if ((arg0 > 0) && (arg0 < 9)) {
            var_a3 = arg0 + 0xAD;
        }
    } else {
        if ((arg0 > 0) && (arg0 < 0x29)) {
            var_a3 = arg0 + 0x29;
        }
    }
    prop = (Prop *)_gccubesearch_entrypoint_14(var_a3, 0);
    if (prop != NULL) {
        _gspropctrl_entrypoint_11(prop, arg1);
        ml_vec3f_assign_value(arg2, 0.0f, ml_normalizeAngle_f((f32)_gspropctrl_entrypoint_12(prop) - 180.0f), 0.0f);
        return TRUE;
    }
    return FALSE;
}
