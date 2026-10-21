#include "ctx.h"
#include "game.h"
#include "roomobj.h"

extern Game D_800EC410_game;

extern void Sound_PlaySEAt_80087AF8(s32, RoomObj *);
extern s32 Mechanism_SwingPairApply_8013D1C4(Mechanism *);

s32 Mechanism_SwingPairUpdate_8013D020(Mechanism *self) {
    RoomObj *obj;
    s32 t;
    s32 u;

    obj = &D_800EC410_game.roomObjs[self->roomObj];

    switch (self->state) {
    case 5:
        if (self->unk10 > 0x200 && self->unk6 == 0) {
            Sound_PlaySEAt_80087AF8(0x77, obj);
        }

        self->unk6 += self->unk8;
        if (self->unk10 < self->unk6) {
            self->unk6 = self->unk10;

            if (self->unk10 >= 0x200) {
                self->unk14 = 0;
                self->state = 6;
            } else {
                self->state = 2;
            }
        }

        Mechanism_SwingPairApply_8013D1C4(self);
        break;
    case 2:
        self->unk6 -= self->unkE;
        if (self->unk6 < 0) {
            self->unk6 = 0;
            t = self->unk10;
            if (t < 0x200) {
                self->state = 4;
                u = 0x4E3;
            } else {
                self->state = 5;
                u = t / 3;
            }

            self->unk10 = u;
        }

        Mechanism_SwingPairApply_8013D1C4(self);
        break;
    case 6:
        if (self->unk12 < ++self->unk14) {
            self->state = 2;
        }

        Mechanism_SwingPairApply_8013D1C4(self);
        break;
    // the explicit cases 1, 3 and 4 make the jump table start at state 1
    case 1:
    case 3:
    case 4:
        break;
    }

    return 0;
}
