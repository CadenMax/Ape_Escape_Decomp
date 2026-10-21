#include "ctx.h"
#include "roommodel.h"
#include "game.h"
#include "roomobj.h"

extern Game D_800EC410_game;
extern RoomModel *D_800B4E24_roomModels;

s32 Mechanism_RiseOnActorAltInit_80143BE4(Mechanism *e) {
    RoomObj *obj;
    int state;
    int idx;
    int idx2;

    obj = &D_800EC410_game.roomObjs[e->roomObj];
    obj->baseX = obj->x;
    obj->baseY = obj->y;
    obj->baseZ = obj->z;
    state = e->unkA;
    if (state == 4) {
        e->state = state;
        e->unk6 = 0;
    } else {
        e->state = 1;
        e->unk6 = obj->sizeY;
        idx = obj->model;
        if (idx >= 0) {
            D_800B4E24_roomModels[idx].posY -= obj->sizeY;
        }

        idx2 = obj->model;
        obj->y -= obj->sizeY;

        if (idx2 >= 0) {
            D_800B4E24_roomModels[idx2].areaMask = 0;
        }
    }

    return 0;
}
