#include "common.h"

s32 _glcrc_entrypoint_1(s32, s32);
s32 _gleeprom_entrypoint_1(s32, void *, s32);
s32 _gleeprom_entrypoint_2(s32, s32, s32);
s32 _glglobaldata_entrypoint_1(s32);

extern s32 D_80079D70[];
extern u8 B_80800270_glgamestore[];

s32 func_80800000_glgamestore(s32 arg0, s32 arg1)
{
    s32 ret;

    ret = _glcrc_entrypoint_1(arg0, arg1);
    if (ret != 0) {
        ret = 3;
    }
    return ret;
}

s32 func_80800030_glgamestore(s32 arg0)
{
    return arg0 << 7;
}

s32 func_80800038_glgamestore(arg0)
    s32 arg0;
{
    return func_80800030_glgamestore(2) + arg0 * 0x1C0;
}

s32 func_8080006C_glgamestore(s32 arg0, s32 arg1, s32 arg2)
{
    s32 ret = 0;

    if (_gleeprom_entrypoint_2(arg0, arg1, arg2)) {
        ret = 2;
    }
    if (ret == 0) {
        ret = func_80800000_glgamestore(arg1, arg2);
    }
    return ret;
}

s32 glgamestore_entrypoint_0(s32 arg0, s32 arg1)
{
    return func_8080006C_glgamestore(func_80800038_glgamestore(arg0), arg1, 0x1C0);
}

s32 glgamestore_entrypoint_1(s32 arg0, s32 arg1)
{
    s32 ret;

    ret = func_8080006C_glgamestore(func_80800030_glgamestore(arg0), arg1, 0x80);
    if (ret == 0) {
        if (!_glglobaldata_entrypoint_1(arg1)) {
            ret = 2;
        }
    }
    return ret;
}

s32 func_8080013C_glgamestore(s32 arg0, s32 arg1, s32 arg2)
{
    s32 ret = 0;

    if (D_80079D70[0x1EC / 4] == 2) {
        if (_gleeprom_entrypoint_1(arg0, arg1, arg2)) {
            ret = 1;
        }
    }
    return ret;
}

s32 glgamestore_entrypoint_2(s32 arg0, s32 arg1)
{
    return func_8080013C_glgamestore(func_80800038_glgamestore(arg0), arg1, 0x1C0);
}

s32 glgamestore_entrypoint_3(s32 arg0, s32 arg1)
{
    return func_8080013C_glgamestore(func_80800030_glgamestore(arg0), arg1, 0x80);
}

s32 func_808001E0_glgamestore(s32 arg0)
{
    s32 ret = 0;

    if (_gleeprom_entrypoint_1(arg0, B_80800270_glgamestore, 8)) {
        ret = 1;
    }
    return ret;
}

void glgamestore_entrypoint_4()
{
    func_808001E0_glgamestore(func_80800038_glgamestore());
}

s32 glgamestore_entrypoint_5(s32 arg0)
{
    return func_808001E0_glgamestore(func_80800030_glgamestore(arg0));
}
