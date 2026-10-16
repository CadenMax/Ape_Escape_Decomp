#include "ctx.h"
#include "roommodel.h"
#include "game.h"
#include "roomobj.h"

extern Game D_800EC410_game;
extern RoomModel *D_800B4E24_roomModels;

s32 Gimmick_PathChainStart_8013DC70(s32 entryIdx, s16 state) {
    SpawnEntry *e;
    RoomObj *obj;
    s16 model;

    e = &D_800EC410_game.gimmickEntries[entryIdx];
    obj = &D_800EC410_game.roomObjs[e->roomObj];
    obj->flags = (obj->flags & 0xFFF0) | 2;
    if (e->unk8 == 0) {
        model = obj->model;
        if (model >= 0) {
            D_800B4E24_roomModels[model].areaMask = 0xFFFF;
        }
    }
    e->state = state;
    return 0;
}
