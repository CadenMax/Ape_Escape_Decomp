#include "ctx.h"
#include "amuseb1boss.h"

void SpecterLand_BossSetAnim_8013EF0C(B1BossBody *self, s32 anim) {
    if (self->animIdx != anim) {
        u16 frame;

        self->animIdx = anim;
        frame = self->anims[anim].start;
        self->animPlaying = 1;
        self->animHold = 0;
        self->animFrame = frame;
    }
}
