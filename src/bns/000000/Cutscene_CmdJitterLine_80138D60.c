#include "ctx.h"

extern u16 D_800AE9D0_rand1[];
extern void Effect_DrawBolt_8006F2D4(SVECTOR *, SVECTOR *, s32);

void Cutscene_CmdJitterLine_80138D60(s32 cmd, s16 *args) {
    SVECTOR a;
    SVECTOR b;

    a.vx = args[0];
    a.vy = args[1];
    a.vz = args[2];
    b.vx = args[3];
    b.vy = args[4];
    b.vz = args[5];
    D_800AE9D0_rand1[0] = D_800AE9D0_rand1[0] * 5 + 1;
    Effect_DrawBolt_8006F2D4(&a, &b, (D_800AE9D0_rand1[0] >> 4) & 0xFF0);
}
