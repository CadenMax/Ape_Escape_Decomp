#include "ctx.h"
#include "game.h"
#include "roomobj.h"

extern Game D_800EC410_game;
extern void Mechanism_MoverPathStep_8013D94C(RoomObj *);

s32 Mechanism_StepPathLiftInit_8013D620(Mechanism *e) {
    RoomObj *obj;

    obj = &D_800EC410_game.roomObjs[e->roomObj];
    obj->flags = (u16) ((obj->flags & 0xFFF0) | 1);
    e->state = 0;
    e->unk6 = 0;

    if (obj->unk32 < ((e->unkA * 2) + 1)) {
        do {
            Mechanism_MoverPathStep_8013D94C(obj);
        } while (obj->unk32 < ((e->unkA * 2) + 1));
    }

    return 0;
}
