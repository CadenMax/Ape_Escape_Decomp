#include "ctx.h"
#include "roommodel.h"
#include "game.h"
#include "roomobj.h"

extern Game D_800EC410_game;
extern RoomModel *D_800B4E24_roomModels;

s32 Trampoline_Init_800939FC(SpawnEntry *e) {
    RoomObj *obj;

    obj = &D_800EC410_game.roomObjs[e->roomObj];
    e->state = 0;
    e->unk6 = 0;
    if (e->unkC > 0) {
        *D_800B4E24_roomModels[obj->model].model |= 0x2000;
    }
    return 0;
}
