#include "ctx.h"
#include "zako.h"

extern s32 ZakoAI_Type3C_PlayerInArea_8013E888(Zako *arg0);

void ZakoAI_Type3C_ResumeIfPlayerNear_8013E8EC(Zako *arg0) {
    if (ZakoAI_Type3C_PlayerInArea_8013E888(arg0) != 0) {
        arg0->state = 3;
        arg0->anim = 0;
        arg0->animFrame = *arg0->animTable;
    }
}
