#include "ctx.h"
#include "game.h"
#include "roomobj.h"

typedef struct Actor {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
    s16 unk8;
} Actor;

extern Game D_800EC410_game;

s32 Gimmick_TriggerCamInit_80141BE4(Actor *self) {
    s32 state;
    SpawnEntry *target;

    self->unk6 = 0;
    target = D_800EC410_game.spawnEntries + self->unk8;
    state = target->state;
    if (state == 1) {
        self->unk2 = state;
    } else {
        self->unk2 = 0;
    }
    return 0;
}
