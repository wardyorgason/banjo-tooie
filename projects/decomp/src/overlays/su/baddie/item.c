#include "common.h"
#include "su/baddielink.h"

typedef struct {
    /* 0x00 */ u8 unk0;
    /* 0x01 */ u8 unk1;
    /* 0x02 */ u8 unk2;
    /* 0x03 */ u8 unk3;
    /* 0x04 */ s16 unk4;
    /* 0x06 */ s16 unk6;
    /* 0x08 */ s32 unk8[2];
    /* 0x10 */ f32 unk10;
} SuBaddieItem;

Unk80132ED0 *func_8008FDEC();
s32 func_8008FE14();
s32 func_800902E4(f32 *, f32, s32, Actor **);
void func_80090768(void *);
s32 func_80090818();
void inventory_addValue(s32, s32);
s32 func_800D1B34(s32);
void func_800FC660(s32);
s32 event_sendToActor(Actor *, s32, s32);
void func_80103DFC(Actor *, f32 *);
s32 _subaddielink_entrypoint_2(s32 *);
void actor_mark_delete(Actor *);
f32 time_getDelta(void);
void func_80800224_subaddieitem(Actor *arg0, SuBaddieItem *arg1, Actor *arg2);

void subaddieitem_entrypoint_0(SuBaddieItem *arg0, s32 arg1, s32 arg2, s32 arg3)
{
    arg0->unk0 = 0;
    arg0->unk4 = arg1;
    arg0->unk6 = arg2;
    arg0->unk1 = arg3;
    arg0->unk2 = 0;
    arg0->unk3 = 0;
    arg0->unk10 = 0.0f;
    _subaddielink_entrypoint_0(arg0->unk8);
}

void subaddieitem_entrypoint_1(SuBaddieItem *arg0, s32 arg1)
{
    arg0->unk2 = arg1;
}

void subaddieitem_entrypoint_2(SuBaddieItem *arg0)
{
    func_80090658(1, arg0);
    arg0->unk3 = 1;
    arg0->unk0 = 1;
    arg0->unk10 = 0.0f;
    _subaddielink_entrypoint_0(arg0->unk8);
}

s32 subaddieitem_entrypoint_3(Actor *arg0, s32 *arg1, SuBaddieItem *arg2)
{
    s32 ret;
    f32 sp30[3];
    Actor *other;

    ret = 0;
    arg2->unk10 += time_getDelta();
    switch (arg2->unk0) {
        case 1:
            if (func_800902E4(arg0->position, (f32)arg2->unk6, arg2->unk4, &arg0)) {
                if (func_8008FE14() == arg2->unk4) {
                    if (func_80090818()) {
                        if (arg1 == NULL) {
                            arg1 = (s32 *)sp30;
                            func_80103DFC(arg0, sp30);
                        }
                        _subaddielink_entrypoint_1(arg2->unk8, (s32)func_8008FDEC());
                        func_80090768(arg1);
                        arg2->unk0 = 2;
                    }
                }
            }
            break;
        case 2:
            if (!_subaddielink_entrypoint_2(arg2->unk8)) {
                func_80800224_subaddieitem(arg0, arg2, NULL);
            } else {
                other = (Actor *)_subaddielink_entrypoint_4(arg2->unk8);
                if (!other->unk64_22 && !other->unk64_23) {
                    func_80800224_subaddieitem(arg0, arg2, other);
                }
            }
            break;
        case 3:
            if (arg2->unk3) {
                func_80090658(0);
                arg2->unk3 = 0;
            }
            _subaddielink_entrypoint_0(arg2->unk8);
            arg2->unk0 = 0;
            ret = 1;
            break;
    }
    return ret;
}

void func_80800224_subaddieitem(Actor *arg0, SuBaddieItem *arg1, Actor *arg2)
{
    if (arg1->unk1 & 2) {
        func_800FC660(0xE);
    }
    if ((arg1->unk1 & 1) && arg2) {
        actor_mark_delete(arg2);
    }
    _subaddielink_entrypoint_0(arg1->unk8);
    if (arg1->unk2) {
        inventory_addValue(func_800D1B34(arg1->unk4), -arg1->unk2);
    }
    event_sendToActor(arg0, 0x2D, arg1->unk4);
    arg1->unk0 = 3;
}
