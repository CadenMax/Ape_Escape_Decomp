#include "ctx.h"
#include "roommodel.h"
#include "game.h"
#include "roomobj.h"

typedef struct Arg {
    s16 unk00;
    s16 state;                          // 0x02 SpawnEntry.state
    s16 roomObj;                        // 0x04 SpawnEntry.roomObj (index into D_800EC410_game.roomObjs)
    s16 raised;                        // how far above baseY it has risen (y grows down: y = baseY - raised)
    s16 watchEntry;                     // spawn entry whose state 2 raises it (state 3 at init: already raised)
} Arg;

extern Game D_800EC410_game;
extern RoomModel *D_800B4E24_roomModels;

s32 Gimmick_RiseOnSignalInit_8014146C(Arg *self) {
    RoomObj *obj;
    SpawnEntry *signal;

    obj = &D_800EC410_game.roomObjs[self->roomObj];
    obj->baseX = obj->x;
    obj->baseY = obj->y;
    obj->baseZ = obj->z;
    signal = &D_800EC410_game.gimmickEntries[self->watchEntry];
    if (signal->state == 3) {
        self->state = 2;
        if (obj->model >= 0) {
            D_800B4E24_roomModels[obj->model].posY -= obj->sizeY;
        }
        obj->y -= obj->sizeY;
    } else {
        self->state = 0;
        self->raised = 0;
    }
    return 0;
}
