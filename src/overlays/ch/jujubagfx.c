#include "common.h"

extern ActorData D_80800470_chjujubagfx;

void _chbaddiesetup_entrypoint_0(u32*);
void _chjujubagfx_entrypoint_1(void);
void _sumumbofx_entrypoint_0(void*, s32, s32, s32);
void _sumumbofx_entrypoint_1(void*, s32);
void _sumumbofx_entrypoint_2(void*);
void _sumumbofx_entrypoint_3(void*, f32);
void _sumumbofx_entrypoint_4(void*);
void _sumumbofx_entrypoint_8(void*, s32);
void _sumumbofx_entrypoint_15(void*, f32);
void _sumumbofx_entrypoint_16(void*, f32);
void _sumumbofx_entrypoint_19(void*, void*);
void _sumumbofx_entrypoint_23(void*, f32);
void _sumumbofx_entrypoint_24(void*, f32);
void func_8010D254(f32*);
s32 func_8010D278();
void func_8008FE94(s32, f32*);
Actor* _subaddiefind_entrypoint_0(f32*, s32, s32, s32);
void _sumumbofx_entrypoint_14(void*);
s32 _sumumbofx_entrypoint_17(void*, f32);
f32 _sumumbofx_entrypoint_21(void*);
f32 _sumumbofx_entrypoint_22(void*);
void _sumumbofx_entrypoint_7(void*, f32, s32, s32, f32*, Vec3f*, Vec3f*);
void _chnewmumbo_entrypoint_0(Actor*, f32*);
Actor* func_80106790(Unk80132ED0*);
void actor_mark_delete(Actor*);
s32 func_80101FDC(Actor*, s32);
s32 flag_getValue(s32);
void flag_setValueFalse(s32);
extern Vec3f D_808004B8_chjujubagfx;
extern Vec3f D_808004C4_chjujubagfx;

void func_8080000C_chjujubagfx(Actor* arg0, s32 arg1);

ActorData* chjujubagfx_entrypoint_0()
{
    return &D_80800470_chjujubagfx;
}

void func_8080000C_chjujubagfx(Actor* arg0, s32 arg1) {
    void* temp;

    func_80101FDC(arg0, arg1);
    switch (arg1) {
    case 2:
        _sumumbofx_entrypoint_0(arg0, 1, 0xA, 0x9E4);
        temp = actor_getAdditionalMem(arg0, 1);
        _sumumbofx_entrypoint_2(temp);
        _sumumbofx_entrypoint_24(temp, 0.15f);
        _sumumbofx_entrypoint_4(temp);
        _sumumbofx_entrypoint_3(temp, 360.0f);
        _sumumbofx_entrypoint_15(temp, 0.5f);
        _sumumbofx_entrypoint_23(temp, 0.0f);
        _sumumbofx_entrypoint_19(temp, 0);
        break;
    case 4:
        flag_setValueFalse(0x9F3);
        _sumumbofx_entrypoint_16(actor_getAdditionalMem(arg0, 1), 0.5f);
        arg0->unk64_20 = 1;
        break;
    }
}

void func_80800100_chjujubagfx(Actor* arg0) {
    if (func_8010D278() != 0xD) {
        arg0->unk3C = _subaddiefind_entrypoint_0(arg0->position, 0x190, -1, 0)->unk0;
    } else {
        func_8008FE94(1, arg0->position);
    }
    *(u8*)((u8*)arg0 + 0x65) &= 0xFFEF;
    func_8080000C_chjujubagfx(arg0, 2);
}

void func_80800174_chjujubagfx(Actor* arg0) {
    if (actor_getAdditionalMem(arg0, 1)) {
        _sumumbofx_entrypoint_1(arg0, 1);
    }
}

void func_808001A8_chjujubagfx(Actor *arg0) {
    Vec3f sp4C;
    Vec3f sp40;
    void *addl;
    s32 pad;

    sp4C = D_808004B8_chjujubagfx;
    sp40 = D_808004C4_chjujubagfx;
    addl = actor_getAdditionalMem(arg0, 1);
    if (flag_getValue(0x9F3)) {
        func_8080000C_chjujubagfx(arg0, 4);
    }
    if (!(arg0->unk64_20)) {
        if (func_8010D278() != 0xD) {
            if (arg0->unk3C) {
                _chnewmumbo_entrypoint_0(func_80106790(arg0->unk3C), arg0->position);
            }
        } else {
            func_8008FE94(1, arg0->position);
        }
    }
    switch (arg0->unk70_10) {
    case 2:
        _sumumbofx_entrypoint_14(addl);
        _sumumbofx_entrypoint_7(addl, 28.0f, 0, 0xA, arg0->position, &sp40, &sp4C);
        if (_sumumbofx_entrypoint_21(addl) == 0.0f) {
            _sumumbofx_entrypoint_17(addl, 10.0f);
            func_8080000C_chjujubagfx(arg0, 3);
        }
        break;
    case 3:
        _sumumbofx_entrypoint_14(addl);
        _sumumbofx_entrypoint_7(addl, 28.0f, 0, 0xA, arg0->position, &sp40, &sp4C);
        break;
    case 4:
        _sumumbofx_entrypoint_14(addl);
        _sumumbofx_entrypoint_7(addl, 28.0f, 0, 0xA, arg0->position, &sp40, &sp4C);
        if (_sumumbofx_entrypoint_22(addl) < 0.05f) {
            actor_mark_delete(arg0);
        }
        break;
    }
}

void func_808003D4_chjujubagfx(Actor* arg0, s32 arg1) {
    _sumumbofx_entrypoint_8(actor_getAdditionalMem(arg0, 1), arg1);
}

void chjujubagfx_entrypoint_1(void) {
    f32 sp1C[3];

    func_8010D254(sp1C);
    func_80108474(0x2F9, sp1C, 0);
}

void chjujubagfx_entrypoint_2(void) {
    _chbaddiesetup_entrypoint_0((u32*)&_chjujubagfx_entrypoint_1);
}
