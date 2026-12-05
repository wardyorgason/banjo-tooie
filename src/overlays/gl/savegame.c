#include "common.h"

typedef struct {
    void* unk0;
    u8* unk4[3];
    s8 unk10[4];
    u8 unk14;
    u8 unk15;
    s8 unk16;
} glsavegameStruct;

extern glsavegameStruct D_80127614;

s32 _glgamedata_entrypoint_3(u8*, s32, s32*, s32*);
s32 _glgamestore_entrypoint_4(s32);
void* _glgamedata_entrypoint_2(void*);
s32 func_80800020_glsavegame(s32, void*);
s32 glsavegame_entrypoint_2(s32 arg0);
s32 _glgamestore_entrypoint_2(s32, s32);
s32 _glgamestore_entrypoint_0(s32, void*);
s32 _glgamedata_entrypoint_4(void*);
s32 _glgamedata_entrypoint_5(void*);
void _glgamedata_entrypoint_6(void*);
s32 _glgamedata_entrypoint_1(s32);
void aligned4_memcpy(void* dst, void* src, int length);

void* func_80800000_glsavegame()
{
    return heap_alloc(0x1C0);
}

s32 func_80800020_glsavegame(s32 arg0, void* arg1)
{
    s32 i;
    s32 ret;

    i = 3;
    do
    {
        ret = _glgamestore_entrypoint_0(arg0, arg1);
        if (ret == 0)
        {
            break;
        }
        i--;
    } while (i != 0);
    if (ret == 0)
    {
        if (_glgamedata_entrypoint_5(arg1) == 2)
        {
            ret = 3;
        }
    }
    if (ret == 0)
    {
        if (!_glgamedata_entrypoint_4(arg1))
        {
            ret = 3;
        }
    }
    if (ret != 0)
    {
        _glgamedata_entrypoint_6(arg1);
    }
    return ret;
}

