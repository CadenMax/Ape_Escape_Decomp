#include "ctx.h"
#include "pad.h"
#include "player.h"

extern Pad D_800E53E0;
extern Player D_800EC2A0_player;

void func_80066728(void) {
    u16 temp;

    temp = D_800E53E0.rightGesture[D_800E53E0.head];
    if ((temp == 0x10) || (temp == 0x20)) {
        D_800EC2A0_player.unk74.vy = 0;
        D_800EC2A0_player.unk74.vx = D_800E53E0.rightWorld.vx;
        D_800EC2A0_player.unk74.vz = D_800E53E0.rightWorld.vz;
    }
}
