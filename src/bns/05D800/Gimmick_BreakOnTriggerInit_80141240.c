#include "ctx.h"
#include "roommodel.h"
#include "game.h"
#include "roomobj.h"

extern RoomModel *D_800B4E24_roomModels;
extern Game D_800EC410_game;

s32 Gimmick_BreakOnTriggerInit_80141240(SpawnEntry *arg0) {
    RoomObj *e;
    s16 idx;

    e = &D_800EC410_game.roomObjs[arg0->roomObj];
    if (arg0->unkA == 0) {
        arg0->state = 0;
    } else {
        arg0->state = 1;
        idx = e->model;
        if (idx >= 0) {
            D_800B4E24_roomModels[idx].areaMask = 0;
        }
        e->flags |= 0x8000;
    }
    return 0;
}
