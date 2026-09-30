#include "ctx.h"
#include "zako.h"

extern void Effect_Spawn_80069918(s32, SVECTOR *);

void ZakoAI_Type39_Dust_8013F450(Zako *z) {
    SVECTOR pos;

    pos.vx = z->posX;
    pos.vy = z->posY;
    pos.vz = z->posZ;
    Effect_Spawn_80069918(5, &pos);
}
