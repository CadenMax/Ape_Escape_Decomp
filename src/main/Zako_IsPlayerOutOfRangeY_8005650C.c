#include "ctx.h"
#include "zako.h"

extern s32 D_800EC2C8_playerPosY;

s32 Zako_IsPlayerOutOfRangeY_8005650C(Zako *arg0, s32 arg1) {
    s32 ret;
    s32 diff;

    ret = 0;
    if (((arg0->flags.w >> 2) & 1) == 0) {
        diff = D_800EC2C8_playerPosY - arg1;
        if (diff >= 0) {
            if (diff >= 0x601) {
                goto set;
            }
        } else {
            if ((arg1 - D_800EC2C8_playerPosY) >= 0x601) {
                goto set;
            }
        }
        goto end;
    }
set:
    ret = 1;
end:
    return ret;
}
