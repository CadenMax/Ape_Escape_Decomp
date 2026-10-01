#include "ctx.h"
#include "specterride.h"
#include "zako.h"

extern u16 D_800AE9D0_rand1;
extern ZakoDebris D_80142C40_type60Debris[];

#define RND() ((u16)(D_800AE9D0_rand1 = D_800AE9D0_rand1 * 5 + 1) >> 8)

void ZakoAI_Type60_BurstDebris_8013F418(Zako *s) {
    ZakoDebris *p;
    s32 i;

    for (i = 0; i < 16; i++) {
        p = &D_80142C40_type60Debris[i];
        p->posX = s->posX;
        p->posY = s->posY;
        p->posZ = s->posZ;
        p->velX = (RND() - 128) / 8;
        p->velZ = (RND() - 128) / 8;
        p->velY = -RND() / 5 - 32;
        p->spinX = ((RND() & 0xF) * 4096) / 360;
        p->spinY = ((RND() & 0xF) * 4096) / 360;
        p->spinZ = ((RND() & 0xF) * 4096) / 360;
        p->rotZ = 0;
        p->rotY = 0;
        p->rotX = 0;
        p->life = 30;
        p->owner = s->slot;
        p->floorY = s->posY - 50;
        p->scale = 4096 / (i % 4 + 1);
    }
}
