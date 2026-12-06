#include "common.h"

#include "memory.h"

typedef void (*GlGlobalDataFunc)(s32 *, void **);
extern GlGlobalDataFunc D_80800230_glglobaldata[];
extern GlGlobalDataFunc D_80800238_glglobaldata[];
void _glcrc_entrypoint_0(u8 *, s32);
void glglobaldata_entrypoint_4(u8 *arg0);
void func_80800124_glglobaldata(u8 *arg0, s32 *arg1);

void glglobaldata_entrypoint_0(void)
{
    s32 total;
    s32 i;
    s32 size;
    void *sp38;

    total = 1;
    for (i = 0; i < 2; i++) {
        D_80800230_glglobaldata[i](&size, &sp38);
        total += size;
    }
}

s32 glglobaldata_entrypoint_1(u8 *arg0)
{
    return arg0[0] == 8;
}

void glglobaldata_entrypoint_2(u8 *arg0)
{
    s32 i;
    s32 offset;
    s32 size;
    void *ptr;

    offset = 1;
    for (i = 0; i < 2; i++) {
        D_80800230_glglobaldata[i](&size, &ptr);
        rare_memcpy(ptr, arg0 + offset, size);
        offset += size;
    }
}

void func_80800124_glglobaldata(u8 *arg0, s32 *arg1)
{
    arg0[*arg1] = 8;
    (*arg1)++;
}

void glglobaldata_entrypoint_3(u8 *arg0)
{
    s32 i;
    s32 offset;
    s32 size;
    void *ptr;

    glglobaldata_entrypoint_4(arg0);
    offset = 0;
    func_80800124_glglobaldata(arg0, &offset);
    for (i = 0; i < 2; i++) {
        D_80800230_glglobaldata[i](&size, &ptr);
        rare_memcpy(arg0 + offset, ptr, size);
        offset += size;
    }
    _glcrc_entrypoint_0(arg0, 0x80);
}

void glglobaldata_entrypoint_4(u8 *arg0)
{
    s32 i;

    for (i = 0; i < 0x80; i++) {
        arg0[i] = 0;
    }
}
