#include "ctx.h"
#include "game.h"
#include "roomobj.h"

typedef struct {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
    s16 unk8;
    s16 unkA;
    s16 unkC;
    s16 unkE;
} Arg;

extern Game D_800EC410_game;

s32 Gimmick_StepPathLiftInitReady_8013D8D8(Arg *arg0) {
    RoomObj *a;
    SpawnEntry *b;

    a = &D_800EC410_game.roomObjs[arg0->unk4];
    a->flags = (a->flags & 0xFFF0) | 1;
    b = &D_800EC410_game.spawnEntries[arg0->unkE];
    b->state = 5;
    arg0->unk2 = 1;
    arg0->unk6 = 0;
    return 0;
}
