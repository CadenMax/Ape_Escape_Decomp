#include "ctx.h"
#include "player.h"

extern Player D_800EC2A0_player;
extern s32 Vec_Length_80046638(s32 arg0, s32 arg1, s32 arg2);

// Limits the change of (velX, velZ) from (prevVelX, prevVelZ) to length arg; returns the unclamped length when it had to clamp, else 0 (Player_Update then clears velSettled). Limits come from D_800AF040_surfaceGrip per surface.
s32 Player_LimitVelChangeXZ_800669FC(s32 maxDelta) {
    s32 dx;
    s32 dz;
    s32 len;

    dx = (D_800EC2A0_player.velX - D_800EC2A0_player.prevVelX) / 64;
    dz = (D_800EC2A0_player.velZ - D_800EC2A0_player.prevVelZ) / 64;
    len = Vec_Length_80046638(dx, 0, dz) * 64;
    if (maxDelta < len) {
        D_800EC2A0_player.velX = D_800EC2A0_player.prevVelX + (dx * maxDelta) / (len / 64);
        D_800EC2A0_player.velZ = D_800EC2A0_player.prevVelZ + (dz * maxDelta) / (len / 64);
        return len;
    }
    return 0;
}
