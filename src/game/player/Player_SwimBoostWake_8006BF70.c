#include "ctx.h"
#include "player.h"

extern void Effect_Spawn_80069918(s32 arg0, void *arg1);

extern Player D_800EC2A0_player;

// Swim-boost effects 0x14 (small bubbles, seen in game from Monkey_SpawnSwimBubbles_80039220) and 0x15 just behind Spike (dir / 64) at y - 0x30. Player_Update calls it while the boost timer D_800F5290_swim.boostEffectTimer >= 0xB.
void Player_SwimBoostWake_8006BF70(void) {
    s16 buf[3];

    buf[0] = D_800EC2A0_player.posX - ((s32)((u16)D_800EC2A0_player.dir.vx << 16) >> 22);
    buf[1] = D_800EC2A0_player.posY - 0x30;
    buf[2] = D_800EC2A0_player.posZ - ((s32)((u16)D_800EC2A0_player.dir.vz << 16) >> 22);
    Effect_Spawn_80069918(0x14, buf);
    Effect_Spawn_80069918(0x15, buf);
}