s32 func_808000CC_glsavegame(u8* arg0)
{
    s32 sp1C;
    s32 sp18;

    if (_glgamedata_entrypoint_3(arg0, 2, &sp1C, &sp18))
    {
        return arg0[sp1C] - 1;
    }
    return -1;
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/gl/savegame/glsavegame_entrypoint_0.s")
#else
// NONMATCHING: base symbol chosen as D_80127614 not D_80127614+4 (same effective addresses, as
// glsavegame_entrypoint_7/_9/_10 above); loops written with an index/slti where the original walks
// pointers with sltu, the slot-assigned test is the opposite branch with then/else laid out swapped,
// frame is 0x70 vs 0x68 with spill slots shifted, and scratch registers differ
s32 glsavegame_entrypoint_0(void)
{
    s8* base;
    s32 flags[4];
    void* buf;
    s32 i;
    s32 j;
    s32 idx;
    s32 ret;

    base = (s8*)D_80127614.unk4;
    D_80127614.unk16 = -1;
    base[0xF] = -1;
    flags[3] = 0;
    for (i = 0; i < 3; i++)
    {
        base[i + 0xC] = -1;
        D_80127614.unk4[i] = func_80800000_glsavegame();
        flags[i] = 0;
        _glgamedata_entrypoint_6(D_80127614.unk4[i]);
    }
    buf = func_80800000_glsavegame();
    for (i = 0; i < 4; i++)
    {
        ret = func_80800020_glsavegame(i, buf);
        if (ret == 0)
        {
            idx = func_808000CC_glsavegame(buf);
            if (base[idx + 0xC] != -1)
            {
                ret = 2;
            }
            else
            {
                base[idx + 0xC] = i;
                flags[i] = 1;
                aligned4_memcpy(D_80127614.unk4[idx], buf, 0x1C0);
            }
        }
        if (ret != 0)
        {
            base[0xF] = i;
        }
    }
    heap_free(buf);
    flags[base[0xF]] = 1;
    for (j = 0; j < 3; j++)
    {
        for (i = 0; (i < 4) && (base[j + 0xC] == -1); i++)
        {
            if (flags[i] == 0)
            {
                base[j + 0xC] = i;
                flags[i] = 1;
            }
        }
    }
    D_80127614.unk14 = 1;
    D_80127614.unk15 = 1;
    return 1;
}
#endif

s32 func_808002E0_glsavegame(s32 arg0, s32 arg1)
{
    s32 i;
    s32 ret;
    void* buf;

    i = 3;
    buf = func_80800000_glsavegame();
    do
    {
        ret = _glgamestore_entrypoint_2(arg0, arg1);
        if (ret == 0)
        {
            func_80800020_glsavegame(arg0, buf);
        }
    } while (ret != 0 && --i != 0);
    heap_free(buf);
    return ret;
}

s32 func_8080036C_glsavegame(s32 arg0)
{
    s32 i;
    s32 ret;

    i = 3;
    do
    {
        ret = _glgamestore_entrypoint_4(arg0);
        if (ret == 0)
        {
            break;
        }
        i--;
    } while (i != 0);
    return ret;
}

void glsavegame_entrypoint_1(void)
{
    s32 i;

    for (i = 1; i < 4; i++)
    {
        if (((u8**)&D_80127614)[i] != NULL)
        {
            heap_free(((u8**)&D_80127614)[i]);
            ((u8**)&D_80127614)[i] = NULL;
        }
    }
    D_80127614.unk14 = 0;
}

s32 glsavegame_entrypoint_2(s32 arg0)
{
    return D_80127614.unk4[arg0][0] != 0;
}

s32 glsavegame_entrypoint_3(void)
{
    s32 i;

    for (i = 0; i < 3; i++)
    {
        if (glsavegame_entrypoint_2(i))
        {
            return 1;
        }
    }
    return 0;
}

u8* glsavegame_entrypoint_4(s32 arg0)
{
    return D_80127614.unk4[arg0];
}

s32 glsavegame_entrypoint_5() 
{
    return 0x1;
}

void glsavegame_entrypoint_6(u8* arg0)
{
    *arg0 = D_80127614.unk16 + 1;
}

void func_808004B8_glsavegame(s32 arg0)
{
    D_80127614.unk16 = arg0;
}

void func_808004C4_glsavegame(void)
{
    D_80127614.unk16 = -1;
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/gl/savegame/glsavegame_entrypoint_7.s")
#else
// NONMATCHING: base symbol chosen as D_80127614 (+0x10/+0x13) not D_80127614+4 (+0xC/+0xF) - same
// effective addresses, exactly as glsavegame_entrypoint_9 above; frame 0x38 vs 0x30 and spill slots shifted
s32 glsavegame_entrypoint_7(s32 arg0)
{
    s8* base;
    s8* p;
    void* buf;
    s32 slot;
    s32 last;
    s32 ret;

    buf = func_80800000_glsavegame();
    base = (s8*)D_80127614.unk4;
    p = base + arg0;
    slot = p[0xC];
    last = base[0xF];
    func_808004B8_glsavegame(last);
    _glgamedata_entrypoint_1((s32)buf);
    func_808004C4_glsavegame();
    ret = func_808002E0_glsavegame(last, (s32)buf);
    if (ret == 0)
    {
        ret = func_8080036C_glsavegame(slot);
    }
    if (ret == 0)
    {
        p[0xC] = last;
        base[0xF] = slot;
    }
    heap_free(buf);
    return ret;
}
#endif

s32 glsavegame_entrypoint_8(s32 arg0)
{
    s32 ret;
    s32 pad;
    void* buf;

    buf = func_80800000_glsavegame();
    ret = func_80800020_glsavegame(D_80127614.unk10[arg0], buf);
    if (ret == 0)
    {
        _glgamedata_entrypoint_2(buf);
    }
    heap_free(buf);
    return ret;
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/gl/savegame/glsavegame_entrypoint_9.s")
#else
// NONMATCHING: base symbol chosen as D_80127614 not D_80127614+4 (same effective addresses), so the
// later unk0/unk10 reads re-emit lui instead of reusing v1; scratch registers and spill slots differ
typedef struct {
    u8* unk0[3];
    s8 unkC[4];
    u8 unk10;
    u8 unk11;
    s8 unk12;
} GlSavegameSlotView;

s32 glsavegame_entrypoint_9(s32 arg0)
{
    GlSavegameSlotView* p;
    s32 slot;
    s32 last;
    s32 ret;

    p = (GlSavegameSlotView*)D_80127614.unk4;
    slot = p->unkC[arg0];
    last = p->unkC[3];
    ret = func_8080036C_glsavegame(slot);
    if (ret == 0)
    {
        p->unkC[arg0] = last;
        p->unkC[3] = slot;
        if (p->unk10 != 0)
        {
            _glgamedata_entrypoint_6(p->unk0[arg0]);
        }
    }
    return ret;
}
#endif

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/overlays/gl/savegame/glsavegame_entrypoint_10.s")
#else
// NONMATCHING: base symbol chosen as D_80127614 not D_80127614+4 (same effective addresses, as
// glsavegame_entrypoint_7/_9 above), so the later pointer reads re-emit lui instead of reusing the
// base, and the frame is 0x28 vs 0x40 with spill slots shifted; scratch registers differ
s32 glsavegame_entrypoint_10(s32 arg0, s32 arg1)
{
    s8* base;
    s8* p;
    void* buf;
    s32 slot;
    s32 last;
    s32 ret;

    buf = func_80800000_glsavegame();
    base = (s8*)D_80127614.unk4;
    p = base + arg0;
    slot = p[0xC];
    last = base[0xF];
    ret = func_80800020_glsavegame(base[arg1 + 0xC], buf);
    _glgamedata_entrypoint_2(buf);
    func_808004B8_glsavegame(arg0);
    _glgamedata_entrypoint_1((s32)buf);
    func_808004C4_glsavegame();
    if (ret == 0)
    {
        ret = func_808002E0_glsavegame(last, (s32)buf);
    }
    if (ret == 0)
    {
        ret = func_8080036C_glsavegame(slot);
    }
    if (ret == 0)
    {
        p[0xC] = last;
        base[0xF] = slot;
        if (base[0x10] != 0)
        {
            aligned4_memcpy(((void**)base)[arg0], ((void**)base)[arg1], 0x1C0);
        }
    }
    heap_free(buf);
    return ret;
}
#endif
