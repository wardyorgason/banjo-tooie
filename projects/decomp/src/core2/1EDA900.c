#include "core2/1EDA900.h"

extern f32 D_80135A70[3];
extern f32 D_80135A7C;
extern void* D_80135A80;

f32 ml_vec3f_distance_sq(f32*, f32*);
s32 func_801012D0(f32*, f32, s32, s32);
s32* func_800BE3F8(f32*);
s32* func_800BDC44(void);
s32 func_800BDC5C(void);

typedef struct {
    Unk80132ED0* unk0;
    s32 unk4;
    u32 pad8_2 : 30;
    u32 unk8_1 : 1;
    u32 unk8_0 : 1;
} UnkE9E88Item;

UnkE9E88Item* func_800E9E88(s16*);
UnkE9E88Item* func_800E9EB4(s16*);

void func_80101010(f32* arg0)
{
    ml_vec3f_copy(D_80135A70, arg0);
}

void func_80101038(f32* arg0)
{
    ml_vec3f_copy(arg0, D_80135A70);
}

void func_8010105C(f32 arg0) {
    D_80135A7C = arg0;
}

f32 func_80101068(void) {
    return D_80135A7C;
}

void func_80101074(void* arg0) {
    D_80135A80 = arg0;
}

void* func_80101080()
{
    return D_80135A80;
}

s32 event_sendToActor(Actor* actor, ActorEventId eventId, s32 arg2)
{
    s32 pad;
    s32 sp28;
    s32 sp24;
    s32 syscallIndex;

    if (actor->unk74_28)
    {
        syscallIndex = func_80081D34(actor->pointerToSyscallEntry);
        if (syscallIndex != 0)
        {
            sp24 = func_80081D80(syscallIndex);
        }
        else
        {
            sp24 = 0;
        }
        //Call the actor's event handler function
        sp28 = (actor_getActorData(actor))->eventHandler(actor, eventId, arg2);
        if ((syscallIndex != 0) && (sp24 == 0) && (sp28 <= 0))
        {
            func_800819B4((Syscall*)actor->pointerToSyscallEntry);
        }
        return sp28;
    }
    return -1;
}

s32 func_8010114C(Unk80132ED0* arg0, ActorEventId eventId, s32 arg2)
{
    return event_sendToActor(func_80106790(arg0), eventId, arg2);
}

s32 event_sendToActorsOfType(s32 propId, ActorEventId eventId, s32 arg2)
{
    Actor* actorToCheck;
    s32 LastIndex;
    s32 temp_v0;
    s32 var_s0;

    var_s0 = 0;
    actorToCheck = actorList_getLast(&LastIndex);
    //Loop through the actors to find matching propIds to send events to
    while (actorToCheck != NULL)
    {
        if (!(actorToCheck->unk64_17) && (propId == actorToCheck->unk6C_9))
        {
            //Send the event to the actor's event handler
            temp_v0 = event_sendToActor(actorToCheck, eventId, arg2);
            if ((temp_v0 > 0) && (var_s0 == 0))
            {
                var_s0 = temp_v0;
            }
        }
        //Get the next Actor in the list
        actorToCheck = actorList_getNext(&LastIndex);
    }
    return var_s0;
}

s32 func_80101238(s32 arg0, s32 arg1)
{
    Actor* actorToCheck;
    s32 LastIndex;
    s32 temp_v0;
    s32 var_s0;

    var_s0 = 0;
    actorToCheck = actorList_getLast(&LastIndex);
    while (actorToCheck != NULL)
    {
        if (!(actorToCheck->unk64_17))
        {
            temp_v0 = event_sendToActor(actorToCheck, arg0, arg1);
            if ((temp_v0 > 0) && (var_s0 == 0))
            {
                var_s0 = temp_v0;
            }
        }
        actorToCheck = actorList_getNext(&LastIndex);
    }
    return var_s0;
}

s32 func_801012D0(f32* arg0, f32 arg1, s32 arg2, s32 arg3)
{
    Actor* actorToCheck;
    s32 LastIndex;
    s32 temp_v0;
    s32 var_s0;

    arg1 = arg1 * arg1;
    var_s0 = 0;
    actorToCheck = actorList_getLast(&LastIndex);
    while (actorToCheck != NULL)
    {
        if (!(actorToCheck->unk64_17) && (ml_vec3f_distance_sq(actorToCheck->position, arg0) < arg1))
        {
            temp_v0 = event_sendToActor(actorToCheck, arg2, arg3);
            if ((temp_v0 > 0) && (var_s0 == 0))
            {
                var_s0 = temp_v0;
            }
        }
        actorToCheck = actorList_getNext(&LastIndex);
    }
    return var_s0;
}

#ifndef NONMATCHING
#pragma GLOBAL_ASM("asm/nonmatchings/core2/1EDA900/func_801013A8.s")
#else
// NONMATCHING: registers and stack slots only (arg0 kept in $s8 instead of spilled at 0x58(sp), so the frame and every sN slot is 8 bytes off)
s32 func_801013A8(f32* arg0, s32 arg1, s32 arg2)
{
    s32 sp48;
    UnkE9E88Item* item;
    UnkE9E88Item* end;
    UnkE9E88Item* item2;
    UnkE9E88Item* end2;
    Unk80132ED0* obj;
    Actor* actor;
    s32* list;
    s32* listEnd;
    f32 dist;
    s32 temp;
    s32 ret;
    s32 last;
    s32 next;

    list = func_800BE3F8(arg0);
    ret = 0;
    next = *list;
    if (next != 0)
    {
        last = sp48;
        do
        {
            item = func_800E9E88((s16*)next);
            end = func_800E9EB4((s16*)*list);
            if (item < end)
            {
                do
                {
                    if (item->unk8_0)
                    {
                        obj = item->unk0;
                        if (*(u16*)((u8*)obj + 0x18) & 1)
                        {
                            temp = func_8010114C(obj, arg1, arg2);
                            last = temp;
                            if ((temp > 0) && (ret == 0))
                            {
                                ret = temp;
                            }
                        }
                    }
                    item++;
                } while (item < end);
            }
            next = list[1];
            list++;
        } while (next != 0);
        sp48 = last;
    }
    listEnd = func_800BDC44();
    item2 = func_800E9E88((s16*)listEnd);
    end2 = func_800E9EB4((s16*)listEnd);
    if (item2 < end2)
    {
        do
        {
            if (item2->unk8_0)
            {
                obj = item2->unk0;
                if (*(u16*)((u8*)obj + 0x18) & 1)
                {
                    actor = func_80106790(obj);
                    dist = ml_vec3f_distance_sq(actor->position, arg0);
                    temp = func_800BDC5C();
                    if (dist < (func_800BDC5C() * 1.5f) * (1.5f * (f32)temp))
                    {
                        event_sendToActor(actor, arg1, arg2);
                        if ((sp48 > 0) && (ret == 0))
                        {
                            ret = sp48;
                        }
                    }
                }
            }
            item2++;
        } while (item2 < end2);
    }
    return ret;
}
#endif
