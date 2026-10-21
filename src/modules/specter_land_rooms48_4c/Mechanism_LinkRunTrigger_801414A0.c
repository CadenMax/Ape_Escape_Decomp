#include "ctx.h"
#include "roommodel.h"
#include "game.h"
#include "roomobj.h"

typedef struct Arg {
    s16 type;                           // 0x00 Mechanism.type
    s16 state;                          // 0x02 Mechanism.state
    s16 roomObj;                        // 0x04 Mechanism.roomObj
    s16 unk6;
    s16 unk8;
    s16 linked;                         // first linked spawn entry of the chain (each entry's unkA is the next), -1 = none
    s16 unkC;
    s16 prevX;                          // room object x as of the last carry step (Mechanism_CarryLinked_80094C4C prevPos)
    s16 prevY;                          // room object y as of the last carry step
    s16 prevZ;                          // room object z as of the last carry step
} Arg;

extern Game D_800EC410_game;
extern RoomModel *D_800B4E24_roomModels;

extern void EventCam_Start_8004D3BC(s32);

s32 Mechanism_LinkRunTrigger_801414A0(Arg *self) {
    RoomObj *obj;
    Mechanism *node;
    s32 idx;

    if (self->roomObj < 0) {
        return 0;
    }

    EventCam_Start_8004D3BC(0);

    D_800EC410_game.freezeFlags = 7;
    obj = &D_800EC410_game.roomObjs[self->roomObj];
    self->state = 1;

    if (obj->model >= 0) {
        D_800B4E24_roomModels[obj->model].areaMask = 0xFFFF;
    }

    obj->flags = (obj->flags & 0xFFF0) | 2;
    self->prevX = obj->x;
    idx = self->linked;
    self->prevY = obj->y;
    self->prevZ = obj->z;

    if (idx >= 0) {
        do {
            node = &D_800EC410_game.mechanisms[idx];
            obj = &D_800EC410_game.roomObjs[node->roomObj];
            if (obj->model >= 0) {
                D_800B4E24_roomModels[obj->model].areaMask = 0xFFFF;
            }

            idx = node->unkA;
        } while (idx >= 0);
    }

    return 0;
}
