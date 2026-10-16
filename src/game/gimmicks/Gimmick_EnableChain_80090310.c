#include "ctx.h"
#include "roommodel.h"
#include "game.h"
#include "roomobj.h"

extern Game D_800EC410_game;
extern RoomModel *D_800B4E24_roomModels;

s32 Gimmick_EnableChain_80090310(SpawnEntry *arg0);

s32 Gimmick_EnableChain_80090310(SpawnEntry *e) {
    RoomObj *obj;
    s16 idx;

    idx = e->roomObj;
    if (idx < 0) {
        return 0;
    }

    obj = &D_800EC410_game.roomObjs[idx];
    e->state = 1;
    if (obj->model >= 0) {
        D_800B4E24_roomModels[obj->model].areaMask = 0xFFFF;
    }
    obj->flags = (obj->flags & 0xFFF0) | 2;
    if (e->unkE >= 0) {
        Gimmick_EnableChain_80090310(&D_800EC410_game.gimmickEntries[e->unkE]);
    }
    if (e->unk10 >= 0) {
        Gimmick_EnableChain_80090310(&D_800EC410_game.gimmickEntries[e->unk10]);
    }
    if (e->unk12 >= 0) {
        Gimmick_EnableChain_80090310(&D_800EC410_game.gimmickEntries[e->unk12]);
    }
    // unkE/unk10/unk12 were the chained entries; once enabled they keep the box's x/y/z
    e->unkE = obj->x;
    e->unk10 = obj->y;
    e->unk12 = obj->z;
    return 0;
}
