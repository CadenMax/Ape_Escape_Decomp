#include "ctx.h"
#include "player.h"

extern Player D_800EC2A0_player;
extern void Effect_GroundImpact_8006B5D0(s16 a0, s16 a1, s16 a2);

// Script callback D_800B035C_playerScriptCallbacks[1]: Effect_GroundImpact_8006B5D0 (ground impact) at Spike's position. Also called by PlayerAct_Land (long falls and the hip-drop landing state 0x45), Player_Update, Player_HandleContact and Player_SetMode_8007B3D4.
void Player_GroundImpact_8006BFE4(void) {
    Effect_GroundImpact_8006B5D0(D_800EC2A0_player.posX, D_800EC2A0_player.posY, D_800EC2A0_player.posZ);
}
