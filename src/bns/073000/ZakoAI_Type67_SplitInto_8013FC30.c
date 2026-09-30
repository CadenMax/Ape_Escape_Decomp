#include "ctx.h"
#include "zako.h"

extern void *ZakoAI_Type67_FindTwin_8013FB38(Zako *, s32, s32);
extern void Zako_Respawn_80056B04(void *, void *, s32);
extern void ZakoAI_Type67_Launch_8013FC08(void *, s32, s32);
extern void ZakoAI_Type67_InitSize_8013FA08(Zako *);

void ZakoAI_Type67_SplitInto_8013FC30(Zako *arg0, s32 arg1) {
    s32 temp_s2;
    s32 temp_s3;
    void *temp_v0;

    temp_s3 = (arg0->dir.vz * -15) >> 12;
    temp_s2 = (arg0->dir.vx * 15) >> 12;
    temp_v0 = ZakoAI_Type67_FindTwin_8013FB38(arg0, arg1, 0);
    if (temp_v0 != 0) {
        Zako_Respawn_80056B04(temp_v0, &arg0->posX, arg0->slot);
        ZakoAI_Type67_Launch_8013FC08(temp_v0, temp_s3, temp_s2);
    }
    arg0->type = arg1;
    ZakoAI_Type67_Launch_8013FC08(arg0, -temp_s3, -temp_s2);
    ZakoAI_Type67_InitSize_8013FA08(arg0);
}
