#include "ctx.h"

typedef struct Vec3s16 {
    u16 x;
    u16 y;
    u16 z;
} Vec3s16;

extern void Effect_Spawn_80069918(s32 arg0, Vec3s16 *arg1);

void ZakoAI_Type28_ShotTrail_80140C0C(Vec3s16 *arg0) {
    Vec3s16 sp10;

    sp10.x = arg0->x;
    sp10.y = arg0->y;
    sp10.z = arg0->z;
    Effect_Spawn_80069918(4, &sp10);
}
