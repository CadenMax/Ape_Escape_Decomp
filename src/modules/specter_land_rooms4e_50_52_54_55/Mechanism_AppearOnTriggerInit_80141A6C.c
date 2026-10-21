#include "ctx.h"
#include "roommodel.h"
#include "game.h"
#include "roomobj.h"

typedef struct Ctrl {
    s16 unk0;
    s16 state;                          // 0x02 Mechanism.state
    s16 roomObj;                        // 0x04 Mechanism.roomObj
    s16 unk6;
    s16 unk8;
    s16 watchEntry;                     // spawn entry whose state 1 makes the object appear (-1 = none)
    s16 unkC;
    s16 unkE;
    s16 unk10;
    s16 unk12;
    s16 unk14;
    s16 count;                          // 0x16 Mechanism.unk16; set -1 here when the watched entry is not on, not read by this mechanism
} Ctrl;

extern Game D_800EC410_game;
extern RoomModel *D_800B4E24_roomModels;

s32 Mechanism_AppearOnTriggerInit_80141A6C(Ctrl *self) {
    s32 mdl;
    s32 st;
    s32 idx;
    RoomObj *obj;
    Mechanism *trig;

    obj = D_800EC410_game.roomObjs + self->roomObj;
    mdl = obj->model;
    obj->flags = (obj->flags & 0xFFF0) | 1;

    if (mdl >= 0) {
        D_800B4E24_roomModels[mdl].areaMask = 0;
    }

    idx = self->watchEntry;
    self->unk6 = 0;

    if (idx >= 0) {
        trig = D_800EC410_game.mechanisms + idx;
        st = trig->state;
        if (st == 1) {
            mdl = obj->model;
            if (mdl >= 0) {
                D_800B4E24_roomModels[mdl].areaMask = 0xFFFF;
            }

            obj->flags = (obj->flags & 0xFFF0) | 2;
            self->state = st;
            return 0;
        }
    }

    self->state = 0;
    self->count = -1;
    return 0;
}
