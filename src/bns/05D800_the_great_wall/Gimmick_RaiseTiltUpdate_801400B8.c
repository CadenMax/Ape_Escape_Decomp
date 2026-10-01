#include "ctx.h"
#include "game.h"
#include "roomobj.h"

typedef struct Ent {
    s16 unk0;
    s16 state;
    s16 id;
    s16 y;
    s16 unk8;
    s16 velUp;
    s16 unkC;
    s16 velDown;
} Ent;

extern Game D_800EC410_game;
extern void Sound_PlaySEAt_80087AF8(s32, void *, s32);
extern void GreatWall_RaiseTiltApply_8014019C(Ent *);

s32 Gimmick_RaiseTiltUpdate_801400B8(Ent *self) {
    u8 *obj;
    s16 st;

    obj = (u8 *)D_800EC410_game.roomObjs + self->id * 0x38;
    st = self->state;
    if (st != 2) {
        if ((st < 3) || (st == 4) || (st != 5)) {
            goto end;
        }
        self->y += self->velUp;
        if (self->y >= 0x4AB) {
            self->y = 0x4AA;
            self->state = 2;
            Sound_PlaySEAt_80087AF8(0xB1, obj, 2);
        }
    } else {
        self->y -= self->velDown;
        if (self->y < 0) {
            self->y = 0;
            self->state = 4;
        }
    }
    GreatWall_RaiseTiltApply_8014019C(self);
end:
    return 0;
}
