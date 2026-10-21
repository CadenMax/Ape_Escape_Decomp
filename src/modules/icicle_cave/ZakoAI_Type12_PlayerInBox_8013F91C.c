#include "ctx.h"
#include "player.h"
#include "zako.h"

extern Player D_800EC2A0_player;
extern s32 D_800EC2C4_playerPosX;

s32 ZakoAI_Type12_PlayerInBox_8013F91C(Zako *z, s32 range) {
    s32 inside;
    s32 dy;

    inside = 0;

    if ((D_800EC2C4_playerPosX - z->posX) >= 0 ? (D_800EC2C4_playerPosX - z->posX) < range : (z->posX - D_800EC2C4_playerPosX) < range) {
        dy = D_800EC2A0_player.posY - z->posY + 0xD7;
        if (dy < 0) {
            dy = -dy;
        }

        if (dy < range) {
            if ((D_800EC2A0_player.posZ - z->posZ) >= 0 ? (D_800EC2A0_player.posZ - z->posZ) < range : (z->posZ - D_800EC2A0_player.posZ) < range) {
                inside = 1;
            }
        }
    }

    return inside;
}
