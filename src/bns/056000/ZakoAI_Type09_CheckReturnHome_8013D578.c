#include "ctx.h"
#include "zako.h"

extern s32 ZakoAI_Type09_PlayerOutOfRange_8013D520(Zako *);

void ZakoAI_Type09_CheckReturnHome_8013D578(Zako *arg0) {
    if (ZakoAI_Type09_PlayerOutOfRange_8013D520(arg0) != 0) {
        arg0->state = 0xB;
        arg0->anim = 0;
        arg0->animFrame = *arg0->animTable;
    }
}
