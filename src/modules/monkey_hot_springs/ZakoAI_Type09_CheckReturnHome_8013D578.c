#include "ctx.h"
#include "zako.h"

extern s32 ZakoAI_Type09_PlayerOutOfRange_8013D520(Zako *);

void ZakoAI_Type09_CheckReturnHome_8013D578(Zako *z) {
    if (ZakoAI_Type09_PlayerOutOfRange_8013D520(z) != 0) {
        z->state = 0xB;
        z->anim = 0;
        z->animFrame = *z->animTable;
    }
}
