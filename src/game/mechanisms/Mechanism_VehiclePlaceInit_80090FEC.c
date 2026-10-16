#include "ctx.h"
#include "game.h"
#include "roomobj.h"

extern Game D_800EC410_game;
extern void Vehicle_Place_8009B658(s32, s32, s32, Mechanism *);

s32 Mechanism_VehiclePlaceInit_80090FEC(Mechanism *e) {
    RoomObj *obj;

    obj = &D_800EC410_game.roomObjs[e->roomObj];
    obj->areaMask = 0x1111;
    obj->flags = (obj->flags & 0xFFF0) | 1;
    e->state = 0;
    e->unk6 = 0;
    Vehicle_Place_8009B658(e->unk8, e->roomObj, e->unkA, e);
    return 0;
}
