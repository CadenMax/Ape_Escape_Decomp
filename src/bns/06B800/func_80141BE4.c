#include "ctx.h"
#include "game.h"

typedef struct SpawnEntry {
    s16 unk0;
    s16 unk2;
    s16 unk4[10];
} Thing;

typedef struct Actor {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
    s16 unk8;
} Actor;

extern Game D_800EC410;

s32 func_80141BE4(Actor *arg0) {
    s32 temp_v1;
    Thing *p;

    arg0->unk6 = 0;
    p = D_800EC410.spawnEntries + arg0->unk8;
    temp_v1 = p->unk2;
    if (temp_v1 == 1) {
        arg0->unk2 = temp_v1;
    } else {
        arg0->unk2 = 0;
    }
    return 0;
}
