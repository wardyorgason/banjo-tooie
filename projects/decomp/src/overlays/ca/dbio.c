#include "common.h"

extern void func_800A5630(void);
extern void func_800A5608(s32);
extern void func_800A58A8(s32, s32);
extern s32 _gsmaker_entrypoint_16(void *, s32);
extern s32 _gsmaker_entrypoint_19(void *, s32, f32 *);
extern s32 _gsmaker_entrypoint_20(void *, s32, f32 *, s32);
extern s32 _gsmaker_entrypoint_21(void *, s32, s32 *);
extern s32 _gsmaker_entrypoint_24(void *, s32, s16 *);
extern s32 _cadbfunc_entrypoint_1(f32 *);
extern s32 _cadbfunc_entrypoint_3(f32 *);
extern s32 _cadbfunc_entrypoint_5(f32 *);
extern s32 _cadbfunc_entrypoint_7(f32, f32);
extern s32 _cadbfunc_entrypoint_9(f32, f32);
extern s32 _cadbfunc_entrypoint_11(f32);
extern s32 _cadbfunc_entrypoint_13(f32);
extern s32 _cadbfunc_entrypoint_15(f32);
extern s32 _cadbfunc_entrypoint_17(s16);
extern s32 _cadbfunc_entrypoint_19(f32);
extern s32 _cadbfunc_entrypoint_21(f32);
extern s32 _cadbfunc_entrypoint_23(s32);
extern s32 _cadbfunc_entrypoint_25(s32);
extern s32 _cadbfunc_entrypoint_27(s32);
extern s32 _cadbfunc_entrypoint_31(s32);
extern s32 _cadbfunc_entrypoint_33(f32);
extern s32 _cadbfunc_entrypoint_35(s32);

void func_80800000_cadbio(void *arg0) {
    f32 sp3C[3];
    f32 sp38;
    s16 sp36;
    s32 sp30;
    s32 sp2C;
    s32 sp28;

    while (_gsmaker_entrypoint_16(arg0, 0) == 0) {
        if (_gsmaker_entrypoint_21(arg0, 1, &sp28)) {
        } else if (_gsmaker_entrypoint_21(arg0, 2, &sp2C)) {
            func_800A58A8(sp28, sp2C);
        } else if (_gsmaker_entrypoint_20(arg0, 3, sp3C, 3)) {
            if (!_cadbfunc_entrypoint_1(sp3C)) {
            }
        } else if (_gsmaker_entrypoint_20(arg0, 4, sp3C, 3)) {
            if (!_cadbfunc_entrypoint_3(sp3C)) {
            }
        } else if (_gsmaker_entrypoint_20(arg0, 5, sp3C, 3)) {
            if (!_cadbfunc_entrypoint_5(sp3C)) {
            }
        } else if (_gsmaker_entrypoint_20(arg0, 6, sp3C, 2)) {
            if (!_cadbfunc_entrypoint_7(sp3C[0], sp3C[1])) {
            }
        } else if (_gsmaker_entrypoint_20(arg0, 7, sp3C, 2)) {
            if (!_cadbfunc_entrypoint_9(sp3C[0], sp3C[1])) {
            }
        } else if (_gsmaker_entrypoint_20(arg0, 8, &sp38, 1)) {
            if (!_cadbfunc_entrypoint_11(sp38)) {
            }
        } else if (_gsmaker_entrypoint_20(arg0, 9, &sp38, 1)) {
            if (!_cadbfunc_entrypoint_13(sp38)) {
            }
        } else if (_gsmaker_entrypoint_20(arg0, 0x11, &sp38, 1)) {
            if (!_cadbfunc_entrypoint_15(sp38)) {
            }
        } else if (_gsmaker_entrypoint_24(arg0, 0xA, &sp36)) {
            if (!_cadbfunc_entrypoint_17(sp36)) {
            }
        } else if (_gsmaker_entrypoint_19(arg0, 0xB, &sp38)) {
            if (!_cadbfunc_entrypoint_19(sp38)) {
            }
        } else if (_gsmaker_entrypoint_19(arg0, 0xC, &sp38)) {
            if (!_cadbfunc_entrypoint_21(sp38)) {
            }
        } else if (_gsmaker_entrypoint_21(arg0, 0xD, &sp30)) {
            if (!_cadbfunc_entrypoint_31(sp30)) {
            }
        } else if (_gsmaker_entrypoint_21(arg0, 0xE, &sp30)) {
            if (!_cadbfunc_entrypoint_23(sp30)) {
            }
        } else if (_gsmaker_entrypoint_21(arg0, 0xF, &sp30)) {
            if (!_cadbfunc_entrypoint_25(sp30)) {
            }
        } else if (_gsmaker_entrypoint_21(arg0, 0x10, &sp30)) {
            if (!_cadbfunc_entrypoint_27(sp30)) {
            }
        } else if (_gsmaker_entrypoint_20(arg0, 0x12, &sp38, 1)) {
            if (!_cadbfunc_entrypoint_33(sp38)) {
            }
        } else if (_gsmaker_entrypoint_21(arg0, 0x13, &sp30)) {
            _cadbfunc_entrypoint_35(sp30);
        }
    }
}

void cadbio_entrypoint_0(void *arg0) {
    s32 sp24;

    func_800A5630();
    if (_gsmaker_entrypoint_21(arg0, 0x14, &sp24) == 0) {
        sp24 = 0x7D;
    }
    func_800A5608(sp24);
    while (_gsmaker_entrypoint_16(arg0, 0) == 0) {
        func_80800000_cadbio(arg0);
    }
}
