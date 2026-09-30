#include "ctx.h"
#include "player.h"

extern Player D_800EC2A0_player;
extern s32 Vec_Length_80046638(s32 arg0, s32 arg1, s32 arg2);

// Moves unk120/unk128 toward velX/velZ by at most arg (returns the remaining distance, 0 when reached). Called by Player_Update with the per-surface limits in D_800AF040.
s32 func_800669FC(s32 arg0) {
    s32 dx;
    s32 dz;
    s32 len;

    dx = (D_800EC2A0_player.velX - D_800EC2A0_player.prevVelX) / 64;
    dz = (D_800EC2A0_player.velZ - D_800EC2A0_player.prevVelZ) / 64;
    len = Vec_Length_80046638(dx, 0, dz) * 64;
    if (arg0 < len) {
        D_800EC2A0_player.velX = D_800EC2A0_player.prevVelX + (dx * arg0) / (len / 64);
        D_800EC2A0_player.velZ = D_800EC2A0_player.prevVelZ + (dz * arg0) / (len / 64);
        return len;
    }
    return 0;
}
