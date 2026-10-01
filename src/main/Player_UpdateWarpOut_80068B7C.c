#include "ctx.h"
#include "player.h"

extern Player D_800EC2A0_player;

extern void Player_DrawWarp_80068A50(void);
extern void Player_WarpOutEffects_8006CC88(void);

// Player_Update mode 13 (level exit, Game_Transition): stops motion, Player_DrawWarp_80068A50, Player_WarpOutEffects_8006CC88 while flyTimer < 0x10, then flyTimer++.
void Player_UpdateWarpOut_80068B7C(void) {
    D_800EC2A0_player.moveZ = 0;
    D_800EC2A0_player.moveY = 0;
    D_800EC2A0_player.moveX = 0;
    Player_DrawWarp_80068A50();
    if (D_800EC2A0_player.flyTimer < 0x10) {
        Player_WarpOutEffects_8006CC88();
    }
    D_800EC2A0_player.flyTimer++;
}
