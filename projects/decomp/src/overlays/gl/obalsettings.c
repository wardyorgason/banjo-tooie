#include "gl/globalsettings.h"

typedef struct {
    s16 unk0;
    s16 unk2;
} GlobalSettingsEntry;

extern GlobalSettingsEntry D_80800560_glglobalsettings[];

void set_widescreen(s32);
void func_80015670(s32, s32);
void func_80012F0C(s32);
void func_80012F34(s32, s32);
s32 _glgamestore_entrypoint_1(s32, void *);
s32 _glgamestore_entrypoint_3(s32, void *);
void _glgamestore_entrypoint_5(s32);
void _glglobaldata_entrypoint_2(void *);
void _glglobaldata_entrypoint_3(void *);
void _glglobaldata_entrypoint_4(void *);

void *func_80800084_glglobalsettings();
s32 func_808000A4_glglobalsettings(s32 arg0, void *arg1);
void func_80800114_glglobalsettings(s32 arg0);
s32 func_80800168_glglobalsettings(void **arg0);
s32 glglobalsettings_entrypoint_3();
void glglobalsettings_entrypoint_4(s32 arg0);
void glglobalsettings_entrypoint_5(s32 *arg0, s32 *arg1);
void glglobalsettings_entrypoint_6(s32 arg0, s32 arg1);
s32 glglobalsettings_entrypoint_7(void);
void glglobalsettings_entrypoint_8(s32 arg0);

void glglobalsettings_entrypoint_0(void) {
    glglobalsettings_entrypoint_4(0);
    glglobalsettings_entrypoint_6(0, 0);
    glglobalsettings_entrypoint_8(1);
}

void func_80800034_glglobalsettings(void) {
    s32 sp24;
    s32 sp20;

    glglobalsettings_entrypoint_4(glglobalsettings_entrypoint_3());
    glglobalsettings_entrypoint_8(glglobalsettings_entrypoint_7());
    glglobalsettings_entrypoint_5(&sp24, &sp20);
    glglobalsettings_entrypoint_6(sp24, sp20);
}

void *func_80800084_glglobalsettings()
{
    return heap_alloc(0x80);
}

s32 func_808000A4_glglobalsettings(s32 arg0, void *arg1) {
    s32 i;
    s32 ret;

    i = 3;
    do {
        ret = _glgamestore_entrypoint_1(arg0, arg1);
        if (ret == 0) {
            break;
        }
        i--;
    } while (i != 0);
    if (ret != 0) {
        _glglobaldata_entrypoint_4(arg1);
    }
    return ret;
}

void func_80800114_glglobalsettings(s32 arg0) {
    s32 i;

    for (i = 0; i != 2; i++) {
        if (i != arg0) {
            _glgamestore_entrypoint_5(i);
        }
    }
}

s32 func_80800168_glglobalsettings(void **arg0) {
    void *buf;
    s32 res;
    s32 i;
    s32 cnt;
    void *tmp;

    buf = func_80800084_glglobalsettings();
    res = -1;
    i = 0;
    cnt = 0;
    for (; i != 2; i++) {
        if (func_808000A4_glglobalsettings(i, buf) == 0) {
            tmp = buf;
            buf = *arg0;
            cnt++;
            res = i;
            *arg0 = tmp;
        }
    }
    if (cnt >= 2) {
        func_80800114_glglobalsettings(res);
    }
    heap_free(buf);
    return res;
}

void glglobalsettings_entrypoint_1(void) {
    s32 pad;
    void *buf;

    buf = func_80800084_glglobalsettings();
    if (func_80800168_glglobalsettings(&buf) == -1) {
        glglobalsettings_entrypoint_0();
    } else {
        _glglobaldata_entrypoint_2(buf);
        func_80800034_glglobalsettings();
    }
    heap_free(buf);
}

s32 func_80800278_glglobalsettings(s32 arg0, void *arg1) {
    void *buf;
    s32 i;
    s32 ret;

    i = 3;
    buf = func_80800084_glglobalsettings();
    do {
        ret = _glgamestore_entrypoint_3(arg0, arg1);
        if (ret == 0) {
            func_808000A4_glglobalsettings(arg0, buf);
        }
    } while (ret != 0 && --i != 0);
    heap_free(buf);
    return ret;
}

s32 glglobalsettings_entrypoint_2(void) {
    s32 ret;
    s32 res;
    s32 i;
    void *buf;

    if (!flag_getValue(0xD54)) {
        return 0;
    }
    buf = func_80800084_glglobalsettings();
    res = func_80800168_glglobalsettings(&buf);
    _glglobaldata_entrypoint_3(buf);
    for (i = 0; i != 2; i++) {
        if (i != res) {
            break;
        }
    }
    ret = func_80800278_glglobalsettings(i, buf);
    if (ret == 0) {
        func_80800114_glglobalsettings(i);
        flag_setValueFalse(0xD54);
    }
    heap_free(buf);
    return ret;
}

s32 glglobalsettings_entrypoint_3()
{
    return flag_getValue(GFLAG_BB9_WIDESCREEN_ENABLED);
}

void glglobalsettings_entrypoint_4(s32 arg0) {
    set_widescreen(arg0);
    flag_setValue(0xBB9, arg0 ? 1 : 0);
}

void glglobalsettings_entrypoint_5(s32 *arg0, s32 *arg1) {
    *arg0 = flag_getMultipleValue(0xBBA, 6) - 0x20;
    *arg1 = flag_getMultipleValue(0xBC0, 6) - 0x28;
}

void glglobalsettings_entrypoint_6(s32 arg0, s32 arg1) {
    func_80015670(arg0, arg1);
    arg0 += 0x20;
    arg1 += 0x28;
    if (arg0 >= 0x40) {
        arg0 = 0x3F;
    }
    if (arg1 >= 0x40) {
        arg1 = 0x3F;
    }
    flag_setMultipleValue(0xBBA, arg0, 6);
    flag_setMultipleValue(0xBC0, arg1, 6);
}

s32 glglobalsettings_entrypoint_7(void) {
    return flag_getMultipleValue(0xBC6, 2);
}

void glglobalsettings_entrypoint_8(s32 arg0) {
    func_80012F0C(D_80800560_glglobalsettings[arg0].unk0);
    func_80012F34(0, D_80800560_glglobalsettings[arg0].unk2);
    func_80012F34(1, D_80800560_glglobalsettings[arg0].unk2);
    flag_setMultipleValue(0xBC6, arg0, 2);
}
