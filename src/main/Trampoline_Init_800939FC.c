#include "ctx.h"
#include "roommodel.h"
#include "game.h"
#include "roomobj.h"

extern Game D_800EC410_game;
extern RoomModel *D_800B4E24_roomModels;

s32 Trampoline_Init_800939FC(SpawnEntry *arg0) {
    RoomObj *item;

    item = &D_800EC410_game.roomObjs[arg0->roomObj];
    arg0->state = 0;
    arg0->unk6 = 0;
    if (arg0->unkC > 0) {
        *D_800B4E24_roomModels[item->model].model |= 0x2000;
    }
    return 0;
}
