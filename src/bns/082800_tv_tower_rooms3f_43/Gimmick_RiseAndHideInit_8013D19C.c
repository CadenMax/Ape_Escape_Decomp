#include "ctx.h"
#include "roommodel.h"
#include "game.h"
#include "roomobj.h"

typedef struct EntA {
    s16 type;                           // 0x00 SpawnEntry.type
    s16 state;                          // 0x02 SpawnEntry.state
    s16 roomObj;                        // 0x04 SpawnEntry.roomObj
    s16 offsetY;                        // y offset added to startY
    s16 watchEntry;                     // spawn entry whose state starts the move
    s16 unkA;
    s16 model;                          // room model moved and hidden (D_800B4E24_roomModels index)
} EntA;

extern Game D_800EC410_game;
extern RoomModel *D_800B4E24_roomModels;

s32 Gimmick_RiseAndHideInit_8013D19C(EntA *g) {
    s16 model;
    SpawnEntry *e;

    g->offsetY = 0;
    e = &D_800EC410_game.gimmickEntries[g->watchEntry];
    if (e->state == 0) {
        g->state = 0;
    } else {
        g->state = 2;
        model = g->model;
        if (model >= 0) {
            D_800B4E24_roomModels[model].areaMask = 0;
        }
    }
    return 0;
}
