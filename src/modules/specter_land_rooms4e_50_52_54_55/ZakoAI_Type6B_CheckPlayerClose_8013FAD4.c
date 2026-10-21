#include "ctx.h"
#include "zako.h"

extern s32 ZakoAI_Type6B_PlayerDistance_8013F2A4(Zako *arg0);

s32 ZakoAI_Type6B_CheckPlayerClose_8013FAD4(Zako *z) {
    if (ZakoAI_Type6B_PlayerDistance_8013F2A4(z) < 0x4E3) {
        z->state = 0xB;
        z->anim = 0xB;
        z->animFrame = z->animTable[0x16];
        return 1;
    }

    return 0;
}
