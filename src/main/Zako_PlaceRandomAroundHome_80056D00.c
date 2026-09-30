#include "ctx.h"
#include "zako.h"

extern u16 D_800AE9D0_rand1;
extern s32 func_8002FB70(s32);
extern s32 func_8002FC40(s32);

void Zako_PlaceRandomAroundHome_80056D00(Zako *arg0, s16 arg1) {
    s32 angle;

    D_800AE9D0_rand1 = (D_800AE9D0_rand1 * 5) + 1;
    angle = (((D_800AE9D0_rand1 >> 8) << 12) / 255) % 4096;
    arg0->posX = arg0->homeX + ((func_8002FB70(angle) * arg1) >> 12);
    arg0->posZ = arg0->homeZ + ((func_8002FC40(angle) * arg1) >> 12);
    arg0->posY = arg0->homeY;
}
