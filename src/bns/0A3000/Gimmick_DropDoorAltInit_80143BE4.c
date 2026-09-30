#include "ctx.h"
#include "roommodel.h"
#include "game.h"
#include "roomobj.h"

extern Game D_800EC410_game;
extern RoomModel *D_800B4E24_roomModels;

s32 Gimmick_DropDoorAltInit_80143BE4(SpawnEntry *arg0) {
    RoomObj *sp;
    int state;
    int idx;
    int idx2;

    sp = &D_800EC410_game.roomObjs[arg0->roomObj];
    sp->baseX = sp->x;
    sp->baseY = sp->y;
    sp->baseZ = sp->z;
    state = arg0->unkA;
    if (state == 4) {
        arg0->state = state;
        arg0->unk6 = 0;
    } else {
        arg0->state = 1;
        arg0->unk6 = sp->sizeY;
        idx = sp->model;
        if (idx >= 0) {
            D_800B4E24_roomModels[idx].posY -= sp->sizeY;
        }
        idx2 = sp->model;
        sp->y -= sp->sizeY;
        if (idx2 >= 0) {
            D_800B4E24_roomModels[idx2].areaMask = 0;
        }
    }
    return 0;
}
