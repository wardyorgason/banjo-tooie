#include "core2/1EDED00.h"
#include "vector.h"
extern s32 D_80136ED8;
extern FreeList* D_80136EC0;
extern FreeList* D_80136ED0;

typedef struct {
    s32 pad0_11 : 21;
    s32 unk0_1 : 10;
    s32 unk0_0 : 1;
    u8 pad4[0x8];
    f32 unkC;
    f32 unk10;
    f32 unk14;
    u32 unk18_7 : 1;
    u32 unk18_6 : 1;
    u32 pad18_0 : 30;
    u8 pad1C[0x8];
    u32 pad24_6 : 26;
    u32 unk27_5 : 1;
    u32 pad24_0 : 5;
    u32 unk28_29 : 3;
    u32 pad28_0 : 29;
    u8 pad2C[0x1C];
} Unk80105494;

typedef struct {
    u32 pad0_1 : 31;
    u32 unk0_0 : 1;
} Unk80105494Word;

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
void* defrag(void* mem);
s32 func_80103AA0(Unk80132ED0*);
void func_800D62E4(s32);
s32 func_80103CDC(Actor*, s32);
s32 func_80103D00(Actor*, s32);
void _glid_entrypoint_5(s32, s32);
void _glid_entrypoint_6(s32, s32);
void func_8010381C(Actor*);
s32 _glidmake_entrypoint_5(s32, s32);
s16* _glidmake_entrypoint_1(s32);
Unk801063C0Elem* func_80106320(Actor* arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4);
void _glidmake_entrypoint_4(s32);

typedef struct {
    void (*unk0)(void*, s32, s32, s32, s32);
    void (*unk4)(void*, s32, s32);
    void (*unk8)(void*);
    void (*unkC)(void*);
} Unk80124440;
extern Unk80124440 D_80124440[];
s32 func_800D7DE8(Actor*);
s32 func_800D8588(Actor*, s32, s32, s32);
s32 func_8010B990(Actor*, s32);
void* func_800D7520(s32);
void func_800C810C(void*, f32, f32*, f32*);
s32 func_80105A5C(Actor*);
void func_801060E4(s16 arg0);
void rare_memset(void* dst, u8 value, int length);
s32 func_800E6A00(void);
void func_800D8648(s32, f32*);
void func_800D86F0(s32, f32, f32*);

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

s32 func_801054D4(Actor* arg0) {
    Unk80105494* p;
    s32 ret;

    p = func_80105494(arg0);
    ret = func_800D8588(arg0, func_800D7DE8(arg0), 0x19, 0x19);
    if (p->unk18_7) {
        func_8010B990(arg0, 0x6000);
    }
    if (p->unk27_5 && func_80105A5C(arg0)) {
        actor_mark_delete(arg0);
    }
    return ret;
}

Unk80105494* func_8010556C(Actor* arg0) {
    s32 sp1C;
    Unk80105494* p;

    sp1C = 0;
    p = freelist_next(&D_80136EC0, &sp1C);
    arg0->unk7C_0 = sp1C;
    rare_memset(p, 0, 0x48);
    p->unk0_1 = -1;
    p->unk28_29 = 7;
    p->unk18_7 = 0;
    p->unk14 = 100.0f;
    p->unk18_6 = func_800E6A00();
    p->unk27_5 = 0;
    return p;
}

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

void func_8010573C(Actor* arg0, f32 arg1) {
    f32 sp3C[3];
    f32 sp30[3];
    Unk80105494* p;
    s32 flags;

    p = func_80105494(arg0);
    flags = func_800D7DE8(arg0);
    p->unk10 = p->unkC;
    p->unkC = arg1;
    func_800D86F0(p->unk0_1, arg1, arg0->position);
    func_800C810C(func_800D7520(p->unk0_1), p->unkC, sp3C, sp30);
    if (flags & 0x100) {
        if (180.0f <= sp30[1]) {
            arg0->unk54 = sp30[1] - 180.0f;
        } else {
            arg0->unk54 = sp30[1] + 180.0f;
        }
    }
    if (flags & 0x200) {
        arg0->unk50 = 360.0f - sp30[0];
    }
    arg0->rotation[1] = arg0->unk54;
    arg0->rotation[0] = arg0->unk50;
}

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

