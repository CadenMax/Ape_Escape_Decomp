#include "ctx.h"
#include "game.h"
#include "roomobj.h"

extern Game D_800EC410_game;
extern void Mechanism_Trigger_8008FD10(s16, Mechanism *);
extern void Mechanism_SwapModel_80090F34(s16, s16, s16, s32);

s32 TouchSwitch_Update_800905E0(Mechanism *e) {
    RoomObj *obj;
    s16 val;

    obj = &D_800EC410_game.roomObjs[e->roomObj];
    // the first touch triggers entry unkC and shows mesh unk10
    if (e->state == 0 && obj->contact >= 0) {
        Mechanism_Trigger_8008FD10(e->unkC, e);
        e->state = 1;
        obj->flags |= 0x8000;
        val = e->unk10;
        Mechanism_SwapModel_80090F34(obj->model, val, val, 0);
    }

    return 0;
}
