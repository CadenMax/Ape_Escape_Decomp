#include "ctx.h"
#include "game.h"
#include "roomobj.h"

extern Game D_800EC410_game;

extern void Mechanism_Trigger_8008FD10(s16, Mechanism *);
extern void Sound_PlaySEAt_80087AF8(s32, RoomObj *);
extern void Mechanism_SwitchSetModel_80140404(s16, s16, s16, s16);
extern void Mechanism_SwitchOffsetPos_80140454(Mechanism *, RoomObj *, s32);

s32 Mechanism_ShiftSwitchUpdate_80140350(Mechanism *e) {
    RoomObj *obj;
    s16 model;

    obj = &D_800EC410_game.roomObjs[e->roomObj];
    if ((e->state == 0) && (obj->contact >= 0)) {
        Mechanism_Trigger_8008FD10(e->unkC, e);
        e->state = 1;
        Mechanism_SwitchOffsetPos_80140454(e, obj, 0x100);
        Sound_PlaySEAt_80087AF8(0x75, obj);
        model = e->unk10;
        Mechanism_SwitchSetModel_80140404(obj->model, model, e->unkE, model);
    }

    return 0;
}
