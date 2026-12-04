#include "common.h"
#include "core2/anctrl.h"
#include "core2/1EB5980.h"

typedef struct {
    s16 unk0;
    s16 unk2;
    u8 unk4;
    u8 unk5;
    u8 pad6[2];
    s16 unk8;
    u8 padA[0xA];
} Struct_80136D88;

typedef struct {
    f32 unk0;
    union {
        u32 unk4;
        struct {
            u16 pad4;
            u16 unk6;
        };
    };
} Struct_80124740;

extern Struct_80124740 D_80124740[];

Struct_80136D88 *func_80104148(s32);
void *func_80104200(s16);
void *func_80104268(s16 *);
void func_801042D8(s16 *);
void func_800ADFE0(s16);
s16 func_800AE020(void);
void func_80100E18(s16);
void func_8008B4A8(AnimCtrl *, s32);

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EE73D0/func_8010DAE0.s")
#else
// NONMATCHING: frame 0x38 not 0x30 (the table pointer spills to sp+0x24, original sp+0x20); all else identical
void func_8010DAE0(AnimCtrl *arg0, s32 arg1)
{
    Struct_80124740 *p;
    s32 flags;

    p = &D_80124740[arg1];
    flags = p->unk6;
    anctrl_reset(arg0);
    anctrl_setIndex(arg0, p->unk4 >> 18);
    anctrl_setDuration(arg0, p->unk0);
    if (flags & 1) {
        anctrl_setPlaybackType(arg0, 2);
        func_8008B4A8(arg0, (flags & 0x100) ? 0 : 1);
    }
    if (flags & 2) {
        anctrl_setPlaybackType(arg0, 1);
    }
    if (flags & 4) {
        anctrl_setPlaybackType(arg0, 3);
    }
    if (flags & 8) {
        func_8008B188(arg0, 1);
    }
    if (flags & 0x10) {
        func_8008B188(arg0, 0);
    }
    if (flags & 0x800) {
        func_8008B188(arg0, rand_percentChance(0.5f) ? 1 : 0);
    }
    if (flags & 0x40) {
        func_8008B10C(arg0, 0.0f);
    }
    if (flags & 0x80) {
        func_8008B10C(arg0, 0.999f);
    }
    if (flags & 0x400) {
        func_8008B10C(arg0, rand_f());
    }
    anctrl_start(arg0);
}
#endif

void func_8010DC50(s32 arg0)
{
    Struct_80136D88 *p;

    p = func_80104148(arg0);
    if (p->unk4 == 0) {
        func_8010DAE0(func_80104268(&p->unk2), arg0);
        p->unk0 = func_800AE020();
    }
    p->unk4++;
}

void func_8010DCB4(s32 arg0)
{
    Struct_80136D88 *p;

    p = func_80104148(arg0);
    if (p->unk4 > 0) {
        p->unk4--;
        if (p->unk4 == 0) {
            func_801042D8(&p->unk2);
            func_800ADFE0(p->unk0);
            p->unk0 = 0;
            if (p->unk8 != 0) {
                func_80100E18(p->unk8);
                p->unk8 = 0;
            }
        }
    }
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EE73D0/func_8010DD20.s")
#else
// NONMATCHING: frame 72 vs 64, spill slots shifted; &D_80124740[arg1] is rebuilt after the call (original spills the finished pointer), register numbers
typedef struct {
    s16 unk0;
    s16 unk2;
    u8 unk4;
    u8 unk5;
    u8 unk6;
    u8 pad7;
    s16 unk8;
    u8 padA[2];
    s32 unkC;
    s32 unk10;
} Local8010DD20;

typedef struct {
    u16 v;
    u8 pad2[6];
} Local80124744;

extern Local80124744 D_80124744[];
s32 func_8008C200(s16, void *, s32);
void func_800AE598(s32, void *);
void func_800DF714(s32);
void func_800DF818(s32);
s32 func_800AE080(s16);
GraphicsBuffers *graphics_getGraphicsBuffer(void);
s32 func_80100A74(s32, s32);
u8 func_80100D24(void *, s32, s32, s32, s32, s32);
s32 func_801015D0(Actor *);
void func_800DF72C(s32);
void *func_800B27E0(void *);

void func_8010DD20(Actor *arg0, s32 arg1, s32 arg2)
{
    Local8010DD20 *slot;
    Struct_80124740 *ent;
    void *anim;
    void *tmp;
    GraphicsBuffers *gb;

    slot = (Local8010DD20 *)func_80104148(arg1);
    func_801015D0(arg0);
    if (arg0->unk74_27) {
        anim = func_80104200(slot->unk2);
        if (anim != 0) {
            if (slot->unk0 != 0) {
                if (slot->unk5 == 0) {
                    func_8008B304(anim);
                    tmp = func_800B27E0((void *)arg2);
                    func_8008C200(slot->unk0, tmp, func_8008AEDC(anim));
                    if ((D_80124744[arg1].v & 3) == 2) {
                        gb = graphics_getGraphicsBuffer();
                        slot->unk10 = (s32)(gb->mtx + 1);
                        func_800AE598(func_800AE080(slot->unk0), &gb->mtx);
                    }
                }
                ent = &D_80124740[arg1];
                func_800DF72C(func_800AE080(slot->unk0));
                switch (ent->pad4 & 3) {
                case 1:
                    if (slot->unk8 == 0) {
                        slot->unk8 = func_80100D24((void *)arg2, arg0->unk0->unk14, 2, 0, arg0->unk0->unk16, 0);
                        slot->unkC = *(s32 *)(arg2 + 0x28);
                    }
                    func_800DF818(func_80100A74(slot->unk8, slot->unk6));
                    if (slot->unk5 != 0) {
                        *(s32 *)(arg2 + 0x28) = 0;
                    } else {
                        *(s32 *)(arg2 + 0x28) = slot->unkC;
                    }
                    break;
                case 2:
                    func_800DF714(slot->unk10);
                    break;
                }
            }
        }
        slot->unk5 = 1;
    }
}
#endif

void func_8010DEFC(void)
{
    s32 i;

    for (i = 0; i < 0xB; i++) {
        func_80104148(i)->unk5 = 0;
    }
}

void func_8010DF3C(void)
{
    s32 i;
    Struct_80136D88 *p;

    for (i = 0; i < 0xB; i++) {
        p = func_80104148(i);
        if (p->unk2 != 0) {
            func_8008ADE4(func_80104200(p->unk2));
        }
    }
}

void func_8010DF98(void)
{
    s32 i;
    Struct_80136D88 *p;

    for (i = 0; i < 0xB; i++) {
        p = func_80104148(i);
        if ((p->unk4 != 0) || (p->unk2 != 0) || (p->unk8 != 0)) {
            p->unk4 = 0;
            p->unk2 = 0;
            p->unk8 = 0;
        }
        if (p->unk0 != 0) {
            func_800ADFE0(p->unk0);
            p->unk0 = 0;
        }
    }
}
