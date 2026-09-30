#include "ctx.h"
#include "game.h"
#include "roomobj.h"

typedef struct {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
    s16 unk8;
} Actor;

extern Game D_800EC410_game;

s32 Gimmick_EventSeqInit_801432F0(Actor *self) {
    SpawnEntry *e;
    self->unk6 = 0;
    e = D_800EC410_game.spawnEntries + self->unk8;
    if (e->state == 1) {
        self->unk2 = 3;
    } else {
        self->unk2 = 0;
    }
    return 0;
}
