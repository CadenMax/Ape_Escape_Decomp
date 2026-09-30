#include "ctx.h"
#include "zako.h"

extern void Obj_PlaySE_80055424(Zako *, int);
extern void Effect_SpawnChunks_80070310(SVECTOR *, void *);
extern void Zako_DropItems_8005218C(Zako *);
extern void Zako_Kill_80051EB8(Zako *, int);
extern u8 D_80141248_type1FDeathChunks[];

void ZakoAI_Type1F_Die_8013D868(Zako *arg0) {
    SVECTOR sp10;

    Obj_PlaySE_80055424(arg0, 0x4D);
    sp10.vx = arg0->posX;
    sp10.vy = arg0->posY;
    sp10.vz = arg0->posZ;
    Effect_SpawnChunks_80070310(&sp10, D_80141248_type1FDeathChunks);
    Zako_DropItems_8005218C(arg0);
    Zako_Kill_80051EB8(arg0, 1);
}
