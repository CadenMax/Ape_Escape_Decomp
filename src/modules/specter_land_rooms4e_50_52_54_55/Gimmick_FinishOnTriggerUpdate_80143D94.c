#include "ctx.h"
#include "game.h"
#include "roomobj.h"

typedef struct Actor {
    s16 unk0;
    s16 state;                          // 0x02 SpawnEntry.state
    s8  unk4[8];
    s16 watchEntry;                     // spawn entry whose state 1 moves this one to state 5
} Actor;

extern Game D_800EC410_game;

s32 Gimmick_FinishOnTriggerUpdate_80143D94(Actor *self) {
    Actor *actor = self;
    SpawnEntry *e;

    if (actor->state == 0) {
        e = D_800EC410_game.gimmickEntries + actor->watchEntry;
        if (e->state == 1) {
            actor->state = 5;
        }
    }
    return 0;
}
