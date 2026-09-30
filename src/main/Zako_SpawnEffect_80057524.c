#include "ctx.h"
#include "zako.h"

typedef struct {
    s16 x;
    s16 y;
    s16 z;
} Vec16_80057524;

extern void Effect_Spawn_80069918(s32 arg0, void *arg1);

void Zako_SpawnEffect_80057524(Zako *arg0, s16 arg1, s32 arg2, s32 arg3, s32 arg4) {
    Vec16_80057524 local;

    local.x = (u16)arg0->posX + arg2;
    local.y = arg0->posY - arg3;
    local.z = arg0->posZ + arg4;
    Effect_Spawn_80069918(arg1, &local);
}
