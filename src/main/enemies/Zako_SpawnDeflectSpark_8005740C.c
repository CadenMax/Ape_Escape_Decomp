#include "ctx.h"
#include "player.h"

typedef struct {
    u16 x;                              // spark position
    u16 y;                              // spark position
    u16 z;                              // spark position
} Struct_arg0;

extern Player D_800EC2A0_player;
extern void *D_800AF600_deflectSparkEffect;
extern void Effect_SpawnRings_800702E4(void *a0, void *a1, s32 a2, s32 a3, void *a4);

// Spawns the D_800AF600_deflectSparkEffect effect template once (Effect_SpawnRings_800702E4) at pos, aimed away from the player in XZ; only caller Zako_SpawnDeflectSparks_8005746C (deflect sparks)
void Zako_SpawnDeflectSpark_8005740C(Struct_arg0 *pos) {
    s16 dir[3];

    dir[0] = pos->x - D_800EC2A0_player.posX;
    dir[1] = 0;
    dir[2] = pos->z - D_800EC2A0_player.posZ;
    Effect_SpawnRings_800702E4(pos, &D_800AF600_deflectSparkEffect, 1, 0, dir);
}
