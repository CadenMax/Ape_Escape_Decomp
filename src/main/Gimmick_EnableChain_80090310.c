#include "ctx.h"
#include "roommodel.h"
#include "game.h"
#include "roomobj.h"

extern Game D_800EC410_game;
extern RoomModel *D_800B4E24_roomModels;

s32 Gimmick_EnableChain_80090310(SpawnEntry *arg0);

s32 Gimmick_EnableChain_80090310(SpawnEntry *arg0) {
    RoomObj *item;
    s16 idx;

    idx = arg0->roomObj;
    if (idx < 0) {
        return 0;
    }

    item = &D_800EC410_game.roomObjs[idx];
    arg0->state = 1;
    if (item->model >= 0) {
        D_800B4E24_roomModels[item->model].areaMask = 0xFFFF;
    }
    item->flags = (item->flags & 0xFFF0) | 2;
    if (arg0->unkE >= 0) {
        Gimmick_EnableChain_80090310(&D_800EC410_game.spawnEntries[arg0->unkE]);
    }
    if (arg0->unk10 >= 0) {
        Gimmick_EnableChain_80090310(&D_800EC410_game.spawnEntries[arg0->unk10]);
    }
    if (arg0->unk12 >= 0) {
        Gimmick_EnableChain_80090310(&D_800EC410_game.spawnEntries[arg0->unk12]);
    }
    arg0->unkE = item->x;
    arg0->unk10 = item->y;
    arg0->unk12 = item->z;
    return 0;
}
