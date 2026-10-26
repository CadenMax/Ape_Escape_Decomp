#include "ctx.h"
#include "effect.h"
#include "player.h"
#include "zako.h"

extern RingEffect D_800AF600_deflectRingEffect;

// Spawns the D_800AF600_deflectRingEffect effect template once (Effect_SpawnRings_800702E4) at pos, aimed away from the player in XZ; only caller Zako_SpawnDeflectSparks_8005746C (deflect sparks)
void Zako_SpawnDeflectRing_8005740C(Vec3u *pos) {
    s16 dir[3];

    dir[0] = pos->x - D_800EC2A0_player.posX;
    dir[1] = 0;
    dir[2] = pos->z - D_800EC2A0_player.posZ;
    Effect_SpawnRings_800702E4((SVECTOR *)pos, &D_800AF600_deflectRingEffect, 1, 0, (SVECTOR *)dir);
}
