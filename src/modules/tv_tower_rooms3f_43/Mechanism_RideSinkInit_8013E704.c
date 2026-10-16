#include "ctx.h"
#include "game.h"
#include "roomobj.h"

typedef struct Actor {
    s16 type;                           // 0x00 Mechanism.type
    s16 state;                          // 0x02 Mechanism.state
    s16 roomObj;                        // 0x04 Mechanism.roomObj
    s16 timer;                          // frames before it returns after Spike leaves
    u8 pad8[8]; // 0x08
    s16 prevX;                          // room object x last carried (Mechanism_CarryLinked prevPos)
    s16 prevY;                          // room object y last carried (Mechanism_CarryLinked prevPos)
    s16 prevZ;                          // room object z last carried (Mechanism_CarryLinked prevPos)
} Actor;

extern Game D_800EC410_game;
extern s32 D_80144630_liftLoopSE;

s32 Mechanism_RideSinkInit_8013E704(Actor *g) {
    RoomObj *obj;

    obj = D_800EC410_game.roomObjs + g->roomObj;
    g->state = 0;
    g->timer = 0;
    g->prevX = obj->x;
    g->prevY = obj->y;
    g->prevZ = obj->z;
    D_80144630_liftLoopSE = -1;
    obj->baseY = obj->y;
    return 0;
}
