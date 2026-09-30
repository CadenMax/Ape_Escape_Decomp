#include "ctx.h"
#include "pad.h"
#include "player.h"

extern Player D_800EC2A0_player;
extern Pad D_800E53E0_pad;
extern void func_80066088(Player *arg0);

// Player action 31: unk74 = the right stick's world direction turned 90 degrees (-z, x), then action 38 (func_80066088).
void func_80066658(void) {
    D_800EC2A0_player.targetDir.vy = 0;
    D_800EC2A0_player.targetDir.vx = -D_800E53E0_pad.rightWorld.vz;
    D_800EC2A0_player.targetDir.vz = D_800E53E0_pad.rightWorld.vx;
    func_80066088(&D_800EC2A0_player);
}
