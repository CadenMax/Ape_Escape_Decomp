#include "ctx.h"
#include "game.h"
#include "roomobj.h"

extern Game D_800EC410_game;

s32 Gimmick_StartLinked_8014173C(s16 arg0, s16 arg1) {
    SpawnEntry *a;
    RoomObj *b;

    a = &D_800EC410_game.spawnEntries[arg0];
    b = &D_800EC410_game.roomObjs[a->roomObj];
    b->flags = (b->flags & 0xFFF0) | 2;
    a->state = arg1;
    a->unk12 = b->x;
    a->unk14 = b->y;
    a->count = b->z;
    return 0;
}
