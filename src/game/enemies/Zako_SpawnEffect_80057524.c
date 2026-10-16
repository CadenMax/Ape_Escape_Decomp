#include "ctx.h"
#include "zako.h"

typedef struct {
    s16 x;
    s16 y;
    s16 z;
} Vec16_80057524;

extern void Effect_Spawn_80069918(s32 arg0, void *arg1);

void Zako_SpawnEffect_80057524(Zako *z, s16 effectId, s32 dx, s32 dy, s32 dz) {
    Vec16_80057524 pos;

    pos.x = (u16)z->posX + dx;
    pos.y = z->posY - dy;
    pos.z = z->posZ + dz;
    Effect_Spawn_80069918(effectId, &pos);
}
