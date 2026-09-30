#include "ctx.h"
#include "roommodel.h"
#include "game.h"
#include "roomobj.h"

extern Game D_800EC410;
extern RoomModel *D_800B4E24;

s32 func_80141C3C(RoomObj *arg0) {
    RoomObj *e;
    int idx;
    unsigned short tmp;

    e = &D_800EC410.roomObjs[arg0->z];
    tmp = e->sizeY;
    idx = e->model;
    e->baseY = tmp;
    if (idx >= 0) {
        D_800B4E24[idx].areaMask = 0;
    }
    arg0->model = -1;
    arg0->y = 0;
    arg0->sizeX = 0;
    arg0->kind = 0;
    arg0->colFlags = 0;
    arg0->surface = 0;
    return 0;
}
