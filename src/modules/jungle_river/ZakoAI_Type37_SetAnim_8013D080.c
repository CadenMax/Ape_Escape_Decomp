#include "ctx.h"
#include "zako.h"

extern void Zako_SetStateAnim_80056E70(Zako *, s32, s32);

void ZakoAI_Type37_SetAnim_8013D080(Zako *z, s16 animId) {
    Zako_SetStateAnim_80056E70(z, 2, animId);

    if (animId == 5) {
        z->height = -0xA0;
        z->radius = 0x78;
    } else if (animId == 1) {
        z->height = -0x14A;
        z->radius = 0xA0;
    }
}
