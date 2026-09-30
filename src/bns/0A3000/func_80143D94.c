#include "ctx.h"
#include "game.h"

typedef struct SpawnEntry {
    s16 unk0;
    s16 unk2;
    s8  unk4[0x14];
} Unk18;

typedef struct Actor {
    s16 unk0;
    s16 unk2;
    s8  unk4[8];
    s16 unkC;
} Actor;

extern Game D_800EC410;

s32 func_80143D94(Actor *arg0) {
    Actor *actor = arg0;
    Unk18 *p;

    if (actor->unk2 == 0) {
        p = D_800EC410.spawnEntries + actor->unkC;
        if (p->unk2 == 1) {
            actor->unk2 = 5;
        }
    }
    return 0;
}
