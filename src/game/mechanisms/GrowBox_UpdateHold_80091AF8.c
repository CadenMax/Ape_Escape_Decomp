#include "ctx.h"
#include "game.h"
#include "roomobj.h"

extern Game D_800EC410_game;
extern void GrowBox_Apply_80091BD0(RoomObj *, Mechanism *);

s32 GrowBox_UpdateHold_80091AF8(Mechanism *e) {
    RoomObj *obj;
    s16 scale;

    obj = &D_800EC410_game.roomObjs[e->roomObj];
    // unk6 is the scale (0 .. 0x1000), unkA the grow step and unkE the shrink step; it holds at either end until the state changes
    switch (e->state) {
    case 0:
        break;
    case 1:
        scale = e->unk6 + e->unkA;
        e->unk6 = scale;

        if (scale > 0x1000) {
            e->unk6 = 0x1000;
        }
        break;
    case 2:
        scale = e->unk6 - e->unkE;
        e->unk6 = scale;

        if (scale < 0) {
            e->unk6 = 0;
        }
        break;
    }

    if (e->state != 0) {
        GrowBox_Apply_80091BD0(obj, e);
    }

    return 0;
}
