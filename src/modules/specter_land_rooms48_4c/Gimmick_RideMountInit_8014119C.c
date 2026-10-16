#include "ctx.h"
#include "game.h"
#include "roomobj.h"

typedef struct Actor {
    s16 type;                           // 0x00 SpawnEntry.type
    s16 state;                          // 0x02 SpawnEntry.state
    s16 roomObj;                        // 0x04 SpawnEntry.roomObj
    s16 timer;                          // frames since boarding (Gimmick_RideMountUpdate)
} Actor;

extern Game D_800EC410_game;

s32 Gimmick_RideMountInit_8014119C(Actor *self) {
    RoomObj *obj;

    obj = D_800EC410_game.roomObjs + self->roomObj;
    self->timer = 0;
    obj->flags = (obj->flags & 0xFFF0) | 1;
    self->state = 0;
    return 0;
}
