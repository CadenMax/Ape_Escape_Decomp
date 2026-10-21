#include "ctx.h"
#include "roommodel.h"
#include "game.h"
#include "roomobj.h"

typedef struct Arg {
    s16 type;                           // 0x00 Mechanism.type
    s16 state;                          // 0x02 Mechanism.state
    s16 roomObj;                        // 0x04 Mechanism.roomObj
    s16 raised;                         // how far above baseY it has risen (0 .. sizeY)
    s16 unk8;
    s16 frame;                          // model frame written to RoomModel.frame (0 .. 0x2000)
} Arg;

extern Game D_800EC410_game;
extern RoomModel *D_800B4E24_roomModels;

s32 Mechanism_RiseLowerInit_80141DB8(Arg *self) {
    RoomObj *obj;
    s16 idx;

    obj = D_800EC410_game.roomObjs + self->roomObj;
    obj->baseX = obj->x;
    obj->baseY = obj->y;
    obj->baseZ = obj->z;
    self->state = 4;
    self->raised = 0;
    self->frame = 0;
    idx = obj->model;
    if (idx >= 0) {
        *D_800B4E24_roomModels[idx].model |= 0x2000;
    }

    return 0;
}
