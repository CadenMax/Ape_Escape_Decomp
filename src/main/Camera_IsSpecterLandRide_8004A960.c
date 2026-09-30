#include "ctx.h"
#include "game.h"

extern Game D_800EC410_game;

// // True while Spike rides (playerMode 2) in rooms 0x48-0x4C: Camera_UpdateFollow then runs bns.09C000's SpecterLand_RideCamFollow_8013D000 and Camera_Select refuses the look camera.
s32 Camera_IsSpecterLandRide_8004A960(void) {
    s32 ret;
    u32 tmp;

    ret = 0;
    if (D_800EC410_game.playerMode == 2) {
        tmp = D_800EC410_game.room - 0x48;
        ret = tmp < 5U;
    }
    return ret;
}
