#include "ctx.h"
#include "player.h"

extern Player D_800EC2A0_player;

void func_8009B490(void) {
    D_800EC2A0_player.flags = D_800EC2A0_player.flags | 0x10;
}
