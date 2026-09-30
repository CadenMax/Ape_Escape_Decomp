#include "ctx.h"
#include "zako.h"

extern void Obj_PlaySE_80055424(Zako *, int);
extern void Effect_SpawnChunks_80070310(SVECTOR *, void *);
extern void Zako_DropItems_8005218C(Zako *);
extern void Zako_Kill_80051EB8(Zako *, int);
extern u8 D_80141248_type1FDeathChunks[];

void ZakoAI_Type1F_Die_8013D868(Zako *self) {
    SVECTOR pos;

    Obj_PlaySE_80055424(self, 0x4D);
    pos.vx = self->posX;
    pos.vy = self->posY;
    pos.vz = self->posZ;
    Effect_SpawnChunks_80070310(&pos, D_80141248_type1FDeathChunks);
    Zako_DropItems_8005218C(self);
    Zako_Kill_80051EB8(self, 1);
}
