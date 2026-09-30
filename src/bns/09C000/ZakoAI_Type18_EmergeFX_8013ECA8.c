#include "ctx.h"
#include "zako.h"

extern void Effect_Spawn_80069918(s32, SVECTOR *);

void ZakoAI_Type18_EmergeFX_8013ECA8(Zako *arg0, s32 arg1) {
    SVECTOR sp10;

    sp10.vx = arg0->posX;
    sp10.vy = (arg0->posY - arg1 * 11) - 0xC8;
    sp10.vz = arg0->posZ;
    Effect_Spawn_80069918(0x2D, &sp10);
}
