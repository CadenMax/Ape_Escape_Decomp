#include "ctx.h"
#include "zako.h"

extern u16 D_800AE9D0_rand1;
extern s32 func_8002FB70(s32);
extern s32 func_8002FC40(s32);

void Zako_PlaceRandomAroundHome_80056D00(Zako *z, s16 radius) {
    s32 angle;

    D_800AE9D0_rand1 = (D_800AE9D0_rand1 * 5) + 1;
    angle = (((D_800AE9D0_rand1 >> 8) << 12) / 255) % 4096;
    z->posX = z->homeX + ((func_8002FB70(angle) * radius) >> 12);
    z->posZ = z->homeZ + ((func_8002FC40(angle) * radius) >> 12);
    z->posY = z->homeY;
}
