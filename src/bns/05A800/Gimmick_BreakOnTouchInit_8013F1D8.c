#include "ctx.h"
#include "roommodel.h"
#include "game.h"
#include "roomobj.h"

extern Game D_800EC410_game;
extern RoomModel *D_800B4E24_roomModels;

// // Unreferenced: no handler table in this module or in main points here.
s32 Gimmick_BreakOnTouchInit_8013F1D8(SpawnEntry *e) {
    RoomObj *obj;
    s16 idx;

    obj = &D_800EC410_game.roomObjs[e->roomObj];
    if (e->unkA == 0) {
        e->state = 0;
        e->unkA = 0;
    } else {
        e->state = 1;
        idx = obj->model;
        if (idx >= 0) {
            D_800B4E24_roomModels[idx].areaMask = 0;
        }
        obj->flags |= 0x8000;
    }
    e->unk6 = 0;
    return 0;
}
