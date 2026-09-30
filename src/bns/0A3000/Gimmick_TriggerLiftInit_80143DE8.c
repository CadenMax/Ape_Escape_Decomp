#include "ctx.h"
#include "game.h"
#include "roomobj.h"

extern Game D_800EC410_game;

s32 Gimmick_TriggerLiftInit_80143DE8(SpawnEntry *arg0) {
    RoomObj *e;

    e = &D_800EC410_game.roomObjs[arg0->roomObj];
    arg0->state = 0;
    arg0->unk6 = 0;
    arg0->unk10 = e->x;
    arg0->unk12 = e->y;
    arg0->unk14 = e->z;
    arg0->count = -1;
    e->baseY = e->y;
    return 0;
}
