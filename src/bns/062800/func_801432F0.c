#include "ctx.h"
#include "game.h"

typedef struct {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
    s16 unk8;
} Actor;

typedef struct SpawnEntry {
    s16 unk0;
    s16 unk2;
    s16 pad[10];
} Entry;

extern Game D_800EC410;

s32 func_801432F0(Actor *arg0) {
    Entry *e;
    arg0->unk6 = 0;
    e = D_800EC410.spawnEntries + arg0->unk8;
    if (e->unk2 == 1) {
        arg0->unk2 = 3;
    } else {
        arg0->unk2 = 0;
    }
    return 0;
}
