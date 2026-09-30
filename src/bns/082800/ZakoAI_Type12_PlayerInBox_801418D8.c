#include "ctx.h"
#include "zako.h"

extern s32 D_800EC2C4_playerPosX;
extern s32 D_800EC2C8_playerPosY;
extern s32 D_800EC2CC_playerPosZ;

s32 ZakoAI_Type12_PlayerInBox_801418D8(Zako *arg0, s32 arg1) {
    s32 ret = 0;

    if (((D_800EC2C4_playerPosX - arg0->posX) >= 0 ? (D_800EC2C4_playerPosX - arg0->posX) < arg1 : (arg0->posX - D_800EC2C4_playerPosX) < arg1) &&
        ((D_800EC2C8_playerPosY - arg0->posY) >= 0 ? (D_800EC2C8_playerPosY - arg0->posY) < arg1 : (arg0->posY - D_800EC2C8_playerPosY) < arg1) &&
        ((D_800EC2CC_playerPosZ - arg0->posZ) >= 0 ? (D_800EC2CC_playerPosZ - arg0->posZ) < arg1 : (arg0->posZ - D_800EC2CC_playerPosZ) < arg1)) {
        ret = 1;
    }
    return ret;
}
