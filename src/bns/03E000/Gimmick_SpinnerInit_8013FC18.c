#include "ctx.h"
#include "game.h"
#include "roomobj.h"

extern Game D_800EC410_game;
extern s32 D_801413E8_spinnerSe;

s32 Gimmick_SpinnerInit_8013FC18(SpawnEntry *g) {
    RoomObj *e;

    e = &D_800EC410_game.roomObjs[g->roomObj];
    g->state = 0;
    g->unk6 = 0;
    g->unk14 = 0;
    D_801413E8_spinnerSe = -1;
    e->unk1C = 0;
    return 0;
}
