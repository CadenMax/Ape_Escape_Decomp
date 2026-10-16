#include "ctx.h"

extern s16 D_800F5224_clubSpinHold;
extern void Player_PlaySE_800689CC(s32 arg0);

// Player action 18: D_800F5224_clubSpinHold = 5 and Player_PlaySE_800689CC(2). Stun Club spin start (0x80/0x81/0x86 -> 0x8A/0x8B, 0x88 -> 0x8A, 0x89 -> 0x8B).
void PlayerAct_ClubSpinStart_800667A4(void) {
    D_800F5224_clubSpinHold = 5;
    Player_PlaySE_800689CC(2);
}
