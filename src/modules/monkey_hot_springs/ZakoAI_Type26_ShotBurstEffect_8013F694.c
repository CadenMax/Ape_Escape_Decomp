#include "ctx.h"

typedef struct Vec3s16 {
    s16 x;
    s16 y;
    s16 z;
} Vec3s16;

extern void Effect_Spawn_80069918(s32 arg0, Vec3s16 *arg1);

// D_800AF430_zakoHandlers[0] also holds 0x8013F694; that entry belongs to Dinosaur Valley (bns.033000), not to this helper.
void ZakoAI_Type26_ShotBurstEffect_8013F694(Vec3s16 *shot) {
    Vec3s16 pos;

    pos.x = shot->x;
    pos.y = shot->y;
    pos.z = shot->z;
    Effect_Spawn_80069918(0x102, &pos);
}
