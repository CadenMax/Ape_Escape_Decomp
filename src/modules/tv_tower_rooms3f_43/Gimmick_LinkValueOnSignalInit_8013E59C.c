#include "ctx.h"
#include "game.h"
#include "roomobj.h"

typedef struct {
    short type;
    short code;
    short value;
    unsigned char pad6[0xA];
} Link;

typedef struct {
    short type;                         // 0x00 SpawnEntry.type
    short state;
    short object;
    short counter;
    short entry;
    short value;
} Task;

extern Game D_800EC410_game;

int Gimmick_LinkValueOnSignalInit_8013E59C(Task *task)
{
    SpawnEntry *entry = &D_800EC410_game.gimmickEntries[task->entry];
    RoomObj *object;
    Link *link;
    if (entry->state != 0) {
        task->state = 1;
        object = &D_800EC410_game.roomObjs[task->object];
        if (object->link >= 0) {
            link = &((Link *)D_800EC410_game.links)[object->link];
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
