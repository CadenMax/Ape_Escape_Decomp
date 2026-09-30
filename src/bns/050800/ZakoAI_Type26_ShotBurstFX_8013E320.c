#include "ctx.h"

extern void Effect_Spawn_80069918(int, SVECTOR *);

void ZakoAI_Type26_ShotBurstFX_8013E320(SVECTOR *arg0) {
    SVECTOR sp10;

    sp10.vx = arg0->vx;
    sp10.vy = arg0->vy;
    sp10.vz = arg0->vz;
    Effect_Spawn_80069918(0x102, &sp10);
}
