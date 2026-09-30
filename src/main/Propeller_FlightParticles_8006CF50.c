#include "ctx.h"
#include "player.h"
#include "game.h"

extern u16 D_800AE9D0_rand1;
extern Player D_800EC2A0_player;
extern Game D_800EC410_game;

extern void Effect_Spawn_80069918(s32 arg0, void *arg1);

// // Propeller flight particles: effect 0x30 randomly around Spike at head height (posY - 0x100), effect 4 every 4th frame. Propeller_Update in states 0x83-0x84.
void Propeller_FlightParticles_8006CF50(void) {
    s16 sp10[3];

    D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1;
    sp10[0] = D_800EC2A0_player.posX + (D_800AE9D0_rand1 >> 8) - 0x80;
    sp10[1] = D_800EC2A0_player.posY - 0x100;
    D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1;
    sp10[2] = D_800EC2A0_player.posZ + (D_800AE9D0_rand1 >> 8) - 0x80;
    Effect_Spawn_80069918(0x30, sp10);
    if (!(D_800EC410_game.frame & 3)) {
        Effect_Spawn_80069918(4, sp10);
    }
}
