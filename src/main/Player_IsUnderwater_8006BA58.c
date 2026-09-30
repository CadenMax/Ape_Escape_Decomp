#include "ctx.h"
#include "player.h"

extern u8 D_800BAE3B;
extern Player D_800EC2A0_player;

// // Returns 1 when Spike is in a water zone (D_800BAE3B) with the surface more than 0x100 above posY; Camera_FollowStep then uses the underwater distance 0x294.
s32 Player_IsUnderwater_8006BA58(void) {
    s32 var_v1;

    var_v1 = 0;
    if (D_800BAE3B != 0) {
        var_v1 = D_800EC2A0_player.posY - 0x100;
        var_v1 = D_800EC2A0_player.waterY < var_v1;
    }
    return var_v1;
}
