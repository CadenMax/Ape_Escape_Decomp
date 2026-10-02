#include "ctx.h"
#include "game.h"
#include "roomobj.h"

typedef struct Arg {
    s16 type;                           // 0x00 SpawnEntry.type
    s16 state;                          // 0x02 SpawnEntry.state
    s16 roomObj;                        // 0x04 SpawnEntry.roomObj
    s16 unk6;
    s16 watchEntry;                     // spawn entry whose count is compared with threshold (< 0 = disabled)
    s16 threshold;                      // count at which it fires (while Game.playerMode is 8)
    s16 eventCam;                       // event camera number + 1
    s16 target;                         // spawn entry set to state 5 when it fires
} Arg;

extern Game D_800EC410_game;
extern void EventCam_Start_8004D3BC(s32);
extern void Sound_PlaySE_800878D0(s32);

s32 Gimmick_CountUnlockUpdate_80141AD0(Arg *self) {
    s16 idx;
    SpawnEntry *sp;

    idx = self->watchEntry;
    if (idx < 0) {
        return 0;
    }
    switch (self->state) {
    case 0:
        sp = (SpawnEntry *)((u8 *)D_800EC410_game.gimmickEntries + idx * sizeof(SpawnEntry));
        if ((sp->count >= self->threshold) && (D_800EC410_game.playerMode == 8)) {
            self->state = 1;
        }
        break;
    case 1:
        if (D_800EC410_game.playerMode == 0) {
            sp = (SpawnEntry *)((u8 *)D_800EC410_game.gimmickEntries + self->target * sizeof(SpawnEntry));
            sp->state = 5;
            EventCam_Start_8004D3BC(self->eventCam - 1);
            D_800EC410_game.freezeFlags = 7;
            self->state = 2;
            Sound_PlaySE_800878D0(0x80);
        }
        break;
    case 2:
        break;
    }
    return 0;
}
