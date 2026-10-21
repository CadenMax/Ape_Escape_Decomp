#include "ctx.h"
#include "player.h"

extern Player D_800EC2A0_player;
extern unsigned short D_800AE9D0_rand1, D_800AE9D2_rand2;
extern unsigned char D_8013F248_spikeAccelEffect[];
extern void Effect_SpawnFrom_8006974C(int, SVECTOR *, void *, int);

// The RNG loop runs 3–10 times, but only the last position is used, so it spawns one effect per call.
void RainingLake_SpikeAccelEffect_8013F0C0(void)
{
    int i;
    SVECTOR position;

    for (i = 0; i < (((D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1) >> 8) & 7) + 3; i++) {
        position.vx = D_800EC2A0_player.posX + (((D_800AE9D2_rand2 = D_800AE9D2_rand2 * 5 + 1) >> 8) & 127) - 64;
        position.vy = D_800EC2A0_player.posY;
        position.vz = D_800EC2A0_player.posZ + (((D_800AE9D2_rand2 = D_800AE9D2_rand2 * 5 + 1) >> 8) & 127) - 64;
    }

    Effect_SpawnFrom_8006974C(200, &position, D_8013F248_spikeAccelEffect, 0);
}
