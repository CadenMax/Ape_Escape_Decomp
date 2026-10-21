#include "ctx.h"
#include "zako.h"

extern Zako *ZakoAI_Type67_FindTwin_8013D130(Zako *, s32, s32);
extern void Zako_Respawn_80056B04(Zako *, void *, s32);
extern void ZakoAI_Type67_Launch_8013D200(Zako *, s32, s32);
extern void ZakoAI_Type67_InitSize_8013D000(Zako *);

void ZakoAI_Type67_SplitInto_8013D228(Zako *z, s32 type) {
    s32 velX;
    s32 velZ;
    Zako *twin;

    velX = (z->dir.vz * -15) >> 12;
    velZ = (z->dir.vx * 15) >> 12;
    twin = ZakoAI_Type67_FindTwin_8013D130(z, type, 0);
    if (twin != 0) {
        Zako_Respawn_80056B04(twin, &z->posX, z->slot);
        ZakoAI_Type67_Launch_8013D200(twin, velX, velZ);
    }

    z->type = type;
    ZakoAI_Type67_Launch_8013D200(z, -velX, -velZ);
    ZakoAI_Type67_InitSize_8013D000(z);
}
