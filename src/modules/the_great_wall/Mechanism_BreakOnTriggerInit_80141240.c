#include "ctx.h"
#include "roommodel.h"
#include "game.h"
#include "roomobj.h"

extern RoomModel *D_800B4E24_roomModels;
extern Game D_800EC410_game;

s32 Mechanism_BreakOnTriggerInit_80141240(Mechanism *se) {
    RoomObj *obj;
    s16 idx;

    obj = &D_800EC410_game.roomObjs[se->roomObj];

    if (se->unkA == 0) {
        se->state = 0;
    } else {
        se->state = 1;
        idx = obj->model;
        if (idx >= 0) {
            D_800B4E24_roomModels[idx].areaMask = 0;
        }

        obj->flags |= 0x8000;
    }

    return 0;
}
