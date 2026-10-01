#include "ctx.h"
#include "zako.h"

extern void Zako_SetStateAnim_80056E70(Zako *, s32, s32);

void ZakoAI_Type37_SetAnim_8013D080(Zako *z, s16 animId) {
    s16 rad;

    Zako_SetStateAnim_80056E70(z, 2, animId);
    if (animId == 5) {
        z->viewRadius = -0xA0;
        rad = 0x78;
        goto block_4;
    }
    if (animId == 1) {
        z->viewRadius = -0x14A;
        rad = 0xA0;
block_4:
        z->radius = rad;
    }
}
