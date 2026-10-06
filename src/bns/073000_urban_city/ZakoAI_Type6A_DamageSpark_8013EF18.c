#include "ctx.h"
#include "zako.h"

extern u16 D_800AE9D0_rand1;
extern u16 D_800AE9D2_rand2;
extern s32 rcos(s32);
extern s32 rsin(s32);
extern void Effect_Spawn_80069918(s32, SVECTOR *);

void ZakoAI_Type6A_DamageSpark_8013EF18(Zako *z) {
    SVECTOR pos;
    s32 angle;

    D_800AE9D0_rand1 = (D_800AE9D0_rand1 * 5) + 1;
    angle = (z->heading + ((((D_800AE9D0_rand1 >> 8) << 12) / 510)) + 0xC00) % 0x1000;
    pos.vx = z->posX + ((rcos(angle) << 8) >> 12);
    D_800AE9D2_rand2 = (D_800AE9D2_rand2 * 5) + 1;
    pos.vy = (z->posY - (D_800AE9D2_rand2 >> 8)) - 0x12C;
    pos.vz = z->posZ + ((rsin(angle) << 8) >> 12);
    Effect_Spawn_80069918(7, &pos);
}
