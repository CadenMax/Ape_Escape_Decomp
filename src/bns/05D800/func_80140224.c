#include "ctx.h"

typedef struct {
    unsigned char pad0[6];
    short x;
    short y;
    short z;
    unsigned char padC[0x0C];
    unsigned short flags;
    unsigned char pad1A[0x18];
    short savedX;
    short savedY;
    short savedZ;
} Object;

typedef struct {
    unsigned char pad0[6];
    short value;
    unsigned char pad8[0x10];
} Entry;

typedef struct {
    unsigned char pad0[0x8214];
    Object *objects;
    unsigned char pad8218[0x10];
    Entry *entries;
} Engine;

typedef struct {
    short field0;
    short state;
    short index;
    short counter;
    short entry;
    short value;
    unsigned char padC[6];
    short field12;
    short field14;
    short field16;
} Task;

extern Engine D_800EC410;

int func_80140224(Task *task)
{
    Object *object = &D_800EC410.objects[task->index];
    short x;
    short y;
    short z;
    Entry *entry;

    object->flags = (object->flags & 0xFFF0) | 1;
    task->state = 0;
    task->counter = 0;
    task->field12 = 0;
    task->field14 = -1;
    x = object->x;
    y = object->y;
    z = object->z;
    object->savedX = x;
    object->savedY = y;
    object->savedZ = z;
    if (task->entry >= 0) {
        entry = &D_800EC410.entries[task->entry];
        entry->value = task->value;
    }
    return 0;
}
