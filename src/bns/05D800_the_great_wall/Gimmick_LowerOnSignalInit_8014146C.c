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

s32 Gimmick_LowerOnSignalInit_8014146C(Arg *self) {
    RoomObj *obj;
    SpawnEntry *signal;

    obj = &D_800EC410_game.roomObjs[self->unk04];
    obj->baseX = obj->x;
    obj->baseY = obj->y;
    obj->baseZ = obj->z;
    signal = &D_800EC410_game.spawnEntries[self->unk08];
    if (signal->state == 3) {
        self->unk02 = 2;
        if (obj->model >= 0) {
            D_800B4E24_roomModels[obj->model].posY -= obj->sizeY;
        }
        obj->y -= obj->sizeY;
    } else {
        self->unk02 = 0;
        self->unk06 = 0;
    }
    return 0;
}
