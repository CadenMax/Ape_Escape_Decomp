#include "ctx.h"
#include "roommodel.h"
#include "game.h"
#include "roomobj.h"

typedef struct EntA {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
    s16 unk8;
    s16 unkA;
    s16 unkC;
} EntA;

extern Game D_800EC410_game;
extern RoomModel *D_800B4E24_roomModels;

s32 Gimmick_RiseAndHideInit_8013D19C(EntA *g) {
    s16 model;
    SpawnEntry *e;

    g->unk6 = 0;
    e = &D_800EC410_game.spawnEntries[g->unk8];
    if (e->state == 0) {
        g->unk2 = 0;
    } else {
        g->unk2 = 2;
        model = g->unkC;
        if (model >= 0) {
            D_800B4E24_roomModels[model].areaMask = 0;
        }
    }
    return 0;
}
