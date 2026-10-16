#include "ctx.h"
#include "game.h"
#include "roomobj.h"

typedef struct Actor {
    s16 type;                           // 0x00 SpawnEntry.type
    s16 state;                          // 0x02 SpawnEntry.state
    s16 roomObj;                        // 0x04 SpawnEntry.roomObj
    s16 unk06;
    s16 watchEntry;                     // spawn entry whose state 2 starts the path
    s16 unk0A;
    s16 unk0C;
    s16 unk0E;
    s16 unk10;
    s16 unk12;
    s16 unk14;
    s16 sound;                          // loop SE 0xB1 handle (-1 = none)
} Actor;

extern Game D_800EC410_game;

s32 Gimmick_SignalMoverInit_8013DF6C(Actor *g) {
    RoomObj *obj;
    SpawnEntry *e;

    obj = &D_800EC410_game.roomObjs[g->roomObj];
    e = &D_800EC410_game.gimmickEntries[g->watchEntry];
    if (e->state == 2) {
        g->state = 1;
        obj->flags = (obj->flags & 0xFFF0) | 2;
    } else {
        g->state = 0;
        obj->flags = (obj->flags & 0xFFF0) | 1;
    }
    g->sound = -1;
    g->unk06 = 0;
    return 0;
}
