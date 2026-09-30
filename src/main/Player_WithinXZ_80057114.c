#include "ctx.h"
#include "player.h"

extern Player D_800EC2A0_player;

// True when Spike is within horizontal radius `arg2` of point (arg0, arg1) (x, z).
s32 Player_WithinXZ_80057114(s32 arg0, s32 arg1, s32 arg2) {
    s32 dx;
    s32 dz;

    dx = D_800EC2A0_player.posX - arg0;
    dz = D_800EC2A0_player.posZ - arg1;
    return ((dx * dx) + (dz * dz)) < (arg2 * arg2);
}
