#include "ctx.h"
#include "roommodel.h"
#include "game.h"
#include "roomobj.h"

typedef struct Arg0 {
    s16 unk0;
    s16 state;                          // 0x02 SpawnEntry.state
    s16 roomObj;                        // 0x04 SpawnEntry.roomObj, -1 = use the passed object
    s16 unk6;
    s16 watchEntry;                     // spawn entry whose state 1 (or D_800AFB04_poweredRideFlag) applies the change
    s16 mode;                           // 0 hide the model (and the object), 1 hidden until triggered then shown, 2 rebind the model from the table
    s16 model;                          // index into D_800B4E24_roomModels
    s16 mesh;                           // mesh bound to the model (RoomModel_BindFromTable_80015CE8 second argument, an index into Game.modelTable)
} Arg0;

extern Game D_800EC410_game;
extern s16 D_800AFB04_poweredRideFlag;
extern RoomModel *D_800B4E24_roomModels;

extern void RoomModel_BindFromTable_80015CE8(RoomModel *, s16, RoomObj *);

s32 Gimmick_ModelOnTriggerInit_801437B4(Arg0 *self, s32 arg1, RoomObj *arg2) {
    s32 idx;
    s32 mode;
    RoomObj *obj;
    SpawnEntry *e;

    obj = arg2;
    idx = self->roomObj;
    if (idx >= 0) {
        obj = D_800EC410_game.roomObjs + idx;
    }
    e = D_800EC410_game.gimmickEntries + self->watchEntry;
    if ((e->state == 1) || (D_800AFB04_poweredRideFlag == 1)) {
        mode = self->mode;
        self->state = 1;
        if (mode == 0) {
            D_800B4E24_roomModels[self->model].areaMask = 0;
            if (self->roomObj >= 0) {
                obj->flags |= 0x8000;
            }
        } else if (mode == 2) {
            RoomModel_BindFromTable_80015CE8(&D_800B4E24_roomModels[self->model], self->mesh, obj);
        }
    } else {
        self->state = 0;
        if (self->mode == 1) {
            D_800B4E24_roomModels[self->model].areaMask = 0;
        }
    }
    return 0;
}
