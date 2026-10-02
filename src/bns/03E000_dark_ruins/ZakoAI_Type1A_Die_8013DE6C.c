#include "ctx.h"
#include "zako.h"

typedef struct {
    s16 vx;                             // SVECTOR.vx
    s16 vy;                             // SVECTOR.vy
    s16 vz;                             // SVECTOR.vz
    s16 unk6;
} Struct8;

extern void func_800A3820(void *, s32, s32);
extern void Effect_SpawnChunks_80070310(Struct8 *, void *);
extern void Obj_PlaySE_80055424(Zako *, s32);
extern void Zako_DropItems_8005218C(Zako *);
extern void Zako_Kill_80051EB8(Zako *, s32);
extern u8 D_80141254_type1ADeathChunks[];

void ZakoAI_Type1A_Die_8013DE6C(Zako *self) {
    Struct8 pos;
    Struct8 posTmp;

    func_800A3820(&posTmp, 0, 8);
    posTmp.vx = self->posX;
    posTmp.vy = self->posY;
    posTmp.vz = self->posZ;
    pos = posTmp;
    Effect_SpawnChunks_80070310(&pos, D_80141254_type1ADeathChunks);
    Obj_PlaySE_80055424(self, 0x4D);
    Zako_DropItems_8005218C(self);
    Zako_Kill_80051EB8(self, 1);
}
