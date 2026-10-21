#include "ctx.h"
#include "zako.h"

extern s32 D_800EC2C4_playerPosX;
extern s32 D_800EC2C8_playerPosY;
extern s32 D_800EC2CC_playerPosZ;

s32 ZakoAI_Type12_PlayerInBox_801418D8(Zako *z, s32 range) {
    s32 ret = 0;

    if (((D_800EC2C4_playerPosX - z->posX) >= 0 ? (D_800EC2C4_playerPosX - z->posX) < range : (z->posX - D_800EC2C4_playerPosX) < range) &&
        ((D_800EC2C8_playerPosY - z->posY) >= 0 ? (D_800EC2C8_playerPosY - z->posY) < range : (z->posY - D_800EC2C8_playerPosY) < range) &&
        ((D_800EC2CC_playerPosZ - z->posZ) >= 0 ? (D_800EC2CC_playerPosZ - z->posZ) < range : (z->posZ - D_800EC2CC_playerPosZ) < range)) {
        ret = 1;
    }

    return ret;
}
