#include "ctx.h"
#include "player.h"
#include "zako.h"

extern Player D_800EC2A0_player;
extern s32 D_800EC2C4_playerPosX;

s32 ZakoAI_Type12_PlayerInBox_8013F91C(Zako *arg0, s32 arg1) {
    s32 var_a3;
    s32 t;

    var_a3 = 0;
    if ((D_800EC2C4_playerPosX - arg0->posX) >= 0 ? (D_800EC2C4_playerPosX - arg0->posX) < arg1 : (arg0->posX - D_800EC2C4_playerPosX) < arg1) {
        t = D_800EC2A0_player.posY - arg0->posY + 0xD7;
        if (t < 0) {
            t = -t;
        }
        if (t < arg1) {
            if ((D_800EC2A0_player.posZ - arg0->posZ) >= 0 ? (D_800EC2A0_player.posZ - arg0->posZ) < arg1 : (arg0->posZ - D_800EC2A0_player.posZ) < arg1) {
                var_a3 = 1;
            }
        }
    }
    return var_a3;
}
