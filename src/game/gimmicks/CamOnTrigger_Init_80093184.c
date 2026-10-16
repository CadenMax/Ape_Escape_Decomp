#include "ctx.h"
#include "game.h"
#include "roomobj.h"

typedef struct Unk93030 {
    s16 type;                           // 0x00 SpawnEntry.type
    s16 state;                          // 0x02 SpawnEntry.state: 0 waiting, 1 done
    s16 roomObj;                        // 0x04 SpawnEntry.roomObj
    s16 unk6;
    s16 watchEntry;                     // spawn entry whose state 1 starts the camera
    s16 unkA;
    s16 eventCam;                       // event camera number + 1
    s16 unkE;
    s16 unk10;
    s16 unk12;
    s16 unk14;
} Unk93030;

extern Game D_800EC410_game;

s32 CamOnTrigger_Init_80093184(Unk93030 *e) {
    SpawnEntry *target;
    s32 st;

    e->unk6 = 0;
    // unk14 != 0 starts in state 1 (done). Gimmicks_RestoreStates_8005AF6C restores unk14 from a save slot for types 10/39/41/42/45-48, where Gimmick_SaveState_8005B150 stores a nonzero value when the state was set
    if (e->unk14 == 0) {
        target = D_800EC410_game.gimmickEntries + e->watchEntry;
        st = target->state;
        if (st == 1) {
            e->state = st;
        } else {
            e->state = 0;
        }
    } else {
        e->state = 1;
    }
    return 0;
}
