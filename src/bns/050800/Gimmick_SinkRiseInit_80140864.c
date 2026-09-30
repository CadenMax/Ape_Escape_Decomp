#include "ctx.h"
#include "roommodel.h"
#include "game.h"
#include "roomobj.h"

extern Game D_800EC410_game;
extern RoomModel *D_800B4E24_roomModels;

s32 Gimmick_SinkRiseInit_80140864(SpawnEntry *arg0) {
    RoomObj *ent;
    s16 idx;

    ent = &D_800EC410_game.roomObjs[arg0->roomObj];
    idx = ent->model;
    if (idx >= 0) {
        *D_800B4E24_roomModels[idx].model |= 0x2000;
    }
    ent->unk32 = ent->sizeX;
    ent->unk34 = ent->sizeY;
    ent->unk36 = ent->sizeZ;
    if (arg0->unk8 == 0) {
        arg0->state = 0;
        arg0->unk6 = 0;
    } else {
        arg0->state = 2;
        arg0->unk6 = 0x1000;
    }
    return 0;
}
