#include "ctx.h"
#include "game.h"
#include "roomobj.h"

extern Game D_800EC410_game;

s32 Gimmick_FallingFloorInit_801406E0(SpawnEntry *arg0) {
    RoomObj *temp;

    temp = &D_800EC410_game.roomObjs[arg0->roomObj];
    temp->flags = (temp->flags & 0xFFF0) | 1;
    temp->baseY = temp->y;
    arg0->state = 0;
    arg0->unk6 = 0;
    return 0;
}
