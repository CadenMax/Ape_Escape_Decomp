#include "ctx.h"

typedef struct {
    unsigned char pad0[0x12];
    unsigned short field12;
    unsigned char pad14[4];
    unsigned short flags;
    unsigned char pad1A[0x1E];
} Object;

typedef struct {
    short field0, state, object;
    unsigned char pad6[0x12];
} Entry;

typedef struct {
    unsigned char pad0[0x8214];
    Object *objects;
    unsigned char pad8218[0x10];
    Entry *entries;
} Engine;

typedef struct {
    short field0, state, object, counter;
    short entries[4];
} Task;

extern Engine D_800EC410;

int func_8013D548(Task *task)
{
    Object *object = &D_800EC410.objects[task->object];
    Entry *entry = &D_800EC410.entries[task->entries[0]];
    int i;
    if (task->state == 0 && entry->state == 1) {
        task->state = 1;
        object->field12 &= 0xFF;
        for (i = 0; i < 2; i++) {
            if (task->entries[i + 2] >= 0) {
                Entry *linked = &D_800EC410.entries[task->entries[i + 2]];
                object = &D_800EC410.objects[linked->object];
                object->flags |= 0x8000;
            }
        }
    }
    return 0;
}
