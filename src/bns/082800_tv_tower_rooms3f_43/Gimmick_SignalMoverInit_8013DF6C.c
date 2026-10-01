#include "ctx.h"
#include "game.h"
#include "roomobj.h"

typedef struct Actor {
    s16 unk00;
    s16 unk02;
    s16 unk04;
    s16 unk06;
    s16 unk08;
    s16 unk0A;
    s16 unk0C;
    s16 unk0E;
    s16 unk10;
    s16 unk12;
    s16 unk14;
    s16 unk16;
} Actor;

extern Game D_800EC410_game;

s32 Gimmick_SignalMoverInit_8013DF6C(Actor *g) {
    RoomObj *obj;
    SpawnEntry *e;

    obj = &D_800EC410_game.roomObjs[g->unk04];
    e = &D_800EC410_game.spawnEntries[g->unk08];
    if (e->state == 2) {
        g->unk02 = 1;
        obj->flags = (obj->flags & 0xFFF0) | 2;
    } else {
        g->unk02 = 0;
        obj->flags = (obj->flags & 0xFFF0) | 1;
    }
    g->unk16 = -1;
    g->unk06 = 0;
    return 0;
}
