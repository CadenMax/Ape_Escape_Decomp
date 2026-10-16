#include "ctx.h"
#include "zako.h"

extern void Effect_Spawn_80069918(s32, SVECTOR *);

void ZakoAI_Type18_EmergeEffect_8013ECA8(Zako *z, s32 arg1) {
    SVECTOR pos;

    pos.vx = z->posX;
    pos.vy = (z->posY - arg1 * 11) - 0xC8;
    pos.vz = z->posZ;
    Effect_Spawn_80069918(0x2D, &pos);
}
