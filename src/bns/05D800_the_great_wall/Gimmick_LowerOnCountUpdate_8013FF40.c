#include "ctx.h"
#include "game.h"
#include "roomobj.h"

typedef struct Arg {
    s16 type;                           // 0x00 SpawnEntry.type
    s16 state;                          // 0x02 SpawnEntry.state
    s16 roomObj;                        // 0x04 SpawnEntry.roomObj (index into D_800EC410_game.roomObjs)
    s16 unk6;
    s16 steps;                          // run ends when the box's unk32 step counter reaches steps * 2 + 1
    s16 watchEntry;                     // spawn entry whose count is compared with threshold
    s16 threshold;                      // count that starts the lowering (at the end of a capture)
    s16 eventCam;                       // event camera number + 1 (0 = none)
} Arg;

extern Game D_800EC410_game;

extern void Sound_PlaySE_800878D0(s32, RoomObj *);
extern void EventCam_Start_8004D3BC(s32);

s32 Gimmick_LowerOnCountUpdate_8013FF40(Arg *self) {
    RoomObj *obj;
    SpawnEntry *counter;
    s16 camId;

    obj = D_800EC410_game.roomObjs + self->roomObj;
    switch (self->state) {
    case 0:
        counter = D_800EC410_game.gimmickEntries + self->watchEntry;
        if ((counter->unk16 >= self->threshold) && (D_800EC410_game.playerMode == 8)) {
            self->state = 1;
        }
        break;
    case 1:
        if (D_800EC410_game.playerMode == 0) {
            obj->flags = (u16) ((obj->flags & 0xFFF0) | 2);
            self->state = 2;
            Sound_PlaySE_800878D0(0x9C, obj);
            camId = self->eventCam;
            if (camId > 0) {
                EventCam_Start_8004D3BC(camId - 1);
                D_800EC410_game.freezeFlags = 7;
            }
        }
        break;
    case 2:
        if (obj->unk32 >= ((self->steps * 2) + 1)) {
            obj->flags = (u16) ((obj->flags & 0xFFF0) | 1);
            self->state = 3;
        }
        break;
    }
    return 0;
}
