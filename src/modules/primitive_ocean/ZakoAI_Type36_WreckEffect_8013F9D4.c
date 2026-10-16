#include "ctx.h"
#include "zako.h"

typedef struct Unk80141200 {
    char unk0[0xC];
} Unk80141200;

extern Unk80141200 D_80141200_type36WreckChunks[];

extern void Effect_SpawnChunks_80070310(SVECTOR *, Unk80141200 *);
extern void Zako_ShakeCamera_800553EC(Zako *, int);
extern void Obj_PlaySE_80055424(Zako *, int);

void ZakoAI_Type36_WreckEffect_8013F9D4(Zako *z) {
    SVECTOR pos;

    pos.vx = z->posX;
    pos.vy = z->posY - 0x64;
    pos.vz = z->posZ;
    Effect_SpawnChunks_80070310(&pos, &D_80141200_type36WreckChunks[0]);
    Effect_SpawnChunks_80070310(&pos, &D_80141200_type36WreckChunks[1]);
    Zako_ShakeCamera_800553EC(z, 0);
    Obj_PlaySE_80055424(z, 0x79);
}
