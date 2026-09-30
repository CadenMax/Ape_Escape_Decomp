#include "ctx.h"
#include "roommodel.h"
#include "game.h"
#include "roomobj.h"

extern Game D_800EC410_game;
extern RoomModel *D_800B4E24_roomModels;

s32 Gimmick_GrowOnStepInit_80141C3C(SpawnEntry *arg0) {
    RoomObj *e;
    int idx;
    unsigned short tmp;

    e = &D_800EC410_game.roomObjs[arg0->roomObj];
    tmp = e->sizeY;
    idx = e->model;
    e->baseY = tmp;
    if (idx >= 0) {
        D_800B4E24_roomModels[idx].areaMask = 0;
    }
    arg0->unkE = -1;
    arg0->state = 0;
    arg0->unk6 = 0;
    arg0->unk12 = 0;
    arg0->unk14 = 0;
    arg0->count = 0;
    return 0;
}
