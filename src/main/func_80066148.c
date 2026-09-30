#include "ctx.h"
#include "player.h"

extern Player D_800EC2A0_player;

// // Player action 9: adds dir << 5 to unk108 / unk110 (an impulse along the facing). Not used by the lists in the player data.
void func_80066148(void) {
    D_800EC2A0_player.unk108 = D_800EC2A0_player.unk108 + (D_800EC2A0_player.dir.vx << 5);
    D_800EC2A0_player.unk110 = D_800EC2A0_player.unk110 + (D_800EC2A0_player.dir.vz << 5);
}
