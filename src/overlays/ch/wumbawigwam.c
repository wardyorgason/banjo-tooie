#include "ch/wumbawigwam.h"

extern ActorData D_8080116C_chwumbawigwam;

void func_80800B9C_chwumbawigwam(s32 arg0, s32 arg1);

extern f32 B_808011C0_chwumbawigwam[];
extern f32 B_808011E4_chwumbawigwam[];
extern f32 B_808011F0_chwumbawigwam[];
void _sumumbofx_entrypoint_9(void*, s32);
void _sumumbofx_entrypoint_8(void*, s32);

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/wumbawigwam/func_80800000_chwumbawigwam.s")
#else
// NONMATCHING: frame 8 bytes small (spills at 0x24/0x2C vs 0x28/0x30-ish) and float literals land in .rodata instead of the overlay's R_ labels
void func_80800000_chwumbawigwam(Actor *arg0) {
    f32 sp2C;
    f32 sp24;
    f32 var_f0;
    f32 var_f2;

    if (map_getCurrent() == MAP_112_TDL_TERRYDACTYLAND) {
        if ((flag_getValue(FLAG_18A_TDL_WIGWAM_ENLARGED) != 0) && (map_getCurrent() == MAP_112_TDL_TERRYDACTYLAND)) {
            arg0->scale = 2.8f;
        } else {
            arg0->scale = 1.0f;
        }
        sp24 = func_80103EAC(arg0);
        if (character_includedInTransformMask(character_getActiveIndex(), 0x40000) != 0) {
            var_f2 = 1.0f;
        } else {
            var_f2 = 0.6f;
        }
        sp2C = var_f2;
        if (character_includedInTransformMask(character_getActiveIndex(), 0x40000) != 0) {
            var_f0 = 40.0f;
        } else {
            var_f0 = arg0->scale * 280.0f;
        }
        if (func_8010C9FC(arg0->position, (s32)(sp2C * sp24), (s32)var_f0, 0) != 0) {
            func_80800B9C_chwumbawigwam((s32)arg0, 2);
        } else {
            func_80800B9C_chwumbawigwam((s32)arg0, 3);
        }
        ml_vec3f_assign_value((f32 *)&arg0->actorData[4], 1.0f, 1.0f, 1.0f);
    }
}
#endif

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/wumbawigwam/func_80800158_chwumbawigwam.s")

