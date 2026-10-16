#include "ctx.h"
#include "zako.h"

extern s32 ZakoAI_Type38_PlayerNearHome_8013E9C8(Zako *arg0);
extern s32 ZakoAI_Type38_AtHome_8013E9F8(Zako *arg0);

void ZakoAI_Type38_SnapHome_8013EA34(Zako *z) {
    if (ZakoAI_Type38_PlayerNearHome_8013E9C8(z) == 0) {
        if (ZakoAI_Type38_AtHome_8013E9F8(z) != 0) {
            z->velZ = 0;
            z->velX = 0;
            z->posX = z->homeX;
            z->posZ = z->homeZ;
        }
    }
}
