#include "ctx.h"
#include "game.h"
#include "roomobj.h"

extern Game D_800EC410_game;

s32 Gimmick_StartMove_80094A9C(s16 idx, s16 state) {
    SpawnEntry *e;
    RoomObj *obj;

    e = &D_800EC410_game.gimmickEntries[idx];
    obj = &D_800EC410_game.roomObjs[e->roomObj];
    obj->flags = (obj->flags & 0xFFF0) | 2;
    e->state = state;
    // unk12/unk14/unk16 keep the box's x/y/z at the start (StepLift_Update keeps the prevPos it passes to Gimmick_CarryLinked in the same three fields)
    e->unk12 = obj->x;
    e->unk14 = obj->y;
    e->unk16 = obj->z;
    return 0;
}
