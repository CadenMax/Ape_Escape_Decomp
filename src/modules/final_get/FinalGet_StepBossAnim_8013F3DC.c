#include "ctx.h"
#include "finalget.h"

void FinalGet_StepBossAnim_8013F3DC(FinalGetBoss *obj) {
    obj->animFrame++;
    if (obj->animFrame == obj->anims[obj->anim].end) {
        obj->animPlaying = 0;
    }

    if (obj->anims[obj->anim].end < obj->animFrame) {
        if (obj->animHold == 1) {
            obj->animFrame = obj->animFrame - 1;
        } else {
            obj->animFrame = obj->anims[obj->anim].start;
        }
    }
}
