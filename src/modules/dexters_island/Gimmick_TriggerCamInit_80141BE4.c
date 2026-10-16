#include "ctx.h"
#include "game.h"
#include "roomobj.h"

typedef struct Actor {
    s16 type;                           // 0x00 SpawnEntry.type
    s16 state;                          // 0x02 SpawnEntry.state
    s16 roomObj;                        // 0x04 SpawnEntry.roomObj
    s16 timer;                          // frames since the camera started; the SE stops at 0x59
    s16 watchEntry;                     // spawn entry whose state 1 starts the camera (< 0 = disabled)
} Actor;

extern Game D_800EC410_game;

s32 Gimmick_TriggerCamInit_80141BE4(Actor *self) {
    s32 state;
    SpawnEntry *target;

    self->timer = 0;
    target = D_800EC410_game.gimmickEntries + self->watchEntry;
    state = target->state;
    if (state == 1) {
        self->state = state;
    } else {
        self->state = 0;
    }
    return 0;
}
