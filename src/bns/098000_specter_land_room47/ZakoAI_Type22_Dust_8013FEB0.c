#include "ctx.h"
#include "zako.h"

extern void Effect_Spawn_80069918(s32, SVECTOR *);

void ZakoAI_Type22_Dust_8013FEB0(Zako *z) {
    SVECTOR pos;

    pos.vx = z->posX;
    pos.vy = z->posY;
    pos.vz = z->posZ;
    Effect_Spawn_80069918(4, &pos);
}
