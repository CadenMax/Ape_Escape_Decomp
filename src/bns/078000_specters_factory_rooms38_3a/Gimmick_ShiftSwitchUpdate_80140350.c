#include "ctx.h"
#include "game.h"
#include "roomobj.h"

extern Game D_800EC410_game;

extern void Gimmick_Trigger_8008FD10(s16, SpawnEntry *);
extern void Sound_PlaySEAt_80087AF8(s32, RoomObj *);
extern void Gimmick_SwitchSetModel_80140404(s16, s16, s16, s16);
extern void Gimmick_SwitchOffsetPos_80140454(SpawnEntry *, RoomObj *, s32);

s32 Gimmick_ShiftSwitchUpdate_80140350(SpawnEntry *e) {
    RoomObj *obj;
    s16 model;

    obj = &D_800EC410_game.roomObjs[e->roomObj];
    if ((e->state == 0) && (obj->contact >= 0)) {
        Gimmick_Trigger_8008FD10(e->unkC, e);
        e->state = 1;
        Gimmick_SwitchOffsetPos_80140454(e, obj, 0x100);
        Sound_PlaySEAt_80087AF8(0x75, obj);
        model = e->unk10;
        Gimmick_SwitchSetModel_80140404(obj->model, model, e->unkE, model);
    }
    return 0;
}
