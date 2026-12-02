#include "core2/1EDED00.h"
#include "vector.h"
extern s32 D_80136ED8;
extern FreeList* D_80136EC0;
extern FreeList* D_80136ED0;

typedef struct {
    s32 pad0_11 : 21;
    s32 unk0_1 : 10;
    s32 pad0_0 : 1;
    u8 pad4[0x8];
    f32 unkC;
    f32 unk10;
    f32 unk14;
    u8 unk18_7 : 1;
    u8 pad18_0 : 7;
    u8 pad19[0xE];
    u8 pad27_6 : 2;
    u8 unk27_5 : 1;
    u8 pad27_0 : 5;
} Unk80105494;

void* func_80105494(Actor* arg0);
void actor_mark_delete(Actor*);
s32 actor_disableCollision(Actor*);
void* func_801063C0(Actor* arg0);
void func_801063EC(s16 arg0, s32 arg1);

typedef struct {
    s32 unk0;
    s16 unk4;
    s16 unk6;
    u8 unk8[0xA0];
} Unk801063C0Elem;

typedef struct {
    s32 unk0;
    Vector* unk4;
} Unk801063C0;

extern Vector* D_80136ED4;
void func_800D86F0(s32, f32, f32*);
void _glidmake_entrypoint_4(s32);

void func_80105410(void) {
	D_80136EC0 = freelist_new(0x48, 8);
}

void func_80105438(void) {
    freelist_free(D_80136EC0);
}

void func_8010545C()
{
    if(D_80136EC0)
    {
       D_80136EC0 = freelist_defrag(D_80136EC0);
    }
}

void* func_80105494(Actor* arg0) {
    if (arg0->unk7C_0 == 0) {
        return NULL;
    }
    return freelist_at(D_80136EC0, arg0->unk7C_0);
}

#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EDED00/func_801054D4.s")

#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EDED00/func_8010556C.s")

void func_80105634(Actor* arg0) {
    if (arg0->unk7C_0 != 0) {
        freelist_erase(D_80136EC0, arg0->unk7C_0);
        arg0->unk7C_0 = 0;
        arg0->unk74_4 = 0;
    }
}

s32 func_8010568C(Actor* arg0, s32 arg1) {
    Unk80105494* p;

    p = func_80105494(arg0);
    if (p == NULL || p->unk0_1 == -1) {
        if (arg1) {
            actor_mark_delete(arg0);
        }
        return 0;
    }
    return 1;
}

void func_801056EC(Actor* arg0, f32 arg1) {
    Unk80105494* p;

    p = func_80105494(arg0);
    p->unk10 = p->unkC;
    p->unkC = arg1;
    func_800D86F0(p->unk0_1, arg1, arg0->position);
}

#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EDED00/func_8010573C.s")

void func_80105834(Actor* arg0)
{
    func_801054D4(arg0);
}

void func_80105854(Actor* arg0) {
    func_801054D4(arg0);
    if (func_80105A5C(arg0)) {
        actor_mark_delete(arg0);
    }
}

void func_8010588C(Actor* arg0) {
    actor_disableCollision(arg0);
    arg0->unk0->unk28_10 = 1;
    func_801054D4(arg0);
}

#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EDED00/func_801058C4.s")

#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EDED00/func_80105998.s")

s32 func_80105A5C(Actor* arg0) {
    return 1.0f == ((Unk80105494*)func_80105494(arg0))->unkC;
}

void func_80105A9C(Actor* arg0, f32 arg1) {
    ((Unk80105494*)func_80105494(arg0))->unk14 = arg1;
}

f32 func_80105AC4(Actor* arg0) {
    return ((Unk80105494*)func_80105494(arg0))->unk14;
}

f32 func_80105AE8(Actor* arg0) {
    return ((Unk80105494*)func_80105494(arg0))->unkC;
}

#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EDED00/func_80105B0C.s")

void func_80105BAC(Actor* arg0) {
    Unk80105494* p;

    p = func_80105494(arg0);
    if (p != NULL) {
        p->unk18_7 = 1;
    }
}

void func_80105BE0(Actor* arg0, s32 arg1) {
    Unk80105494* p;

    p = func_80105494(arg0);
    if (p != NULL) {
        p->unk27_5 = arg1;
    }
}

void func_80105C20(void) {
    D_80136ED0 = freelist_new(8, 0);
}

#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EDED00/func_80105C48.s")

#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EDED00/func_80105CD0.s")

#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EDED00/func_80105DFC.s")

void func_801060E4(s16 arg0) {
    Unk801063C0* p;

    p = freelist_at(D_80136ED0, arg0);
    vector_free(p->unk4);
    _glidmake_entrypoint_4(p->unk0);
    freelist_erase(D_80136ED0, arg0);
}

#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EDED00/func_80106138.s")

#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EDED00/func_801061D8.s")

s32 func_80106314()
{
    return D_80136ED8;
}

#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EDED00/func_80106320.s")

void* func_801063C0(Actor* arg0) {
    return freelist_at(D_80136ED0, arg0->unk90);
}

void func_801063EC(s16 arg0, s32 arg1) {
    Unk801063C0* p;
    Unk801063C0Elem* begin;
    Unk801063C0Elem* end;
    Unk801063C0Elem* it;

    p = freelist_at(D_80136ED0, arg0);
    if (arg1 != p->unk0) {
        end = vector_end(p->unk4);
        begin = vector_begin(p->unk4);
        for (it = begin; it < end; it++) {
            it->unk0 = arg1;
        }
        p->unk0 = arg1;
    }
}

void func_8010647C(Actor* arg0, s32 arg1) {
    func_801063EC(arg0->unk90, arg1);
}

void* func_8010649C(Actor* arg0, s32 arg1) {
    Unk801063C0Elem* begin;
    Unk801063C0Elem* end;
    Unk801063C0* p;
    Unk801063C0Elem* it;

    p = func_801063C0(arg0);
    end = vector_end(p->unk4);
    begin = vector_begin(p->unk4);
    for (it = begin; it < end; it++) {
        if (it->unk4 == 2 && it->unk6 == arg1) {
            return it->unk8;
        }
    }
    return NULL;
}

void* func_80106520(s32 arg0) {
    Unk801063C0Elem* begin;
    Unk801063C0Elem* end;
    Unk801063C0Elem* it;

    end = vector_end(D_80136ED4);
    begin = vector_begin(D_80136ED4);
    for (it = begin; it < end; it++) {
        if (it->unk4 == 7 && it->unk6 == arg0) {
            return it->unk8;
        }
    }
    return NULL;
}

s32 func_801065A4(Actor* arg0) {
    if (arg0->unk90 != 0) {
        return *(s32*)func_801063C0(arg0);
    }
    return 0;
}
