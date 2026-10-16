#include "ctx.h"

typedef struct Vec3s16 {
    s16 x;
    s16 y;
    s16 z;
} Vec3s16;

extern void Effect_Spawn_80069918(s32 arg0, Vec3s16 *arg1);

void ZakoAI_Type28_ShotTrailEffect_8013EFA4(Vec3s16 *src) {
    Vec3s16 pos;

    pos.x = src->x;
    pos.y = src->y;
    pos.z = src->z;
    Effect_Spawn_80069918(4, &pos);
}
