#include "ctx.h"
#include "roommodel.h"
#include "game.h"
#include "roomobj.h"

typedef struct Task {
    s16 unk0;
    s16 state;                          // 0x02 Mechanism.state
    s16 roomObj;                        // 0x04 Mechanism.roomObj
    s16 timer;                          // grow frame counter (the Update compares it with duration)
    s16 watchEntry;                     // spawn entry whose state 1 starts the grow-in
} Task;

extern Game D_800EC410_game;
extern RoomModel *D_800B4E24_roomModels;

s32 Mechanism_GrowInInit_80144438(Task *self) {
    RoomObj *obj;
    Mechanism *trigger;
    s32 model;

    obj = &D_800EC410_game.roomObjs[self->roomObj];
    trigger = &D_800EC410_game.mechanisms[self->watchEntry];
    if (trigger->state == 1) {
        self->state = 2;
    } else {
        model = obj->model;
        obj->flags |= 0x8000;

        if (model >= 0) {
            D_800B4E24_roomModels[model].areaMask = 0;
        }

        self->state = 0;
        self->timer = 0;
        obj->unk32 = obj->sizeX;
        obj->unk34 = obj->sizeY;
        obj->unk36 = obj->sizeZ;
    }

    return 0;
}
