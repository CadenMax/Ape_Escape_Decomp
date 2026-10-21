#include "ctx.h"
#include "game.h"
#include "roomobj.h"

typedef struct Entity {
    s16 type;                           // 0x00 Mechanism.type
    s16 state;                          // 0x02 Mechanism.state
    s16 roomObj;                        // 0x04 Mechanism.roomObj
    s16 unk6;
    s16 watchEntry;                     // spawn entry whose count is compared with threshold
    s16 threshold;                      // the count must exceed this
} Entity;

typedef struct Actor {
    u8 pad[0x16];
    s16 count;                          // 0x16 Mechanism.unk16
} Actor;

typedef struct ActorList {
    Actor entries[1];
} ActorList;

extern Game D_800EC410_game;

s32 Mechanism_CountEventInit_80140538(Entity *e) {
    ActorList *list;

    list = (ActorList *)D_800EC410_game.mechanisms;
    if (list->entries[e->watchEntry].count > e->threshold) {
        e->state = 2;
    } else {
        e->state = 0;
    }

    return 0;
}
