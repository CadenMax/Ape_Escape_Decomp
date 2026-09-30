#include "ctx.h"
#include "zako.h"

extern Zako *ZakoAI_Type67_FindTwin_8013D130(Zako *, s32, s32);
extern void Zako_Respawn_80056B04(Zako *, void *, s32);
extern void ZakoAI_Type67_Launch_8013D200(Zako *, s32, s32);
extern void ZakoAI_Type67_InitSize_8013D000(Zako *);

void ZakoAI_Type67_SplitInto_8013D228(Zako *arg0, s32 arg1) {
    s32 s3;
    s32 s2;
    Zako *sp;

    s3 = (arg0->dir.vz * -15) >> 12;
    s2 = (arg0->dir.vx * 15) >> 12;
    sp = ZakoAI_Type67_FindTwin_8013D130(arg0, arg1, 0);
    if (sp != 0) {
        Zako_Respawn_80056B04(sp, &arg0->posX, arg0->slot);
        ZakoAI_Type67_Launch_8013D200(sp, s3, s2);
    }
    arg0->type = arg1;
    ZakoAI_Type67_Launch_8013D200(arg0, -s3, -s2);
    ZakoAI_Type67_InitSize_8013D000(arg0);
}
