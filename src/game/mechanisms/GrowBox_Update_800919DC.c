#include "ctx.h"
#include "game.h"
#include "roomobj.h"

extern Game D_800EC410_game;

extern void Sound_PlaySEAt_80087AF8(s32, RoomObj *);
extern void GrowBox_Apply_80091BD0(RoomObj *, Mechanism *);

s32 GrowBox_Update_800919DC(Mechanism *e) {
    RoomObj *obj;
    s16 state;

    obj = &D_800EC410_game.roomObjs[e->roomObj];
    state = e->state;
    // unk6 is the scale (0 .. 0x1000), unkA the grow step and unkE the shrink step per frame; state 1 grows, 2 shrinks back
    switch (state) {
    case 0:
        break;
    case 1:
        if (e->unk6 == 0) {
            Sound_PlaySEAt_80087AF8(0x9B, obj);
        }

        e->unk6 += e->unkA;
        if (e->unk6 > 0x1000) {
            e->unk6 = 0x1000;
            e->state = 2;
            Sound_PlaySEAt_80087AF8(0x9B, obj);
        }
        break;
    case 2:
        e->unk6 -= e->unkE;
        if (e->unk6 < 0) {
            e->unk6 = 0;
            e->state = 0;
        }
        break;
    }

    if (e->state != 0) {
        GrowBox_Apply_80091BD0(obj, e);
    }

    return 0;
}
