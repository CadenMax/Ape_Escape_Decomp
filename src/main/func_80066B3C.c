#include "ctx.h"
#include "player.h"

extern Player D_800EC2A0_player;
extern s32 Vec_Length_80046638(s32 arg0, s32 arg1, s32 arg2);

// // As func_800669FC but also limits velY toward unk118 (3-D). Called by Player_Update with 0x1000.
s32 func_80066B3C(s32 arg0) {
    s32 dx;
    s32 dy;
    s32 dz;
    s32 len;

    dx = (D_800EC2A0_player.unk120 - D_800EC2A0_player.velX) / 64;
    dy = (D_800EC2A0_player.velY - D_800EC2A0_player.unk118) / 64;
    dz = (D_800EC2A0_player.unk128 - D_800EC2A0_player.velZ) / 64;
    len = Vec_Length_80046638(dx, dy, dz) * 64;
    if (arg0 < len) {
        D_800EC2A0_player.unk120 = D_800EC2A0_player.velX + (dx * arg0) / (len / 64);
        D_800EC2A0_player.velY = D_800EC2A0_player.unk118 + (dy * arg0) / (len / 64);
        D_800EC2A0_player.unk128 = D_800EC2A0_player.velZ + (dz * arg0) / (len / 64);
        return len;
    }
    return 0;
}
