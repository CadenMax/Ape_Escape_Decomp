#include "ctx.h"
#include "game.h"
#include "roomobj.h"

typedef struct Actor {
    s16 type;                           // 0x00 Mechanism.type
    s16 state;                          // 0x02 Mechanism.state
    s16 roomObj;                        // 0x04 Mechanism.roomObj
    s16 timer;                          // frames since boarding (Mechanism_RideMountUpdate)
} Actor;

extern Game D_800EC410_game;

s32 Mechanism_RideMountInit_8014119C(Actor *self) {
    RoomObj *obj;

    obj = D_800EC410_game.roomObjs + self->roomObj;
    self->timer = 0;
    obj->flags = (obj->flags & 0xFFF0) | 1;
    self->state = 0;
    return 0;
}
