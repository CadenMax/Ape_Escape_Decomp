#include "ctx.h"
#include "zakoshots.h"
#include "zako.h"

extern ZakoType57Debris D_80145280_type57Debris[20];
extern u16 D_800AE9D0_rand1;
extern u16 D_800AE9D2_rand2;

#define RAND0() (t = D_800AE9D0_rand1 * 5 + 1, D_800AE9D0_rand1 = t, t >> 8)
#define RAND1() (t = D_800AE9D2_rand2 * 5 + 1, D_800AE9D2_rand2 = t, t >> 8)
void ZakoAI_Type57_BurstDebris_8013F1CC(Zako *obj) {
    ZakoType57Debris *p;
    s32 i;
    s32 a;
    u16 t;

    for (i = 0; i < 20; i++) {
        p = &D_80145280_type57Debris[i];
        p->posX = obj->posX + RAND1() - 0x80;
        p->posY = obj->posY - RAND1();
        p->posZ = obj->posZ + RAND1() - 0x80;
        a = RAND0() - 0x80;
        p->velX = a / 4 + ((obj->dir.vx * 15) >> 11);
        p->velZ = (RAND0() - 0x80) / 4 + ((obj->dir.vz * 15) >> 11);
        p->velY = -RAND0() / 4 - 0x20;
        p->spinX = ((u16)(RAND0() % 20U) << 12) / 360;
        p->spinY = ((u16)(RAND0() % 20U) << 12) / 360;
        p->spinZ = ((u16)(RAND0() % 20U) << 12) / 360;
        p->rotZ = 0;
        p->rotY = 0;
        p->rotX = 0;
        p->life = 0x1E;
        p->owner = obj->slot;
        p->floorY = obj->posY - 0x32;
        p->scale = (i % 3 + 2) << 12;
    }
}
