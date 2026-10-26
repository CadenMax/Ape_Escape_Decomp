#include "ctx.h"
#include "zako.h"

extern void Effect_Spawn_80069918(s32 arg0, void *arg1);

void Zako_SpawnEffect_80057524(Zako *z, s16 effectId, s32 dx, s32 dy, s32 dz) {
    Vec3s pos;

    pos.x = z->posX + dx;
    pos.y = z->posY - dy;
    pos.z = z->posZ + dz;
    Effect_Spawn_80069918(effectId, &pos);
}
