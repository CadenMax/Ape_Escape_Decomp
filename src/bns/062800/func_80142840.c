#include "ctx.h"

typedef struct {
    short x, y, z;
    unsigned char pad6[8];
    short link;
    unsigned char pad10[0x18];
    short savedZ;
    unsigned char pad2A[4];
    short field2E;
    unsigned char pad30[8];
} Object;

typedef struct {
    short field0, state;
    unsigned char pad4[0x14];
} Entry;

typedef struct {
    unsigned char pad0[0x8214];
    Object *objects;
    unsigned char pad8218[0x10];
    Entry *entries;
} Engine;

typedef struct {
    unsigned char pad0[0x14];
    short z;
    unsigned char pad16[0xA];
} Link;

typedef struct {
    short field0, state, object, counter, entry, fieldA, offsetZ, value;
} Task;

extern Engine D_800EC410;
extern Link *D_800B4E24;

int func_80142840(Task *task)
{
    Object *object = &D_800EC410.objects[task->object];
    Entry *entry = &D_800EC410.entries[task->entry];
    if (entry->state == 1) {
        task->state = 3;
        object->z += task->offsetZ;
        object->field2E = task->value;
        object->savedZ = object->z;
        object = &D_800EC410.objects[task->object + 1];
        object->z += task->offsetZ;
        object->field2E = task->value;
        object->savedZ = object->z;
        if (object->link >= 0) {
            D_800B4E24[object->link].z = object->z;
        }
    } else {
        task->state = 0;
        task->counter = 0;
        object->savedZ = object->z;
        object = &D_800EC410.objects[task->object + 1];
        object->savedZ = object->z;
    }
    return 0;
}
