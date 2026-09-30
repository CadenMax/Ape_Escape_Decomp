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

s32 Gimmick_TriggerCamInit_80141BE4(Actor *arg0) {
    s32 temp_v1;
    SpawnEntry *p;

    arg0->unk6 = 0;
    p = D_800EC410_game.spawnEntries + arg0->unk8;
    temp_v1 = p->state;
    if (temp_v1 == 1) {
        arg0->unk2 = temp_v1;
    } else {
        arg0->unk2 = 0;
    }
    return 0;
}
