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

s32 Gimmick_StepPathLiftInitReady_8013D8D8(Arg *g) {
    RoomObj *obj;
    SpawnEntry *e;

    obj = &D_800EC410_game.roomObjs[g->unk4];
    obj->flags = (obj->flags & 0xFFF0) | 1;
    e = &D_800EC410_game.spawnEntries[g->unkE];
    e->state = 5;
    g->unk2 = 1;
    g->unk6 = 0;
    return 0;
}
