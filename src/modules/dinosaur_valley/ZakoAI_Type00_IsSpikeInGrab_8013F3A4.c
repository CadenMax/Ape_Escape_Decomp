#include "ctx.h"
#include "zako.h"

extern s32 D_800EC2C4_playerPosX;
extern s32 D_800EC2C8_playerPosY;
extern s32 D_800EC2CC_playerPosZ;

extern void ZakoAI_Type00_GrabPoint_8013F300(Zako *, s16 *);

s32 ZakoAI_Type00_IsSpikeInGrab_8013F3A4(Zako *z) {
    s16 grab[4];
    s32 dx, dy, dz;
    s32 spikeY;
    s32 ret;

    ZakoAI_Type00_GrabPoint_8013F300(z, grab);
    ret = 0;
    dx = D_800EC2C4_playerPosX - grab[0];
    if (dx >= 0 ? (dx < 0x80) : ((grab[0] - D_800EC2C4_playerPosX) < 0x80)) {
        spikeY = D_800EC2C8_playerPosY + 0x1F4;
        dy = spikeY - z->posY;
        if (dy >= 0 ? (dy < 0x80) : ((z->posY - spikeY) < 0x80)) {
            dz = D_800EC2CC_playerPosZ - grab[2];
            if (dz >= 0 ? (dz < 0x80) : ((grab[2] - D_800EC2CC_playerPosZ) < 0x80)) {
                ret = 1;
            }
        }
    }

    return ret;
}
