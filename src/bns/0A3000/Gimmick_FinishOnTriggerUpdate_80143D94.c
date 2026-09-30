#include "ctx.h"
#include "game.h"
#include "roomobj.h"

typedef struct Actor {
    s16 unk0;
    s16 unk2;
    s8  unk4[8];
    s16 unkC;
} Actor;

extern Game D_800EC410_game;

s32 Gimmick_FinishOnTriggerUpdate_80143D94(Actor *arg0) {
    Actor *actor = arg0;
    SpawnEntry *p;

    if (actor->unk2 == 0) {
        p = D_800EC410_game.spawnEntries + actor->unkC;
        if (p->state == 1) {
            actor->unk2 = 5;
        }
    }
    return 0;
}
