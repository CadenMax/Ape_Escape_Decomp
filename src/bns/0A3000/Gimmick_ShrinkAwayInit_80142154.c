#include "ctx.h"
#include "roommodel.h"
#include "game.h"
#include "roomobj.h"

extern Game D_800EC410_game;
extern RoomModel *D_800B4E24_roomModels;

s32 Gimmick_ShrinkAwayInit_80142154(SpawnEntry *arg0) {
    RoomObj *e;
    s16 idx;

    e = &D_800EC410_game.roomObjs[arg0->roomObj];
    e->unk34 = e->sizeY;
    arg0->unk6 = 0;
    if (arg0->unk14 != 0) {
        idx = e->model;
        if (idx >= 0) {
            D_800B4E24_roomModels[idx].areaMask = 0;
        }
        e->flags |= 0x8000;
        arg0->state = 2;
    } else {
        arg0->state = 0;
    }
    return 0;
}
