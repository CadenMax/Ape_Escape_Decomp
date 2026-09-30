#include "ctx.h"
#include "player.h"

extern Player D_800EC2A0_player;

// True when Spike is within horizontal radius `radius` of point (x, z).
s32 Player_WithinXZ_80057114(s32 x, s32 z, s32 radius) {
    s32 dx;
    s32 dz;

    dx = D_800EC2A0_player.posX - x;
    dz = D_800EC2A0_player.posZ - z;
    return ((dx * dx) + (dz * dz)) < (radius * radius);
}
