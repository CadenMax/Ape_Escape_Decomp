#include "ctx.h"

extern void Player_DrawWarp_80068A50(void);
extern void Player_WarpInEffects_8006C98C(void);
extern s16 D_800EC3A0_playerFlyTimer;

// Player_Update mode 12 (stage arrival, Game_Transition: flyWarpTimer 0x1E, posY -= 0x200, state 0x24): Player_DrawWarp_80068A50, and Player_WarpInEffects_8006C98C while flyWarpTimer < 0x1E.
void Player_UpdateWarpIn_80068B3C(void) {
    Player_DrawWarp_80068A50();

    if (D_800EC3A0_playerFlyTimer < 0x1E) {
        Player_WarpInEffects_8006C98C();
    }
}
