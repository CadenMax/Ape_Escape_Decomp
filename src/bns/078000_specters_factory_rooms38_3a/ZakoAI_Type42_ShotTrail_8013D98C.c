#include "ctx.h"

typedef struct {
    s16 x;                              // shot position x
    s16 y;                              // shot position y
    s16 z;                              // shot position z
} Vec3s;

extern void Effect_Spawn_80069918(s32, Vec3s *);

void ZakoAI_Type42_ShotTrail_8013D98C(Vec3s *pos) {
    Vec3s v;

    v.x = pos->x;
    v.y = pos->y;
    v.z = pos->z;
    Effect_Spawn_80069918(4, &v);
}
