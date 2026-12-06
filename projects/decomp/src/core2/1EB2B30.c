#include "core2/1EB2B30.h"
#include "core2/1ECE0B0.h"
#include "gl/cutDll.h"

void func_800F8E78();
s32 func_800F89BC();
void _glcutDll_entrypoint_12(s32);
void func_800F9070(s32, s32);
s32 func_800F8AA4();
s32 func_800F8DA8(s32);
void func_800F78C8(s32, u32);

void func_800D9240(void) {
    s32 pad;
    s32 sp18;

    func_800F8E78();
    sp18 = func_800F89BC();
    _glcutDll_entrypoint_10(func_800F8A5C(sp18));
    func_800F9070(sp18, 1);
    _glcutDll_entrypoint_12(1);
}

void func_800D9290(void) {
    s32 i;

    for (i = 0; i < character_getMaxCharacters(); i++) {
        if (character_existsAtIndex(i)) {
            func_800F8EE4(i);
        }
    }
}

void func_800D92EC(void) {
}

void func_800D92F4(void) {
    s32 sp1C;

    sp1C = func_800F8AA4();
    if (func_800F8DA8(sp1C)) {
        func_800F8E78(sp1C);
    }
}

void func_800D9330(u32 arg0) {
    s32 i;

    for (i = 0; i < character_getMaxCharacters(); i++) {
        if (character_existsAtIndex(i)) {
            func_800F78C8(i, arg0);
        }
    }
}
