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
    short type;                         // 0x00 Mechanism.type
    short state;
    unsigned char pad4[0x14];
} Entry;

typedef struct {
    unsigned char pad0[0x214];
    Object *objects;
    unsigned char pad218[8];
    Link *links;
    unsigned char pad224[4];
    Entry *entries;
} Engine;

typedef struct {
    short type;                         // 0x00 Mechanism.type
    short state;
    short object;
    short counter;
    short entry;
    short value;
} Task;

extern u8 D_800EC410_game[];

int Mechanism_LinkValueOnSignalUpdate_8013E64C(Task *task)
{
    u32 base = (u32)D_800EC410_game;
    Engine *engine;
    Entry *entry;
    Object *object;
    Link *link;
    engine = (Engine *)(base + 0x8000);

    if (task->state == 0) {
        entry = &engine->entries[task->entry];
        if (entry->state != 0) {
            task->state = 1;
            object = &engine->objects[task->object];
            if (object->link >= 0) {
                link = &engine->links[object->link];
                if (link->type == 3 && link->code == 90) {
                    link->value = task->value;
                }
            }
        }
    }

    return 0;
}
