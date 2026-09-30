#include "ctx.h"
#include "player.h"

extern u8 D_800BAE3B;
extern Player D_800EC2A0_player;

// // Returns 1 when D_800BAE3B is set and the water surface (unk13C) is above posY - 0x100.
s32 func_8006BA58(void) {
    s32 var_v1;

    var_v1 = 0;
    if (D_800BAE3B != 0) {
        var_v1 = D_800EC2A0_player.posY - 0x100;
        var_v1 = D_800EC2A0_player.unk13C < var_v1;
    }
    return var_v1;
}
