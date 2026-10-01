#include "ctx.h"
#include "tvtowerboss.h"

void TVTower_SetActorAnim_80140948(TVBossActor *obj, s32 anim) {
    if (obj->animIdx != anim) {
        obj->animIdx = anim;
        obj->animFrame = obj->anims[anim].start;
        obj->animPlaying = 1;
    }
}
