#include "ctx.h"
#include "game.h"
#include "roomobj.h"

typedef struct Arg8009309C {
    s16 type;                           // 0x00 SpawnEntry.type
    s16 state;                          // 0x02 SpawnEntry.state
    s16 roomObj;                        // 0x04 SpawnEntry.roomObj
    s16 unk6;
    s16 watchEntry;                     // spawn entry whose count (unk16) is compared with threshold
    s16 threshold;                      // count at which the camera starts
    s16 eventCam;                       // event camera number + 1
    s16 unkE;
} Arg8009309C;

extern Game D_800EC410_game;
extern void EventCam_Start_8004D3BC(s32);

s32 CamOnCount_Update_8009309C(Arg8009309C *e) {
    s16 idx;
    SpawnEntry *target;

    idx = e->watchEntry;
    if (idx < 0) {
        return 0;
    }
    switch (e->state) {
    case 0:
        target = &D_800EC410_game.gimmickEntries[idx];
        if ((target->unk16 >= e->threshold) && (D_800EC410_game.playerMode == 8)) {
            e->state = 1;
        }
        break;
    case 1:
        if (D_800EC410_game.playerMode == 0) {
            EventCam_Start_8004D3BC(e->eventCam - 1);
            D_800EC410_game.freezeFlags = 7;
            e->state = 2;
        }
        break;
    case 2:
        break;
    }
    return 0;
}
