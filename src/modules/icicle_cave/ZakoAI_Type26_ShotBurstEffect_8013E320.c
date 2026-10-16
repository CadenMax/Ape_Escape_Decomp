#include "ctx.h"

extern void Effect_Spawn_80069918(int, SVECTOR *);

void ZakoAI_Type26_ShotBurstEffect_8013E320(SVECTOR *pos) {
    SVECTOR v;

    v.vx = pos->vx;
    v.vy = pos->vy;
    v.vz = pos->vz;
    Effect_Spawn_80069918(0x102, &v);
}
