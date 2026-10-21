#include "ctx.h"
#include "game.h"
#include "roomobj.h"

extern Game D_800EC410_game;

extern void Mechanism_Trigger_8008FD10(s16, Mechanism *);
extern void Mechanism_SwapModel_80090F34(s16, s16, s16, s32);

s32 FloorSwitch_Init_80090684(Mechanism *e) {
    RoomObj *obj;
    s16 val;

    obj = &D_800EC410_game.roomObjs[e->roomObj];
    // unkA != 0 starts it pressed (triggers unkC at once); unkE is the up mesh, unk10 the pressed mesh
    if (e->unkA == 0) {
        e->state = 0;
        obj->flags |= 0x8000;
        val = e->unkE;
        Mechanism_SwapModel_80090F34(obj->model, val, val, e->unk10);
    } else {
        Mechanism_Trigger_8008FD10(e->unkC, e);
        e->state = 1;
        obj->flags |= 0x8000;
        val = e->unk10;
        Mechanism_SwapModel_80090F34(obj->model, val, e->unkE, val);
    }

    return 0;
}
