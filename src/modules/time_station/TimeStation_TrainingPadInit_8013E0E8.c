#include "ctx.h"
#include "game.h"
#include "roomobj.h"
#include "roommodel.h"

extern Game D_800EC410_game;
extern RoomModel *D_800B4E24_roomModels;

extern s32 Training_IsDone_800979C0(s32);
extern void RoomModel_BindFromTable_80015CE8(RoomModel *, s32);

// Room 0x5A (SELECT3) init: DefaultInit plus room model unkC bound to table entry unkE once training unk8 is done.
s32 TimeStation_TrainingPadInit_8013E0E8(Mechanism *spawn) {
    RoomObj *obj;

    obj = &D_800EC410_game.roomObjs[spawn->roomObj];
    obj->flags = (obj->flags & 0xFFF0) | 1;
    spawn->state = 0;
    spawn->unk6 = 0;

    if (Training_IsDone_800979C0(spawn->unk8)) {
        RoomModel_BindFromTable_80015CE8(&D_800B4E24_roomModels[spawn->unkC], spawn->unkE);
    }

    return 0;
}
