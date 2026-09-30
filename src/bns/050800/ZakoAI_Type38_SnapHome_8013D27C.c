#include "ctx.h"
#include "zako.h"

extern s32 ZakoAI_Type38_PlayerNearHome_8013D210(Zako *);
extern s32 ZakoAI_Type38_AtHome_8013D240(Zako *);

void ZakoAI_Type38_SnapHome_8013D27C(Zako *arg0) {
    if ((ZakoAI_Type38_PlayerNearHome_8013D210(arg0) == 0) && (ZakoAI_Type38_AtHome_8013D240(arg0) != 0)) {
        arg0->velZ = 0;
        arg0->velX = 0;
        arg0->posX = arg0->homeX;
        arg0->posZ = arg0->homeZ;
    }
}
