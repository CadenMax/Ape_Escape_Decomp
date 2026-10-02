#include "ctx.h"
#include "game.h"
#include "roomobj.h"

typedef struct Arg8014205C {
    s16 unk0;
    s16 state;                          // 0x02 SpawnEntry.state
    s16 roomObj;                        // 0x04 SpawnEntry.roomObj
    s16 unk6;
    s16 watchEntry;                     // spawn entry whose state 1 starts the object (event camera, freezeFlags 7)
    s16 unkA;
    s16 stopStep;                       // half the room object's unk32 (path step counter on path kinds) at which it stops: flags mode 1, state 2
} Arg8014205C;

extern Game D_800EC410_game;
extern void EventCam_Start_8004D3BC(s32, Arg8014205C *, s32);

s32 Gimmick_RunOnTriggerUpdate_8014205C(Arg8014205C *self) {
    RoomObj *obj;
    SpawnEntry *e;
    int state;

    obj = &D_800EC410_game.roomObjs[self->roomObj];
    switch (self->state) {
    case 0:
        e = &D_800EC410_game.gimmickEntries[self->watchEntry];
        state = e->state;
        if (state == 1) {
            self->state = state;
            obj->flags = (obj->flags & 0xFFF0) | 2;
            EventCam_Start_8004D3BC(0, self, 1);
            D_800EC410_game.freezeFlags = 7;
        }
        break;
    case 1:
        if (obj->unk32 >= self->stopStep * 2) {
            obj->flags = (obj->flags & 0xFFF0) | 1;
            self->state = 2;
        }
        break;
    case 2:
        break;
    }
    return 0;
}
