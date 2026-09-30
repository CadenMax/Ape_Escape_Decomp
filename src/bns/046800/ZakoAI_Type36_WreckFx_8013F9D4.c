#include "ctx.h"
#include "zako.h"

typedef struct Unk80141200 {
    char unk0[0xC];
} Unk80141200;

extern Unk80141200 D_80141200_type36WreckChunks[];

extern void Effect_SpawnChunks_80070310(SVECTOR *, Unk80141200 *);
extern void Zako_ShakeCamera_800553EC(Zako *, int);
extern void Obj_PlaySE_80055424(Zako *, int);

void ZakoAI_Type36_WreckFx_8013F9D4(Zako *arg0) {
    SVECTOR sp10;

    sp10.vx = arg0->posX;
    sp10.vy = arg0->posY - 0x64;
    sp10.vz = arg0->posZ;
    Effect_SpawnChunks_80070310(&sp10, &D_80141200_type36WreckChunks[0]);
    Effect_SpawnChunks_80070310(&sp10, &D_80141200_type36WreckChunks[1]);
    Zako_ShakeCamera_800553EC(arg0, 0);
    Obj_PlaySE_80055424(arg0, 0x79);
}
