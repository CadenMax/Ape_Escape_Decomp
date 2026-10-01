#include "ctx.h"
#include "player.h"

extern Player D_800EC2A0_player;
extern s32 D_800EC0E4_jump4;

// Player action 4 (state 0x16 -> 0x17, after L3 in the air): stops horizontal motion and sets vertical
// velocity to jump4, so Spike falls straight down; landing in state 0x45 calls Player_GroundImpact. The
// game's help text: L3 while jumping lands "straight down with a Hip Drop Attack" (PAL .bin 0x2BC8FC /
// 0x2BC92D).
void PlayerAct_HipDrop_80065E4C(void) {
    D_800EC2A0_player.velX = 0;
    D_800EC2A0_player.prevVelX = 0;
    D_800EC2A0_player.velZ = 0;
    D_800EC2A0_player.prevVelZ = 0;
    D_800EC2A0_player.velY = D_800EC0E4_jump4 << 7;
}
