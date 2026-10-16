#include "ctx.h"
#include "zako.h"

extern s32 ZakoAI_Type3C_PlayerInArea_8013E888(Zako *arg0);

void ZakoAI_Type3C_ResumeIfPlayerNear_8013E8EC(Zako *z) {
    if (ZakoAI_Type3C_PlayerInArea_8013E888(z) != 0) {
        z->state = 3;
        z->anim = 0;
        z->animFrame = *z->animTable;
    }
}
