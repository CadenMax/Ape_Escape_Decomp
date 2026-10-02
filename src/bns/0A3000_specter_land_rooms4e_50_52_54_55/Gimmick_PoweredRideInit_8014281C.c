#include "ctx.h"
#include "roommodel.h"
#include "game.h"
#include "roomobj.h"

typedef struct {
    s16 unk0;
    s16 state;                          // 0x02 SpawnEntry.state; 3 when the watched entry is already 1, else 0
    s16 roomObj;                        // 0x04 SpawnEntry.roomObj
    s16 unk6;
    s16 watchEntry;                     // spawn entry whose state 1 powers the ride and sets D_800AFB04_poweredRideFlag
    s16 unkA;
    s16 unkC;
    s16 unkE;
    s16 hideEntry;                      // spawn entry whose room object is hidden (flag 0x8000, model areaMask 0) at init when already powered
} Arg;

extern Game D_800EC410_game;
extern s16 D_800AFB04_poweredRideFlag;
extern RoomModel *D_800B4E24_roomModels;

s32 Gimmick_PoweredRideInit_8014281C(Arg *self) {
    RoomObj *obj;
    RoomObj *switchObj;
    SpawnEntry *e;
    s32 state;
    s32 idx;

    obj = &D_800EC410_game.roomObjs[self->roomObj];
    obj->flags = (obj->flags & 0xFFF0) | 1;
    e = &D_800EC410_game.gimmickEntries[self->watchEntry];
    state = e->state;
    if (state == 1) {
        self->state = 3;
        D_800AFB04_poweredRideFlag = state;
        e = &D_800EC410_game.gimmickEntries[self->hideEntry];
        switchObj = &D_800EC410_game.roomObjs[e->roomObj];
        idx = switchObj->model;
        switchObj->flags |= 0x8000;
        if (idx >= 0) {
            D_800B4E24_roomModels[idx].areaMask = 0;
        }
    } else {
        self->state = 0;
        D_800AFB04_poweredRideFlag = 0;
    }
    self->unk6 = 0;
    return 0;
}
