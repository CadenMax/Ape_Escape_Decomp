#include "ctx.h"
#include "zako.h"

extern s32 ZakoAI_Type38_PlayerNearHome_8013E70C(Zako *);
extern s32 ZakoAI_Type38_AtHome_8013E73C(Zako *);

void ZakoAI_Type38_SnapHome_8013E778(Zako *z) {
    if ((ZakoAI_Type38_PlayerNearHome_8013E70C(z) == 0) && (ZakoAI_Type38_AtHome_8013E73C(z) != 0)) {
        z->velZ = 0;
        z->velX = 0;
        z->posX = z->homeX;
        z->posZ = z->homeZ;
    }
}
