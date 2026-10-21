#include "ctx.h"
#include "room46boss.h"

void SpecterLand_Room46Boss_StepAnim_8013EF44(Room46BossBody *self) {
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