void func_801058C4(Actor* arg0, s32 arg1, f32 arg2, u32 arg3) {
    Unk80105494* p;

    p = func_80105494(arg0);
    if (p == NULL) {
        p = func_8010556C(arg0);
    }
    if (arg1 != -1) {
        p->unk0_1 = arg1;
    }
    if (arg3) {
        func_800D8648(p->unk0_1, arg0->position);
    }
    p->unkC = 0.0f;
    p->unk10 = 0.0f;
    p->unk14 = arg2;
    arg0->unk74_4 = 1;
    ((Unk80105494Word*)p)->unk0_0 = 1;
    p->unk28_29 = 0;
}

s32 func_80105998(Actor* arg0, f32 arg1) {
    Unk80105494* p;
    f32 cur;
    f32 prev;

    p = func_80105494(arg0);
    cur = p->unkC;
    prev = p->unk10;
    if (prev == cur) {
        return 0;
    }
    return (prev < cur) ? ((prev <= arg1) && (arg1 < cur)) : ((prev <= arg1) || (arg1 < cur));
}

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

f32 func_80105B0C(Actor* arg0, s32 arg1) {
    f32 sp34[3];
    f32 sp28[3];
    Unk80105494* p;
    s32 flags;
    f32 ret;

    p = func_80105494(arg0);
    flags = func_800D7DE8(arg0);
    func_800C810C(func_800D7520(p->unk0_1), p->unkC, sp34, sp28);
    if (flags & 0x100) {
        if (180.0f <= sp28[1]) {
            ret = sp28[1] - 180.0f;
        } else {
            ret = sp28[1] + 180.0f;
        }
        return ret;
    }
    return sp28[1];
}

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

void func_80105C48(void) {
    s32 cap;
    s32 i;

    cap = freelist_capacity(D_80136ED0);
    for (i = 1; i < cap; i++) {
        if (freelist_is_element_alive(D_80136ED0, i)) {
            func_801060E4(i);
        }
    }
    freelist_free(D_80136ED0);
    D_80136ED0 = NULL;
}

void func_80105CD0(void) {
    s32 cap;
    s32 i;
    Unk801063C0* p;
    Unk801063C0Elem* end;
    Unk801063C0Elem* it;

    if (D_80136ED0 != NULL) {
        cap = freelist_capacity(D_80136ED0);
        for (i = 1; i < cap; i++) {
            if (freelist_is_element_alive(D_80136ED0, i)) {
                p = freelist_at(D_80136ED0, i);
                func_801063EC(i, (s32)defrag((void*)p->unk0));
                p->unk4 = vector_defrag(p->unk4);
                end = vector_end(p->unk4);
                for (it = vector_begin(p->unk4); it < end; it++) {
                    if (D_80124440[it->unk4].unkC != NULL) {
                        D_80124440[it->unk4].unkC(it->unk8);
                    }
                }
            }
        }
        D_80136ED0 = freelist_defrag(D_80136ED0);
        ((Vector**)&D_80136ED0)[1] = NULL;
    }
}

typedef struct {
    s16 id;
    s16 len;
    s16 data[1];
} Unk80105DFCEntry;

