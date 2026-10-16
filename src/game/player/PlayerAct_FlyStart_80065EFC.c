#include "ctx.h"
#include "player.h"

extern Player D_800EC2A0_player;
extern void Pad_Vibrate_8001418C(s32, s32, s32);

void PlayerAct_FlyStart_80065EFC(void) {
    D_800EC2A0_player.flyWarpTimer = 0;
    D_800EC2A0_player.velY = 0;
    Pad_Vibrate_8001418C(1, 0xFF, 0x14);
}
