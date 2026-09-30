#include "ctx.h"

extern u16 D_800EC32E_playerAnimSpeed;

void PlayerAct_AnimSpeedHalf_80066540(void) {
    D_800EC32E_playerAnimSpeed = 0x800;
}
