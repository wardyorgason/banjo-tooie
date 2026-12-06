#include "common.h"
#include "core2/1EB2840.h"
#include "core2/1EB3750.h"
#include "core2/1EDB4D0.h"
#include "core2/1EE4020.h"

typedef struct {
    f32 unk0;
    u8 pad4[0x10];
    f32 unk14;
} ArchGrillData;

#define ARCHGRILL_DATA(a) ((ArchGrillData *)(a)->actorData)

void func_80800000_chlavaarchgrill(Actor *this)
{
    ARCHGRILL_DATA(this)->unk14 = this->position[1];
    flag_setMultipleValue(0xA1A, 0, 3);
    func_8010A800(this, 2);
}

typedef struct {
    u8 unk0;
    u8 pad1;
    u16 unk2;
    u8 unk4;
    u8 unk5;
    u8 unk6;
    u8 unk7;
    u8 unk8;
    u8 unk9;
} ArchGrillEntry;

extern ArchGrillEntry D_80800610_chlavaarchgrill[];
void _capod_entrypoint_13(Unk80132ED0*, Unk80132ED0*, u32, u32);
void _capod_entrypoint_14(void);

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/lava/archgrill/func_80800044_chlavaarchgrill.s")
#else
// NONMATCHING: loop end pointer (&D[12]) recomputed per iteration in the original vs multu here; ret/e spill slots differ
s32 func_80800044_chlavaarchgrill(Actor *this, u32 arg1, u32 arg2)
{
    ArchGrillEntry *e;
    s32 n;
    s32 flag = flag_getMultipleValue(0xA1A, 3);
    u32 a = (u32)*(u16 *)((u8 *)this + 0x76) >> 7;
    s32 ret;

    n = 12;

    for (e = D_80800610_chlavaarchgrill; e < &D_80800610_chlavaarchgrill[n]; e++) {
        if (e->unk0 == a && e->unk2 == arg1 && ((u32)*(u16 *)((u8 *)this + 0x72) >> 10) == e->unk5 && e->unk4 == arg2
            && e->unk9 == flag) {
            ret = 1;
            func_80101FDC(this, e->unk6);
            if (e->unk7 != 0) {
                if (e->unk4 != 0) {
                    _capod_entrypoint_14();
                    _capod_entrypoint_13(this->unk0, NULL, e->unk7, 0x2010);
                    ret = 4;
                } else {
                    _capod_entrypoint_13(this->unk0, NULL, e->unk7, 0x10);
                }
            }
            switch (e->unk8) {
                case 1:
                    ARCHGRILL_DATA(this)->unk0 = 0.75f;
                    break;
                case 2:
                    flag_setMultipleValue(0xA1A, 1, 3);
                    event_sendToActorsOfType(0x288, 0x61, 0);
                    break;
                case 3:
                    ARCHGRILL_DATA(this)->unk0 = 0.75f;
                    flag_setMultipleValue(0xA1A, 2, 3);
                    break;
                case 4:
                    flag_setMultipleValue(0xA1A, 3, 3);
                    event_sendToActorsOfType(0x288, 0x5D, 0);
                    break;
                case 5:
                    ARCHGRILL_DATA(this)->unk0 = 0.75f;
                    flag_setMultipleValue(0xA1A, 4, 3);
                    break;
            }
            return ret;
        }
    }
    return 0;
}
#endif

void func_80800288_chlavaarchgrill(Actor *this, u32 arg1)
{
    if (timer_reachedZero(&ARCHGRILL_DATA(this)->unk0)) {
        func_80101FDC(this, arg1);
        this->unk58 = 2.0f;
    }
}

extern u32 D_80800688_chlavaarchgrill[];
extern s32 D_80800698_chlavaarchgrill[];
f32 func_800F12D4(f32, f32, f32, f32, f32);
s32 _subaddieaudioloop_entrypoint_4(Actor *, f32 *, u32, u32 *);
void _subaddieaudioquick_entrypoint_2(Actor *, f32 *, s32 *);

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/lava/archgrill/func_808002D0_chlavaarchgrill.s")
#else
// NONMATCHING: x/2.0f emitted as x*0.5f, mul operand order, frame size 72 vs 64 (spill slots); jtbl label vs .rodata
void func_808002D0_chlavaarchgrill(Actor *this)
{
    s32 r3;
    s32 r6;
    s32 r9;
    s32 r11;
    f32 y;
    f32 h;

    switch ((u32)*(u16 *)((u8 *)this + 0x72) >> 10) {
        case 2:
            func_80800288_chlavaarchgrill(this, 3);
            break;
        case 3:
            r3 = timer_reachedZero(&this->unk58);
            y = *(f32 *)((u8 *)this + 0x2C);
            this->position[1] = func_800F12D4(this->unk58, 0.0f, 2.0f, y + 190.0f * this->scale / 2.0f, y);
            _subaddieaudioloop_entrypoint_4(this, this->position, 1, D_80800688_chlavaarchgrill);
            if (r3) {
                func_80101FDC(this, 4);
            }
            break;
        case 5:
            func_80800288_chlavaarchgrill(this, 6);
            break;
        case 6:
            r6 = timer_reachedZero(&this->unk58);
            y = *(f32 *)((u8 *)this + 0x2C);
            h = 190.0f * this->scale;
            this->position[1] = func_800F12D4(this->unk58, 0.0f, 2.0f, y + h, y + h / 2.0f);
            _subaddieaudioloop_entrypoint_4(this, this->position, 1, D_80800688_chlavaarchgrill);
            if (r6) {
                func_80101FDC(this, 7);
                _subaddieaudioquick_entrypoint_2(this, this->position, D_80800698_chlavaarchgrill);
            }
            break;
        case 8:
            func_80800288_chlavaarchgrill(this, 9);
            break;
        case 9:
            r9 = timer_reachedZero(&this->unk58);
            y = *(f32 *)((u8 *)this + 0x2C);
            this->position[1] = func_800F12D4(this->unk58, 2.0f, 0.0f, y + 190.0f * this->scale / 2.0f, y);
            _subaddieaudioloop_entrypoint_4(this, this->position, 1, D_80800688_chlavaarchgrill);
            if (r9) {
                func_80101FDC(this, 1);
                _subaddieaudioquick_entrypoint_2(this, this->position, D_80800698_chlavaarchgrill);
            }
            break;
        case 10:
            if (timer_reachedZero(&ARCHGRILL_DATA(this)->unk0)) {
                func_80101FDC(this, 0xB);
                this->unk58 = 4.0f;
            }
            break;
        case 11:
            r11 = timer_reachedZero(&this->unk58);
            y = *(f32 *)((u8 *)this + 0x2C);
            this->position[1] = func_800F12D4(this->unk58, 0.0f, 4.0f, y + 190.0f * this->scale, y);
            _subaddieaudioloop_entrypoint_4(this, this->position, 1, D_80800688_chlavaarchgrill);
            if (r11) {
                func_80101FDC(this, 0xC);
            }
            break;
        case 4:
        case 7:
            break;
    }
}
#endif

extern ActorData D_808006A4_chlavaarchgrill;
ActorData* chlavaarchgrill_entrypoint_0()
{
    return &D_808006A4_chlavaarchgrill;
}
