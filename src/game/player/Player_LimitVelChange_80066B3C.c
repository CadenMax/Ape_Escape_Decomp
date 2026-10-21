#include "ctx.h"
#include "player.h"

extern Player D_800EC2A0_player;
extern s32 Vec_Length_80046638(s32 arg0, s32 arg1, s32 arg2);

// 3-D form of Player_LimitVelChangeXZ_800669FC: also limits velY - prevVelY. Called by Player_Update with 0x1000.
s32 Player_LimitVelChange_80066B3C(s32 maxDelta) {
    s32 dx;
    s32 dy;
    s32 dz;
    s32 len;

    dx = (D_800EC2A0_player.velX - D_800EC2A0_player.prevVelX) / 64;
    dy = (D_800EC2A0_player.velY - D_800EC2A0_player.prevVelY) / 64;
    dz = (D_800EC2A0_player.velZ - D_800EC2A0_player.prevVelZ) / 64;
    len = Vec_Length_80046638(dx, dy, dz) * 64;
    if (maxDelta < len) {
        D_800EC2A0_player.velX = D_800EC2A0_player.prevVelX + (dx * maxDelta) / (len / 64);
        D_800EC2A0_player.velY = D_800EC2A0_player.prevVelY + (dy * maxDelta) / (len / 64);
        D_800EC2A0_player.velZ = D_800EC2A0_player.prevVelZ + (dz * maxDelta) / (len / 64);
        return len;
    }

    return 0;
}
