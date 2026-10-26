#include "ctx.h"
#include "effect.h"
#include "player.h"

extern RingEffect D_800AF600_deflectRingEffect;
extern void Effect_SpawnRings_800702E4(void *a0, void *a1, s32 a2, s32 a3, void *a4);

// Spawns the D_800AF600_deflectRingEffect effect template once (Effect_SpawnRings_800702E4) at pos, aimed away from the player in XZ; only caller Zako_SpawnDeflectSparks_8005746C (deflect sparks)
void Zako_SpawnDeflectRing_8005740C(Vec3u *pos) {
    s16 dir[3];

    dir[0] = pos->x - D_800EC2A0_player.posX;
    dir[1] = 0;
    dir[2] = pos->z - D_800EC2A0_player.posZ;
    Effect_SpawnRings_800702E4(pos, &D_800AF600_deflectRingEffect, 1, 0, dir);
}
