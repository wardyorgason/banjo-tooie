#include "gc/introtext.h"

typedef struct {
    u32 map : 10;
    u32 text : 16;
    u32 unk : 6;
} GcIntroTextEntry;

extern GcIntroTextEntry D_80800250_gcintrotext[199];
extern u16 D_8080056C_gcintrotext[26];

s32 map_getCurrent(void);
GcIntroTextEntry *func_808000C8_gcintrotext(s32 map);
s32 func_808001AC_gcintrotext(s32 map);

void gcintrotext_entrypoint_0()
{
    flag_setValueTrue(FLAG2_6CB_UNK);
}

s32 gcintrotext_entrypoint_1(void)
{
    if (func_800DA9E4(0x6CB, 0)) {
        return 1;
    }
    return 0;
}

s32 gcintrotext_entrypoint_2(s32 map, s32 *text, s32 *arg2)
{
    GcIntroTextEntry *entry;

    if (map == -1) {
        map = map_getCurrent();
    }
    entry = func_808000C8_gcintrotext(map);
    if (entry == NULL) {
        return -1;
    }
    *text = entry->text;
    *arg2 = entry->unk;
    return func_808001AC_gcintrotext(map);
}

GcIntroTextEntry *func_808000C8_gcintrotext(s32 map)
{
    s32 i;

    for (i = 0; i < 199; i++) {
        if (map == D_80800250_gcintrotext[i].map) {
            return &D_80800250_gcintrotext[i];
        }
    }
    return NULL;
}

s32 func_808001AC_gcintrotext(s32 map)
{
    s32 i;

    for (i = 0; i < 26; i++) {
        if (map == D_8080056C_gcintrotext[i]) {
            return 0;
        }
    }
    return 1;
}
