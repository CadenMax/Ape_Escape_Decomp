#include "ctx.h"

typedef struct {
    s16 x;
    s16 y;
    s16 z;
} Vec3s;

extern void Effect_Spawn_80069918(s32, Vec3s *);

void ZakoAI_Type26_ShotTrailEffect_8013F654(Vec3s *shot) {
    Vec3s pos;

    pos.x = shot->x;
    pos.y = shot->y;
    pos.z = shot->z;
    Effect_Spawn_80069918(4, &pos);
}
