#include "ctx.h"
#include "zako.h"

extern s32 ZakoAI_Type6B_PlayerDistance_8013F2A4(Zako *arg0);

s32 ZakoAI_Type6B_CheckPlayerClose_8013FAD4(Zako *arg0) {
    if (ZakoAI_Type6B_PlayerDistance_8013F2A4(arg0) < 0x4E3) {
        arg0->state = 0xB;
        arg0->anim = 0xB;
        arg0->animFrame = arg0->animTable[0x16];
        return 1;
    }
    return 0;
}
