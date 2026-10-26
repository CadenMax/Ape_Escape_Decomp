#include "ctx.h"
#include "zako.h"

extern u16 D_800AE9D2_rand2;

void Zako_SetRandomDir_80055D48(Zako *z, s16 speed, s16 headingOffset) {
    z->velY = 0;
    D_800AE9D2_rand2 = D_800AE9D2_rand2 * 5 + 1;
    z->velX = (u32)((D_800AE9D2_rand2 >> 8) * 3) / 32 - 12;
    D_800AE9D2_rand2 = D_800AE9D2_rand2 * 5 + 1;
    z->velZ = (u32)((D_800AE9D2_rand2 >> 8) * 3) / 32 - 12;
    Zako_SetMoveDir_80055544(z, &z->velX, speed, headingOffset);
}
