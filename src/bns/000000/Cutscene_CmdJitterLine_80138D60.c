#include "ctx.h"

extern u16 D_800AE9D0_rand1[];
extern void Effect_DrawBolt_8006F2D4(SVECTOR *, SVECTOR *, s32);

void Cutscene_CmdJitterLine_80138D60(s32 arg0, s16 *arg1) {
    SVECTOR a;
    SVECTOR b;

    a.vx = arg1[0];
    a.vy = arg1[1];
    a.vz = arg1[2];
    b.vx = arg1[3];
    b.vy = arg1[4];
    b.vz = arg1[5];
    D_800AE9D0_rand1[0] = D_800AE9D0_rand1[0] * 5 + 1;
    Effect_DrawBolt_8006F2D4(&a, &b, (D_800AE9D0_rand1[0] >> 4) & 0xFF0);
}
