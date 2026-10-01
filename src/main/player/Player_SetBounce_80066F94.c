#include "ctx.h"
#include "player.h"

extern Player D_800EC2A0_player;

// Sets player flags 0x40; the next Player_Update moves Spike up 1, sets moveY = -0x6E and state 0x2C (a hop). Callers are room-object code (Trampoline_Update_80093A6C).
void Player_SetBounce_80066F94(void) {
    D_800EC2A0_player.flags |= 0x40;
}
