#include "ctx.h"
#include "game.h"
#include "roomobj.h"

extern Game D_800EC410_game;

s32 Gimmick_StartMove_80094A9C(s16 arg0, s16 arg1) {
    SpawnEntry *entry;
    RoomObj *sp;

    entry = &D_800EC410_game.spawnEntries[arg0];
    sp = &D_800EC410_game.roomObjs[entry->roomObj];
    sp->flags = (sp->flags & 0xFFF0) | 2;
    entry->state = arg1;
    entry->unk12 = sp->x;
    entry->unk14 = sp->y;
    entry->count = sp->z;
    return 0;
}
