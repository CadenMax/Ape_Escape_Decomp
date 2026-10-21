#include "ctx.h"
#include "game.h"
#include "roomobj.h"
#include "roommodel.h"

extern Game D_800EC410_game;
extern RoomModel *D_800B4E24_roomModels;

extern void RoomModel_BindFromTable_80015CE8(RoomModel *, s32);

// Init: binds the object model to table entry unkE (unk8 == 0) or unk10, and starts it hidden (areaMask 0).
s32 Mechanism_ShowOnTriggerInit_8013D158(Mechanism *spawn) {
    RoomObj *obj;

    obj = &D_800EC410_game.roomObjs[spawn->roomObj];
    spawn->state = 0;
    spawn->unk6 = 0;

    if (obj->model >= 0) {
        if (spawn->unk8 == 0) {
            RoomModel_BindFromTable_80015CE8(&D_800B4E24_roomModels[obj->model], spawn->unkE);
        } else {
            RoomModel_BindFromTable_80015CE8(&D_800B4E24_roomModels[obj->model], spawn->unk10);
        }

        D_800B4E24_roomModels[obj->model].areaMask = 0;
    }

    return 0;
}
