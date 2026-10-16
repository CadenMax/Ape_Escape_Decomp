#include "ctx.h"
#include "player.h"

extern Player D_800EC2A0_player;

void StageObj_RequestBoard_8009B490(void) {
    D_800EC2A0_player.flags = D_800EC2A0_player.flags | 0x10;
}
