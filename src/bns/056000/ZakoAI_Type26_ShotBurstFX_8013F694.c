#include "ctx.h"

typedef struct Vec3s16 {
    s16 x;
    s16 y;
    s16 z;
} Vec3s16;

extern void Effect_Spawn_80069918(s32 arg0, Vec3s16 *arg1);

// // D_800AF430_zakoHandlers[0] also holds 0x8013F694; that entry belongs to Dinosaur Valley (bns.033000), not to this helper.
void ZakoAI_Type26_ShotBurstFX_8013F694(Vec3s16 *arg0) {
    Vec3s16 sp10;

    sp10.x = arg0->x;
    sp10.y = arg0->y;
    sp10.z = arg0->z;
    Effect_Spawn_80069918(0x102, &sp10);
}
