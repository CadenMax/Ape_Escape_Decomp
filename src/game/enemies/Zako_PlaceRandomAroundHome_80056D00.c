#include "ctx.h"
#include "zako.h"

extern u16 D_800AE9D0_rand1;
extern s32 rsin(s32);
extern s32 rcos(s32);

void Zako_PlaceRandomAroundHome_80056D00(Zako *z, s16 radius) {
    s32 angle;

    D_800AE9D0_rand1 = (D_800AE9D0_rand1 * 5) + 1;
    angle = (((D_800AE9D0_rand1 >> 8) << 12) / 255) % 4096;
    z->posX = z->homeX + ((rsin(angle) * radius) >> 12);
    z->posZ = z->homeZ + ((rcos(angle) * radius) >> 12);
    z->posY = z->homeY;
}
