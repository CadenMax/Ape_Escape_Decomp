#include "ctx.h"
#include "player.h"

extern u8 D_800BAE3B_playerInWater;
extern Player D_800EC2A0_player;

// // Returns 1 when Spike is in a water zone (D_800BAE3B_playerInWater) with the surface more than 0x100 above posY; Camera_FollowStep then uses the underwater distance 0x294.
s32 Player_IsUnderwater_8006BA58(void) {
    s32 ret;

    ret = 0;
    if (D_800BAE3B_playerInWater != 0) {
        ret = D_800EC2A0_player.posY - 0x100;
        ret = D_800EC2A0_player.waterY < ret;
    }
    return ret;
}
