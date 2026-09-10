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
    unsigned char pad8[0x0E];
    short frame;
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
    short field8;
    short entry;
    short limit;
    unsigned char padE[4];
    short field12;
    short field14;
    short field16;
} Task;

extern Engine D_800EC410;

int func_8013FEA4(Task *task)
{
    Object *object = &D_800EC410.objects[task->index];
    Entry *entry;

    if (task->field14 == 0) {
        entry = &D_800EC410.entries[task->entry];
        if (entry->frame < task->limit) {
            object->flags = (object->flags & 0xFFF0) | 1;
            task->state = 0;
            task->counter = 0;
        } else {
            task->state = 2;
        }
    } else {
        task->state = 2;
    }
    return 0;
}
