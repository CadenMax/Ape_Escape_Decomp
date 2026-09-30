#include "ctx.h"
#include "zako.h"

extern u16 D_800AE9D0_rand1;
extern u16 D_800AE9D2_rand2;
extern s32 func_8002FC40(s32);
extern s32 func_8002FB70(s32);
extern void Effect_Spawn_80069918(s32, SVECTOR *);

void ZakoAI_Type6A_DamageSpark_8013EF18(Zako *arg0) {
    SVECTOR sp10;
    s32 angle;

    D_800AE9D0_rand1 = (D_800AE9D0_rand1 * 5) + 1;
    angle = (arg0->heading + ((((D_800AE9D0_rand1 >> 8) << 12) / 510)) + 0xC00) % 0x1000;
    sp10.vx = arg0->posX + ((func_8002FC40(angle) << 8) >> 12);
    D_800AE9D2_rand2 = (D_800AE9D2_rand2 * 5) + 1;
    sp10.vy = (arg0->posY - (D_800AE9D2_rand2 >> 8)) - 0x12C;
    sp10.vz = arg0->posZ + ((func_8002FB70(angle) << 8) >> 12);
    Effect_Spawn_80069918(7, &sp10);
}
