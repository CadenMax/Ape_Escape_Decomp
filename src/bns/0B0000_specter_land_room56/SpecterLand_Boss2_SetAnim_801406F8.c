#include "ctx.h"
#include "specterboss2.h"

extern Boss2Ctl D_80144BE8_bossCtl;

void SpecterLand_Boss2_SetAnim_801406F8(s32 anim) {
    s16 temp;

    if (D_80144BE8_bossCtl.anim != anim) {
        D_80144BE8_bossCtl.anim = anim;
        temp = D_80144BE8_bossCtl.animTable[anim].start;
        D_80144BE8_bossCtl.animPlaying = 1;
        D_80144BE8_bossCtl.animHold = 0;
        D_80144BE8_bossCtl.animFrame = temp;
    }
}
