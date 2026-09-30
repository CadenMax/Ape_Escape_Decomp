#include "ctx.h"
#include "player.h"

extern Player D_800EC2A0_player;

void func_80066F94(void) {
    D_800EC2A0_player.flags |= 0x40;
}