extern s16 _chmumbopad_entrypoint_0(s32);
extern void _sumumbofx_entrypoint_0(Actor*, s32, s32, s16);
extern void _sumumbofx_entrypoint_1(Actor*, s32);
extern void _sumumbofx_entrypoint_2(void*);
extern void _sumumbofx_entrypoint_15(void*, f32);
extern void _sumumbofx_entrypoint_16(void*, f32);
extern void _sumumbofx_entrypoint_17(void*, f32);
extern void _sumumbofx_entrypoint_18(void*, f32);
extern void _sumumbofx_entrypoint_24(void*, f32);
extern void _sumumbofx_entrypoint_25(void*, s32, s32*);

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/wumbawigwam/func_80800B9C_chwumbawigwam.s")
#else
// NONMATCHING: frame 0x38 vs 0x40 (sp34 array 8 bytes lower), lui 0x3f80 scheduling in case 9; jump table and float rodata labels
void func_80800B9C_chwumbawigwam(s32 arg0, s32 arg1)
{
    s32 sp34[3];
    void* mem;

    switch (arg1) {
    case 4:
        _subaddieDll_entrypoint_4((Actor*)arg0, 1);
        *(u8*)(arg0 + 0x65) &= 0xFFEF;
        *(u8*)(arg0 + 0x65) &= 0xF7;
        *(u8*)(arg0 + 0x74) &= 0xFFDF;
        func_8010A800((Actor*)arg0, 2);
        break;
    case 5:
        sp34[0] = 0;
        sp34[1] = 0;
        sp34[2] = 0;
        _sumumbofx_entrypoint_0((Actor*)arg0, 1, 0x28, (s16)_chmumbopad_entrypoint_0(9));
        _sumumbofx_entrypoint_2(actor_getAdditionalMem((Actor*)arg0, 1));
        _sumumbofx_entrypoint_25(actor_getAdditionalMem((Actor*)arg0, 1), 0x7D, sp34);
        mem = actor_getAdditionalMem((Actor*)arg0, 1);
        flag_getValue(0x18A);
        _sumumbofx_entrypoint_24(mem, 1.5f);
        _sumumbofx_entrypoint_15(actor_getAdditionalMem((Actor*)arg0, 1), 3.0f);
        event_sendToActorsOfType(0x2B0, 0xBB, 9);
        _capod_entrypoint_13(((Actor*)arg0)->unk0, 0, 0xE, 0x210);
        flag_setValueTrue(0x57D);
        break;
    case 6:
        _sumumbofx_entrypoint_18(actor_getAdditionalMem((Actor*)arg0, 1), 3.0f);
        break;
    case 7:
        _sumumbofx_entrypoint_17(actor_getAdditionalMem((Actor*)arg0, 1), 4.0f);
        flag_setValueTrue(0x18A);
        break;
    case 8:
        _sumumbofx_entrypoint_17(actor_getAdditionalMem((Actor*)arg0, 1), 4.0f);
        flag_setValueFalse(0x18A);
        break;
    case 9:
        _sumumbofx_entrypoint_16(actor_getAdditionalMem((Actor*)arg0, 1), 3.0f);
        if (flag_getValue(0x18A) != 0) {
            ((Actor*)arg0)->scale = 2.8f;
        } else {
            ((Actor*)arg0)->scale = 1.0f;
        }
        *(f32*)&((Actor*)arg0)->actorData[4] = 1.0f;
        *(f32*)&((Actor*)arg0)->actorData[5] = 1.0f;
        *(f32*)&((Actor*)arg0)->actorData[6] = 1.0f;
        _chglowbo_entrypoint_6();
        break;
    case 10:
        _sumumbofx_entrypoint_1((Actor*)arg0, 1);
        func_8010A800((Actor*)arg0, 0);
        flag_setValueTrue(0x9DF);
        _subaddieDll_entrypoint_4((Actor*)arg0, 0);
        break;
    default:
        break;
    }
    func_80101FDC((Actor*)arg0, arg1);
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/wumbawigwam/func_80800E04_chwumbawigwam.s")
#else
// NONMATCHING: only scheduling; `li s1,4` and the %hi/%lo pair for B_808011F0 land in different slots
void func_80800E04_chwumbawigwam(Actor* arg0, s32 arg1)
{
    f32* p;
    f32* q;
    s32 i;
    s32 sp;

    if (actor_getAdditionalMem(arg0, 1) != NULL) {
        _sumumbofx_entrypoint_9(actor_getAdditionalMem(arg0, 1), arg1);
    }

    if ((((u32)*(u16*)((u8*)arg0 + 0x72)) >> 10) == 7 || (((u32)*(u16*)((u8*)arg0 + 0x72)) >> 10) == 8) {
        p = B_808011F0_chwumbawigwam;
        q = B_808011E4_chwumbawigwam;
        i = 4;
        do {
            ml_vec3f_copy(p, q);
            if (p[0] != 0.0f && p[1] != 0.0f) {
                if (p[2] != 0.0f) {
                    sp = 0xA0 - i * 0x1E;
                    func_800DF500(p[0], p[1], p[2]);
                    _subaddiefade_entrypoint_1(arg0, sp);
                    *(u8*)((u8*)arg0 + 0x7A) = (*(u8*)((u8*)arg0 + 0x7A) & 0xFF3F) | 0x80;
                    func_80101870(arg0, (void*)arg1);
                }
            }
            i--;
            p -= 3;
            q -= 3;
        } while (i != 0);

        ml_vec3f_copy(B_808011C0_chwumbawigwam, (f32*)&arg0->actorData[4]);
        if (((f32*)&arg0->actorData[4])[0] != 0.0f && ((f32*)&arg0->actorData[4])[1] != 0.0f && ((f32*)&arg0->actorData[4])[2] != 0.0f) {
            func_800DF500(((f32*)&arg0->actorData[4])[0], ((f32*)&arg0->actorData[4])[1], ((f32*)&arg0->actorData[4])[2]);
        }
        *(u8*)((u8*)arg0 + 0x7A) = (*(u8*)((u8*)arg0 + 0x7A) & 0xFF3F) | 0x40;
    }
    _subaddiefade_entrypoint_1(arg0, 0xFF);
    func_80101870(arg0, (void*)arg1);
    if (actor_getAdditionalMem(arg0, 1) != NULL) {
        _sumumbofx_entrypoint_8(actor_getAdditionalMem(arg0, 1), arg1);
    }
}
#endif

#pragma GLOBAL_ASM("asm/nonmatchings/overlays/ch/wumbawigwam/func_80800FEC_chwumbawigwam.s")

ActorData* chwumbawigwam_entrypoint_0()
{
    return &D_8080116C_chwumbawigwam;
}
