#include "ctx.h"
#include "roommodel.h"
#include "game.h"
#include "roomobj.h"

extern Game D_800EC410_game;
extern RoomModel *D_800B4E24_roomModels;

s32 ReflectWall_Init_80093F54(SpawnEntry *arg0) {
    RoomObj *item;

    item = &D_800EC410_game.roomObjs[arg0->roomObj];
    if (arg0->unk8 >= 4) {
        item->flags |= 0x8000;
    }
    if (item->model >= 0) {
        *D_800B4E24_roomModels[item->model].model |= 0x2000;
    }
    arg0->state = 0;
    arg0->unk6 = 0;
    return 0;
}
