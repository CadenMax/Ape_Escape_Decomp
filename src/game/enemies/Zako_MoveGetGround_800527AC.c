#include "ctx.h"
#include "game.h"
#include "zako.h"

extern Game D_800EC410_game;
extern int Zako_GetGroundY_80056C78(Zako *, int, int, int);

short Zako_MoveGetGround_800527AC(Zako *actor)
{
    actor->posX += actor->velX;
    actor->posZ += actor->velZ;
    actor->posY += actor->velY;
    D_800EC410_game.skipAreaFloor = 1;
    return Zako_GetGroundY_80056C78(actor, 0, 0, 0);
}
