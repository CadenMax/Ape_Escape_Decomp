#include "ctx.h"
#include "roommodel.h"
#include "game.h"
#include "roomobj.h"

extern Game D_800EC410_game;
extern RoomModel *D_800B4E24_roomModels;

s32 Gimmick_PathChainStart_8013DC70(s32 arg0, s16 arg1) {
    SpawnEntry *a;
    RoomObj *b;
    s16 idx;

    a = &D_800EC410_game.spawnEntries[arg0];
    b = &D_800EC410_game.roomObjs[a->roomObj];
    b->flags = (b->flags & 0xFFF0) | 2;
    if (a->unk8 == 0) {
        idx = b->model;
        if (idx >= 0) {
            D_800B4E24_roomModels[idx].areaMask = 0xFFFF;
        }
    }
    a->state = arg1;
    return 0;
}
