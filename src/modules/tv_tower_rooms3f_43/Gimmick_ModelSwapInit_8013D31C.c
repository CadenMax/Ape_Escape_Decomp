#include "ctx.h"
#include "roommodel.h"
#include "game.h"
#include "roomobj.h"

typedef struct Actor {
    s16 type;                           // 0x00 SpawnEntry.type
    s16 state;                          // 0x02 SpawnEntry.state
    s16 roomObj;                        // 0x04 SpawnEntry.roomObj
    s16 unk6;
    s16 watchEntry;                     // spawn entry whose state 1 swaps the model
    s16 unkA;
    s16 model;                          // room model swapped (D_800B4E24_roomModels index, < 0 = none)
    s16 mesh;                           // table mesh bound to it; < 0 hides the model instead
} Actor;

extern Game D_800EC410_game;
extern RoomModel *D_800B4E24_roomModels;
extern void RoomModel_BindFromTable_80015CE8(RoomModel *, s32);

s32 Gimmick_ModelSwapInit_8013D31C(Actor *g) {
    s32 idx;
    s32 sub;
    SpawnEntry *e;

    g->unk6 = 0;
    e = &D_800EC410_game.gimmickEntries[g->watchEntry];
    if (e->state == 0) {
        g->state = 0;
    } else {
        idx = g->model;
        g->state = 1;
        if (idx >= 0) {
            sub = g->mesh;
            if (sub >= 0) {
                RoomModel_BindFromTable_80015CE8(&D_800B4E24_roomModels[idx], sub);
            } else {
                D_800B4E24_roomModels[idx].areaMask = 0;
            }
        }
    }
    return 0;
}
