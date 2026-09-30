#include "ctx.h"
#include "zako.h"

extern s32 D_800EC2C4;
extern s32 D_800EC2C8;
extern s32 D_800EC2CC;

s32 ZakoAI_Type12_PlayerInBox_801418D8(Zako *arg0, s32 arg1) {
    s32 ret = 0;

    if (((D_800EC2C4 - arg0->posX) >= 0 ? (D_800EC2C4 - arg0->posX) < arg1 : (arg0->posX - D_800EC2C4) < arg1) &&
        ((D_800EC2C8 - arg0->posY) >= 0 ? (D_800EC2C8 - arg0->posY) < arg1 : (arg0->posY - D_800EC2C8) < arg1) &&
        ((D_800EC2CC - arg0->posZ) >= 0 ? (D_800EC2CC - arg0->posZ) < arg1 : (arg0->posZ - D_800EC2CC) < arg1)) {
        ret = 1;
    }
    return ret;
}
