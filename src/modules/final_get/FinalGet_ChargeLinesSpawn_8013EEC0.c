#include "ctx.h"
#include "finalget.h"

extern u16 D_800AE9D0_rand1;
extern FinalGetChargeLine D_801427C0_chargeLines[];

#define RND() (D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1)

void FinalGet_ChargeLinesSpawn_8013EEC0(FinalGetBoss *src, s32 big) {
    s32 i;
    s16 t;
    FinalGetChargeLine *p;
    s32 life;
    s32 k;

    i = 31;
    p = D_801427C0_chargeLines;
    life = 0x20;

    for (; i >= 0; i--, p++) {
        p->life = life;
        p->effect = (RND() >> 8) & 1;
        p->delay = (RND() >> 8) & 0xF;
        k = -0x24E;

        if (big != 0) {
            p->x = src->posX + (((RND() >> 8) - 0x80) << 4);
            t = ((RND() >> 4) & 0xFF0) - 0xA4E;
            p->y = src->posY + t;
            p->z = src->posZ + (((RND() >> 8) - 0x80) << 4);
            p->dy = k;
        } else {
            p->x = src->posX + (((RND() >> 8) - 0x80) << 3);
            p->y = src->posY - ((RND() >> 6) & 0x3FC);
            p->z = src->posZ + (((RND() >> 8) - 0x80) << 3);
            p->dy = -0x40;
        }
    }
}
