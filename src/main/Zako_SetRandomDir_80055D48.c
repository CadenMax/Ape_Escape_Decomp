#include "ctx.h"
#include "zako.h"

extern u16 D_800AE9D2_rand2;
extern void Zako_SetMoveDir_80055544(Zako *, s16 *, s16, s16);

void Zako_SetRandomDir_80055D48(Zako *arg0, s16 arg1, s16 arg2) {
    arg0->velY = 0;
    D_800AE9D2_rand2 = D_800AE9D2_rand2 * 5 + 1;
    arg0->velX = (u32)((D_800AE9D2_rand2 >> 8) * 3) / 32 - 12;
    D_800AE9D2_rand2 = D_800AE9D2_rand2 * 5 + 1;
    arg0->velZ = (u32)((D_800AE9D2_rand2 >> 8) * 3) / 32 - 12;
    Zako_SetMoveDir_80055544(arg0, &arg0->velX, arg1, arg2);
}
