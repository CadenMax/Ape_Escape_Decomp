#include "ctx.h"
#include "zako.h"

extern s32 ZakoAI_Type38_PlayerNearHome_8013D210(Zako *);
extern s32 ZakoAI_Type38_AtHome_8013D240(Zako *);

void ZakoAI_Type38_SnapHome_8013D27C(Zako *z) {
    if ((ZakoAI_Type38_PlayerNearHome_8013D210(z) == 0) && (ZakoAI_Type38_AtHome_8013D240(z) != 0)) {
        z->velZ = 0;
        z->velX = 0;
        z->posX = z->homeX;
        z->posZ = z->homeZ;
    }
}
