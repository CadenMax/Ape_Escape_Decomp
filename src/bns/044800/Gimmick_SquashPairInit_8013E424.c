#include "ctx.h"
#include "roommodel.h"
#include "game.h"
#include "roomobj.h"

extern Game D_800EC410_game;
extern RoomModel *D_800B4E24_roomModels;

s32 Gimmick_SquashPairInit_8013E424(SpawnEntry *arg0) {
    RoomObj *p1;
    RoomObj *p2;
    s16 idx;

    p1 = &D_800EC410_game.roomObjs[arg0->roomObj];
    p1->baseY = p1->sizeY;
    p2 = &D_800EC410_game.roomObjs[arg0->unkA];
    p2->baseY = p2->sizeY;
    idx = p1->model;
    if (idx >= 0) {
        *D_800B4E24_roomModels[idx].model |= 0x2000;
    }
    if (arg0->unk14 == 0) {
        arg0->state = 0;
        arg0->unk6 = 0;
    } else {
        arg0->state = 4;
        arg0->unk6 = 0;
        idx = p1->model;
        if (idx >= 0) {
            D_800B4E24_roomModels[idx].frame = 0x2000;
        }
        p1->sizeY = 0;
        p1->flags |= 0x8000;
        p2->sizeY = 0;
        p2->flags |= 0x8000;
    }
    return 0;
}
