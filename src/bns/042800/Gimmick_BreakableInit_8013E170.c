#include "ctx.h"
#include "roommodel.h"
#include "game.h"
#include "roomobj.h"

extern Game D_800EC410_game;
extern RoomModel *D_800B4E24_roomModels;

s32 Gimmick_BreakableInit_8013E170(SpawnEntry *arg0) {
    RoomObj *ent;
    s16 idx;

    ent = &D_800EC410_game.roomObjs[arg0->roomObj];
    if ((arg0->unk8 >> 8) == 0) {
        arg0->state = 0;
        arg0->unk6 = 3;
        arg0->unkA = 0;
        arg0->count = 0;
    } else {
        arg0->state = 2;
        idx = ent->model;
        if (idx >= 0) {
            D_800B4E24_roomModels[idx].areaMask = 0;
        }
        ent->flags |= 0x8000;
    }
    return 0;
}
