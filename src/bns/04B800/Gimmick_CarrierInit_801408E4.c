#include "ctx.h"
#include "game.h"
#include "roomobj.h"

extern Game D_800EC410_game;

s32 Gimmick_CarrierInit_801408E4(SpawnEntry *arg0) {
    RoomObj *entry;

    entry = &D_800EC410_game.roomObjs[arg0->roomObj];
    arg0->unkE = entry->x;
    arg0->unk10 = entry->y;
    arg0->unk12 = entry->z;
    return 0;
}
