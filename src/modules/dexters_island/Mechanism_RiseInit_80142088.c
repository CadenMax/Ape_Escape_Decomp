#include "ctx.h"
#include "roommodel.h"
#include "game.h"
#include "roomobj.h"

typedef struct Actor {
    s16 type;                           // 0x00 Mechanism.type
    s16 state;                          // 0x02 Mechanism.state
    s16 roomObj;                        // 0x04 Mechanism.roomObj
    s16 raised;                         // how far above baseY it has risen (0 .. sizeY)
    s16 unk8;
    s16 frame;                          // model frame written to RoomModel.frame (0 .. 0x2000)
    s16 unkC;
    s16 unkE;
    s16 unk10;
    s16 unk12;
    s16 startState;                     // 4: start in state 4 (waiting; model header flag 0x2000 = frame set by code); anything else: start in the end state 1 (model hidden, collision off). on room re-entry Mechanisms_RestoreStates_8005AF6C writes the room's saved state here, so a risen entry stays risen (seen in PCSX-Redux, in-game tests round 14)
} Actor;

extern Game D_800EC410_game;
extern RoomModel *D_800B4E24_roomModels;

s32 Mechanism_RiseInit_80142088(Actor *self) {
    RoomObj *obj;
    int mode;
    int idx;

    obj = D_800EC410_game.roomObjs + self->roomObj;
    obj->baseX = obj->x;
    obj->baseY = obj->y;
    obj->baseZ = obj->z;
    mode = self->startState;
    if (mode == 4) {
        self->state = mode;
        self->raised = 0;
        self->frame = 0;
        idx = obj->model;
        if (idx >= 0) {
            *D_800B4E24_roomModels[idx].model |= 0x2000;
        }
    } else {
        self->state = 1;
        idx = obj->model;
        if (idx >= 0) {
            D_800B4E24_roomModels[idx].areaMask = 0;
        }

        obj->flags |= 0x8000;
    }

    return 0;
}
