#include "ctx.h"

typedef struct Vec3s {
    s16 x;
    s16 y;
    s16 z;
} Vec3s;

extern void Effect_Spawn_80069918(s32 arg0, Vec3s *arg1);

void ZakoAI_Type3F_ShotBurst_8013D850(Vec3s *pos) {
    Vec3s v;

    v.x = pos->x;
    v.y = pos->y;
    v.z = pos->z;
    Effect_Spawn_80069918(0x102, &v);
}
