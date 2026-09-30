#include "ctx.h"
#include "amuseb1boss.h"

void SpecterLand_BossStepAnim_8013EF44(B1BossBody *self) {
    self->animFrame++;
    if (self->animFrame == self->anims[self->animIdx].end) {
        self->animPlaying = 0;
    }
    if (self->anims[self->animIdx].end < self->animFrame) {
        if (self->animHold == 1) {
            self->animFrame = self->animFrame - 1;
        } else {
            self->animFrame = self->anims[self->animIdx].start;
        }
    }
}
