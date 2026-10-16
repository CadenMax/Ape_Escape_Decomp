#include "ctx.h"
#include "game.h"
#include "roomobj.h"

typedef struct {
    s16 unk0;
    s16 state;                          // 0x02 SpawnEntry.state
    s16 unk4;
    s16 timer;                          // frame counter of the sequence
    s16 watchEntry;                     // spawn entry whose state 1 starts the sequence
} Actor;

extern Game D_800EC410_game;

s32 Gimmick_EventSeqInit_801432F0(Actor *self) {
    SpawnEntry *e;
    self->timer = 0;
    e = D_800EC410_game.gimmickEntries + self->watchEntry;
    if (e->state == 1) {
        self->state = 3;
    } else {
        self->state = 0;
    }
    return 0;
}
