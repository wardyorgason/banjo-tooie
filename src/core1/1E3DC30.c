#include "common.h"

typedef struct {
    /* 0x0 */ u8 pad0[0x30];
    /* 0x30 */ u32 unk30;
} Struct_1E3DC30;

void func_8002ACE0(void *, s32, s32, s32, s32, s32);

#pragma GLOBAL_ASM("asm/nonmatchings/core1/1E3DC30/func_80026100.s")

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core1/1E3DC30/func_80026188.s")
#else
// NONMATCHING: original spills both args to the frame and reloads them, and has a dead b/nop tail; same call and constants
void func_80026188(s32 arg0, s32 arg1) {
    func_8002ACE0((void *)arg0, 0, 0xB0, arg1, 0xFC, 0);
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core1/1E3DC30/func_800261D0.s")
#else
// NONMATCHING: original spills both args to the frame and reloads them, and has a dead b/nop tail; same call and constants
void func_800261D0(Struct_1E3DC30 *arg0, s32 arg1) {
    arg0->unk30 |= 1 << arg1;
    func_8002ACE0(arg0, 0, 0xB0, arg1, 0xFC, 0xFF);
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core1/1E3DC30/func_80026238.s")
#else
// NONMATCHING: original spills every arg to the frame and reloads them, and has a dead b/nop tail; same call and constants
void func_80026238(s32 arg0, s32 arg1, u8 arg2, s32 arg3) {
    func_8002ACE0((void *)arg0, 0, 0xB0, arg1, 0xFF, arg2);
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core1/1E3DC30/func_8002628C.s")
#else
// NONMATCHING: original spills every arg to the frame and reloads them, and has a dead b/nop tail; same call and constants
void func_8002628C(s32 arg0, s32 arg1, u8 arg2) {
    func_8002ACE0((void *)arg0, 0, 0xB0, arg1, 0x41, arg2);
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core1/1E3DC30/func_800262DC.s")
#else
// NONMATCHING: original spills every arg to the frame and reloads them, and has a dead b/nop tail; same call and constants
void func_800262DC(s32 arg0, s32 arg1, u8 arg2) {
    func_8002ACE0((void *)arg0, 0, 0xB0, arg1, 0xFC, arg2);
}
#endif
