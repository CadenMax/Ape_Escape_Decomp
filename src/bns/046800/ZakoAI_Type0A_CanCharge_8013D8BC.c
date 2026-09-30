#include "ctx.h"
#include "zako.h"

extern s32 D_800EC2C8_playerPosY;
extern s32 Zako_SeesPlayer_800567D8(Zako *arg0, s32 arg1, s32 arg2, s32 arg3);
extern s32 Zako_IsOutsideArea_80055390(Zako *arg0, s32 arg1);

s32 ZakoAI_Type0A_CanCharge_8013D8BC(Zako *arg0) {
    s32 diff;

    if (Zako_SeesPlayer_800567D8(arg0, 0x5A, 0xB50, 0x400) != 0) {
        if (Zako_SeesPlayer_800567D8(arg0, 0x5A, 0xB50, 0x100) == 0) {
            diff = D_800EC2C8_playerPosY - arg0->posY;
            if (diff < 0) {
                diff = arg0->posY - D_800EC2C8_playerPosY;
            }
            if (diff < 0x401) {
                if ((arg0->pathLen != 0) || (Zako_IsOutsideArea_80055390(arg0, 0) == 0)) {
                    return 1;
                }
                return 0;
            }
            return 0;
        }
        return 0;
    }
    return 0;
}
