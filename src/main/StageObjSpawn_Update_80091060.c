#include "ctx.h"
#include "player.h"
#include "game.h"
#include "roomobj.h"

extern Player D_800EC2A0_player;
extern Game D_800EC410_game;
extern void StageObj_RequestBoard_8009B490(s32);

s32 StageObjSpawn_Update_80091060(SpawnEntry *arg0) {
    RoomObj *e;
    s32 dx;
    s32 dz;
    s32 r;
    s32 y;

    e = &D_800EC410_game.roomObjs[arg0->roomObj];
    if (e->flags & 0x8000) {
        return 0;
    }
    dx = e->x - D_800EC2A0_player.posX;
    dz = e->z - D_800EC2A0_player.posZ;
    r = e->sizeX;
    if (((dx * dx) + (dz * dz)) >= (r * r)) {
        return 0;
    }
    y = e->y;
    if (D_800EC2A0_player.posY < (y - e->sizeY)) {
        return 0;
    }
    if (y < D_800EC2A0_player.posY) {
        return 0;
    }
    StageObj_RequestBoard_8009B490(0);
    return 0;
}
