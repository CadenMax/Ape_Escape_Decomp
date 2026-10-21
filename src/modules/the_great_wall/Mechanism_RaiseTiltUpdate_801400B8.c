#include "ctx.h"
#include "game.h"
#include "roomobj.h"

typedef struct Ent {
    s16 unk0;
    s16 state;
    s16 roomObj;                        // 0x04 Mechanism.roomObj
    s16 angle;                          // tilt, 0 .. 0x4AA; z rotation = angle * angleScale (not a position)
    s16 angleScale;                     // multiplier: rot.z = angle * angleScale
    s16 velUp;
    s16 model;                          // room model it rotates (D_800B4E24_roomModels index)
    s16 velDown;
} Ent;

extern Game D_800EC410_game;
extern void Sound_PlaySEAt_80087AF8(s32, void *, s32);
extern void GreatWall_RaiseTiltApply_8014019C(Ent *);

s32 Mechanism_RaiseTiltUpdate_801400B8(Ent *self) {
    u8 *obj;
    s16 st;

    obj = (u8 *)D_800EC410_game.roomObjs + self->roomObj * 0x38;
    st = self->state;
    if (st != 2) {
        if ((st < 3) || (st == 4) || (st != 5)) {
            goto end;
        }

        self->angle += self->velUp;
        if (self->angle >= 0x4AB) {
            self->angle = 0x4AA;
            self->state = 2;
            Sound_PlaySEAt_80087AF8(0xB1, obj, 2);
        }
    } else {
        self->angle -= self->velDown;
        if (self->angle < 0) {
            self->angle = 0;
            self->state = 4;
        }
    }

    GreatWall_RaiseTiltApply_8014019C(self);
end:
    return 0;
}
