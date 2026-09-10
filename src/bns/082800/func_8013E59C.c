#include "ctx.h"

typedef struct {
    unsigned char pad0[0x30];
    short link;
    unsigned char pad32[6];
} Object;

typedef struct {
    short type;
    short code;
    short value;
    unsigned char pad6[0xA];
} Link;

typedef struct {
    short field0;
    short state;
    unsigned char pad4[0x14];
} Entry;

typedef struct {
    unsigned char pad0[0x8214];
    Object *objects;
    unsigned char pad8218[8];
    Link *links;
    unsigned char pad8224[4];
    Entry *entries;
} Engine;

typedef struct {
    short field0;
    short state;
    short object;
    short counter;
    short entry;
    short value;
} Task;

extern Engine D_800EC410;

int func_8013E59C(Task *task)
{
    Entry *entry = &D_800EC410.entries[task->entry];
    Object *object;
    Link *link;
    if (entry->state != 0) {
        task->state = 1;
        object = &D_800EC410.objects[task->object];
        if (object->link >= 0) {
            link = &D_800EC410.links[object->link];
            if (link->type == 3 && link->code == 90) {
                link->value = task->value;
            }
        }
    } else {
        task->state = 0;
    }
    task->counter = 0;
    return 0;
}
