#include "ctx.h"

typedef struct Vec3s {
    s16 x;
    s16 y;
    s16 z;
} Vec3s;

extern void Effect_Spawn_80069918(s32 arg0, Vec3s *arg1);

void ZakoAI_Type28_ShotTrail_801402F8(Vec3s *shot) {
    Vec3s pos;

    pos.x = shot->x;
    pos.y = shot->y;
    pos.z = shot->z;
    Effect_Spawn_80069918(4, &pos);
}
