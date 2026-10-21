#include "ctx.h"
#include "roommodel.h"
#include "game.h"
#include "roomobj.h"

typedef struct Node {
    s16 type;                           // 0x00 Mechanism.type
    s16 state;                          // 0x02 Mechanism.state: 0 intact, 1 breaking (90 frames), 2 broken
    s16 roomObj;                        // 0x04 Mechanism.roomObj
    s16 counter;                        // state 0: frames touched (RoomObj.contact >= 0; not reset when contact stops), breaks when it exceeds contactLimit; state 1: frames since breaking, state 2 at 0x5B
    s16 list[4];                        // [0] nonzero at init = start broken (state 2, model hidden); [1..3] room objects switched to flag mode 1 when broken
    s16 unk10;
    s16 unk12;
    s16 targetEntry;                    // spawn entry whose unkA (Mechanism_SpinBar speed) this drives: each frame of state 1 it is set to targetEntry - targetEntry * counter / 90 (the formula uses this index itself as the start value), then 0 when broken
} Node;

extern Game D_800EC410_game;
extern RoomModel *D_800B4E24_roomModels;

s32 Mechanism_HitBreakInit_8013FC2C(Node *self) {
    RoomObj *obj;
    RoomObj *link;
    Mechanism *e;
    s16 tmp;
    s32 i;

    obj = &D_800EC410_game.roomObjs[self->roomObj];

    if (self->list[0] == 0) {
        self->state = 0;
        self->counter = 0;
    } else {
        self->state = 2;
        tmp = obj->model;
        if (tmp >= 0) {
            D_800B4E24_roomModels[tmp].areaMask = 0;
        }

        obj->flags |= 0x8000;

        for (i = 1; i < 4; i++) {
            tmp = self->list[i];
            if (tmp >= 0) {
                link = &D_800EC410_game.roomObjs[tmp];
                link->flags = (link->flags & 0xFFF0) | 1;
            }
        }

        tmp = self->targetEntry;
        if (tmp >= 0) {
            e = &D_800EC410_game.mechanisms[tmp];
            e->unkA = 0;
        }
    }

    return 0;
}
