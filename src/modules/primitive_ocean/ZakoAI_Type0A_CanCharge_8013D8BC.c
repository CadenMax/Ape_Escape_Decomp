#include "ctx.h"
#include "zako.h"

extern s32 D_800EC2C8_playerPosY;
extern s32 Zako_SeesPlayer_800567D8(Zako *arg0, s32 arg1, s32 arg2, s32 arg3);
extern s32 Zako_IsOutsideArea_80055390(Zako *arg0, s32 arg1);

s32 ZakoAI_Type0A_CanCharge_8013D8BC(Zako *z) {
    s32 dy;

    if (Zako_SeesPlayer_800567D8(z, 0x5A, 0xB50, 0x400) != 0) {
        if (Zako_SeesPlayer_800567D8(z, 0x5A, 0xB50, 0x100) == 0) {
            dy = D_800EC2C8_playerPosY - z->posY;
            if (dy < 0) {
                dy = z->posY - D_800EC2C8_playerPosY;
            }

            if (dy < 0x401) {
                if ((z->pathLen != 0) || (Zako_IsOutsideArea_80055390(z, 0) == 0)) {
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
