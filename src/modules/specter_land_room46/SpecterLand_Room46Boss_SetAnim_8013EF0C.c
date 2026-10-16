#include "ctx.h"
#include "room46boss.h"

void SpecterLand_Room46Boss_SetAnim_8013EF0C(Room46BossBody *self, s32 anim) {
    if (self->animIdx != anim) {
        u16 frame;

        self->animIdx = anim;
        frame = self->anims[anim].start;
        self->animPlaying = 1;
        self->animHold = 0;
        self->animFrame = frame;
    }
}
