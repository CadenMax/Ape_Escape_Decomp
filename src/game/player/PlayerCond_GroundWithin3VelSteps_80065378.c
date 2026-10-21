#include "ctx.h"
#include "player.h"

extern Player D_800EC2A0_player;
extern s16 Ground_GetHeight_80043420(s32 arg0, s32 arg1, s32 arg2);

// Player condition 20: not in a pit (notInPit) and the ground height one velY step ahead is above posY + (velY / 4096) * 3 (divided first, then multiplied). Not used by the player-data lists seen in play: no call or table read over ground, air, swim, tank and RC car play (seen in PCSX-Redux, in-game tests round 14).
s32 PlayerCond_GroundWithin3VelSteps_80065378(void) {
    s32 ret;
    s16 groundY;

    ret = 0;

    if (D_800EC2A0_player.notInPit != 0) {
        groundY = Ground_GetHeight_80043420(D_800EC2A0_player.posX, D_800EC2A0_player.posY + D_800EC2A0_player.velY / 4096, D_800EC2A0_player.posZ);
        if (groundY < D_800EC2A0_player.posY + (D_800EC2A0_player.velY / 4096) * 3) {
            ret = 1;
        }
    }

    return ret;
}
