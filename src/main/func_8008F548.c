#include "ctx.h"

typedef struct {
    short x, y, z;
    unsigned char pad6[2];
    unsigned short value;
    unsigned char padA[0x1A];
    short savedX, savedY, savedZ;
    unsigned char pad2A[0xE];
} Object;

typedef struct {
    unsigned char pad0[6];
    unsigned short value;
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
    short object;
    unsigned short counter;
    short field8;
    short fieldA;
    short mode;
    short entry1;
    short entry2;
    short field12;
} Task;

extern Engine D_800EC410;

int func_8008F548(Task *task)
{
    Object *object = &D_800EC410.objects[task->object];
    short x = object->x;
    short y = object->y;
    short z = object->z;
    object->savedX = x;
    object->savedY = y;
    object->savedZ = z;
    if (task->entry1 >= 0) {
        Entry *entry = &D_800EC410.entries[task->entry1];
        entry->value = object->value;
    }
    if (task->entry2 >= 0) {
        Entry *entry = &D_800EC410.entries[task->entry2];
        entry->value = object->value;
    }
    if (task->mode == 0) {
        task->state = 3;
        task->counter = 0;
    } else {
        task->state = 0;
        task->counter = object->value;
    }
    task->field12 = -1;
    return 0;
}
