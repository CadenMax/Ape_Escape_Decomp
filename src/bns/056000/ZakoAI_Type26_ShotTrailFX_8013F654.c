#include "ctx.h"

typedef struct {
    s16 x;
    s16 y;
    s16 z;
} Vec3s;

extern void Effect_Spawn_80069918(s32, Vec3s *);

void ZakoAI_Type26_ShotTrailFX_8013F654(Vec3s *arg0) {
    Vec3s sp10;

    sp10.x = arg0->x;
    sp10.y = arg0->y;
    sp10.z = arg0->z;
    Effect_Spawn_80069918(4, &sp10);
}
