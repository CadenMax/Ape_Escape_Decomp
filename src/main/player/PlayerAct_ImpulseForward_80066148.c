#include "ctx.h"
#include "player.h"

extern Player D_800EC2A0_player;

// Player action 9: adds dir << 5 to accelX / accelZ (an impulse along the facing). No transition, per-frame or state-script entry of the 10 animation sets uses action 9 (RAM dump) and nothing calls it directly.
void PlayerAct_ImpulseForward_80066148(void) {
    D_800EC2A0_player.accelX = D_800EC2A0_player.accelX + (D_800EC2A0_player.dir.vx << 5);
    D_800EC2A0_player.accelZ = D_800EC2A0_player.accelZ + (D_800EC2A0_player.dir.vz << 5);
}
