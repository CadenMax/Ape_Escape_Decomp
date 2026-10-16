#include "ctx.h"
#include "player.h"

extern Player D_800EC2A0_player;
extern s16 Ground_GetHeight_80043420(s32 arg0, s32 arg1, s32 arg2);
extern void Effect_Spawn_80069918(s32 arg0, void *arg1);

// Script callback D_800B035C_playerScriptCallbacks[2]: effect 5 on the ground below Spike.
void Player_SpawnGroundEffect_8006B710(void) {
    u16 buf[3];

    buf[0] = (u16) D_800EC2A0_player.posX;
    buf[1] = Ground_GetHeight_80043420(D_800EC2A0_player.posX, D_800EC2A0_player.posY, D_800EC2A0_player.posZ);
    buf[2] = (u16) D_800EC2A0_player.posZ;
    Effect_Spawn_80069918(5, buf);
}
