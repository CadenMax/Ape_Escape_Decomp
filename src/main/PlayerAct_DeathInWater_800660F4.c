#include "ctx.h"

extern void Player_SetState_80064268(s32 arg0);
extern u16 D_800EC3D8_playerArea;

// // Player action 39: in a water area (kind 1), Player_SetState(0x49). Player_Update calls it right after setting the out-of-cookies death state 0x22.
void PlayerAct_DeathInWater_800660F4(void) {
    if ((D_800EC3D8_playerArea >> 0xC) == 1) {
        Player_SetState_80064268(0x49);
    }
}
