#include "ctx.h"
#include "player.h"
#include "game.h"
#include "roomobj.h"

extern Player D_800EC2A0_player;
extern Game D_800EC410_game;
extern void Vehicle_RequestBoard_8009B490(s32);

s32 Mechanism_VehiclePlaceUpdate_80091060(Mechanism *e) {
    RoomObj *obj;
    s32 dx;
    s32 dz;
    s32 r;
    s32 y;

    obj = &D_800EC410_game.roomObjs[e->roomObj];
    if (obj->flags & 0x8000) {
        return 0;
    }

    dx = obj->x - D_800EC2A0_player.posX;
    dz = obj->z - D_800EC2A0_player.posZ;
    r = obj->sizeX;
    if (((dx * dx) + (dz * dz)) >= (r * r)) {
        return 0;
    }

    y = obj->y;
    if (D_800EC2A0_player.posY < (y - obj->sizeY)) {
        return 0;
    }

    if (y < D_800EC2A0_player.posY) {
        return 0;
    }

    // Vehicle_RequestBoard takes no argument; the 0 is ignored
    Vehicle_RequestBoard_8009B490(0);
    return 0;
}