void func_80105DFC(Actor* arg0) {
    s16* sp44;
    Unk801063C0* p;
    s16* cur;
    s32 sp38;
    s32 i;
    s32 id;

    sp38 = 0;
    if (arg0->unk90 == 0) {
        p = freelist_next(&D_80136ED0, &sp38);
        arg0->unk90 = sp38;
        p->unk0 = _glidmake_entrypoint_5(arg0->unk0->unk14, 0);
        if (p->unk0 == 0) {
            freelist_erase(D_80136ED0, sp38);
            arg0->unk90 = 0;
            return;
        }
        p->unk4 = vector_new(0xA8, 0);
        sp44 = _glidmake_entrypoint_1(p->unk0);
        cur = sp44 + 1;
        for (i = 0; i < *sp44; i++) {
            id = cur[0];
            if (id > 0x64 && id < 0xC8) {
                func_80106320(arg0, id, 1, id - 0x64, 0);
            } else if (id >= 0xC8 && id < 0x12C) {
                func_80106320(arg0, id, 0, id - 0xC8, 0);
            } else if (id >= 0x12C && id < 0x190) {
                func_80106320(arg0, id, 3, id - 0x12C, 0);
            } else if (id >= 0x190 && id < 0x1F4) {
                func_80106320(arg0, id, 2, id - 0x190, 0);
            } else if (id >= 0x1F4 && id < 0x258) {
                func_80106320(arg0, id, 4, id - 0x1F4, 0);
            } else if (id >= 0x258 && id < 0x2BC) {
                func_80106320(arg0, id, 2, id - 0x258, 0);
            } else if (id >= 0x2BC && id < 0x320) {
                func_80106320(arg0, id, 5, id - 0x2BC, 0);
            } else if (id >= 0x320 && id < 0x384) {
                func_80106320(arg0, id, 6, id - 0x320, 0);
            } else if (id >= 0x384 && id < 0x3E8) {
                func_80106320(arg0, id, 7, id - 0x384, 0);
            } else if (id >= 0x4B0 && id < 0x6A4) {
                func_80106320(arg0, id, 8, id - 0x4B0, 0);
            } else if (id >= 0x6A4 && id < 0x708) {
                func_80106320(arg0, id, 0xA, id - 0x6A4, 0);
            } else if (id >= 0x76C && id < 0x7D0) {
                func_80106320(arg0, id, 9, id - 0x76C, 0);
            }
            cur = (s16*)&((Unk80105DFCEntry*)cur)->data[cur[1]];
        }
    }
}

void func_801060E4(s16 arg0) {
    Unk801063C0* p;

    p = freelist_at(D_80136ED0, arg0);
    vector_free(p->unk4);
    _glidmake_entrypoint_4(p->unk0);
    freelist_erase(D_80136ED0, arg0);
}

void func_80106138(Actor* arg0) {
    Unk801063C0* p;
    Unk801063C0Elem* end;
    Unk801063C0Elem* it;

    p = func_801063C0(arg0);
    end = vector_end(p->unk4);
    for (it = vector_begin(p->unk4); it < end; it++) {
        D_80124440[it->unk4].unk8(it->unk8);
    }
    func_801060E4(arg0->unk90);
    arg0->unk90 = 0;
}

void func_801061D8(Actor* arg0) {
    Unk801063C0* q;
    s32 r;
    Unk801063C0Elem* end;
    Unk801063C0Elem* it;

    q = func_801063C0(arg0);
    r = func_80103AA0(arg0->unk0);
    if (r) {
        func_800D62E4(arg0->unk0->unk14);
        _glid_entrypoint_5(q->unk0, func_80103CDC(arg0, r));
        if (arg0->unk70_24) {
            _glid_entrypoint_6(q->unk0, func_80103D00(arg0, r));
        }
        if (arg0->unk7C_12 && !arg0->unk74_22) {
            end = vector_end(q->unk4);
            D_80136ED4 = q->unk4;
            for (it = vector_begin(q->unk4); it < end; it++) {
                D_80124440[it->unk4].unk4(it->unk8, it->unk0, it->unk6);
            }
        }
    } else if (arg0->unk70_3) {
        func_8010381C(arg0);
    }
}

s32 func_80106314()
{
    return D_80136ED8;
}

Unk801063C0Elem* func_80106320(Actor* arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4) {
    Unk801063C0* p;
    Unk801063C0Elem* e;

    p = func_801063C0(arg0);
    e = vector_push_back(&p->unk4);
    e->unk4 = arg2;
    e->unk0 = p->unk0;
    e->unk6 = arg1;
    D_80136ED8 = (s32)arg0->unk0;
    D_80124440[e->unk4].unk0(e->unk8, arg3, e->unk0, e->unk6, 4);
    return e;
}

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
