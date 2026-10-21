#include "ctx.h"
#include "zako.h"

extern void *ZakoAI_Type67_FindTwin_8013FB38(Zako *, s32, s32);
extern void Zako_Respawn_80056B04(void *, void *, s32);
extern void ZakoAI_Type67_Launch_8013FC08(void *, s32, s32);
extern void ZakoAI_Type67_InitSize_8013FA08(Zako *);

void ZakoAI_Type67_SplitInto_8013FC30(Zako *z, s32 type) {
    s32 vz;
    s32 vx;
    void *twin;

    vx = (z->dir.vz * -15) >> 12;
    vz = (z->dir.vx * 15) >> 12;
    twin = ZakoAI_Type67_FindTwin_8013FB38(z, type, 0);
    if (twin != 0) {
        Zako_Respawn_80056B04(twin, &z->posX, z->slot);
        ZakoAI_Type67_Launch_8013FC08(twin, vx, vz);
    }

    z->type = type;
    ZakoAI_Type67_Launch_8013FC08(z, -vx, -vz);
    ZakoAI_Type67_InitSize_8013FA08(z);
}
