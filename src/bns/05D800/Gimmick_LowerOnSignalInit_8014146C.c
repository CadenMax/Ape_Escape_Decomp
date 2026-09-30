#include "ctx.h"
#include "roommodel.h"
#include "game.h"
#include "roomobj.h"

typedef struct Arg {
    s16 unk00;
    s16 unk02;
    s16 unk04;
    s16 unk06;
    s16 unk08;
} Arg;

extern Game D_800EC410_game;
extern RoomModel *D_800B4E24_roomModels;

s32 Gimmick_LowerOnSignalInit_8014146C(Arg *arg0) {
    RoomObj *obj;
    SpawnEntry *o2;

    obj = &D_800EC410_game.roomObjs[arg0->unk04];
    obj->baseX = obj->x;
    obj->baseY = obj->y;
    obj->baseZ = obj->z;
    o2 = &D_800EC410_game.spawnEntries[arg0->unk08];
    if (o2->state == 3) {
        arg0->unk02 = 2;
        if (obj->model >= 0) {
            D_800B4E24_roomModels[obj->model].posY -= obj->sizeY;
        }
        obj->y -= obj->sizeY;
    } else {
        arg0->unk02 = 0;
        arg0->unk06 = 0;
    }
    return 0;
}
