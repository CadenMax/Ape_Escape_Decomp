#include "ctx.h"
#include "zako.h"

extern void Effect_Spawn_80069918(s32, SVECTOR *);

void ZakoAI_Type22_Dust_8013FEB0(Zako *arg0) {
    SVECTOR sp10;

    sp10.vx = arg0->posX;
    sp10.vy = arg0->posY;
    sp10.vz = arg0->posZ;
    Effect_Spawn_80069918(4, &sp10);
}
