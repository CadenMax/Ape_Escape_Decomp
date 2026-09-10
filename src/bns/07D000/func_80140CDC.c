#include "ctx.h"

typedef struct {
    short x;
    short y;
    short z;
    unsigned char pad6[0x1E];
    short savedX;
    short savedY;
    short savedZ;
    unsigned char pad2A[0x0E];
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

int func_80140CDC(Task *task)
{
    Object *object = &D_800EC410.objects[task->index];
    short x = object->x;
    short y = object->y;
    short z = object->z;
    Entry *entry;

    object->savedX = x;
    object->savedY = y;
    object->savedZ = z;
    task->state = 0;
    task->counter = 0;
    task->field12 = 0;
    task->field16 = -1;
    if (task->entry >= 0) {
        entry = &D_800EC410.entries[task->entry];
        entry->value = task->value;
    }
    return 0;
}
