#include "ctx.h"
#include "roommodel.h"
#include "game.h"
#include "roomobj.h"

extern Game D_800EC410_game;
extern RoomModel *D_800B4E24_roomModels;

s32 Gimmick_ProximityRiseInit_801422FC(SpawnEntry *arg0) {
    RoomObj *sp;
    s16 idx;

    sp = &D_800EC410_game.roomObjs[arg0->roomObj];
    sp->baseX = sp->x;
    sp->baseY = sp->y;
    sp->baseZ = sp->z;
    if (arg0->unkA == 0) {
        arg0->state = 0;
        arg0->unk6 = 0;
        arg0->unk8 = 0;
        idx = sp->model;
        if (idx >= 0) {
            *D_800B4E24_roomModels[idx].model |= 0x2000;
        }
        arg0->unkE = sp->sizeX * 2;
        arg0->unk10 = sp->sizeZ + 0x200;
    } else {
        arg0->state = 6;
        idx = sp->model;
        if (idx >= 0) {
            D_800B4E24_roomModels[idx].areaMask = 0;
        }
        sp->flags |= 0x8000;
    }
    return 0;
}
