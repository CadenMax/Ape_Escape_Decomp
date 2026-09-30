#include "ctx.h"
#include "finalget.h"

void FinalGet_SetBossAnim_8013F3A4(FinalGetBoss *actor, s32 idx) {
    s16 temp;

    if (actor->anim != idx) {
        actor->anim = idx;
        temp = actor->anims[idx].start;
        actor->animPlaying = 1;
        actor->animHold = 0;
        actor->animFrame = temp;
    }
}
